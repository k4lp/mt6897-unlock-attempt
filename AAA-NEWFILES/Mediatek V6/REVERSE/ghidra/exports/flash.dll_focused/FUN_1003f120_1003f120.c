// PROGRAM: flash.dll
// FUNCTION: FUN_1003f120 @ 1003f120
// DIRECT CALL TARGETS:
//   1003f15d -> FUN_1003e1f0 @ 1003e1f0
//   1003f164 -> FUN_1003e2e0 @ 1003e2e0
//   1003f178 -> FUN_1003e1f0 @ 1003e1f0
//   1003f17f -> FUN_1003e730 @ 1003e730
//   1003f18d -> FUN_1004e930 @ 1004e930
//   1003f19c -> _memset @ 10085730
//   1003f1ea -> FUN_1003dd30 @ 1003dd30
//   1003f282 -> __security_check_cookie @ 1004e91f


void FUN_1003f120(undefined4 *param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  int *piVar5;
  undefined4 local_24;
  undefined4 *local_20;
  int local_1c;
  int *piStack_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_100c9948;
  local_10 = ExceptionList;
  local_14 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  if (param_1 != (undefined4 *)0x0) {
    puVar3 = FUN_1003e1f0();
    uVar4 = FUN_1003e2e0(puVar3);
    piVar5 = &local_1c;
    _local_1c = 0;
    puVar3 = FUN_1003e1f0();
    FUN_1003e730(puVar3,piVar5);
    local_8 = 0;
    puVar3 = (undefined4 *)FUN_1004e930(0x2c);
    local_20 = puVar3;
    _memset(puVar3,0,0x2c);
    *puVar3 = BootRom::vftable;
    puVar3[1] = 0;
    puVar3[2] = 0;
    local_20 = (undefined4 *)0x0;
    puVar3[3] = 30000;
    *(undefined1 *)(puVar3 + 4) = 0;
    puVar3[9] = 0;
    puVar3[10] = 0xf;
    *(undefined1 *)(puVar3 + 5) = 0;
    local_24 = 0;
    FUN_1003dd30(&local_24,puVar3);
    *(undefined4 *)(local_1c + 0x20) = local_24;
    piVar5 = *(int **)(local_1c + 0x24);
    *(undefined4 **)(local_1c + 0x24) = local_20;
    local_8 = CONCAT31(local_8._1_3_,1);
    if (piVar5 != (int *)0x0) {
      LOCK();
      iVar2 = piVar5[1] + -1;
      piVar5[1] = iVar2;
      UNLOCK();
      if (iVar2 == 0) {
        (**(code **)*piVar5)();
        LOCK();
        iVar2 = piVar5[2] + -1;
        piVar5[2] = iVar2;
        UNLOCK();
        if (iVar2 == 0) {
          (**(code **)(*piVar5 + 4))();
        }
      }
    }
    *(undefined4 *)(local_1c + 0x30) = 0;
    local_8 = 3;
    piVar5 = piStack_18;
    if (piStack_18 != (int *)0x0) {
      LOCK();
      iVar2 = piStack_18[1] + -1;
      piStack_18[1] = iVar2;
      UNLOCK();
      if (iVar2 == 0) {
        (**(code **)*piStack_18)();
        LOCK();
        piVar1 = piVar5 + 2;
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*piVar5 + 4))();
        }
      }
    }
    *param_1 = uVar4;
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


