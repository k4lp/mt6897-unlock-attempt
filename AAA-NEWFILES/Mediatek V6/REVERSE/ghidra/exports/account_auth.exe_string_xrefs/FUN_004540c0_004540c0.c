// PROGRAM: account_auth.exe
// FUNCTION: FUN_004540c0 @ 004540c0
// REFERENCED STRINGS:
//   signature


void __fastcall FUN_004540c0(int *param_1,void *param_2,uint *param_3,uint *param_4)

{
  void *this;
  char cVar1;
  void **ppvVar2;
  uint *puVar3;
  undefined4 *puVar4;
  undefined4 ***pppuVar5;
  int iVar6;
  undefined4 ****ppppuVar7;
  undefined *puVar8;
  int *piVar9;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar10;
  uint *puVar11;
  undefined4 ***local_1ec;
  undefined4 **local_1e8;
  void *local_1e4;
  undefined4 local_1e0 [10];
  undefined4 ***local_1b8 [4];
  int local_1a8;
  uint local_1a4;
  void *local_168 [5];
  uint local_154;
  void *local_150 [4];
  undefined4 local_140;
  uint local_13c;
  void *local_138 [4];
  undefined4 local_128;
  uint local_124;
  void *local_120 [4];
  undefined4 local_110;
  uint local_10c;
  void *local_108 [4];
  undefined4 local_f8;
  uint local_f4;
  void *local_f0 [4];
  undefined4 local_e0;
  uint local_dc;
  void *local_d8 [4];
  undefined4 local_c8;
  uint local_c4;
  void *local_c0 [4];
  undefined4 local_b0;
  uint local_ac;
  void *local_a8 [4];
  int local_98;
  uint local_94;
  void *local_90 [4];
  undefined4 local_80;
  uint local_7c;
  void *local_78 [4];
  undefined4 local_68;
  uint local_64;
  uint ***local_60 [4];
  undefined4 local_50;
  uint local_4c;
  void *local_48 [4];
  undefined4 local_38;
  uint local_34;
  undefined4 ***local_30 [4];
  undefined4 **local_20;
  undefined4 **local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c224e;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_8 = 0;
  piVar9 = param_1;
  if (0xf < (uint)param_1[5]) {
    piVar9 = (int *)*param_1;
  }
  local_1e4 = param_2;
  FUN_0043cd10(0x40,piVar9);
  local_ac = 0xf;
  local_b0 = 0;
  local_c0[0] = (void *)((uint)local_c0[0] & 0xffffff00);
  local_94 = 0xf;
  local_98 = 0;
  local_a8[0] = (void *)((uint)local_a8[0] & 0xffffff00);
  local_7c = 0xf;
  local_80 = 0;
  local_90[0] = (void *)((uint)local_90[0] & 0xffffff00);
  local_64 = 0xf;
  local_68 = 0;
  local_78[0] = (void *)((uint)local_78[0] & 0xffffff00);
  uVar10 = extraout_ECX;
  if ((DAT_004fe390 & 1) == 0) {
    DAT_004fe390 = DAT_004fe390 | 1;
    local_8._0_1_ = 2;
    FUN_0043e200();
    FUN_00495d0f(&LAB_004c5e60);
    uVar10 = extraout_ECX_00;
  }
  local_8 = CONCAT31(local_8._1_3_,1);
  ppvVar2 = (void **)FUN_00445610(&DAT_004fe398,local_48,uVar10,(undefined4 *)0x0);
  if (local_c0 != ppvVar2) {
    if (0xf < local_ac) {
      FID_conflict__free(local_c0[0]);
    }
    local_ac = 0xf;
    local_b0 = 0;
    local_c0[0] = (void *)((uint)local_c0[0] & 0xffffff00);
    FUN_00402650(local_c0,(undefined8 *)ppvVar2);
  }
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  if ((DAT_004fe390 & 1) == 0) {
    DAT_004fe390 = DAT_004fe390 | 1;
    local_8._0_1_ = 3;
    FUN_0043e200();
    FUN_00495d0f(&LAB_004c5e60);
    local_8 = CONCAT31(local_8._1_3_,1);
  }
  ppvVar2 = (void **)FUN_004454d0(&DAT_004fe398,local_48);
  if (local_a8 != ppvVar2) {
    if (0xf < local_94) {
      FID_conflict__free(local_a8[0]);
    }
    local_94 = 0xf;
    local_98 = 0;
    local_a8[0] = (void *)((uint)local_a8[0] & 0xffffff00);
    FUN_00402650(local_a8,(undefined8 *)ppvVar2);
  }
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  if ((DAT_004fe390 & 1) == 0) {
    DAT_004fe390 = DAT_004fe390 | 1;
    local_8._0_1_ = 4;
    FUN_0043e200();
    FUN_00495d0f(&LAB_004c5e60);
    local_8 = CONCAT31(local_8._1_3_,1);
  }
  ppvVar2 = (void **)FUN_004458e0(&DAT_004fe398,local_48);
  if (local_78 != ppvVar2) {
    if (0xf < local_64) {
      FID_conflict__free(local_78[0]);
    }
    local_64 = 0xf;
    local_68 = 0;
    local_78[0] = (void *)((uint)local_78[0] & 0xffffff00);
    FUN_00402650(local_78,(undefined8 *)ppvVar2);
  }
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  if ((DAT_004fe390 & 1) == 0) {
    DAT_004fe390 = DAT_004fe390 | 1;
    local_8._0_1_ = 5;
    FUN_0043e200();
    FUN_00495d0f(&LAB_004c5e60);
    local_8 = CONCAT31(local_8._1_3_,1);
  }
  ppvVar2 = (void **)FUN_004457a0(&DAT_004fe398,local_48);
  if (local_90 != ppvVar2) {
    if (0xf < local_7c) {
      FID_conflict__free(local_90[0]);
    }
    local_7c = 0xf;
    local_80 = 0;
    local_90[0] = (void *)((uint)local_90[0] & 0xffffff00);
    FUN_00402650(local_90,(undefined8 *)ppvVar2);
  }
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  if (param_3 != param_4) {
    puVar11 = param_3 + 6;
    do {
      if (local_98 != 0) {
        puVar3 = (uint *)FUN_00448430((undefined8 *)local_48,(int *)local_a8,(int *)puVar11);
        if (puVar11 != puVar3) {
          if (0xf < puVar11[5]) {
            FID_conflict__free((void *)*puVar11);
          }
          puVar11[5] = 0xf;
          puVar11[4] = 0;
          *(undefined1 *)puVar11 = 0;
          if (puVar3[5] < 0x10) {
            if (puVar3[4] + 1 != 0) {
              FUN_004955a0((undefined8 *)puVar11,(undefined8 *)puVar3,puVar3[4] + 1);
            }
          }
          else {
            *puVar11 = *puVar3;
            *puVar3 = 0;
          }
          puVar11[4] = puVar3[4];
          puVar11[5] = puVar3[5];
          puVar3[5] = 0xf;
          puVar3[4] = 0;
          *(undefined1 *)puVar3 = 0;
        }
        if (0xf < local_34) {
          FID_conflict__free(local_48[0]);
        }
      }
      puVar3 = puVar11 + 6;
      puVar11 = puVar11 + 0xc;
    } while (puVar3 != param_4);
  }
  FUN_00448a60(local_150,param_1,(int *)&param_3,local_a8);
  local_f4 = 0xf;
  local_f8 = 0;
  local_108[0] = (void *)((uint)local_108[0] & 0xffffff00);
  local_dc = 0xf;
  local_e0 = 0;
  local_f0[0] = (void *)((uint)local_f0[0] & 0xffffff00);
  local_8._0_1_ = 7;
  FUN_00402b40(local_108,(int *)"signature",9);
  FUN_00402860(local_f0,(int *)local_150,0,0xffffffff);
  FUN_00453b00(&param_3,local_108);
  local_c4 = 0xf;
  local_c8 = 0;
  local_d8[0] = (void *)((uint)local_d8[0] & 0xffffff00);
  FUN_00402b40(local_d8,(int *)"unlockApi",9);
  if ((DAT_004fe390 & 1) == 0) {
    DAT_004fe390 = DAT_004fe390 | 1;
    local_8._0_1_ = 9;
    FUN_0043e200();
    FUN_00495d0f(&LAB_004c5e60);
  }
  local_8._0_1_ = 8;
  puVar4 = (undefined4 *)FUN_00445a60(&DAT_004fe398,(undefined1 *)local_48);
  local_8 = CONCAT31(local_8._1_3_,10);
  pppuVar5 = (undefined4 ***)FUN_004482b0(local_d8,puVar4,local_c0);
  local_1e8 = pppuVar5;
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  local_8._0_1_ = 7;
  local_34 = 0xf;
  local_38 = 0;
  local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
  if (0xf < local_c4) {
    FID_conflict__free(local_d8[0]);
  }
  local_c4 = 0xf;
  local_c8 = 0;
  local_d8[0] = (void *)((uint)local_d8[0] & 0xffffff00);
  FUN_00447d40((uint *)local_138,&param_3,'\x01');
  local_1c = (undefined4 ***)0xf;
  local_20 = (undefined4 ***)0x0;
  local_30[0] = (undefined4 ***)((uint)local_30[0] & 0xffffff00);
  local_8._0_1_ = 0xc;
  if (local_98 == 0) {
    iVar6 = FUN_00448030(param_1,local_138,pppuVar5,(undefined8 *)local_30);
  }
  else {
    iVar6 = FUN_00448030(param_1,local_138,pppuVar5,(undefined8 *)local_30);
    ppppuVar7 = (undefined4 ****)
                FUN_004484e0((undefined8 *)local_168,(int *)local_a8,(int *)local_30);
    if (local_30 != ppppuVar7) {
      if ((undefined4 ***)0xf < local_1c) {
        FID_conflict__free(local_30[0]);
      }
      local_1c = (undefined4 **)0xf;
      local_20 = (undefined4 **)0x0;
      local_30[0] = (undefined4 ***)((uint)local_30[0] & 0xffffff00);
      if (ppppuVar7[5] < (undefined4 ***)0x10) {
        if ((int)ppppuVar7[4] + 1U != 0) {
          FUN_004955a0((undefined8 *)local_30,(undefined8 *)ppppuVar7,(int)ppppuVar7[4] + 1U);
        }
      }
      else {
        local_30[0] = *ppppuVar7;
        *ppppuVar7 = (undefined4 ***)0x0;
      }
      local_20 = ppppuVar7[4];
      local_1c = ppppuVar7[5];
      ppppuVar7[5] = (undefined4 ***)0xf;
      ppppuVar7[4] = (undefined4 ***)0x0;
      *(undefined1 *)ppppuVar7 = 0;
    }
    local_8._0_1_ = 0xc;
    if (0xf < local_154) {
      FID_conflict__free(local_168[0]);
    }
  }
  curl_slist_free_all(local_1e8);
  if (iVar6 == 0) {
    local_4c = 0xf;
    local_50 = 0;
    local_60[0] = (uint ***)((uint)local_60[0] & 0xffffff00);
    local_8._0_1_ = 0xe;
    local_1ec = local_30;
    if ((undefined4 ***)0xf < local_1c) {
      local_1ec = local_30[0];
    }
    local_1e8 = local_20;
    cVar1 = FUN_00421870(&local_1ec,local_60);
    if (cVar1 == '\0') {
      FUN_0043cd10(2,"invalid base64 %s");
    }
    else {
      FUN_00434840(local_1e0);
      local_8._0_1_ = 0xf;
      FUN_00402860(local_1b8,(int *)local_60,0,0xffffffff);
      this = local_1e4;
      ppppuVar7 = local_1b8;
      if (0xf < local_1a4) {
        ppppuVar7 = (undefined4 ****)local_1b8[0];
      }
      cVar1 = FUN_004349b0(local_1e0,ppppuVar7,local_1a8 + (int)ppppuVar7,local_1e4);
      if (cVar1 == '\0') {
        FUN_0043cd10(2,"invalid json:%s");
      }
      else {
        FUN_00433470(this,(undefined1 *)local_120);
        local_8._0_1_ = 0x10;
        FUN_0043cd10(0x40,"result:%s");
        puVar8 = FUN_00432f60(this,"code");
        if ((puVar8 == PTR_DAT_004dcf58) ||
           (piVar9 = FUN_00432d90(this,"code"), (char)piVar9[2] != '\x01')) {
          FUN_0043cda0(2,L"invalid code field (MUST int type)");
        }
        if (0xf < local_10c) {
          FID_conflict__free(local_120[0]);
        }
        local_10c = 0xf;
        local_110 = 0;
        local_120[0] = (void *)((uint)local_120[0] & 0xffffff00);
      }
      FUN_0040e4f0(local_1e0);
    }
    if (0xf < local_4c) {
      FID_conflict__free(local_60[0]);
    }
    local_4c = 0xf;
    local_50 = 0;
    local_60[0] = (uint ***)((uint)local_60[0] & 0xffffff00);
  }
  else {
    FUN_0043cd10(2,"net err:%d url:%s");
  }
  if ((undefined4 ***)0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = (undefined4 **)0xf;
  local_20 = (undefined4 **)0x0;
  local_30[0] = (undefined4 ***)((uint)local_30[0] & 0xffffff00);
  if (0xf < local_124) {
    FID_conflict__free(local_138[0]);
  }
  local_124 = 0xf;
  local_128 = 0;
  local_138[0] = (void *)((uint)local_138[0] & 0xffffff00);
  if (0xf < local_dc) {
    FID_conflict__free(local_f0[0]);
  }
  local_dc = 0xf;
  local_e0 = 0;
  local_f0[0] = (void *)((uint)local_f0[0] & 0xffffff00);
  if (0xf < local_f4) {
    FID_conflict__free(local_108[0]);
  }
  local_f4 = 0xf;
  local_f8 = 0;
  local_108[0] = (void *)((uint)local_108[0] & 0xffffff00);
  if (0xf < local_13c) {
    FID_conflict__free(local_150[0]);
  }
  local_13c = 0xf;
  local_140 = 0;
  local_150[0] = (void *)((uint)local_150[0] & 0xffffff00);
  FUN_00450850(local_c0);
  if (param_3 != (uint *)0x0) {
    FUN_00449400(param_3,param_4);
    FID_conflict__free(param_3);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


