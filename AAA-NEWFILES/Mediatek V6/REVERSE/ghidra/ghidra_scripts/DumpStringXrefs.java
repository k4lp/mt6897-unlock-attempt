// Ghidra headless script: decompile every function that references a protocol-relevant string.
//@category Reverse

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.util.task.ConsoleTaskMonitor;

import java.io.File;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Set;

public class DumpStringXrefs extends GhidraScript {

    /*
     * Locate protocol strings, map their direct references to containing functions,
     * and emit deterministic decompiler artifacts plus a reference manifest.
     */
    @Override
    public void run() throws Exception {
        String exportRoot = System.getenv("REV_EXPORT");
        if (exportRoot == null || exportRoot.isBlank()) {
            exportRoot = System.getProperty("user.dir");
        }

        File outputDir = new File(exportRoot, currentProgram.getName() + "_string_xrefs");
        if (!outputDir.exists() && !outputDir.mkdirs()) {
            throw new IllegalStateException("Cannot create output directory: " + outputDir);
        }

        Listing listing = currentProgram.getListing();
        ReferenceManager references = currentProgram.getReferenceManager();
        Map<Function, Set<String>> matchedFunctions = new LinkedHashMap<>();
        List<String> unmatchedStrings = new ArrayList<>();

        for (Data data : listing.getDefinedData(true)) {
            Object value = data.getValue();
            if (!(value instanceof String)) {
                continue;
            }

            String stringValue = (String) value;
            if (!isProtocolRelevant(stringValue)) {
                continue;
            }

            boolean matched = false;
            ReferenceIterator iterator = references.getReferencesTo(data.getAddress());
            while (iterator.hasNext()) {
                Reference reference = iterator.next();
                Function function = listing.getFunctionContaining(reference.getFromAddress());
                if (function == null) {
                    continue;
                }
                matchedFunctions
                    .computeIfAbsent(function, ignored -> new LinkedHashSet<>())
                    .add(stringValue);
                matched = true;
            }
            if (!matched) {
                unmatchedStrings.add(formatString(data.getAddress(), stringValue));
            }
        }

        try (PrintWriter manifest = new PrintWriter(new File(outputDir, "manifest.txt"), "UTF-8")) {
            manifest.println("PROGRAM=" + currentProgram.getName());
            manifest.println("IMAGE_BASE=" + currentProgram.getImageBase());
            manifest.println("MATCHED_FUNCTIONS=" + matchedFunctions.size());
            manifest.println("UNMATCHED_STRINGS=" + unmatchedStrings.size());
            manifest.println();

            DecompInterface decompiler = new DecompInterface();
            decompiler.toggleCCode(true);
            decompiler.toggleSyntaxTree(true);
            if (!decompiler.openProgram(currentProgram)) {
                throw new IllegalStateException("Decompiler could not open program");
            }

            ConsoleTaskMonitor monitor = new ConsoleTaskMonitor();
            for (Map.Entry<Function, Set<String>> entry : matchedFunctions.entrySet()) {
                Function function = entry.getKey();
                manifest.println("FUNCTION " + function.getName() + " @ " + function.getEntryPoint());
                for (String matchedString : entry.getValue()) {
                    manifest.println("  STRING " + sanitizeLine(matchedString));
                }

                DecompileResults results = decompiler.decompileFunction(function, 120, monitor);
                String decompiled = results.decompileCompleted() && results.getDecompiledFunction() != null
                    ? results.getDecompiledFunction().getC()
                    : "// DECOMPILE_FAILED: " + results.getErrorMessage();

                File outputFile = new File(
                    outputDir,
                    sanitizeFileName(function.getName()) + "_" + function.getEntryPoint() + ".c"
                );
                try (PrintWriter writer = new PrintWriter(outputFile, "UTF-8")) {
                    writer.println("// PROGRAM: " + currentProgram.getName());
                    writer.println("// FUNCTION: " + function.getName() + " @ " + function.getEntryPoint());
                    writer.println("// REFERENCED STRINGS:");
                    for (String matchedString : entry.getValue()) {
                        writer.println("//   " + sanitizeLine(matchedString));
                    }
                    writer.println();
                    writer.println(decompiled);
                }
            }

            manifest.println();
            manifest.println("UNMATCHED:");
            for (String unmatched : unmatchedStrings) {
                manifest.println("  " + unmatched);
            }
            decompiler.dispose();
        }

        println(
            "DumpStringXrefs wrote " + matchedFunctions.size() +
            " functions to " + outputDir.getAbsolutePath()
        );
    }
    /* End protocol-string discovery and decompilation. */

    /*
     * Match only authentication, transport, IPC, and flash protocol evidence.
     */
    private boolean isProtocolRelevant(String value) {
        String normalized = value.toLowerCase(Locale.ROOT);
        List<String> needles = Arrays.asList(
            "/api/",
            "account.xiaomi.com",
            "unlock.update",
            "clientid",
            "clientsign",
            "signature",
            "joinedstr",
            "servicetoken",
            "passtoken",
            "ssecurity",
            "flashtoken",
            "nonce",
            "userstatus",
            "applybind",
            "ahaflash",
            "xiaomipcsuite",
            "content-type:",
            "cookie:",
            "authorization:",
            "pipe\\loginpro",
            "pipe/loginpro",
            "queryauthsignature",
            "sla_challenge"
        );
        for (String needle : needles) {
            if (normalized.contains(needle)) {
                return true;
            }
        }
        return false;
    }
    /* End protocol relevance filtering. */

    /*
     * Keep generated filenames and manifest lines stable and filesystem-safe.
     */
    private String sanitizeFileName(String value) {
        return value.replaceAll("[^a-zA-Z0-9_@.-]", "_");
    }

    private String sanitizeLine(String value) {
        return value.replace("\r", "\\r").replace("\n", "\\n");
    }

    private String formatString(Address address, String value) {
        return address + " " + sanitizeLine(value);
    }
    /* End output sanitization. */
}
