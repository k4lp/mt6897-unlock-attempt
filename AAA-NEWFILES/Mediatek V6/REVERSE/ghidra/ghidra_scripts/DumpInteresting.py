# Ghidra Python post-script
#@category Reverse
from ghidra.app.decompiler import DecompInterface
from ghidra.util.task import ConsoleTaskMonitor
import os

export_root = os.environ.get("REV_EXPORT")
if not export_root:
    export_root = os.getcwd()
prog = currentProgram
name = prog.getName()
out_dir = os.path.join(export_root, name + "_decomp")
if not os.path.exists(out_dir):
    os.makedirs(out_dir)

fm = prog.getFunctionManager()
funcs = list(fm.getFunctions(True))
with open(os.path.join(out_dir, "all_function_names.txt"), "w") as f:
    for fn in funcs:
        f.write("%s @ %s\n" % (fn.getName(), fn.getEntryPoint()))

keys = ("sla","auth","http","curl","request","post","login","challenge","sign","token",
        "flash","nonce","bind","miui","xiaomi","unlock","encrypt","rsa","send","url",
        "json","api","server","network","query","pcid","aha")
interesting = []
for fn in funcs:
    nl = fn.getName().lower()
    if any(k in nl for k in keys):
        interesting.append(fn)

with open(os.path.join(out_dir, "interesting_funcs.txt"), "w") as f:
    for fn in interesting:
        f.write("%s @ %s size=%s\n" % (fn.getName(), fn.getEntryPoint(), fn.getBody().getNumAddresses()))

ifc = DecompInterface()
ifc.openProgram(prog)
mon = ConsoleTaskMonitor()
limit = min(len(interesting), 60)
for i in range(limit):
    fn = interesting[i]
    try:
        res = ifc.decompileFunction(fn, 45, mon)
        c = "// fail"
        if res and res.getDecompiledFunction():
            c = res.getDecompiledFunction().getC()
        safe = "".join(ch if ch.isalnum() or ch in "_@" else "_" for ch in fn.getName())
        path = os.path.join(out_dir, "%s_%s.c" % (safe, fn.getEntryPoint()))
        with open(path, "w") as out:
            out.write("// %s @ %s\n" % (fn.getName(), fn.getEntryPoint()))
            out.write(c)
    except Exception as e:
        pass
print("Decompiled %d / %d interesting funcs for %s" % (limit, len(interesting), name))
