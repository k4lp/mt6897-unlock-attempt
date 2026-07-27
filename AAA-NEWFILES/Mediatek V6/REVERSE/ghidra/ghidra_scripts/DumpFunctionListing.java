// Ghidra headless script: print disassembly for explicitly requested functions.
//@category Reverse

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;

public class DumpFunctionListing extends GhidraScript {

    /*
     * Preserve the exact x86 argument setup when decompiler prototypes are lossy.
     */
    @Override
    public void run() throws Exception {
        for (String argument : getScriptArgs()) {
            Address address = toAddr(argument);
            Function function = currentProgram.getListing().getFunctionAt(address);
            if (function == null) {
                function = currentProgram.getListing().getFunctionContaining(address);
            }
            if (function == null) {
                println("No function at " + address);
                continue;
            }

            println("LISTING " + function.getName() + " @ " + function.getEntryPoint());
            for (Instruction instruction : currentProgram.getListing().getInstructions(function.getBody(), true)) {
                println(instruction.getAddress() + "  " + instruction);
            }
        }
    }
    /* End exact function disassembly. */
}
