// PROGRAM: account_auth.exe
// FUNCTION: FUN_00444330 @ 00444330
// REFERENCED STRINGS:
//   serviceToken=


/* WARNING: Type propagation algorithm not settling */

void __fastcall FUN_00444330(undefined4 *param_1,int *param_2,int param_3)

{
  undefined1 uVar1;
  char cVar2;
  bool bVar3;
  int *piVar4;
  char *pcVar5;
  int iVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  uint uVar9;
  undefined8 *puVar10;
  byte *pbVar11;
  void **ppvVar12;
  byte *******pppppppbVar13;
  undefined4 local_180 [2];
  uint local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  int *local_164;
  int local_160;
  undefined4 *local_15c;
  int *local_158;
  int local_154;
  undefined4 local_150 [30];
  byte ******local_d8 [6];
  void *local_c0 [4];
  undefined4 local_b0;
  uint local_ac;
  void *local_a8 [4];
  undefined4 local_98;
  uint local_94;
  byte *******local_90 [4];
  uint local_80;
  uint local_7c;
  void *local_78 [5];
  uint local_64;
  byte *******local_60 [4];
  uint local_50;
  uint local_4c;
  void *local_48 [5];
  uint local_34;
  void *local_30 [4];
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c0a32;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  iVar6 = *param_2;
  local_160 = param_3;
  local_164 = param_2;
  local_15c = param_1;
  if (((iVar6 == 0x12d) || (iVar6 == 0x12e)) || (iVar6 != 200)) goto LAB_00444b9b;
  local_178 = local_178 & 0xfffffe00;
  local_174 = 0;
  local_170 = 0;
  local_16c = 0;
  local_8 = 1;
  FUN_00434840(local_150);
  piVar4 = param_2 + 7;
  local_8._0_1_ = 2;
  local_158 = piVar4;
  if (0xf < (uint)param_2[0xc]) {
    local_158 = (int *)*piVar4;
  }
  local_154 = param_2[0xb];
  FUN_004180c0((int *)local_c0,&local_158);
  local_8._0_1_ = 3;
  uVar1 = (undefined1)local_8;
  local_8._0_1_ = 3;
  if (param_2[0xb] == 0) {
LAB_004445d2:
    local_8._0_1_ = uVar1;
    FUN_00407e30(local_d8,local_164 + 1);
    local_94 = 0xf;
    local_98 = 0;
    local_a8[0] = (void *)((uint)local_a8[0] & 0xffffff00);
    local_1c = 0xf;
    local_20 = 0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    local_8._0_1_ = 7;
    pbVar11 = (byte *)&DAT_004f8128;
    if (0xf < DAT_004f813c) {
      pbVar11 = DAT_004f8128;
    }
    uVar9 = FUN_0040ad40(local_d8,pbVar11,0,DAT_004f8138);
    uVar1 = (undefined1)local_8;
    puVar7 = local_15c;
    if (uVar9 != 0xffffffff) {
      pbVar11 = (byte *)&DAT_004f8128;
      if (0xf < DAT_004f813c) {
        pbVar11 = DAT_004f8128;
      }
      uVar9 = FUN_0040ad40(local_d8,pbVar11,0,DAT_004f8138);
      puVar10 = (undefined8 *)FUN_0040a870(local_d8,(undefined1 *)local_48,uVar9,0xffffffff);
      FUN_00404810(local_a8,puVar10);
      FUN_00402500(local_48);
      uVar1 = (undefined1)local_8;
      puVar7 = local_15c;
    }
    while( true ) {
      local_8._0_1_ = uVar1;
      pbVar11 = (byte *)&DAT_004f8128;
      if (0xf < DAT_004f813c) {
        pbVar11 = DAT_004f8128;
      }
      uVar9 = FUN_0040ad40(local_a8,pbVar11,0,DAT_004f8138);
      if (uVar9 == 0xffffffff) break;
      pbVar11 = (byte *)&DAT_004f8128;
      if (0xf < DAT_004f813c) {
        pbVar11 = DAT_004f8128;
      }
      uVar9 = FUN_0040ad40(local_a8,pbVar11,0,DAT_004f8138);
      ppvVar12 = (void **)FUN_0040a870(local_a8,(undefined1 *)local_48,uVar9 + DAT_004f8138 + 2,
                                       0xffffffff);
      if (local_a8 != ppvVar12) {
        if (0xf < local_94) {
          FID_conflict__free(local_a8[0]);
        }
        local_94 = 0xf;
        local_98 = 0;
        local_a8[0] = (void *)((uint)local_a8[0] & 0xffffff00);
        FUN_00402650(local_a8,(undefined8 *)ppvVar12);
      }
      if (0xf < local_34) {
        FID_conflict__free(local_48[0]);
      }
      uVar9 = FUN_0040ad40(local_a8,&DAT_004da680,0,2);
      FUN_0040a870(local_a8,(undefined1 *)local_78,0,uVar9);
      local_8 = CONCAT31(local_8._1_3_,8);
      uVar9 = FUN_0040ad40(local_78,(byte *)"userId=",0,7);
      if (uVar9 == 0xffffffff) {
LAB_00444868:
        uVar9 = FUN_0040ad40(local_78,(byte *)"serviceToken=",0,0xd);
        if (uVar9 != 0xffffffff) {
          ppvVar12 = (void **)FUN_0040a870(local_78,(undefined1 *)local_48,uVar9 + 0xd,0xffffffff);
          if (local_30 != ppvVar12) {
            if (0xf < local_1c) {
              FID_conflict__free(local_30[0]);
            }
            local_1c = 0xf;
            local_20 = 0;
            local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
            FUN_00402650(local_30,(undefined8 *)ppvVar12);
          }
          if (0xf < local_34) {
            FID_conflict__free(local_48[0]);
          }
          uVar9 = FUN_0040ad40(local_30,&DAT_004de668,0,1);
          if (uVar9 != 0xffffffff) {
            puVar10 = (undefined8 *)FUN_0040a870(local_30,(undefined1 *)local_48,0,uVar9);
            FUN_00404810((void *)(param_3 + 0x30),puVar10);
            if (0xf < local_34) {
              FID_conflict__free(local_48[0]);
            }
            piVar4 = FUN_00427db0((int *)&local_158);
            iVar6 = piVar4[1];
            *(int *)(param_3 + 0x78) = *piVar4;
            *(int *)(param_3 + 0x7c) = iVar6;
            goto LAB_0044484a;
          }
        }
        FUN_00403410(local_90,puVar7,(int *)&DAT_004dea54);
        local_8 = CONCAT31(local_8._1_3_,9);
        pppppppbVar13 = (byte *******)local_90;
        if (0xf < local_7c) {
          pppppppbVar13 = local_90[0];
        }
        uVar9 = FUN_0040ad40(local_78,(byte *)pppppppbVar13,0,local_80);
        if (uVar9 != 0xffffffff) {
          ppvVar12 = (void **)FUN_0040a870(local_78,(undefined1 *)local_48,uVar9 + local_80,
                                           0xffffffff);
          if (local_30 != ppvVar12) {
            if (0xf < local_1c) {
              FID_conflict__free(local_30[0]);
            }
            local_1c = 0xf;
            local_20 = 0;
            local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
            FUN_00402650(local_30,(undefined8 *)ppvVar12);
          }
          if (0xf < local_34) {
            FID_conflict__free(local_48[0]);
          }
          uVar9 = FUN_0040ad40(local_30,&DAT_004de668,0,1);
          if (uVar9 == 0xffffffff) goto LAB_00444a15;
          puVar10 = (undefined8 *)FUN_0040a870(local_30,(undefined1 *)local_48,0,uVar9);
          FUN_00404810((void *)(param_3 + 0x48),puVar10);
          if (0xf < local_34) {
            FID_conflict__free(local_48[0]);
          }
LAB_00444af3:
          if (0xf < local_7c) {
            FID_conflict__free(local_90[0]);
          }
          local_7c = 0xf;
          local_80 = 0;
          local_90[0] = (byte *******)((uint)local_90[0] & 0xffffff00);
          goto LAB_0044484a;
        }
LAB_00444a15:
        FUN_00403410(local_60,puVar7,(int *)"_slh=");
        local_8 = CONCAT31(local_8._1_3_,10);
        pppppppbVar13 = (byte *******)local_60;
        if (0xf < local_4c) {
          pppppppbVar13 = local_60[0];
        }
        uVar9 = FUN_0040ad40(local_78,(byte *)pppppppbVar13,0,local_50);
        if (uVar9 == 0xffffffff) {
LAB_00444ad0:
          if (0xf < local_4c) {
            FID_conflict__free(local_60[0]);
          }
          local_4c = 0xf;
          local_50 = 0;
          local_60[0] = (byte *******)((uint)local_60[0] & 0xffffff00);
          goto LAB_00444af3;
        }
        puVar10 = (undefined8 *)
                  FUN_0040a870(local_78,(undefined1 *)local_48,uVar9 + local_50,0xffffffff);
        FUN_00404810(local_30,puVar10);
        if (0xf < local_34) {
          FID_conflict__free(local_48[0]);
        }
        uVar9 = FUN_00410e90(local_30,&DAT_004de668);
        if (uVar9 == 0xffffffff) goto LAB_00444ad0;
        puVar10 = (undefined8 *)FUN_0040a870(local_30,(undefined1 *)local_48,0,uVar9);
        FUN_00404810((void *)(param_3 + 0x60),puVar10);
        FUN_00402500(local_48);
        FUN_00402500(local_60);
        FUN_00402500(local_90);
        local_8._0_1_ = 7;
        FUN_00402500(local_78);
        uVar1 = (undefined1)local_8;
      }
      else {
        ppvVar12 = (void **)FUN_0040a870(local_78,(undefined1 *)local_48,uVar9 + 7,0xffffffff);
        if (local_30 != ppvVar12) {
          if (0xf < local_1c) {
            FID_conflict__free(local_30[0]);
          }
          local_1c = 0xf;
          local_20 = 0;
          local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
          FUN_00402650(local_30,(undefined8 *)ppvVar12);
        }
        if (0xf < local_34) {
          FID_conflict__free(local_48[0]);
        }
        uVar9 = FUN_0040ad40(local_30,&DAT_004de668,0,1);
        if (uVar9 == 0xffffffff) goto LAB_00444868;
        puVar10 = (undefined8 *)FUN_0040a870(local_30,(undefined1 *)local_48,0,uVar9);
        FUN_00404810((void *)(param_3 + 0x18),puVar10);
        if (0xf < local_34) {
          FID_conflict__free(local_48[0]);
        }
LAB_0044484a:
        local_8._0_1_ = 7;
        uVar1 = (undefined1)local_8;
        local_8._0_1_ = 7;
        if (0xf < local_64) {
          FID_conflict__free(local_78[0]);
          uVar1 = (undefined1)local_8;
        }
      }
    }
    FUN_00402500(local_30);
    FUN_00402500(local_a8);
    pppppppbVar13 = local_d8;
LAB_00444b3c:
    FUN_00402500(pppppppbVar13);
  }
  else {
    cVar2 = FUN_00434970(local_150,piVar4,local_180);
    if (cVar2 != '\0') {
      piVar4 = FUN_00432d90(local_180,"S");
      pcVar5 = FUN_00432380(piVar4,(char *)local_48);
      if (0xf < *(uint *)(pcVar5 + 0x14)) {
        pcVar5 = *(char **)pcVar5;
      }
      iVar6 = __stricmp(pcVar5,"Ok");
      FUN_00402500(local_48);
      param_3 = local_160;
      uVar1 = (undefined1)local_8;
      if (iVar6 == 0) goto LAB_004445d2;
      local_4c = 0xf;
      local_50 = 0;
      local_60[0] = (byte *******)((uint)local_60[0] & 0xffffff00);
      local_8._0_1_ = 4;
      piVar4 = FUN_00432d90(local_180,"R");
      if ((char)piVar4[2] == '\x04') {
        piVar4 = FUN_00432d90(local_180,"R");
        pcVar5 = FUN_00432380(piVar4,(char *)local_48);
        FUN_00404810(local_60,(undefined8 *)pcVar5);
        FUN_00402500(local_48);
        bVar3 = FUN_00404a30((byte *)local_60,&DAT_004dea28);
        if (((!bVar3) && (bVar3 = FUN_00404a30((byte *)local_60,&DAT_004dea3c), !bVar3)) &&
           ((bVar3 = FUN_00404a30((byte *)local_60,&DAT_004dea40), !bVar3 &&
            (bVar3 = FUN_00404a30((byte *)local_60,&DAT_004dea34), !bVar3)))) {
          FUN_00404a30((byte *)local_60,&DAT_004dea38);
        }
      }
      puVar7 = FUN_0043c950(&local_158,"MiAccount::ParseServiceAuthResponse","json_value[S] = %d");
      uVar8 = FUN_0043ca10(puVar7);
      FUN_0043cda0(2,uVar8);
      FUN_0043c9e0(&local_158);
      pppppppbVar13 = (byte *******)local_60;
      goto LAB_00444b3c;
    }
  }
  if (7 < local_ac) {
    FID_conflict__free(local_c0[0]);
  }
  local_ac = 7;
  local_b0 = 0;
  local_c0[0] = (void *)((uint)local_c0[0] & 0xffff0000);
  FUN_0040e4f0(local_150);
  local_8 = 0xffffffff;
  FUN_00432130(local_180);
LAB_00444b9b:
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


