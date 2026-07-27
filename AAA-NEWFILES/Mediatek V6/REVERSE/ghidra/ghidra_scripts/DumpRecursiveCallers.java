// Ghidra headless script: recursively decompile callers of requested functions.
//@category Reverse

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ReferenceManager;
import ghidra.util.task.ConsoleTaskMonitor;

import java.io.File;
import java.io.PrintWriter;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.Deque;
import java.util.LinkedHashMap;
import java.util.LinkedHashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;

public class DumpRecursiveCallers extends GhidraScript {

    /*
     * Walk inbound references from each seed function, preserving the minimum
     * call depth and exporting every discovered caller for cross-build review.
     */
    @Override
    public void run() throws Exception {
        String exportRoot = System.getenv("REV_EXPORT");
        if (exportRoot == null || exportRoot.isBlank()) {
            exportRoot = System.getProperty("user.dir");
        }

        String[] arguments = getScriptArgs();
        if (arguments.length == 0) {
            throw new IllegalArgumentException(
                "Pass one or more function addresses; optional final argument depth=N"
            );
        }

        int maximumDepth = 4;
        List<String> seedArguments = new ArrayList<>();
        for (String argument : arguments) {
            if (argument.startsWith("depth=")) {
                maximumDepth = Integer.parseInt(argument.substring("depth=".length()));
            } else {
                seedArguments.add(argument);
            }
        }

        File outputDir = new File(exportRoot, currentProgram.getName() + "_recursive_callers");
        if (!outputDir.exists() && !outputDir.mkdirs()) {
            throw new IllegalStateException("Cannot create output directory: " + outputDir);
        }

        Listing listing = currentProgram.getListing();
        ReferenceManager referenceManager = currentProgram.getReferenceManager();
        Map<Function, Integer> minimumDepths = new LinkedHashMap<>();
        Map<Function, Set<Function>> calledBy = new LinkedHashMap<>();
        Deque<FunctionDepth> pending = new ArrayDeque<>();

        for (String argument : seedArguments) {
            Address address = toAddr(argument);
            Function function = listing.getFunctionAt(address);
            if (function == null) {
                function = listing.getFunctionContaining(address);
            }
            if (function == null) {
                println("No function at " + address);
                continue;
            }
            minimumDepths.put(function, 0);
            pending.addLast(new FunctionDepth(function, 0));
        }

        while (!pending.isEmpty()) {
            FunctionDepth current = pending.removeFirst();
            if (current.depth >= maximumDepth) {
                continue;
            }

            ReferenceIterator references =
                referenceManager.getReferencesTo(current.function.getEntryPoint());
            while (references.hasNext()) {
                Reference reference = references.next();
                Function caller = listing.getFunctionContaining(reference.getFromAddress());
                if (caller == null || caller.equals(current.function)) {
                    continue;
                }

                calledBy
                    .computeIfAbsent(current.function, ignored -> new LinkedHashSet<>())
                    .add(caller);

                int callerDepth = current.depth + 1;
                Integer existingDepth = minimumDepths.get(caller);
                if (existingDepth == null || callerDepth < existingDepth) {
                    minimumDepths.put(caller, callerDepth);
                    pending.addLast(new FunctionDepth(caller, callerDepth));
                }
            }
        }

        List<Map.Entry<Function, Integer>> ordered = new ArrayList<>(minimumDepths.entrySet());
        ordered.sort(
            Comparator
                .comparingInt((Map.Entry<Function, Integer> entry) -> entry.getValue())
                .thenComparing(entry -> entry.getKey().getEntryPoint())
        );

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
            manifest.println("MAXIMUM_DEPTH=" + maximumDepth);
            manifest.println("DISCOVERED_FUNCTIONS=" + ordered.size());
            manifest.println();

            for (Map.Entry<Function, Integer> entry : ordered) {
                Function function = entry.getKey();
                int depth = entry.getValue();
                manifest.println(
                    "FUNCTION depth=" + depth + " " + function.getName() +
                    " @ " + function.getEntryPoint()
                );

                DecompileResults results = decompiler.decompileFunction(function, 180, monitor);
                String decompiled = results.decompileCompleted() &&
                    results.getDecompiledFunction() != null
                    ? results.getDecompiledFunction().getC()
                    : "// DECOMPILE_FAILED: " + results.getErrorMessage();

                File outputFile = new File(
                    outputDir,
                    "depth" + depth + "_" +
                    function.getName().replaceAll("[^a-zA-Z0-9_@.-]", "_") +
                    "_" + function.getEntryPoint() + ".c"
                );
                try (PrintWriter writer = new PrintWriter(outputFile, "UTF-8")) {
                    writer.println("// PROGRAM: " + currentProgram.getName());
                    writer.println("// CALLER DEPTH: " + depth);
                    writer.println(
                        "// FUNCTION: " + function.getName() + " @ " +
                        function.getEntryPoint()
                    );
                    writer.println();
                    writer.println(decompiled);
                }
            }
        }

        decompiler.dispose();
        println(
            "DumpRecursiveCallers wrote " + ordered.size() +
            " functions to " + outputDir.getAbsolutePath()
        );
    }
    /* End recursive inbound call-graph export. */

    /*
     * Keep the traversal queue explicit so call depth cannot be confused with
     * function ordering during recursive reference discovery.
     */
    private static final class FunctionDepth {
        private final Function function;
        private final int depth;

        private FunctionDepth(Function function, int depth) {
            this.function = function;
            this.depth = depth;
        }
    }
    /* End traversal queue record. */
}
