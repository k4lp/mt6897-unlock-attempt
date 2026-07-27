# LoginPro decompilation reverified

Date: 2026-07-26 19:20 IST

## Result

`LoginPro.exe` remains preserved at:

```text
C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\mi\LoginPro.exe
```

Its SHA-256 before and after the test was identical:

```text
63D02EE8D83DFB3CE3D370714D20CDC95C9BCA4B92828735F015F85E9951D91E
```

The reusable Ghidra project is:

```text
AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\focused_project\FocusedRE.gpr
```

The documented headless command was tested with Ghidra 12.1.2. It exited with
code `0` and exported eight decompiled string-reference functions plus a
manifest to:

```text
AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\exports\
LoginPro.exe_string_xrefs\
```

## Documentation correction

Ghidra rejects a project path whose first element is `.`. The earlier README
example passed `.\AAA-NEWFILES\...` from the current directory and failed.
The README now resolves the project and script directories to absolute paths
before calling `analyzeHeadless.bat`.

This confirms LoginPro can be decompiled again on demand without modifying the
original executable.
