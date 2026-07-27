// PROGRAM: flash.dll
// FUNCTION: FUN_1003eee0 @ 1003eee0
// DIRECT CALL TARGETS:
//   1003ef20 -> FUN_1003e1f0 @ 1003e1f0
//   1003ef27 -> FUN_1003e730 @ 1003e730
//   1003ef41 -> FUN_10040330 @ 10040330
//   1003ef60 -> __Mtx_lock @ 10050f02
//   1003ef6d -> _Throw_C_error @ 10050b1f
//   1003efc1 -> FUN_1000c8c0 @ 1000c8c0
//   1003efd1 -> FUN_10040330 @ 10040330
//   1003eff4 -> FUN_1000c8c0 @ 1000c8c0
//   1003f004 -> FUN_10040330 @ 10040330
//   1003f050 -> FUN_1000c8c0 @ 1000c8c0
//   1003f060 -> FUN_10040330 @ 10040330
//   1003f07a -> __Mtx_unlock @ 10050f27
//   1003f087 -> _Throw_C_error @ 10050b1f
//   1003f0d3 -> __security_check_cookie @ 1004e91f


void __fastcall FUN_1003eee0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  uint uVar2;
  undefined4 *this;
  int iVar3;
  uint *puVar4;
  int iVar5;
  uint *puVar6;
  char *pcVar7;
  int *piVar8;
  int local_1c;
  int *piStack_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_100c9910;
  local_10 = ExceptionList;
  uVar2 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  piVar8 = &local_1c;
  _local_1c = 0;
  local_14 = uVar2;
  this = FUN_1003e1f0();
  FUN_1003e730(this,piVar8);
  local_8 = 0;
  iVar5 = local_1c;
  if (local_1c == 0) {
    FUN_10040330(4,"invalid session.");
  }
  else {
    iVar3 = __Mtx_lock((_Mtx_internal_imp_t *)(local_1c + 0x34));
    if (iVar3 != 0) {
      std::_Throw_C_error(iVar3);
    }
    local_8 = CONCAT31(local_8._1_3_,2);
    iVar3 = *(int *)(iVar5 + 0x30);
    if (iVar3 == 1) {
      iVar3 = (**(code **)(**(int **)(iVar5 + 0x20) + 0x3c))(param_2,param_3);
      if (iVar3 < 0) {
        puVar4 = (uint *)(**(code **)(**(int **)(iVar5 + 0x20) + 0x40))();
        puVar6 = puVar4;
        do {
          uVar2 = *puVar6;
          puVar6 = (uint *)((int)puVar6 + 1);
        } while ((char)uVar2 != '\0');
        pcVar7 = (char *)(iVar5 + 100);
        FUN_1000c8c0(pcVar7,puVar4,(int)puVar6 - ((int)puVar4 + 1));
        if (0xf < *(uint *)(iVar5 + 0x78)) {
          pcVar7 = *(char **)pcVar7;
        }
        FUN_10040330(4,pcVar7);
      }
    }
    else if ((iVar3 == 2) || (iVar3 == 3)) {
      (**(code **)(**(int **)(iVar5 + 0x28) + 8))(param_3,uVar2);
      iVar3 = (**(code **)(**(int **)(iVar5 + 0x28) + 0xc))(param_2);
      if (iVar3 < 0) {
        puVar4 = (uint *)(**(code **)(**(int **)(iVar5 + 0x28) + 0x10))();
        puVar6 = puVar4;
        do {
          uVar2 = *puVar6;
          puVar6 = (uint *)((int)puVar6 + 1);
        } while ((char)uVar2 != '\0');
        pcVar7 = (char *)(iVar5 + 100);
        FUN_1000c8c0(pcVar7,puVar4,(int)puVar6 - ((int)puVar4 + 1));
        if (0xf < *(uint *)(iVar5 + 0x78)) {
          pcVar7 = *(char **)pcVar7;
        }
        FUN_10040330(4,pcVar7);
      }
      (**(code **)(**(int **)(iVar5 + 0x28) + 8))(0);
    }
    else {
      pcVar7 = (char *)(iVar5 + 100);
      FUN_1000c8c0(pcVar7,(uint *)"Not in DA flash mode or BROM mode.",0x22);
      if (0xf < *(uint *)(iVar5 + 0x78)) {
        pcVar7 = *(char **)pcVar7;
      }
      FUN_10040330(4,pcVar7);
    }
    local_8 = CONCAT31(local_8._1_3_,4);
    iVar5 = __Mtx_unlock(iVar5 + 0x34);
    if (iVar5 != 0) {
      std::_Throw_C_error(iVar5);
    }
  }
  local_8 = 5;
  piVar8 = piStack_18;
  if (piStack_18 != (int *)0x0) {
    LOCK();
    iVar5 = piStack_18[1] + -1;
    piStack_18[1] = iVar5;
    UNLOCK();
    if (iVar5 == 0) {
      (**(code **)*piStack_18)();
      LOCK();
      piVar1 = piVar8 + 2;
      iVar5 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*piVar8 + 4))();
      }
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


