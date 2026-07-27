// PROGRAM: account_auth.exe
// FUNCTION: FUN_00445610 @ 00445610
// DIRECT CALL TARGETS:
//   0044567f -> FUN_00402b40 @ 00402b40
//   00445699 -> FUN_004301f0 @ 004301f0
//   004456af -> FID_conflict:_free @ 00495d46
//   004456dd -> FUN_00402b40 @ 00402b40
//   004456ef -> FUN_00445f40 @ 00445f40
//   00445703 -> FUN_00402860 @ 00402860
//   00445715 -> FID_conflict:_free @ 00495d46
//   00445729 -> FUN_00402430 @ 00402430
//   00445738 -> FUN_00445f40 @ 00445f40
//   00445751 -> FID_conflict:_free @ 00495d46
//   0044575f -> FUN_00402490 @ 00402490
//   0044576d -> FID_conflict:_free @ 00495d46
//   0044578a -> FUN_0049558e @ 0049558e


void __thiscall FUN_00445610(void *this,void *param_1,undefined4 param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  byte *pbVar4;
  int local_58 [2];
  int *local_50;
  char local_49;
  void *local_48 [4];
  undefined4 local_38;
  uint local_34;
  void *local_30 [4];
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  puStack_c = &LAB_004c0be8;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_58[1] = 0;
  local_34 = 0xf;
  local_38 = 0;
  local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
  local_8 = 0;
  local_1c = 0xf;
  local_20 = 0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  FUN_00402b40(local_30,(int *)"unlockApi",9);
  local_50 = (int *)((int)this + 0x110);
  iVar1 = *local_50;
  piVar3 = (int *)FUN_004301f0(local_50,local_58,(byte *)local_30);
  local_49 = *piVar3 == iVar1;
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  if (local_49 == '\0') {
    local_1c = 0xf;
    local_20 = 0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    FUN_00402b40(local_30,(int *)"unlockApi",9);
    piVar3 = local_50;
    local_8 = CONCAT31(local_8._1_3_,1);
    pbVar4 = FUN_00445f40(local_50,(byte *)local_30);
    if (local_48 != (void **)(pbVar4 + 0x30)) {
      FUN_00402860(local_48,(int *)(pbVar4 + 0x30),0,0xffffffff);
    }
    local_8 = local_8 & 0xffffff00;
    if (0xf < local_1c) {
      FID_conflict__free(local_30[0]);
    }
    if (param_3 != (undefined4 *)0x0) {
      FUN_00402430(local_30,(int *)"unlockApi");
      local_8 = CONCAT31(local_8._1_3_,2);
      pbVar4 = FUN_00445f40(piVar3,(byte *)local_30);
      uVar2 = *(undefined4 *)(pbVar4 + 0x7c);
      *param_3 = *(undefined4 *)(pbVar4 + 0x78);
      param_3[1] = uVar2;
      if (0xf < local_1c) {
        FID_conflict__free(local_30[0]);
      }
    }
  }
  FUN_00402490(param_1,(undefined8 *)local_48);
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


