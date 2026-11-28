import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;
import ghidra.util.task.TaskMonitor;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.Iterator;
import java.util.List;
import java.util.Set;

/**
 * Export a reproducible, text-only map of an analyzed SH7058 ROM.
 *
 * Usage (analyzeHeadless -process <project> <program> -scriptPath <dir>
 *        -postScript ExportFullMap.java "<outDir>" "<mapFile>" "<decompAddressesFile>"):
 *   args[0] = output directory
 *   args[1] = optional IDA/HEW .map file whose publics are applied as symbols
 *   args[2] = optional file with one function-entry address per line for decompilation
 *
 * Nothing in the Ghidra program is assumed to be correctly named: symbols already
 * present are kept unless they are auto-generated FUN_/thunk_FUN_ names.
 */
public class ExportFullMap extends GhidraScript {

    private Address addr(long v) {
        return currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(v);
    }

    private static String hex(Address a) {
        return a == null ? "-" : String.format("%08X", a.getOffset());
    }

    private static String safe(String s) {
        if (s == null) return "";
        return s.replace('\t', ' ').replace('\n', ' ').replace('\r', ' ');
    }

    /** Apply the public-symbol table of a HEW/IDA .map file. */
    private int applyMap(String mapPath) throws Exception {
        if (mapPath == null || mapPath.isEmpty()) return 0;
        int applied = 0;
        FunctionManager fm = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();
        try (BufferedReader r = new BufferedReader(new FileReader(mapPath))) {
            String line;
            while ((line = r.readLine()) != null) {
                String[] f = line.trim().split("\\s+");
                if (f.length < 2 || !f[0].contains(":")) continue;
                String[] seg = f[0].split(":");
                long off;
                try { off = Long.parseLong(seg[1], 16); } catch (NumberFormatException e) { continue; }
                String name = f[1];
                if (name.equals("ROM") || name.equals("RAM") || name.equals("Name")) continue;
                Address a = addr(off);
                Function fn = fm.getFunctionAt(a);
                if (fn != null) {
                    String cur = fn.getName();
                    if (cur.startsWith("FUN_") || cur.startsWith("thunk_FUN_") || cur.startsWith("LOCAL_")) {
                        try { fn.setName(name, SourceType.IMPORTED); applied++; }
                        catch (Exception ignored) { }
                    }
                } else {
                    boolean exists = false;
                    for (Symbol s : st.getSymbols(a)) {
                        if (s.getName().equals(name)) { exists = true; break; }
                    }
                    if (!exists) {
                        try { st.createLabel(a, name, SourceType.IMPORTED); applied++; }
                        catch (Exception ignored) { }
                    }
                }
            }
        }
        return applied;
    }

    private int writeRef(PrintWriter pw, Reference ref, Set<String> seen) {
        Address from = ref.getFromAddress(), to = ref.getToAddress();
        String key = hex(from) + ":" + hex(to) + ":" + ref.getReferenceType();
        if (!seen.add(key)) return 0;
        Function ff = currentProgram.getFunctionManager().getFunctionContaining(from);
        Function tf = currentProgram.getFunctionManager().getFunctionContaining(to);
        pw.printf("%s\t%s\t%s\t%s\t%s\t%b%n", hex(from),
                ff == null ? "-" : safe(ff.getName()), hex(to),
                tf == null ? "-" : safe(tf.getName()),
                ref.getReferenceType(), ref.getReferenceType().isCall());
        return 1;
    }

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) throw new IllegalArgumentException("need output directory argument");
        File outDir = new File(args[0]);
        if (!outDir.exists() && !outDir.mkdirs()) throw new Exception("cannot create " + outDir);
        String mapPath = args.length > 1 ? args[1] : null;
        String decompPath = args.length > 2 ? args[2] : null;

        int applied = applyMap(mapPath);
        println("Applied " + applied + " map symbols");

        FunctionManager fm = currentProgram.getFunctionManager();
        List<Function> funcs = new ArrayList<>();
        for (Iterator<Function> it = fm.getFunctions(true); it.hasNext();) funcs.add(it.next());
        println("Functions: " + funcs.size());

        // ---- functions.tsv -------------------------------------------------
        try (PrintWriter pw = new PrintWriter(new File(outDir, "functions_full.tsv"))) {
            pw.println("entry\tname\tsize\tbytes\tcallers\tcallees\tsignature");
            for (Function f : funcs) {
                pw.printf("%s\t%s\t%d\t%d\t%d\t%d\t%s%n",
                        hex(f.getEntryPoint()), safe(f.getName()),
                        f.getBody().getNumAddresses(),
                        f.getBody().getNumAddresses(),
                        f.getCallingFunctions(monitor).size(),
                        f.getCalledFunctions(monitor).size(),
                        safe(f.getSignature().getPrototypeString()));
            }
        }

        // ---- callgraph.tsv (resolved static edges) -------------------------
        try (PrintWriter pw = new PrintWriter(new File(outDir, "callgraph.tsv"))) {
            pw.println("caller\tcaller_name\tcallee\tcallee_name");
            for (Function f : funcs) {
                for (Function callee : f.getCalledFunctions(monitor)) {
                    pw.printf("%s\t%s\t%s\t%s%n", hex(f.getEntryPoint()), safe(f.getName()),
                            hex(callee.getEntryPoint()), safe(callee.getName()));
                }
            }
        }

        // ---- symbols.tsv ---------------------------------------------------
        try (PrintWriter pw = new PrintWriter(new File(outDir, "symbols.tsv"))) {
            pw.println("address\tname\ttype\tsource\tnamespace");
            for (Iterator<Symbol> it = currentProgram.getSymbolTable().getAllSymbols(true); it.hasNext();) {
                Symbol s = it.next();
                pw.printf("%s\t%s\t%s\t%s\t%s%n", hex(s.getAddress()), safe(s.getName()),
                        s.getSymbolType(), s.getSource(),
                        safe(s.getParentNamespace() == null ? "" : s.getParentNamespace().getName()));
            }
        }

        // ---- data_items.tsv ------------------------------------------------
        try (PrintWriter pw = new PrintWriter(new File(outDir, "data_items.tsv"))) {
            pw.println("address\tname\ttype\tsize\tvalue");
            for (Iterator<Data> it = currentProgram.getListing().getDefinedData(true); it.hasNext();) {
                Data d = it.next();
                String label = "-";
                Symbol[] ss = currentProgram.getSymbolTable().getSymbols(d.getAddress());
                if (ss.length > 0) label = safe(ss[0].getName());
                String value;
                try { value = d.getDefaultValueRepresentation(); }
                catch (Exception e) { value = ""; }
                pw.printf("%s\t%s\t%s\t%d\t%s%n", hex(d.getAddress()), label,
                        safe(d.getDataType().getName()), d.getLength(), safe(value));
            }
        }

        // ---- memory_blocks.tsv ---------------------------------------------
        try (PrintWriter pw = new PrintWriter(new File(outDir, "memory_blocks.tsv"))) {
            pw.println("name\tstart\tend\tsize\tread\twrite\texec\tinitialized");
            for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
                pw.printf("%s\t%s\t%s\t%d\t%b\t%b\t%b\t%b%n", safe(b.getName()),
                        hex(b.getStart()), hex(b.getEnd()), b.getSize(),
                        b.isRead(), b.isWrite(), b.isExecute(), b.isInitialized());
            }
        }

        // ---- xrefs_all.tsv -------------------------------------------------
        ReferenceManager rm = currentProgram.getReferenceManager();
        int xrefCount = 0;
        try (PrintWriter pw = new PrintWriter(new File(outDir, "xrefs_all.tsv"))) {
            pw.println("from\tfrom_function\tto\tto_function\ttype\tcall");
            // Ghidra 12.2 no longer exposes a global Reference iterator; walk
            // every instruction and defined data object and collect their refs.
            Set<String> seen = new HashSet<>();
            InstructionIterator ii = currentProgram.getListing().getInstructions(true);
            while (ii.hasNext()) {
                Instruction ins = ii.next();
                for (Reference ref : rm.getReferencesFrom(ins.getAddress())) {
                    xrefCount += writeRef(pw, ref, seen);
                }
            }
            for (Iterator<Data> di = currentProgram.getListing().getDefinedData(true); di.hasNext();) {
                for (Reference ref : rm.getReferencesFrom(di.next().getAddress())) {
                    xrefCount += writeRef(pw, ref, seen);
                }
            }
        }
        println("References: " + xrefCount);

        // ---- key function decompilations -----------------------------------
        if (decompPath != null && !decompPath.isEmpty()) {
            DecompInterface dec = new DecompInterface();
            dec.toggleCCode(true);
            dec.openProgram(currentProgram);
            try (BufferedReader r = new BufferedReader(new FileReader(decompPath))) {
                String line;
                while ((line = r.readLine()) != null) {
                    line = line.trim();
                    int hash = line.indexOf('#');
                    if (hash >= 0) line = line.substring(0, hash).trim();
                    if (line.isEmpty()) continue;
                    long v;
                    try { v = Long.decode(line); } catch (NumberFormatException e) { continue; }
                    Address a = addr(v);
                    Function f = fm.getFunctionAt(a);
                    if (f == null) {
                        println("no function at " + line);
                        continue;
                    }
                    DecompileResults res = dec.decompileFunction(f, 180, monitor);
                    String c = (res != null && res.decompileCompleted())
                            ? res.getDecompiledFunction().getC()
                            : "FAILED: " + (res == null ? "null" : res.getErrorMessage());
                    String fname = String.format("%08X", v) + "_" + safe(f.getName()).replaceAll("[^A-Za-z0-9_]", "_");
                    try (PrintWriter dpw = new PrintWriter(new File(outDir, "decomp_" + fname + ".c"))) {
                        dpw.println("/* " + safe(f.getName()) + " @ " + a + " */");
                        dpw.println(c);
                    }
                }
            }
            dec.dispose();
        }
        println("Export complete -> " + outDir.getAbsolutePath());
    }
}
