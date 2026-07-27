// Ghidra headless script: decompile functions that reference preloader USB,
// download-agent, and authorization-path strings.
//@category Reverse

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.util.task.ConsoleTaskMonitor;

import java.io.File;
import java.io.PrintWriter;
import java.util.Arrays;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Set;

public class DumpPreloaderProtocolXrefs extends GhidraScript {

    /*
     * Resolve protocol/security strings to their containing functions and
     * export deterministic decompilation for dispatcher-path reconstruction.
     */
    @Override
    public void run() throws Exception {
        String exportRoot = System.getenv("REV_EXPORT");
        if (exportRoot == null || exportRoot.isBlank()) {
            exportRoot = System.getProperty("user.dir");
        }

        File outputDir = new File(exportRoot, currentProgram.getName() + "_protocol_xrefs");
        if (!outputDir.exists() && !outputDir.mkdirs()) {
            throw new IllegalStateException("Cannot create output directory: " + outputDir);
        }

        Listing listing = currentProgram.getListing();
        ReferenceManager references = currentProgram.getReferenceManager();
        Map<Function, Set<String>> matches = new LinkedHashMap<>();

        for (Data data : listing.getDefinedData(true)) {
            Object value = data.getValue();
            if (!(value instanceof String)) {
                continue;
            }

            String stringValue = (String) value;
            if (!isRelevant(stringValue)) {
                continue;
            }

            ReferenceIterator iterator = references.getReferencesTo(data.getAddress());
            while (iterator.hasNext()) {
                Reference reference = iterator.next();
                Function function = listing.getFunctionContaining(reference.getFromAddress());
                if (function != null) {
                    matches
                        .computeIfAbsent(function, ignored -> new LinkedHashSet<>())
                        .add(stringValue);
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
            manifest.println("MATCHED_FUNCTIONS=" + matches.size());
            manifest.println();

            for (Map.Entry<Function, Set<String>> entry : matches.entrySet()) {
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
                    writer.println("// REFERENCED STRINGS:");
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
            "DumpPreloaderProtocolXrefs wrote " + matches.size() +
            " functions to " + outputDir.getAbsolutePath()
        );
    }
    /* End protocol reference export. */

    /*
     * Cover only download transport and admission/authentication evidence so
     * storage, PMIC, and unrelated peripheral command logs stay out of scope.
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
    /* End protocol/security string filtering. */

    /*
     * Keep generated evidence single-line without changing its content.
     */
    private String sanitizeLine(String value) {
        return value.replace("\r", "\\r").replace("\n", "\\n");
    }
    /* End output sanitization. */
}
