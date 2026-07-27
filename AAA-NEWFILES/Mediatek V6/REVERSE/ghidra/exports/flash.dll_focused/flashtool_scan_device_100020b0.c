// PROGRAM: flash.dll
// FUNCTION: flashtool_scan_device @ 100020b0
// DIRECT CALL TARGETS:
//   100020c4 -> FUN_10040330 @ 10040330


undefined4 __cdecl
flashtool_scan_device
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
          undefined4 param_5)

{
  undefined4 uVar1;
  
                    /* 0x20b0  9  flashtool_scan_device */
  if (DAT_1010bd98 == (int *)0x0) {
    FUN_10040330(4,"Main log module is null.");
    return 0xffffffff;
  }
  uVar1 = (**(code **)(*DAT_1010bd98 + 8))(param_1,param_2,param_3,param_4,param_5);
  return uVar1;
}


