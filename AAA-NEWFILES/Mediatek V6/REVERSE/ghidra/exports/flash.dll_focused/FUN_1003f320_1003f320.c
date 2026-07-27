// PROGRAM: flash.dll
// FUNCTION: FUN_1003f320 @ 1003f320
// DIRECT CALL TARGETS:
//   1003f35a -> FUN_1003e1f0 @ 1003e1f0
//   1003f361 -> FUN_1003e730 @ 1003e730
//   1003f3ae -> __Mtx_lock @ 10050f02
//   1003f3bb -> _Throw_C_error @ 10050b1f
//   1003f3d3 -> __Mtx_unlock @ 10050f27
//   1003f3e0 -> _Throw_C_error @ 10050b1f
//   1003f42c -> __security_check_cookie @ 1004e91f


void FUN_1003f320(void)

{
  int *piVar1;
  _Mtx_internal_imp_t *p_Var2;
  uint uVar3;
  undefined4 *this;
  int iVar4;
  int *piVar5;
  int local_1c;
  int *piStack_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_100c9978;
  local_10 = ExceptionList;
  uVar3 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  piVar5 = &local_1c;
  _local_1c = 0;
  local_14 = uVar3;
  this = FUN_1003e1f0();
  FUN_1003e730(this,piVar5);
  local_8 = 0;
  if (local_1c == 0) {
    local_8 = 1;
    piVar5 = piStack_18;
    if (piStack_18 != (int *)0x0) {
      LOCK();
      iVar4 = piStack_18[1] + -1;
      piStack_18[1] = iVar4;
      UNLOCK();
      if (iVar4 == 0) {
        (**(code **)*piStack_18)(uVar3);
        LOCK();
        piVar1 = piVar5 + 2;
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*piVar5 + 4))();
        }
      }
    }
  }
  else {
    p_Var2 = (_Mtx_internal_imp_t *)(local_1c + 0x34);
    iVar4 = __Mtx_lock(p_Var2);
    if (iVar4 != 0) {
      std::_Throw_C_error(iVar4);
    }
    local_8 = CONCAT31(local_8._1_3_,2);
    iVar4 = __Mtx_unlock((int)p_Var2);
    if (iVar4 != 0) {
      std::_Throw_C_error(iVar4);
    }
    local_8 = 3;
    piVar5 = piStack_18;
    if (piStack_18 != (int *)0x0) {
      LOCK();
      iVar4 = piStack_18[1] + -1;
      piStack_18[1] = iVar4;
      UNLOCK();
      if (iVar4 == 0) {
        (**(code **)*piStack_18)();
        LOCK();
        piVar1 = piVar5 + 2;
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*piVar5 + 4))();
        }
      }
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


