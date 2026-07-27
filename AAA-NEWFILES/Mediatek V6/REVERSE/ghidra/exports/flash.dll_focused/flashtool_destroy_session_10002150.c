// PROGRAM: flash.dll
// FUNCTION: flashtool_destroy_session @ 10002150
// DIRECT CALL TARGETS:
//   10002164 -> FUN_10040330 @ 10040330


undefined4 __cdecl flashtool_destroy_session(undefined4 param_1)

{
  undefined4 uVar1;
  
                    /* 0x2150  4  flashtool_destroy_session */
  if (DAT_1010bd98 == (int *)0x0) {
    FUN_10040330(4,"Main log module is null.");
    return 0xffffffff;
  }
  uVar1 = (**(code **)(*DAT_1010bd98 + 0x10))(param_1);
  return uVar1;
}


