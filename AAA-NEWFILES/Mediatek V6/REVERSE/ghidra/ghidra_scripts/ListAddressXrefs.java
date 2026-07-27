// Ghidra headless script: list code references to requested addresses.
//@category Reverse

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;

public class ListAddressXrefs extends GhidraScript {

    /*
     * Identify every function that reads or writes a protocol-relevant global.
     */
    @Override
    public void run() throws Exception {
        for (String argument : getScriptArgs()) {
            Address address = toAddr(argument);
            println("XREFS " + address);
            ReferenceIterator iterator = currentProgram.getReferenceManager().getReferencesTo(address);
            while (iterator.hasNext()) {
                Reference reference = iterator.next();
                Function function = currentProgram
                    .getListing()
                    .getFunctionContaining(reference.getFromAddress());
                println(
                    "  " + reference.getFromAddress() +
                    " " + reference.getReferenceType() +
                    " function=" +
                    (function == null ? "<none>" : function.getName() + "@" + function.getEntryPoint())
                );
            }
        }
    }
    /* End global reference listing. */
}
