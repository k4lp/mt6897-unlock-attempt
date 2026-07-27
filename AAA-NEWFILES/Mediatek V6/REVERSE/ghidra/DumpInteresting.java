// Ghidra headless script: dump exports and decompile network/SLA-related funcs
//@category Reverse
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.util.task.ConsoleTaskMonitor;
import java.io.*;
import java.util.*;

public class DumpInteresting extends ghidra.app.script.GhidraScript {
  public void run() throws Exception {
    String outDir = System.getProperty("user.dir");
    // prefer env
    String exportRoot = System.getenv("REV_EXPORT");
    if (exportRoot == null) exportRoot = outDir;
    File dir = new File(exportRoot, currentProgram.getName() + "_decomp");
    dir.mkdirs();
    PrintWriter exp = new PrintWriter(new File(dir, "exports_and_funcs.txt"));
    SymbolTable st = currentProgram.getSymbolTable();
    FunctionManager fm = currentProgram.getFunctionManager();
    // list exports
    SymbolIterator it = st.getExternalEntryPointIterator();
    // all functions by name
    List<Function> interesting = new ArrayList<>();
    for (Function f : fm.getFunctions(true)) {
      String n = f.getName();
      exp.println(String.format("%s @ %s size=%d", n, f.getEntryPoint(), f.getBody().getNumAddresses()));
      String nl = n.toLowerCase();
      if (nl.contains("sla") || nl.contains("auth") || nl.contains("http") || nl.contains("curl") ||
          nl.contains("request") || nl.contains("post") || nl.contains("login") || nl.contains("challenge") ||
          nl.contains("sign") || nl.contains("token") || nl.contains("flash") || nl.contains("nonce") ||
          nl.contains("bind") || nl.contains("miui") || nl.contains("xiaomi") || nl.contains("unlock") ||
          nl.contains("encrypt") || nl.contains("rsa") || nl.contains("send") || nl.contains("url") ||
          nl.contains("json") || nl.contains("api") || nl.contains("server") || nl.contains("network")) {
        interesting.add(f);
      }
    }
    exp.println("INTERESTING_COUNT=" + interesting.size());
    exp.close();

    DecompInterface ifc = new DecompInterface();
    ifc.openProgram(currentProgram);
    ConsoleTaskMonitor mon = new ConsoleTaskMonitor();
    int limit = Math.min(interesting.size(), 80);
    for (int i = 0; i < limit; i++) {
      Function f = interesting.get(i);
      try {
        DecompileResults res = ifc.decompileFunction(f, 60, mon);
        String c = res.getDecompiledFunction() != null ? res.getDecompiledFunction().getC() : "// decompile failed";
        File out = new File(dir, sanitize(f.getName()) + "_" + f.getEntryPoint() + ".c");
        PrintWriter pw = new PrintWriter(out);
        pw.println("// " + f.getName() + " @ " + f.getEntryPoint());
        pw.println(c);
        pw.close();
      } catch (Exception e) {
        // skip
      }
    }
    // always dump entry/export symbols
    PrintWriter pw2 = new PrintWriter(new File(dir, "all_function_names.txt"));
    for (Function f : fm.getFunctions(true)) pw2.println(f.getName());
    pw2.close();
  }
  String sanitize(String s) {
    return s.replaceAll("[^a-zA-Z0-9_@]", "_");
  }
}
