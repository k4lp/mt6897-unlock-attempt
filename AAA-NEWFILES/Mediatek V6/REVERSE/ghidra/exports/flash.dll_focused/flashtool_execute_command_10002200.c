// PROGRAM: flash.dll
// FUNCTION: flashtool_execute_command @ 10002200
// DIRECT CALL TARGETS:
//   10002214 -> FUN_10040330 @ 10040330


undefined4 __cdecl
flashtool_execute_command(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
                    /* 0x2200  7  flashtool_execute_command */
  if (DAT_1010bd98 == (int *)0x0) {
    FUN_10040330(4,"Main log module is null.");
    return 0xffffffff;
  }
  uVar1 = (**(code **)(*DAT_1010bd98 + 0x1c))(param_1,param_2,param_3);
  return uVar1;
}


