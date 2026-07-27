// PROGRAM: flash.dll
// FUNCTION: FUN_1003f290 @ 1003f290
// DIRECT CALL TARGETS:
//   1003f296 -> FUN_1003e1f0 @ 1003e1f0
//   1003f29d -> FUN_1003e560 @ 1003e560


undefined4 FUN_1003f290(void)

{
  undefined4 *puVar1;
  
  puVar1 = FUN_1003e1f0();
  FUN_1003e560(puVar1);
  return 0;
}


