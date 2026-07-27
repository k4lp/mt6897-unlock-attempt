// PROGRAM: flash.dll
// FUNCTION: flashtool_startup @ 10001fc0
// DIRECT CALL TARGETS:
//   10001ff3 -> FUN_1004e930 @ 1004e930
//   10002065 -> FUN_1003f0e0 @ 1003f0e0
//   10002074 -> FUN_10040330 @ 10040330


int __cdecl flashtool_startup(undefined4 param_1)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
                    /* 0x1fc0  10  flashtool_startup */
  local_8 = 0xffffffff;
  puStack_c = &LAB_100c4680;
  local_10 = ExceptionList;
  uVar3 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  piVar4 = DAT_1010bd9c;
  if (DAT_1010bd98 == (int *)0x0) {
    piVar4 = (int *)FUN_1004e930(0x10);
    piVar4[1] = 1;
    DAT_1010bd98 = piVar4 + 3;
    piVar4[2] = 1;
    *piVar4 = (int)std::_Ref_count_obj<logic_functions>::vftable;
    *DAT_1010bd98 = (int)logic_functions::vftable;
    piVar2 = DAT_1010bd9c;
    local_8 = 0;
    if (DAT_1010bd9c != (int *)0x0) {
      LOCK();
      piVar1 = DAT_1010bd9c + 1;
      iVar5 = *piVar1 + -1;
      DAT_1010bd9c = piVar4;
      *piVar1 = iVar5;
      UNLOCK();
      piVar4 = DAT_1010bd9c;
      if (iVar5 == 0) {
        (**(code **)*piVar2)();
        LOCK();
        piVar4 = piVar2 + 2;
        iVar5 = *piVar4;
        *piVar4 = *piVar4 + -1;
        UNLOCK();
        piVar4 = DAT_1010bd9c;
        if (iVar5 == 1) {
          (**(code **)(*piVar2 + 4))();
          piVar4 = DAT_1010bd9c;
        }
      }
    }
  }
  DAT_1010bd9c = piVar4;
  local_8 = 0xffffffff;
  iVar5 = (**(code **)*DAT_1010bd98)(param_1,uVar3);
  if (iVar5 != 0) {
    FUN_10040330(5,"main logic module startup error.");
  }
  ExceptionList = local_10;
  return iVar5;
}


