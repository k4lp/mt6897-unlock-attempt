// PROGRAM: account_auth.exe
// FUNCTION: FUN_004452a0 @ 004452a0
// REFERENCED STRINGS:
//   https://account.xiaomi.com/pass/serviceLoginAuth2


void __fastcall FUN_004452a0(undefined1 *param_1,int *param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  void **ppvVar3;
  void *local_8c [5];
  uint local_78;
  void *local_74 [4];
  undefined4 local_64;
  uint local_60;
  void *local_5c [4];
  undefined4 local_4c;
  uint local_48;
  void *local_44 [4];
  undefined4 local_34;
  uint local_30;
  void *local_2c [4];
  undefined4 local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c0b63;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  FUN_00402860(local_2c,param_2,0,0xffffffff);
  local_8._0_1_ = 0;
  local_8._1_3_ = 0;
  if (param_2[4] == 0) {
    *(undefined4 *)(param_1 + 0x14) = 0xf;
    *(undefined4 *)(param_1 + 0x10) = 0;
    *param_1 = 0;
    FUN_00402860(param_1,param_2,0,0xffffffff);
  }
  else {
    local_30 = 0xf;
    local_34 = 0;
    local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
    FUN_00402b40(local_44,(int *)"https://account.xiaomi.com/pass/serviceLoginAuth2",0x31);
    local_8._0_1_ = 1;
    FUN_0044c170(local_5c,(int *)local_44);
    local_8._0_1_ = 2;
    uVar1 = FUN_0040ad40(local_2c,&DAT_004deae4,0,4);
    if (uVar1 == 0xffffffff) {
      puVar2 = FUN_00437230(local_8c,(int *)"https://",local_5c);
      local_8._0_1_ = 3;
      ppvVar3 = FUN_00446840(local_74,puVar2,local_2c);
      if (local_2c != ppvVar3) {
        if (0xf < local_18) {
          FID_conflict__free(local_2c[0]);
        }
        local_18 = 0xf;
        local_1c = 0;
        local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
        FUN_00402650(local_2c,(undefined8 *)ppvVar3);
      }
      if (0xf < local_60) {
        FID_conflict__free(local_74[0]);
      }
      local_60 = 0xf;
      local_64 = 0;
      local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
      if (0xf < local_78) {
        FID_conflict__free(local_8c[0]);
      }
    }
    FUN_00402490(param_1,(undefined8 *)local_2c);
    if (0xf < local_48) {
      FID_conflict__free(local_5c[0]);
    }
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = (void *)((uint)local_5c[0] & 0xffffff00);
    if (0xf < local_30) {
      FID_conflict__free(local_44[0]);
    }
    local_30 = 0xf;
    local_34 = 0;
    local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
  }
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


