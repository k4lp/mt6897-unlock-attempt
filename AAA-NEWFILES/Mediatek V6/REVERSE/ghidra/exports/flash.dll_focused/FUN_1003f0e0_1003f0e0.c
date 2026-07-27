// PROGRAM: flash.dll
// FUNCTION: FUN_1003f0e0 @ 1003f0e0
// DIRECT CALL TARGETS:
//   1003f0e0 -> FUN_10019e40 @ 10019e40
//   1003f0e7 -> FUN_10019f00 @ 10019f00
//   1003f0ec -> FUN_1003e1f0 @ 1003e1f0


undefined4 FUN_1003f0e0(void)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_10019e40();
  FUN_10019f00(puVar1);
  FUN_1003e1f0();
  return 0;
}


