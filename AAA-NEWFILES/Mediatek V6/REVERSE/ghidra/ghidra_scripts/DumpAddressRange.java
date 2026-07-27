// Ghidra headless script: print disassembly across an exact address range.
//@category Reverse

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Instruction;

public class DumpAddressRange extends GhidraScript {

    /*
     * Preserve static-initializer instruction ranges that Ghidra does not place
     * inside a recognized function.
     */
    @Override
    public void run() throws Exception {
        String[] arguments = getScriptArgs();
        if (arguments.length != 2) {
            throw new IllegalArgumentException("Pass start and end addresses");
        }

        Address start = toAddr(arguments[0]);
        Address end = toAddr(arguments[1]);
        println("RANGE " + start + "-" + end);
        for (
            Instruction instruction = currentProgram.getListing().getInstructionAt(start);
            instruction != null && instruction.getAddress().compareTo(end) <= 0;
            instruction = instruction.getNext()
        ) {
            println(instruction.getAddress() + "  " + instruction);
        }
    }
    /* End exact address-range disassembly. */
}
