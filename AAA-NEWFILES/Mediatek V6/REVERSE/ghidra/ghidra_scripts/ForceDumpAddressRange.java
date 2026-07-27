// Ghidra headless script: force AArch64 disassembly across an exact range and
// print the resulting instructions for raw-import regions missed by analysis.
//@category Reverse

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Instruction;

public class ForceDumpAddressRange extends GhidraScript {

    /*
     * Disassemble each still-undefined aligned address, then emit only the
     * requested range so raw protocol handlers can be bounded safely.
     */
    @Override
    public void run() throws Exception {
        String[] arguments = getScriptArgs();
        if (arguments.length != 2) {
            throw new IllegalArgumentException("Pass start and end addresses");
        }

        Address start = toAddr(arguments[0]);
        Address end = toAddr(arguments[1]);
        for (
            Address address = start;
            address.compareTo(end) <= 0;
            address = address.add(4)
        ) {
            if (currentProgram.getListing().getInstructionAt(address) == null) {
                disassemble(address);
            }
        }

        println("FORCED_RANGE " + start + "-" + end);
        for (Instruction instruction : currentProgram.getListing().getInstructions(start, true)) {
            if (instruction.getAddress().compareTo(end) > 0) {
                break;
            }
            println(instruction.getAddress() + "  " + instruction);
        }
    }
    /* End forced raw-range disassembly. */
}
