# Reproducible Ghidra decompilation

The reusable Ghidra project is `focused_project\FocusedRE.gpr`. It contains
`account_auth.exe` and `LoginPro.exe`; the original binaries are preserved in
`imports\`.

Run this from the repository root to regenerate the protocol-focused LoginPro
decompilation:

```powershell
$env:REV_EXPORT = (Resolve-Path `
  "AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\exports").Path
$projectDir = (Resolve-Path `
  "AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\focused_project").Path
$scriptDir = (Resolve-Path `
  "AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\ghidra_scripts").Path

& "C:\Ghidra\support\analyzeHeadless.bat" `
  $projectDir `
  "FocusedRE" `
  -process "LoginPro.exe" `
  -scriptPath $scriptDir `
  -postScript DumpStringXrefs.java `
  -noanalysis
```

Output is written to `exports\LoginPro.exe_string_xrefs\`. To decompile an
exact function and its direct-call list, replace the post-script with:

```powershell
-postScript DumpFocusedFunctions.java 004016f0 00403d30 00429a50
```

The same commands work for `account_auth.exe` by changing the `-process`
value. Supporting scripts can dump data placeholders, address references,
exact disassembly, and static-initializer address ranges without modifying the
original executables.
