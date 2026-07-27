// Ghidra headless script: scan raw memory for protocol strings and decompile
// every function that references any byte within those strings.
//@category Reverse

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.util.task.ConsoleTaskMonitor;

import java.io.File;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.util.Arrays;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Set;

public class DumpRawProtocolStrings extends GhidraScript {

    /*
     * Scan initialized memory instead of relying on Ghidra-defined string data,
     * then resolve references to the complete byte range of each matched string.
     */
    @Override
    public void run() throws Exception {
        String exportRoot = System.getenv("REV_EXPORT");
        if (exportRoot == null || exportRoot.isBlank()) {
            exportRoot = System.getProperty("user.dir");
        }

        File outputDir = new File(exportRoot, currentProgram.getName() + "_raw_protocol_xrefs");
        if (!outputDir.exists() && !outputDir.mkdirs()) {
            throw new IllegalStateException("Cannot create output directory: " + outputDir);
        }

        Listing listing = currentProgram.getListing();
        Memory memory = currentProgram.getMemory();
        ReferenceManager referenceManager = currentProgram.getReferenceManager();
        Map<Function, Set<String>> functionMatches = new LinkedHashMap<>();
        Map<Address, String> rawMatches = new LinkedHashMap<>();

        for (MemoryBlock block : memory.getBlocks()) {
            if (!block.isInitialized() || block.getSize() > Integer.MAX_VALUE) {
                continue;
            }

            byte[] bytes = new byte[(int) block.getSize()];
            block.getBytes(block.getStart(), bytes);
            int offset = 0;
            while (offset < bytes.length) {
                while (offset < bytes.length && !isStringByte(bytes[offset])) {
                    offset++;
                }
                int start = offset;
                while (offset < bytes.length && isStringByte(bytes[offset])) {
                    offset++;
                }
                int length = offset - start;
                if (length < 4) {
                    continue;
                }

                String value = new String(bytes, start, length, StandardCharsets.US_ASCII);
                if (!isRelevant(value)) {
                    continue;
                }

                Address stringAddress = block.getStart().add(start);
                rawMatches.put(stringAddress, value);
                for (int index = 0; index < length; index++) {
                    ReferenceIterator references =
                        referenceManager.getReferencesTo(stringAddress.add(index));
                    while (references.hasNext()) {
                        Reference reference = references.next();
                        Function function =
                            listing.getFunctionContaining(reference.getFromAddress());
                        if (function != null) {
                            functionMatches
                                .computeIfAbsent(function, ignored -> new LinkedHashSet<>())
                                .add(value);
                        }
                    }
                }
            }
        }

        DecompInterface decompiler = new DecompInterface();
        decompiler.toggleCCode(true);
        decompiler.toggleSyntaxTree(true);
        if (!decompiler.openProgram(currentProgram)) {
            throw new IllegalStateException("Decompiler could not open program");
        }

        ConsoleTaskMonitor monitor = new ConsoleTaskMonitor();
        try (PrintWriter manifest = new PrintWriter(new File(outputDir, "manifest.txt"), "UTF-8")) {
            manifest.println("PROGRAM=" + currentProgram.getName());
            manifest.println("IMAGE_BASE=" + currentProgram.getImageBase());
            manifest.println("RAW_MATCHES=" + rawMatches.size());
            manifest.println("MATCHED_FUNCTIONS=" + functionMatches.size());
            manifest.println();

            for (Map.Entry<Address, String> entry : rawMatches.entrySet()) {
                manifest.println(
                    "RAW_STRING " + entry.getKey() + " " + sanitizeLine(entry.getValue())
                );
            }
            manifest.println();

            for (Map.Entry<Function, Set<String>> entry : functionMatches.entrySet()) {
                Function function = entry.getKey();
                manifest.println("FUNCTION " + function.getName() + " @ " + function.getEntryPoint());
                for (String stringValue : entry.getValue()) {
                    manifest.println("  STRING " + sanitizeLine(stringValue));
                }

                DecompileResults results = decompiler.decompileFunction(function, 180, monitor);
                String decompiled = results.decompileCompleted() &&
                    results.getDecompiledFunction() != null
                    ? results.getDecompiledFunction().getC()
                    : "// DECOMPILE_FAILED: " + results.getErrorMessage();

                File outputFile = new File(
                    outputDir,
                    function.getName().replaceAll("[^a-zA-Z0-9_@.-]", "_") +
                    "_" + function.getEntryPoint() + ".c"
                );
                try (PrintWriter writer = new PrintWriter(outputFile, "UTF-8")) {
                    writer.println("// PROGRAM: " + currentProgram.getName());
                    writer.println(
                        "// FUNCTION: " + function.getName() + " @ " +
                        function.getEntryPoint()
                    );
                    writer.println("// REFERENCED RAW STRINGS:");
                    for (String stringValue : entry.getValue()) {
                        writer.println("//   " + sanitizeLine(stringValue));
                    }
                    writer.println();
                    writer.println(decompiled);
                }
            }
        }

        decompiler.dispose();
        println(
            "DumpRawProtocolStrings found " + rawMatches.size() + " strings and " +
            functionMatches.size() + " referencing functions in " +
            outputDir.getAbsolutePath()
        );
    }
    /* End raw protocol-string reference export. */

    /*
     * Treat normal printable text and embedded formatting line breaks as a
     * single C-style diagnostic string.
     */
    private boolean isStringByte(byte value) {
        int unsigned = value & 0xff;
        return (unsigned >= 0x20 && unsigned <= 0x7e) ||
            unsigned == '\r' || unsigned == '\n' || unsigned == '\t';
    }
    /* End raw string-byte classification. */

    /*
     * Restrict raw scanning to the download and admission surface.
     */
    private boolean isRelevant(String value) {
        String normalized = value.toLowerCase(Locale.ROOT);
        List<String> needles = Arrays.asList(
            "bypass usb handshake",
            "usb listen timeout",
            "usb receive timeout",
            "usb send timeout",
            "start cmd handshake timeout",
            "cannot detect tools",
            "usbtty_buffer_size",
            "usbdl_",
            "send_da",
            "verify_da",
            "download.c",
            "download mode",
            "brom download",
            "br cmd is disabled",
            "img_auth_request",
            "img_auth_required",
            "img auth fail",
            "img auth ok",
            "sec_enable_auth_pass",
            "get_dev_socid",
            "get_cert_socid"
        );
        for (String needle : needles) {
            if (normalized.contains(needle)) {
                return true;
            }
        }
        return false;
    }
    /* End raw protocol string filtering. */

    /*
     * Preserve evidence content while keeping one manifest record per line.
     */
    private String sanitizeLine(String value) {
        return value.replace("\r", "\\r").replace("\n", "\\n").replace("\t", "\\t");
    }
    /* End output sanitization. */
}
