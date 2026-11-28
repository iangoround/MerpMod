#!/usr/bin/env python3
"""Build a Markdown function index from the reproducible Ghidra TSV exports.

Usage: python3 generate_function_index.py --ghidra <dir> --out FUNCTION_INDEX.md

The index is derived, not authoritative: names come from Targets/AE5L500L.map
and from earlier analyst-labelled functions in the Ghidra project. Addresses,
body sizes and call edges are observed Ghidra facts for the stock ROM
SHA-256 4fe88a9ccef1661... (see validation/).
"""
from __future__ import annotations

import argparse
import re
from collections import Counter, defaultdict
from pathlib import Path

BASE = Path(__file__).resolve().parents[1]


def rows(path: Path) -> list[dict[str, str]]:
    with path.open(errors="replace") as f:
        head = f.readline().rstrip("\n").split("\t")
        return [dict(zip(head, line.rstrip("\n").split("\t"))) for line in f]


def hx(s: str) -> int:
    try:
        return int(s, 16)
    except ValueError:
        return 0


def group(addr: int) -> str:
    """Coarse ROM subsystem buckets (inferred from address ranges + table map)."""
    table = [
        (0x00000, 0x0FFFF, "Reset vectors / boot"),
        (0x10000, 0x1FFFF, "CALID region / periodic task setup"),
        (0x20000, 0x2FFFF, "Sensor acquisition / SSM dispatch"),
        (0x30000, 0x3FFFF, "Fuel control / POLF / rev limiter"),
        (0x40000, 0x4FFFF, "MAF/WGDC/timing core + hook vector table"),
        (0x50000, 0xBFFFF, "OEM application code"),
        (0xC0000, 0xD97FF, "Calibration tables / descriptors"),
        (0xD9800, 0xDAE87, "ECUID / end of calibration data"),
        (0xDAE88, 0xF8FFF, "ROM hole (MerpMod code when patched)"),
        (0xF9000, 0xFFFFF, "Tail tables / checksum / reset vector"),
    ]
    for lo, hi, name in table:
        if lo <= addr <= hi:
            return name
    return "?"


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--ghidra", default=str(BASE / "ghidra"))
    ap.add_argument("--out", default=str(BASE / "FUNCTION_INDEX.md"))
    args = ap.parse_args()

    gdir = Path(args.ghidra)
    funcs = rows(gdir / "functions_full.tsv")
    calls = rows(gdir / "callgraph.tsv")
    xrefs = rows(gdir / "xrefs_all.tsv")

    # Analyst names (evidence-backed inferences) override auto names for display.
    names_file = Path(__file__).with_name("analyst_names.tsv")
    analyst: dict[str, str] = {}
    if names_file.exists():
        for line in names_file.read_text().splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            parts = line.split("\t")
            if len(parts) >= 2:
                analyst[f"{hx(parts[0].strip()):08X}"] = parts[1].strip()
    aliases: dict[str, str] = {}
    for f in funcs:
        a = analyst.get(f"{hx(f['entry']):08X}")
        if a:
            aliases[f["entry"]] = f["name"]
            f["name"] = a

    named = [f for f in funcs if not re.match(r"^(FUN_|thunk_FUN_|LOCAL_)", f["name"])]
    anonymous = [f for f in funcs if f not in named]

    incoming: Counter[str] = Counter()
    for e in calls:
        incoming[e["callee"]] += 1
    xref_counts: Counter[str] = Counter()
    for x in xrefs:
        if x["to"] != "-":
            xref_counts[x["to"]] += 1

    # Overlap check: functions must not share a body byte range.
    spans = sorted((hx(f["entry"]), hx(f["entry"]) + int(f["size"]) - 1, f["name"]) for f in funcs)
    overlaps = []
    for i in range(1, len(spans)):
        if spans[i][0] <= spans[i - 1][1]:
            overlaps.append((spans[i - 1], spans[i]))

    out: list[str] = []
    w = out.append
    w("# AE5L500L — complete OEM function index (derived)")
    w("")
    w(f"Generated from `{gdir.name}/functions_full.tsv`, `callgraph.tsv` and `xrefs_all.tsv`.")
    w("Source ROM: `SD-Flash/roms/AE5L500L.bin`, SHA-256 `4fe88a9ccef166127b7741dffa583cac015ed8a604f3d71d436a5c35abe8ef82`.")
    w("Reproduce with `Docs/AE5L500L/tools/ExportFullMap.java` (Ghidra 12.2 headless, `SuperH4:BE:32:default`, RAM block `0xFFFF0000`).")
    w("")
    w("## Summary")
    w("")
    w(f"- Functions discovered by Ghidra auto-analysis: **{len(funcs)}**")
    w(f"- Analyst/target-map named functions: **{len(named)}**")
    w(f"- Auto-named (`FUN_*`) functions: **{len(anonymous)}**")
    w(f"- Static call edges: **{len(calls)}**")
    w(f"- References (all types): **{len(xrefs)}**")
    w(f"- Body-range overlaps detected: **{len(overlaps)}**")
    w("")
    w("Names are a mix of `Targets/AE5L500L.map` publics (HOOK*/SBR*/TABLE* names) and")
    w("evidence-backed analyst names from `tools/analyst_names.tsv` (sPolf, sPull2DFloat, ...).")
    w("These are inferences from decompilation, not OEM symbols. Unnamed functions are")
    w("still mapped: address, size and call graph are available.")
    w("")
    w("## Named / target-relevant functions")
    w("")
    w("| Address | Name | Bytes | Callers | Callees | Subsystem |")
    w("|---|---|---:|---:|---:|---|")
    by_entry = {f["entry"]: f for f in funcs}
    for f in sorted(named, key=lambda r: hx(r["entry"])):
        inc = incoming.get(f["entry"], 0)
        w(f"| 0x{int(f['entry'],16):06X} | `{f['name']}` | {f['size']} | {inc} | {f['callees']} | {group(hx(f['entry']))} |")
    w("")
    if aliases:
        w("### Aliases retained in the Ghidra symbol table")
        w("")
        for entry, old in sorted(aliases.items(), key=lambda kv: hx(kv[0])):
            f = by_entry.get(entry)
            if f:
                w(f"- 0x{hx(entry):06X}: analyst `{f['name']}` / map label `{old}`")
        w("")
    w("## Most-called functions (static call-graph in-degree)")
    w("")
    w("| Address | Name | Callers | Bytes |")
    w("|---|---|---:|---:|")
    for entry, n in incoming.most_common(30):
        f = by_entry.get(entry)
        if not f:
            continue
        w(f"| 0x{hx(entry):06X} | `{f['name']}` | {n} | {f['size']} |")
    w("")
    w("## Most-referenced addresses (all reference types)")
    w("")
    w("| Address | Name | References |")
    w("|---|---|---:|")
    for addr, n in xref_counts.most_common(30):
        f = by_entry.get(addr)
        name = f["name"] if f else "-"
        w(f"| 0x{hx(addr):06X} | `{name}` | {n} |")
    w("")
    w("## Functions by ROM region")
    w("")
    buckets: dict[str, list[dict[str, str]]] = defaultdict(list)
    for f in funcs:
        buckets[group(hx(f["entry"]))].append(f)
    w("| Region | Address range | Functions | Bytes of function bodies |")
    w("|---|---|---:|---:|")
    for name in sorted(buckets, key=lambda n: min(hx(f["entry"]) for f in buckets[n])):
        fs = buckets[name]
        lo = min(hx(f["entry"]) for f in fs)
        hi = max(hx(f["entry"]) for f in fs)
        w(f"| {name} | 0x{lo:06X}–0x{hi:06X} | {len(fs)} | {sum(int(f['size']) for f in fs)} |")
    w("")
    w("## Complete function table (all 4,035)")
    w("")
    w("| Address | Name | Bytes | Callers | Callees |")
    w("|---|---|---:|---:|---:|")
    for f in sorted(funcs, key=lambda r: hx(r["entry"])):
        w(f"| 0x{hx(f['entry']):06X} | `{f['name']}` | {f['size']} | {incoming.get(f['entry'],0)} | {f['callees']} |")
    w("")
    if overlaps:
        w("## Body-range overlaps (review these)")
        w("")
        for a, b in overlaps:
            w(f"- 0x{a[0]:06X} `{a[2]}` [..0x{a[1]:06X}] vs 0x{b[0]:06X} `{b[2]}` [..0x{b[1]:06X}]")
        w("")

    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(out) + "\n")
    print(f"Wrote {out_path}: {len(funcs)} functions, {len(named)} named, {len(overlaps)} overlaps")


if __name__ == "__main__":
    main()
