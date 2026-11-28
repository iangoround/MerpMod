import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;

public class AddRamBlock extends GhidraScript {
    @Override
    public void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        Address start = currentProgram.getAddressFactory()
                .getDefaultAddressSpace().getAddress(0xFFFF0000L);
        if (mem.getBlock(start) == null) {
            MemoryBlock b = mem.createUninitializedBlock("RAM", start, 0x10000L, false);
            b.setRead(true);
            b.setWrite(true);
            b.setExecute(false);
            println("Added RAM block at " + start + " size 0x10000");
        } else {
            println("RAM block already present at " + start);
        }
    }
}
