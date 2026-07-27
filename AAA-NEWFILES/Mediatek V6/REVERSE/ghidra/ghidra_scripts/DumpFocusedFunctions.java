// Ghidra headless script: decompile explicitly requested function addresses.
//@category Reverse

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.util.task.ConsoleTaskMonitor;

import java.io.File;
import java.io.PrintWriter;

public class DumpFocusedFunctions extends GhidraScript {

    /*
     * Decompile each requested address and include its direct call targets so the
     * request-building chain can be followed without relying on guessed names.
     */
    @Override
    public void run() throws Exception {
        String exportRoot = System.getenv("REV_EXPORT");
        if (exportRoot == null || exportRoot.isBlank()) {
            exportRoot = System.getProperty("user.dir");
        }

        String[] arguments = getScriptArgs();
        if (arguments.length == 0) {
            throw new IllegalArgumentException("Pass one or more function addresses");
        }

        File outputDir = new File(exportRoot, currentProgram.getName() + "_focused");
        if (!outputDir.exists() && !outputDir.mkdirs()) {
            throw new IllegalStateException("Cannot create output directory: " + outputDir);
        }

        Listing listing = currentProgram.getListing();
        DecompInterface decompiler = new DecompInterface();
        decompiler.toggleCCode(true);
        decompiler.toggleSyntaxTree(true);
        if (!decompiler.openProgram(currentProgram)) {
            throw new IllegalStateException("Decompiler could not open program");
        }

        ConsoleTaskMonitor monitor = new ConsoleTaskMonitor();
        for (String argument : arguments) {
            Address address = toAddr(argument);
            Function function = listing.getFunctionAt(address);
            if (function == null) {
                function = listing.getFunctionContaining(address);
            }
            if (function == null) {
                println("No function at " + address);
                continue;
            }

            DecompileResults results = decompiler.decompileFunction(function, 180, monitor);
            String decompiled = results.decompileCompleted() && results.getDecompiledFunction() != null
                ? results.getDecompiledFunction().getC()
                : "// DECOMPILE_FAILED: " + results.getErrorMessage();

            File outputFile = new File(
                outputDir,
                function.getName().replaceAll("[^a-zA-Z0-9_@.-]", "_") +
                "_" + function.getEntryPoint() + ".c"
            );
            try (PrintWriter writer = new PrintWriter(outputFile, "UTF-8")) {
                writer.println("// PROGRAM: " + currentProgram.getName());
                writer.println("// FUNCTION: " + function.getName() + " @ " + function.getEntryPoint());
                writer.println("// DIRECT CALL TARGETS:");
                for (Instruction instruction : listing.getInstructions(function.getBody(), true)) {
                    if (!instruction.getFlowType().isCall()) {
                        continue;
                    }
                    Reference[] references = instruction.getReferencesFrom();
                    for (Reference reference : references) {
                        if (!reference.getReferenceType().isCall()) {
                            continue;
                        }
                        Function target = listing.getFunctionAt(reference.getToAddress());
                        writer.println(
                            "//   " + instruction.getAddress() + " -> " +
                            (target == null ? reference.getToAddress() : target.getName() + " @ " + target.getEntryPoint())
                        );
                    }
                }
                writer.println();
                writer.println(decompiled);
            }
            println("Decompiled " + function.getName() + " @ " + function.getEntryPoint());
        }

        decompiler.dispose();
    }
    /* End focused function decompilation. */
}
