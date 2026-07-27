// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_00406d60 @ 00406d60
// DIRECT CALL TARGETS:
//   00406dde -> flashtool_create_session @ 00418c70
//   00406ded -> operator.new @ 004ba8c8
//   00406e0b -> FUN_00481ea0 @ 00481ea0
//   00406e1b -> FUN_0050f830 @ 0050f830
//   00406e2b -> operator.new @ 004ba8c8
//   00406e58 -> FUN_00402830 @ 00402830
//   00406e79 -> FUN_0050f210 @ 0050f210
//   00406ea4 -> FUN_0050f820 @ 0050f820
//   00406eb2 -> FUN_0050f810 @ 0050f810


void __thiscall
FUN_00406d60(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 local_24;
  int *local_20;
  
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = &DAT_007055b0;
  iVar5 = param_2[1];
  param_1[3] = *param_2;
  param_1[4] = iVar5;
  if (iVar5 != 0) {
    LOCK();
    *(int *)(iVar5 + 4) = *(int *)(iVar5 + 4) + 1;
    UNLOCK();
  }
  param_1[5] = *param_3;
  iVar5 = param_3[1];
  param_1[6] = iVar5;
  if (iVar5 != 0) {
    LOCK();
    *(int *)(iVar5 + 4) = *(int *)(iVar5 + 4) + 1;
    UNLOCK();
  }
  uVar2 = *param_4;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = uVar2;
  iVar5 = param_4[1];
  param_1[10] = iVar5;
  if (iVar5 != 0) {
    LOCK();
    *(int *)(iVar5 + 4) = *(int *)(iVar5 + 4) + 1;
    UNLOCK();
  }
  puVar6 = param_1 + 0xc;
  for (iVar5 = 0x80; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  uVar2 = flashtool_create_session();
  param_1[0xb] = uVar2;
  piVar3 = operator_new(0x2c);
  piVar3[1] = 1;
  piVar3[2] = 1;
  *piVar3 = (int)&PTR_LAB_007083e4;
  FUN_00481ea0();
  uVar2 = (**(code **)(*piVar3 + 0x10))(&PTR_PTR_vtable_00701c10);
  piVar4 = operator_new(0x30);
  piVar4[1] = 1;
  piVar4[2] = 1;
  *piVar4 = (int)&PTR_LAB_0070825c;
  local_24 = uVar2;
  local_20 = piVar3;
  FUN_00402830(&local_24);
  piVar3 = local_20;
  if (local_20 != (int *)0x0) {
    LOCK();
    piVar1 = local_20 + 1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (*piVar1 == 0) {
      (**(code **)(*local_20 + 8))();
      LOCK();
      piVar1 = piVar3 + 2;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (*piVar1 == 0) {
        (**(code **)(*piVar3 + 0xc))();
      }
    }
  }
  uVar2 = (**(code **)(*piVar4 + 0x10))(&PTR_PTR_vtable_00701c10);
  piVar3 = (int *)param_1[8];
  param_1[7] = uVar2;
  param_1[8] = piVar4;
  if (piVar3 != (int *)0x0) {
    LOCK();
    piVar4 = piVar3 + 1;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (*piVar4 == 0) {
      (**(code **)(*piVar3 + 8))();
      LOCK();
      piVar4 = piVar3 + 2;
      *piVar4 = *piVar4 + -1;
      UNLOCK();
      if (*piVar4 == 0) {
        (**(code **)(*piVar3 + 0xc))();
      }
    }
  }
  return;
}


