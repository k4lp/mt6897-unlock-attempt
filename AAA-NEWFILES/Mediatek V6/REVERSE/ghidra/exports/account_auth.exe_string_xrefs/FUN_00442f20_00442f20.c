// PROGRAM: account_auth.exe
// FUNCTION: FUN_00442f20 @ 00442f20
// REFERENCED STRINGS:
//   https://account.xiaomi.com/
//   Cookie: passToken=
//   https://account.xiaomi.com/pass/logout


void __fastcall FUN_00442f20(void *param_1)

{
  undefined4 *puVar1;
  void *this;
  undefined1 uVar2;
  undefined4 *puVar3;
  int *piVar4;
  void **ppvVar5;
  uint uVar6;
  undefined4 in_stack_fffffd14;
  int local_2a4 [4];
  int local_294 [22];
  undefined **local_23c [19];
  undefined4 *local_1f0;
  undefined4 *local_1ec;
  undefined4 local_1e8;
  uint local_1e4;
  void *local_1e0;
  undefined4 local_1dc [69];
  undefined4 local_c8;
  void *local_c4;
  undefined4 local_b4;
  uint local_b0;
  void *local_ac;
  undefined4 local_9c;
  uint local_98;
  void *local_94 [4];
  undefined4 local_84;
  uint local_80;
  void *local_7c [4];
  undefined4 local_6c;
  uint local_68;
  void *local_64 [4];
  undefined4 local_54;
  uint local_50;
  void *local_4c [4];
  undefined4 local_3c;
  uint local_38;
  int *local_34;
  undefined4 local_30;
  void *local_2c [4];
  undefined4 local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c07ef;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_68 = 0xf;
  local_6c = 0;
  local_7c[0] = (void *)((uint)local_7c[0] & 0xffffff00);
  local_1e0 = param_1;
  FUN_00402b40(local_7c,(int *)"https://account.xiaomi.com/pass/logout",0x26);
  local_8 = 0;
  FUN_00402770(local_7c,(int *)"?userId=",8);
  puVar3 = (undefined4 *)FUN_00445a60(param_1,(undefined1 *)local_2c);
  local_8._0_1_ = 1;
  FUN_004026b0(local_7c,puVar3,0,0xffffffff);
  local_8._0_1_ = 0;
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  FUN_00402770(local_7c,(int *)"&callback=",10);
  FUN_00402770(local_7c,(int *)"https://account.xiaomi.com/",0x1b);
  FUN_00402770(local_7c,(int *)"&_json=true&passive=true&hidden=false",0x25);
  FUN_004460a0(local_2a4);
  local_8._0_1_ = 2;
  puVar3 = (undefined4 *)FUN_00445ae0(param_1,(undefined1 *)local_2c);
  local_8._0_1_ = 3;
  piVar4 = FUN_00417720(local_294,"Cookie: passToken=");
  piVar4 = FUN_0041eee0(piVar4,(undefined4 *)((int)param_1 + 0x38));
  piVar4 = FUN_00417720(piVar4,"; userId=");
  piVar4 = FUN_0041eee0(piVar4,puVar3);
  piVar4 = FUN_00417720(piVar4,"; deviceId=");
  FUN_0041eee0(piVar4,(undefined4 *)((int)param_1 + 0x130));
  local_8._0_1_ = 2;
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  this = local_1e0;
  local_80 = 0xf;
  local_84 = 0;
  local_94[0] = (void *)((uint)local_94[0] & 0xffffff00);
  FUN_00402860(local_94,(int *)((int)local_1e0 + 0x20),0,0xffffffff);
  piVar4 = (int *)FUN_0043e3e0((undefined1 *)local_1dc);
  local_8._0_1_ = 5;
  FUN_0043fc70(this,piVar4);
  local_8._0_1_ = 4;
  FUN_0043e4f0(local_1dc);
  piVar4 = (int *)((int)this + 0x110);
  FUN_00446360(*(int **)(*(int *)((int)this + 0x110) + 4));
  *(int *)(*piVar4 + 4) = *piVar4;
  *(int *)*piVar4 = *piVar4;
  *(int *)(*piVar4 + 8) = *piVar4;
  *(undefined4 *)((int)this + 0x114) = 0;
  local_50 = 0xf;
  local_54 = 0;
  local_64[0] = (void *)((uint)local_64[0] & 0xffffff00);
  local_38 = 0xf;
  local_3c = 0;
  local_4c[0] = (void *)((uint)local_4c[0] & 0xffffff00);
  local_8._0_1_ = 7;
  local_34 = (int *)0x0;
  local_30 = 0;
  local_34 = (int *)FUN_0040b6e0();
  local_8 = CONCAT31(local_8._1_3_,8);
  FUN_00402860(local_64,(int *)local_7c,0,0xffffffff);
  ppvVar5 = FUN_00446200(local_2a4,local_2c);
  if (local_4c != ppvVar5) {
    if (0xf < local_38) {
      FID_conflict__free(local_4c[0]);
    }
    local_38 = 0xf;
    local_3c = 0;
    local_4c[0] = (void *)((uint)local_4c[0] & 0xffffff00);
    FUN_00402650(local_4c,(undefined8 *)ppvVar5);
  }
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  local_c8 = 0;
  local_b0 = 0xf;
  local_b4 = 0;
  local_c4 = (void *)((uint)local_c4 & 0xffffff00);
  local_98 = 0xf;
  local_9c = 0;
  local_ac = (void *)((uint)local_ac & 0xffffff00);
  local_8._0_1_ = 9;
  FUN_0043fb60(&stack0xfffffd14,(int *)local_64);
  local_1e4 = 10000000;
  local_1e0 = (void *)0x0;
  FUN_0043ea80(&local_1e4,(int)&local_c8,in_stack_fffffd14);
  local_1f0 = (undefined4 *)0x0;
  local_1ec = (undefined4 *)0x0;
  local_1e8 = 0;
  local_8._0_1_ = 10;
  uVar2 = (undefined1)local_8;
  local_8._0_1_ = 10;
  uVar6 = 0;
  if (*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2 != 0) {
    do {
      local_18 = 0xf;
      local_1c = 0;
      local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
      FUN_00402b40(local_2c,(int *)"https://account.xiaomi.com/",0x1b);
      local_8._0_1_ = 0xb;
      uVar2 = (undefined1)local_8;
      local_8._0_1_ = 0xb;
      if ((uint)(*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2) <= uVar6) {
        local_8._0_1_ = uVar2;
                    /* WARNING: Subroutine does not return */
        FUN_00494c5c("invalid vector<T> subscript");
      }
      (**(code **)(**(int **)(*(int *)((int)this + 400) + uVar6 * 4) + 8))();
      local_8._0_1_ = 10;
      if (0xf < local_18) {
        FID_conflict__free(local_2c[0]);
      }
      puVar3 = local_1ec;
      uVar6 = uVar6 + 1;
    } while (uVar6 < (uint)(*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2));
    uVar2 = (undefined1)local_8;
    puVar1 = local_1f0;
    if (local_1f0 != (undefined4 *)0x0) {
      for (; puVar1 != puVar3; puVar1 = puVar1 + 6) {
        if (0xf < (uint)puVar1[5]) {
          FID_conflict__free((void *)*puVar1);
        }
        puVar1[5] = 0xf;
        puVar1[4] = 0;
        *(undefined1 *)puVar1 = 0;
      }
      FID_conflict__free(local_1f0);
      local_1f0 = (undefined4 *)0x0;
      local_1ec = (undefined4 *)0x0;
      local_1e8 = 0;
      uVar2 = (undefined1)local_8;
    }
  }
  local_8._0_1_ = uVar2;
  if (0xf < local_98) {
    FID_conflict__free(local_ac);
  }
  local_98 = 0xf;
  local_9c = 0;
  local_ac = (void *)((uint)local_ac & 0xffffff00);
  if (0xf < local_b0) {
    FID_conflict__free(local_c4);
  }
  local_b0 = 0xf;
  local_b4 = 0;
  local_c4 = (void *)((uint)local_c4 & 0xffffff00);
  FUN_0040b390(&local_34,&local_1e0,(int *)*local_34,local_34);
  FID_conflict__free(local_34);
  if (0xf < local_38) {
    FID_conflict__free(local_4c[0]);
  }
  local_38 = 0xf;
  local_3c = 0;
  local_4c[0] = (void *)((uint)local_4c[0] & 0xffffff00);
  if (0xf < local_50) {
    FID_conflict__free(local_64[0]);
  }
  local_50 = 0xf;
  local_54 = 0;
  local_64[0] = (void *)((uint)local_64[0] & 0xffffff00);
  if (0xf < local_80) {
    FID_conflict__free(local_94[0]);
  }
  local_80 = 0xf;
  local_84 = 0;
  local_94[0] = (void *)((uint)local_94[0] & 0xffffff00);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00446150((int)local_23c);
  local_23c[0] = std::ios_base::vftable;
  std::ios_base::_Ios_base_dtor((ios_base *)local_23c);
  if (0xf < local_68) {
    FID_conflict__free(local_7c[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


