// PROGRAM: account_auth.exe
// FUNCTION: FUN_00442820 @ 00442820
// REFERENCED STRINGS:
//   https://account.xiaomi.com/
//   https://account.xiaomi.com/pass/loginStep2
//   Cookie: step1Token =


void __thiscall FUN_00442820(void *this,byte *param_1)

{
  int iVar1;
  undefined1 uVar2;
  char cVar3;
  byte *pbVar4;
  byte *this_00;
  void **ppvVar5;
  undefined4 *puVar6;
  void *pvVar7;
  int *piVar8;
  uint uVar9;
  undefined4 in_stack_fffffec0;
  int local_f8 [2];
  uint local_f0;
  byte *local_ec [2];
  void *local_e4 [5];
  uint local_d0;
  int local_cc;
  void *local_c8;
  undefined4 local_b8;
  uint local_b4;
  void *local_b0;
  undefined4 local_a0;
  uint local_9c;
  void *local_98 [4];
  undefined4 local_88;
  uint local_84;
  void *local_80 [4];
  undefined4 local_70;
  uint local_6c;
  void *local_68 [4];
  undefined4 local_58;
  uint local_54;
  int *local_50;
  undefined4 local_4c;
  void *local_48 [4];
  undefined4 local_38;
  uint local_34;
  void *local_30 [3];
  undefined4 *local_24;
  undefined4 *local_20;
  undefined4 *local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c0754;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_ec[0] = param_1;
  local_6c = 0xf;
  local_70 = 0;
  local_80[0] = (void *)((uint)local_80[0] & 0xffffff00);
  local_54 = 0xf;
  local_58 = 0;
  local_68[0] = (void *)((uint)local_68[0] & 0xffffff00);
  local_8 = 1;
  local_50 = (int *)0x0;
  local_4c = 0;
  local_50 = (int *)FUN_0040b6e0();
  local_8 = 2;
  local_1c = (undefined4 *)0xf;
  local_20 = (undefined4 *)0x0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  FUN_00402b40(local_30,(int *)"_sign",5);
  local_8 = CONCAT31(local_8._1_3_,3);
  pbVar4 = FUN_00445e90(&local_50,(byte *)local_30);
  if (pbVar4 != (byte *)((int)this + 0xb0)) {
    FUN_00402860(pbVar4,(int *)((int)this + 0xb0),0,0xffffffff);
  }
  local_8._0_1_ = 2;
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = (undefined4 *)0xf;
  local_20 = (undefined4 *)0x0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  FUN_00402b40(local_30,(int *)&DAT_004de594,2);
  local_8 = CONCAT31(local_8._1_3_,4);
  pbVar4 = FUN_00445e90(&local_50,(byte *)local_30);
  if (pbVar4 != (byte *)((int)this + 200)) {
    FUN_00402860(pbVar4,(int *)((int)this + 200),0,0xffffffff);
  }
  local_8._0_1_ = 2;
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = (undefined4 *)0xf;
  local_20 = (undefined4 *)0x0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  FUN_00402b40(local_30,(int *)&DAT_004de5b0,4);
  local_8._0_1_ = 5;
  pbVar4 = (byte *)FUN_00445ae0(this,(undefined1 *)local_48);
  local_8 = CONCAT31(local_8._1_3_,6);
  this_00 = FUN_00445e90(&local_50,(byte *)local_30);
  if (this_00 != pbVar4) {
    if (0xf < *(uint *)(this_00 + 0x14)) {
      FID_conflict__free(*(void **)this_00);
    }
    this_00[0x14] = 0xf;
    this_00[0x15] = 0;
    this_00[0x16] = 0;
    this_00[0x17] = 0;
    this_00[0x10] = 0;
    this_00[0x11] = 0;
    this_00[0x12] = 0;
    this_00[0x13] = 0;
    *this_00 = 0;
    FUN_00402650(this_00,(undefined8 *)pbVar4);
  }
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  local_8._0_1_ = 2;
  local_34 = 0xf;
  local_38 = 0;
  local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = (undefined4 *)0xf;
  local_20 = (undefined4 *)0x0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  FUN_00402b40(local_30,(int *)"code ",5);
  local_8 = CONCAT31(local_8._1_3_,7);
  pbVar4 = FUN_00445e90(&local_50,(byte *)local_30);
  if (pbVar4 != local_ec[0]) {
    FUN_00402860(pbVar4,(int *)local_ec[0],0,0xffffffff);
  }
  local_8._0_1_ = 2;
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = (undefined4 *)0xf;
  local_20 = (undefined4 *)0x0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  FUN_00402b40(local_30,(int *)"trust",5);
  local_8._0_1_ = 8;
  pbVar4 = FUN_00445e90(&local_50,(byte *)local_30);
  FUN_00402b40(pbVar4,(int *)"false",5);
  local_8._0_1_ = 2;
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = (undefined4 *)0xf;
  local_20 = (undefined4 *)0x0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  FUN_00402b40(local_30,(int *)"https://account.xiaomi.com/pass/loginStep2",0x2a);
  local_8 = CONCAT31(local_8._1_3_,9);
  ppvVar5 = FUN_00417de0(local_48,local_30,(int *)"?_json=true");
  if (local_80 != ppvVar5) {
    if (0xf < local_6c) {
      FID_conflict__free(local_80[0]);
    }
    local_6c = 0xf;
    local_70 = 0;
    local_80[0] = (void *)((uint)local_80[0] & 0xffffff00);
    FUN_00402650(local_80,(undefined8 *)ppvVar5);
  }
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  local_8._0_1_ = 2;
  local_34 = 0xf;
  local_38 = 0;
  local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  puVar6 = FUN_00437230(local_e4,(int *)"Cookie: step1Token =",(undefined4 *)((int)this + 0xf8));
  local_8._0_1_ = 10;
  pvVar7 = FUN_00417de0(local_98,puVar6,(int *)"; deviceId=");
  local_8._0_1_ = 0xb;
  pvVar7 = FUN_00446840(local_30,pvVar7,(undefined4 *)((int)this + 0x130));
  local_8 = CONCAT31(local_8._1_3_,0xc);
  ppvVar5 = FUN_00417de0(local_48,pvVar7,(int *)&DAT_004de668);
  if (local_68 != ppvVar5) {
    if (0xf < local_54) {
      FID_conflict__free(local_68[0]);
    }
    local_54 = 0xf;
    local_58 = 0;
    local_68[0] = (void *)((uint)local_68[0] & 0xffffff00);
    FUN_00402650(local_68,(undefined8 *)ppvVar5);
  }
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  local_34 = 0xf;
  local_38 = 0;
  local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = (undefined4 *)0xf;
  local_20 = (undefined4 *)0x0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  if (0xf < local_84) {
    FID_conflict__free(local_98[0]);
  }
  local_84 = 0xf;
  local_88 = 0;
  local_98[0] = (void *)((uint)local_98[0] & 0xffffff00);
  if (0xf < local_d0) {
    FID_conflict__free(local_e4[0]);
  }
  local_cc = 0;
  local_b4 = 0xf;
  local_b8 = 0;
  local_c8 = (void *)((uint)local_c8 & 0xffffff00);
  local_9c = 0xf;
  local_a0 = 0;
  local_b0 = (void *)((uint)local_b0 & 0xffffff00);
  local_8._0_1_ = 0xd;
  FUN_0043fb60(&stack0xfffffec0,(int *)local_80);
  local_f0 = 10000000;
  local_ec[0] = (byte *)0x0;
  cVar3 = FUN_0043ea80(&local_f0,(int)&local_cc,in_stack_fffffec0);
  if ((cVar3 != '\0') &&
     (local_ec[0] = (byte *)FUN_00440790(&local_cc,this), local_ec[0] == (byte *)0x0)) {
    piVar8 = FUN_00427db0(local_f8);
    iVar1 = piVar8[1];
    *(int *)((int)this + 0x1a0) = *piVar8;
    *(int *)((int)this + 0x1a4) = iVar1;
    local_8._0_1_ = 0xe;
    uVar9 = 0;
    local_24 = (undefined4 *)0x0;
    local_20 = local_24;
    local_1c = local_24;
    if (*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2 != 0) {
      do {
        local_34 = 0xf;
        local_38 = 0;
        local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
        FUN_00402b40(local_48,(int *)"https://account.xiaomi.com/",0x1b);
        local_8._0_1_ = 0xf;
        uVar2 = (undefined1)local_8;
        local_8._0_1_ = 0xf;
        if ((uint)(*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2) <= uVar9) {
          local_8._0_1_ = uVar2;
                    /* WARNING: Subroutine does not return */
          FUN_00494c5c("invalid vector<T> subscript");
        }
        piVar8 = *(int **)(*(int *)((int)this + 400) + uVar9 * 4);
        FUN_00445a60(this,(undefined1 *)local_98);
        local_8 = CONCAT31(local_8._1_3_,0x10);
        (**(code **)(*piVar8 + 4))();
        if (0xf < local_84) {
          FID_conflict__free(local_98[0]);
        }
        local_8._0_1_ = 0xe;
        local_84 = 0xf;
        local_88 = 0;
        local_98[0] = (void *)((uint)local_98[0] & 0xffffff00);
        if (0xf < local_34) {
          FID_conflict__free(local_48[0]);
        }
        uVar9 = uVar9 + 1;
      } while (uVar9 < (uint)(*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2));
      if (local_24 != (undefined4 *)0x0) {
        FUN_0040ade0(local_24,local_20);
        FID_conflict__free(local_24);
      }
    }
  }
  if (0xf < local_9c) {
    FID_conflict__free(local_b0);
  }
  local_9c = 0xf;
  local_a0 = 0;
  local_b0 = (void *)((uint)local_b0 & 0xffffff00);
  if (0xf < local_b4) {
    FID_conflict__free(local_c8);
  }
  local_b4 = 0xf;
  local_b8 = 0;
  local_c8 = (void *)((uint)local_c8 & 0xffffff00);
  FUN_0040b390(&local_50,local_ec,(int *)*local_50,local_50);
  FID_conflict__free(local_50);
  if (0xf < local_54) {
    FID_conflict__free(local_68[0]);
  }
  local_54 = 0xf;
  local_58 = 0;
  local_68[0] = (void *)((uint)local_68[0] & 0xffffff00);
  if (0xf < local_6c) {
    FID_conflict__free(local_80[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


