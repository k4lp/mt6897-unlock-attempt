// PROGRAM: flash.dll
// FUNCTION: flashtool_enter_mode @ 100021c0
// DIRECT CALL TARGETS:
//   100021d4 -> FUN_10040330 @ 10040330


undefined4 __cdecl
flashtool_enter_mode
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
          undefined4 param_5)

{
  undefined4 uVar1;
  
                    /* 0x21c0  5  flashtool_enter_mode */
  if (DAT_1010bd98 == (int *)0x0) {
    FUN_10040330(4,"Main log module is null.");
    return 0xffffffff;
  }
  uVar1 = (**(code **)(*DAT_1010bd98 + 0x18))(param_1,param_2,param_3,param_4,param_5);
  return uVar1;
}


