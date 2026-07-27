// Ghidra headless script: print defined data and nearby bytes at requested addresses.
//@category Reverse

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;

public class DumpDataValues extends GhidraScript {

    /*
     * Resolve decompiler DAT_* placeholders without modifying program analysis.
     */
    @Override
    public void run() throws Exception {
        for (String argument : getScriptArgs()) {
            Address address = toAddr(argument);
            Data data = currentProgram.getListing().getDataContaining(address);
            byte[] bytes = new byte[64];
            int read = currentProgram.getMemory().getBytes(address, bytes);

            StringBuilder hex = new StringBuilder();
            StringBuilder ascii = new StringBuilder();
            for (int index = 0; index < read; index++) {
                int value = bytes[index] & 0xff;
                hex.append(String.format("%02x", value));
                ascii.append(value >= 0x20 && value <= 0x7e ? (char) value : '.');
            }

            println(
                address +
                " data=" + (data == null ? "<none>" : data.getValue()) +
                " hex=" + hex +
                " ascii=" + ascii
            );
        }
    }
    /* End data placeholder resolution. */
}
