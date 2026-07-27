// PROGRAM: flash.dll
// FUNCTION: flashtool_get_last_error_msg @ 10002240
// DIRECT CALL TARGETS:
//   10002254 -> FUN_10040330 @ 10040330


undefined4 __cdecl flashtool_get_last_error_msg(undefined4 param_1)

{
  undefined4 uVar1;
  
                    /* 0x2240  8  flashtool_get_last_error_msg */
  if (DAT_1010bd98 == (int *)0x0) {
    FUN_10040330(4,"Main log module is null.");
    return 0;
  }
  uVar1 = (**(code **)(*DAT_1010bd98 + 0x20))(param_1);
  return uVar1;
}


