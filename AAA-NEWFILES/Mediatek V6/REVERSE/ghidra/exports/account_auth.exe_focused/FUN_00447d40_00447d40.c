// PROGRAM: account_auth.exe
// FUNCTION: FUN_00447d40 @ 00447d40
// DIRECT CALL TARGETS:
//   00447dd2 -> FUN_00402860 @ 00402860
//   00447df8 -> FUN_00402860 @ 00402860
//   00447e1e -> FUN_00402860 @ 00402860
//   00447e31 -> FUN_00402770 @ 00402770
//   00447e45 -> FUN_00447c40 @ 00447c40
//   00447e70 -> FUN_00402860 @ 00402860
//   00447e90 -> FUN_004026b0 @ 004026b0
//   00447eac -> FID_conflict:_free @ 00495d46
//   00447ee7 -> FID_conflict:_free @ 00495d46
//   00447ef9 -> FUN_0042b430 @ 0042b430
//   00447f07 -> FID_conflict:_free @ 00495d46
//   00447f1c -> FID_conflict:_free @ 00495d46
//   00447f3f -> FID_conflict:_free @ 00495d46
//   00447f6e -> FUN_00402b40 @ 00402b40
//   00447f89 -> FUN_00420700 @ 00420700
//   00447f9a -> FID_conflict:_free @ 00495d46
//   00447fd8 -> FID_conflict:_free @ 00495d46
//   00447ff9 -> FID_conflict:_free @ 00495d46
//   0044801e -> FUN_0049558e @ 0049558e


void __fastcall FUN_00447d40(uint *param_1,undefined4 *param_2,char param_3)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 *_Memory;
  undefined4 *puVar3;
  void **ppvVar4;
  uint uVar5;
  int *piVar6;
  undefined4 *local_bc;
  undefined4 *local_b8;
  undefined4 local_b4;
  uint *local_b0;
  uint local_ac;
  undefined1 local_a8;
  undefined4 local_98;
  undefined4 local_94;
  void *local_90 [5];
  uint local_7c;
  void *local_78 [4];
  undefined4 local_68;
  uint local_64;
  void *local_60 [4];
  undefined4 local_50;
  uint local_4c;
  void *local_48 [4];
  undefined4 local_38;
  uint local_34;
  void *local_30 [4];
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c0eb7;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  uVar5 = 0;
  local_ac = 0;
  local_94 = 0xf;
  local_98 = 0;
  local_a8 = 0;
  local_bc = (undefined4 *)0x0;
  local_b8 = (undefined4 *)0x0;
  local_b4 = 0;
  local_8._1_3_ = 0;
  local_8._0_1_ = 1;
  piVar1 = (int *)param_2[1];
  ppvVar4 = &local_10;
  local_b0 = param_1;
  local_10 = ExceptionList;
  for (piVar6 = (int *)*param_2; ExceptionList = ppvVar4, piVar6 != piVar1; piVar6 = piVar6 + 0xc) {
    local_64 = 0xf;
    local_68 = 0;
    local_78[0] = (void *)((uint)local_78[0] & 0xffffff00);
    FUN_00402860(local_78,piVar6,0,0xffffffff);
    local_8._0_1_ = 2;
    local_4c = 0xf;
    local_50 = 0;
    local_60[0] = (void *)((uint)local_60[0] & 0xffffff00);
    FUN_00402860(local_60,piVar6 + 6,0,0xffffffff);
    local_8._0_1_ = 3;
    local_34 = 0xf;
    local_38 = 0;
    local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
    FUN_00402860(local_48,(int *)local_78,0,0xffffffff);
    local_8._0_1_ = 4;
    FUN_00402770(local_48,(int *)&DAT_004dd7c0,1);
    if (param_3 == '\0') {
      local_1c = 0xf;
      local_20 = 0;
      local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
      FUN_00402860(local_30,(int *)local_60,0,0xffffffff);
      ppvVar4 = local_30;
      local_8 = 6;
      uVar5 = uVar5 | 2;
    }
    else {
      ppvVar4 = (void **)FUN_00447c40(local_90,local_60);
      local_8 = CONCAT31(local_8._1_3_,5);
      uVar5 = uVar5 | 1;
    }
    local_ac = uVar5;
    FUN_004026b0(local_48,ppvVar4,0,0xffffffff);
    if ((uVar5 & 2) != 0) {
      uVar5 = uVar5 & 0xfffffffd;
      local_ac = uVar5;
      if (0xf < local_1c) {
        FID_conflict__free(local_30[0]);
      }
      local_1c = 0xf;
      local_20 = 0;
      local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    }
    local_8 = 4;
    if (((uVar5 & 1) != 0) && (uVar5 = uVar5 & 0xfffffffe, local_ac = uVar5, 0xf < local_7c)) {
      FID_conflict__free(local_90[0]);
    }
    FUN_0042b430(&local_bc,(int *)local_48);
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
    local_8._0_1_ = 1;
    if (0xf < local_4c) {
      FID_conflict__free(local_60[0]);
    }
    local_4c = 0xf;
    local_50 = 0;
    local_60[0] = (void *)((uint)local_60[0] & 0xffffff00);
    if (0xf < local_64) {
      FID_conflict__free(local_78[0]);
    }
    ppvVar4 = ExceptionList;
  }
  local_1c = 0xf;
  local_20 = 0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  FUN_00402b40(local_30,(int *)&DAT_004dec1c,1);
  local_8 = CONCAT31(local_8._1_3_,7);
  FUN_00420700(local_b0,(int *)&local_bc,local_30);
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  puVar3 = local_b8;
  _Memory = local_bc;
  local_1c = 0xf;
  local_20 = 0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  puVar2 = local_bc;
  if (local_bc != (undefined4 *)0x0) {
    for (; puVar2 != puVar3; puVar2 = puVar2 + 6) {
      if (0xf < (uint)puVar2[5]) {
        FID_conflict__free((void *)*puVar2);
      }
      puVar2[5] = 0xf;
      puVar2[4] = 0;
      *(undefined1 *)puVar2 = 0;
    }
    FID_conflict__free(_Memory);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


