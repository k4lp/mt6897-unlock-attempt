// PROGRAM: account_auth.exe
// FUNCTION: FUN_0043fd90 @ 0043fd90
// REFERENCED STRINGS:
//   https://account.xiaomi.com/pass/serviceLoginAuth2
//   https://account.xiaomi.com/
//   Cookie: ick=


void __thiscall FUN_0043fd90(void *this,int *param_1,byte *param_2,byte *param_3)

{
  int iVar1;
  char cVar2;
  byte *pbVar3;
  byte *pbVar4;
  void **ppvVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined8 *puVar8;
  void *pvVar9;
  int *piVar10;
  uint uVar11;
  undefined4 in_stack_fffffe30;
  uint local_188;
  byte *local_184;
  void *local_17c;
  void *local_178 [5];
  uint local_164;
  void *local_160 [4];
  undefined4 local_150;
  uint local_14c;
  void *local_148 [4];
  undefined4 local_138;
  uint local_134;
  byte local_130 [16];
  undefined4 local_120;
  undefined4 local_11c;
  byte local_118 [16];
  undefined4 local_108;
  undefined4 local_104;
  byte local_100 [16];
  undefined4 local_f0;
  undefined4 local_ec;
  int local_e4;
  void *local_e0;
  undefined4 local_d0;
  uint local_cc;
  void *local_c8;
  undefined4 local_b8;
  uint local_b4;
  void *local_b0 [4];
  undefined4 local_a0;
  uint local_9c;
  void *local_98 [4];
  undefined4 local_88;
  uint local_84;
  void *local_80 [4];
  void *local_70;
  void *local_6c;
  void *local_68 [4];
  void *local_58;
  uint local_54;
  void *local_50;
  void *local_4c;
  void *local_48 [4];
  undefined4 local_38;
  uint local_34;
  void *local_30 [3];
  undefined4 *local_24;
  undefined4 *local_20;
  uint local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c03b3;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_184 = param_3;
  if ((int *)((int)this + 0x118) != param_1) {
    FUN_00402860((int *)((int)this + 0x118),param_1,0,0xffffffff);
  }
  local_11c = 0xf;
  local_120 = 0;
  local_130[0] = 0;
  local_104 = 0xf;
  local_108 = 0;
  local_118[0] = 0;
  local_ec = 0xf;
  local_f0 = 0;
  local_100[0] = 0;
  local_8 = 0;
  FUN_00402b40(local_130,(int *)"passport",8);
  local_17c = (void *)FUN_0043f140((char *)local_130);
  if (local_17c == (void *)0x0) {
    local_6c = (void *)0xf;
    local_80[0] = (void *)((uint)local_80[0] & 0xffffff00);
    local_54 = 0xf;
    local_68[0] = (void *)((uint)local_68[0] & 0xffffff00);
    local_8._0_1_ = 2;
    local_70 = local_17c;
    local_58 = local_17c;
    local_50 = local_17c;
    local_4c = local_17c;
    local_50 = (void *)FUN_0040b6e0();
    local_8._0_1_ = 3;
    local_1c = 0xf;
    local_20 = (undefined4 *)0x0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    FUN_00402b40(local_30,(int *)&DAT_004de5c4,3);
    local_8 = CONCAT31(local_8._1_3_,4);
    pbVar3 = FUN_00445e90(&local_50,(byte *)local_30);
    if (pbVar3 != param_2) {
      FUN_00402860(pbVar3,(int *)param_2,0,0xffffffff);
    }
    local_8._0_1_ = 3;
    if (0xf < local_1c) {
      FID_conflict__free(local_30[0]);
    }
    local_1c = 0xf;
    local_20 = (undefined4 *)0x0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    FUN_00402b40(local_30,(int *)"callback",8);
    local_8 = CONCAT31(local_8._1_3_,5);
    pbVar3 = FUN_00445e90(&local_50,(byte *)local_30);
    if (pbVar3 != (byte *)((int)this + 0x98)) {
      FUN_00402860(pbVar3,(int *)((int)this + 0x98),0,0xffffffff);
    }
    local_8._0_1_ = 3;
    if (0xf < local_1c) {
      FID_conflict__free(local_30[0]);
    }
    local_1c = 0xf;
    local_20 = (undefined4 *)0x0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    FUN_00402b40(local_30,(int *)"_sign",5);
    local_8 = CONCAT31(local_8._1_3_,6);
    pbVar3 = FUN_00445e90(&local_50,(byte *)local_30);
    if (pbVar3 != local_118) {
      FUN_00402860(pbVar3,(int *)local_118,0,0xffffffff);
    }
    local_8._0_1_ = 3;
    if (0xf < local_1c) {
      FID_conflict__free(local_30[0]);
    }
    local_1c = 0xf;
    local_20 = (undefined4 *)0x0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    FUN_00402b40(local_30,(int *)&DAT_004de594,2);
    local_8 = CONCAT31(local_8._1_3_,7);
    pbVar3 = FUN_00445e90(&local_50,(byte *)local_30);
    if (pbVar3 != local_100) {
      FUN_00402860(pbVar3,(int *)local_100,0,0xffffffff);
    }
    local_8._0_1_ = 3;
    if (0xf < local_1c) {
      FID_conflict__free(local_30[0]);
    }
    local_1c = 0xf;
    local_20 = (undefined4 *)0x0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    FUN_00402b40(local_30,(int *)&DAT_004de5b0,4);
    local_8._0_1_ = 8;
    pbVar3 = (byte *)FUN_00445ae0(this,(undefined1 *)local_48);
    local_8 = CONCAT31(local_8._1_3_,9);
    pbVar4 = FUN_00445e90(&local_50,(byte *)local_30);
    if (pbVar4 != pbVar3) {
      if (0xf < *(uint *)(pbVar4 + 0x14)) {
        FID_conflict__free(*(void **)pbVar4);
      }
      pbVar4[0x14] = 0xf;
      pbVar4[0x15] = 0;
      pbVar4[0x16] = 0;
      pbVar4[0x17] = 0;
      pbVar4[0x10] = 0;
      pbVar4[0x11] = 0;
      pbVar4[0x12] = 0;
      pbVar4[0x13] = 0;
      *pbVar4 = 0;
      if (*(uint *)(pbVar3 + 0x14) < 0x10) {
        if (*(int *)(pbVar3 + 0x10) + 1U != 0) {
          FUN_004955a0((undefined8 *)pbVar4,(undefined8 *)pbVar3,*(int *)(pbVar3 + 0x10) + 1U);
        }
      }
      else {
        *(undefined4 *)pbVar4 = *(undefined4 *)pbVar3;
        pbVar3[0] = 0;
        pbVar3[1] = 0;
        pbVar3[2] = 0;
        pbVar3[3] = 0;
      }
      *(undefined4 *)(pbVar4 + 0x10) = *(undefined4 *)(pbVar3 + 0x10);
      *(undefined4 *)(pbVar4 + 0x14) = *(undefined4 *)(pbVar3 + 0x14);
      pbVar3[0x14] = 0xf;
      pbVar3[0x15] = 0;
      pbVar3[0x16] = 0;
      pbVar3[0x17] = 0;
      pbVar3[0x10] = 0;
      pbVar3[0x11] = 0;
      pbVar3[0x12] = 0;
      pbVar3[0x13] = 0;
      *pbVar3 = 0;
    }
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
    local_8._0_1_ = 3;
    local_34 = 0xf;
    local_38 = 0;
    local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
    if (0xf < local_1c) {
      FID_conflict__free(local_30[0]);
    }
    local_1c = 0xf;
    local_20 = (undefined4 *)0x0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    FUN_00402b40(local_30,(int *)&DAT_004de5a4,3);
    local_8 = CONCAT31(local_8._1_3_,10);
    pbVar3 = FUN_00445e90(&local_50,(byte *)local_30);
    if (pbVar3 != local_130) {
      FUN_00402860(pbVar3,(int *)local_130,0,0xffffffff);
    }
    local_8._0_1_ = 3;
    if (0xf < local_1c) {
      FID_conflict__free(local_30[0]);
    }
    pbVar3 = local_184;
    if (*(int *)(local_184 + 0x10) != 0) {
      local_1c = 0xf;
      local_20 = (undefined4 *)0x0;
      local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
      FUN_00402b40(local_30,(int *)"captCode",8);
      local_8 = CONCAT31(local_8._1_3_,0xb);
      pbVar4 = FUN_00445e90(&local_50,(byte *)local_30);
      if (pbVar4 != pbVar3) {
        FUN_00402860(pbVar4,(int *)pbVar3,0,0xffffffff);
      }
      local_8._0_1_ = 3;
      if (0xf < local_1c) {
        FID_conflict__free(local_30[0]);
      }
    }
    local_1c = 0xf;
    local_20 = (undefined4 *)0x0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    FUN_00402b40(local_30,(int *)"https://account.xiaomi.com/pass/serviceLoginAuth2",0x31);
    local_8 = CONCAT31(local_8._1_3_,0xc);
    ppvVar5 = FUN_00417de0(local_48,local_30,(int *)"?_json=true");
    if (local_80 != ppvVar5) {
      if ((void *)0xf < local_6c) {
        FID_conflict__free(local_80[0]);
      }
      local_6c = (void *)0xf;
      local_70 = (void *)0x0;
      local_80[0] = (void *)((uint)local_80[0] & 0xffffff00);
      if (ppvVar5[5] < (void *)0x10) {
        if ((int)ppvVar5[4] + 1U != 0) {
          FUN_004955a0((undefined8 *)local_80,(undefined8 *)ppvVar5,(int)ppvVar5[4] + 1U);
        }
      }
      else {
        local_80[0] = *ppvVar5;
        *ppvVar5 = (void *)0x0;
      }
      local_70 = ppvVar5[4];
      local_6c = ppvVar5[5];
      ppvVar5[5] = (void *)0xf;
      ppvVar5[4] = (void *)0x0;
      *(undefined1 *)ppvVar5 = 0;
    }
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
    local_8._0_1_ = 3;
    local_34 = 0xf;
    local_38 = 0;
    local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
    if (0xf < local_1c) {
      FID_conflict__free(local_30[0]);
    }
    puVar6 = (undefined4 *)FUN_00445ae0(this,(undefined1 *)local_178);
    local_8._0_1_ = 0xd;
    puVar7 = FUN_00437230(local_98,(int *)"Cookie: ick=",(undefined4 *)((int)this + 0x80));
    local_8._0_1_ = 0xe;
    puVar8 = FUN_00417de0(local_b0,puVar7,(int *)"; userId=");
    local_8._0_1_ = 0xf;
    pvVar9 = FUN_00417e30(local_148,puVar8,puVar6);
    local_8._0_1_ = 0x10;
    pvVar9 = FUN_00417de0(local_160,pvVar9,(int *)"; deviceId=");
    local_8._0_1_ = 0x11;
    pvVar9 = FUN_00446840(local_30,pvVar9,(undefined4 *)((int)this + 0x130));
    local_8 = CONCAT31(local_8._1_3_,0x12);
    ppvVar5 = FUN_00417de0(local_48,pvVar9,(int *)&DAT_004de5d4);
    if (local_68 != ppvVar5) {
      if (0xf < local_54) {
        FID_conflict__free(local_68[0]);
      }
      local_54 = 0xf;
      local_58 = (void *)0x0;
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
    local_1c = 0xf;
    local_20 = (undefined4 *)0x0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    if (0xf < local_14c) {
      FID_conflict__free(local_160[0]);
    }
    local_14c = 0xf;
    local_150 = 0;
    local_160[0] = (void *)((uint)local_160[0] & 0xffffff00);
    if (0xf < local_134) {
      FID_conflict__free(local_148[0]);
    }
    local_134 = 0xf;
    local_138 = 0;
    local_148[0] = (void *)((uint)local_148[0] & 0xffffff00);
    if (0xf < local_9c) {
      FID_conflict__free(local_b0[0]);
    }
    local_9c = 0xf;
    local_a0 = 0;
    local_b0[0] = (void *)((uint)local_b0[0] & 0xffffff00);
    if (0xf < local_84) {
      FID_conflict__free(local_98[0]);
    }
    local_84 = 0xf;
    local_88 = 0;
    local_98[0] = (void *)((uint)local_98[0] & 0xffffff00);
    if (0xf < local_164) {
      FID_conflict__free(local_178[0]);
    }
    local_e4 = 0;
    local_cc = 0xf;
    local_d0 = 0;
    local_e0 = (void *)((uint)local_e0 & 0xffffff00);
    local_b4 = 0xf;
    local_b8 = 0;
    local_c8 = (void *)((uint)local_c8 & 0xffffff00);
    local_8 = CONCAT31(local_8._1_3_,0x13);
    FUN_0043fb60(&stack0xfffffe30,(int *)local_80);
    local_188 = 10000000;
    local_184 = (byte *)0x0;
    cVar2 = FUN_0043ea80(&local_188,(int)&local_e4,in_stack_fffffe30);
    if (cVar2 == '\0') {
      local_17c = (void *)0x3ec;
      FUN_0043fb10((int)&local_e4);
      FUN_0043ef20(local_80);
      FUN_00440720((undefined4 *)local_130);
      goto LAB_0044051c;
    }
    local_17c = (void *)FUN_00440790(&local_e4,this);
    if (0xf < local_b4) {
      FID_conflict__free(local_c8);
    }
    local_b4 = 0xf;
    local_b8 = 0;
    local_c8 = (void *)((uint)local_c8 & 0xffffff00);
    if (0xf < local_cc) {
      FID_conflict__free(local_e0);
    }
    local_cc = 0xf;
    local_d0 = 0;
    local_e0 = (void *)((uint)local_e0 & 0xffffff00);
    FUN_0043ef20(local_80);
  }
  local_8 = 0xffffffff;
  FUN_00440720((undefined4 *)local_130);
  if (local_17c == (void *)0x0) {
    piVar10 = FUN_00427db0((int *)&local_188);
    iVar1 = piVar10[1];
    *(int *)((int)this + 0x1a0) = *piVar10;
    *(int *)((int)this + 0x1a4) = iVar1;
    local_24 = (undefined4 *)0x0;
    local_20 = (undefined4 *)0x0;
    local_1c = 0;
    local_8 = 0x14;
    uVar11 = 0;
    if (*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2 != 0) {
      do {
        FUN_00402430(local_b0,(int *)"https://account.xiaomi.com/");
        local_8._0_1_ = 0x15;
        if ((uint)(*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2) <= uVar11) {
                    /* WARNING: Subroutine does not return */
          FUN_00494c5c("invalid vector<T> subscript");
        }
        piVar10 = *(int **)(*(int *)((int)this + 400) + uVar11 * 4);
        FUN_00445a60(this,(undefined1 *)local_98);
        local_8 = CONCAT31(local_8._1_3_,0x16);
        (**(code **)(*piVar10 + 4))();
        if (0xf < local_84) {
          FID_conflict__free(local_98[0]);
        }
        local_8 = CONCAT31(local_8._1_3_,0x14);
        local_84 = 0xf;
        local_88 = 0;
        local_98[0] = (void *)((uint)local_98[0] & 0xffffff00);
        if (0xf < local_9c) {
          FID_conflict__free(local_b0[0]);
        }
        uVar11 = uVar11 + 1;
      } while (uVar11 < (uint)(*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2));
      if (local_24 != (undefined4 *)0x0) {
        FUN_0040ade0(local_24,local_20);
        FID_conflict__free(local_24);
      }
    }
  }
LAB_0044051c:
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


