// PROGRAM: LoginPro.exe
// FUNCTION: FUN_00438460 @ 00438460
// REFERENCED STRINGS:
//   passToken


void FUN_00438460(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  byte ****ppppbVar4;
  byte *pbVar5;
  byte *pbVar6;
  char *pcVar7;
  byte *pbVar8;
  bool bVar9;
  undefined1 auStack_f4 [7];
  char local_ed;
  int local_ec;
  int *local_e8;
  undefined4 local_e4;
  undefined **local_e0;
  int local_dc;
  undefined1 local_d8;
  undefined4 local_d0;
  uint local_cc;
  byte ***local_c8 [4];
  uint local_b8;
  uint local_b4;
  byte ***local_b0 [4];
  uint local_a0;
  uint local_9c;
  void *local_98 [4];
  undefined4 local_88;
  uint local_84;
  void *local_80 [4];
  undefined4 local_70;
  uint local_6c;
  byte local_68 [16];
  undefined4 local_58;
  undefined4 local_54;
  undefined1 local_50 [16];
  undefined4 local_40;
  undefined4 local_3c;
  undefined1 local_38 [16];
  undefined4 local_28;
  undefined4 local_24;
  byte local_20 [4];
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  puStack_10 = &LAB_004b9a28;
  local_14 = ExceptionList;
  local_1c = DAT_004e54c0 ^ (uint)auStack_f4;
  ExceptionList = &local_14;
  local_e0 = CefStringBase<CefStringTraitsUTF16>::vftable;
  local_dc = 0;
  if (param_1 + 4 != 0) {
    local_dc = param_1 + 4;
  }
  local_d8 = 0;
  local_c = 0;
  FUN_00438f40(&local_e0,local_c8);
  local_e0 = CefStringBase<CefStringTraitsUTF16>::vftable;
  local_dc = 0;
  if (param_1 + 0x10 != 0) {
    local_dc = param_1 + 0x10;
  }
  local_d8 = 0;
  local_c._0_1_ = 3;
  FUN_00438f40(&local_e0,local_b0);
  local_c._0_1_ = 5;
  FUN_00427da0(0x40,"name: %s = %s");
  local_54 = 0xf;
  local_58 = 0;
  local_68[0] = 0;
  FUN_00402820(local_68,(int *)"deviceId",8);
  local_c._0_1_ = 6;
  local_3c = 0xf;
  local_40 = 0;
  local_50[0] = 0;
  FUN_00402820(local_50,(int *)"userId",6);
  local_c._0_1_ = 7;
  local_24 = 0xf;
  local_28 = 0;
  local_38[0] = 0;
  FUN_00402820(local_38,(int *)"passToken",9);
  local_c._0_1_ = 8;
  pbVar8 = local_68;
  local_ed = '\0';
  do {
    uVar3 = *(uint *)(pbVar8 + 0x10);
    pbVar6 = pbVar8;
    if (0xf < *(uint *)(pbVar8 + 0x14)) {
      pbVar6 = *(byte **)pbVar8;
    }
    ppppbVar4 = local_c8;
    if (0xf < local_b4) {
      ppppbVar4 = (byte ****)local_c8[0];
    }
    uVar2 = uVar3;
    if (local_b8 < uVar3) {
      uVar2 = local_b8;
    }
    if (uVar2 == 0) {
LAB_00438695:
      if (local_b8 < uVar3) {
        uVar3 = 0xffffffff;
      }
      else {
        uVar3 = (uint)(local_b8 != uVar3);
      }
      bVar9 = uVar3 == 0;
    }
    else {
      while (uVar1 = uVar2 - 4, 3 < uVar2) {
        if (*ppppbVar4 != *(byte ****)pbVar6) goto LAB_00438657;
        ppppbVar4 = ppppbVar4 + 1;
        pbVar6 = pbVar6 + 4;
        uVar2 = uVar1;
      }
      if (uVar1 == 0xfffffffc) {
LAB_0043868b:
        uVar2 = 0;
      }
      else {
LAB_00438657:
        bVar9 = *(byte *)ppppbVar4 < *pbVar6;
        if ((*(byte *)ppppbVar4 == *pbVar6) &&
           ((uVar1 == 0xfffffffd ||
            ((bVar9 = *(byte *)((int)ppppbVar4 + 1) < pbVar6[1],
             *(byte *)((int)ppppbVar4 + 1) == pbVar6[1] &&
             ((uVar1 == 0xfffffffe ||
              ((bVar9 = *(byte *)((int)ppppbVar4 + 2) < pbVar6[2],
               *(byte *)((int)ppppbVar4 + 2) == pbVar6[2] &&
               ((uVar1 == 0xffffffff ||
                (bVar9 = *(byte *)((int)ppppbVar4 + 3) < pbVar6[3],
                *(byte *)((int)ppppbVar4 + 3) == pbVar6[3])))))))))))) goto LAB_0043868b;
        uVar2 = -(uint)bVar9 | 1;
      }
      bVar9 = false;
      if (uVar2 == 0) goto LAB_00438695;
    }
    if (bVar9) {
      local_ed = '\x01';
      break;
    }
    pbVar8 = pbVar8 + 0x18;
  } while (pbVar8 != local_20);
  ppppbVar4 = local_c8;
  if (0xf < local_b4) {
    ppppbVar4 = (byte ****)local_c8[0];
  }
  uVar3 = 8;
  if (local_b8 < 8) {
    uVar3 = local_b8;
  }
  if (uVar3 == 0) {
LAB_00438743:
    if (local_b8 < 8) {
      uVar3 = 0xffffffff;
    }
    else {
      uVar3 = (uint)(local_b8 != 8);
    }
    bVar9 = uVar3 == 0;
  }
  else {
    pcVar7 = "passInfo";
    while (uVar2 = uVar3 - 4, 3 < uVar3) {
      if (*ppppbVar4 != *(byte ****)pcVar7) goto LAB_00438709;
      ppppbVar4 = ppppbVar4 + 1;
      pcVar7 = pcVar7 + 4;
      uVar3 = uVar2;
    }
    if (uVar2 == 0xfffffffc) {
LAB_0043873d:
      uVar3 = 0;
    }
    else {
LAB_00438709:
      bVar9 = *(byte *)ppppbVar4 < (byte)*pcVar7;
      if ((*(byte *)ppppbVar4 == *pcVar7) &&
         ((uVar2 == 0xfffffffd ||
          ((bVar9 = *(byte *)((int)ppppbVar4 + 1) < (byte)pcVar7[1],
           *(byte *)((int)ppppbVar4 + 1) == pcVar7[1] &&
           ((uVar2 == 0xfffffffe ||
            ((bVar9 = *(byte *)((int)ppppbVar4 + 2) < (byte)pcVar7[2],
             *(byte *)((int)ppppbVar4 + 2) == pcVar7[2] &&
             ((uVar2 == 0xffffffff ||
              (bVar9 = *(byte *)((int)ppppbVar4 + 3) < (byte)pcVar7[3],
              *(byte *)((int)ppppbVar4 + 3) == pcVar7[3])))))))))))) goto LAB_0043873d;
      uVar3 = -(uint)bVar9 | 1;
    }
    bVar9 = false;
    if (uVar3 == 0) goto LAB_00438743;
  }
  if (!bVar9) goto LAB_00438809;
  ppppbVar4 = local_b0;
  if (0xf < local_9c) {
    ppppbVar4 = (byte ****)local_b0[0];
  }
  uVar3 = 9;
  if (local_a0 < 9) {
    uVar3 = local_a0;
  }
  if (uVar3 == 0) {
LAB_004387e0:
    if (local_a0 < 9) {
      uVar3 = 0xffffffff;
    }
    else {
      uVar3 = (uint)(local_a0 != 9);
    }
    bVar9 = uVar3 == 0;
  }
  else {
    pcVar7 = "login-end";
    while (uVar2 = uVar3 - 4, 3 < uVar3) {
      if (*ppppbVar4 != *(byte ****)pcVar7) goto LAB_004387a6;
      ppppbVar4 = ppppbVar4 + 1;
      pcVar7 = pcVar7 + 4;
      uVar3 = uVar2;
    }
    if (uVar2 == 0xfffffffc) {
LAB_004387da:
      uVar3 = 0;
    }
    else {
LAB_004387a6:
      bVar9 = *(byte *)ppppbVar4 < (byte)*pcVar7;
      if ((*(byte *)ppppbVar4 == *pcVar7) &&
         ((uVar2 == 0xfffffffd ||
          ((bVar9 = *(byte *)((int)ppppbVar4 + 1) < (byte)pcVar7[1],
           *(byte *)((int)ppppbVar4 + 1) == pcVar7[1] &&
           ((uVar2 == 0xfffffffe ||
            ((bVar9 = *(byte *)((int)ppppbVar4 + 2) < (byte)pcVar7[2],
             *(byte *)((int)ppppbVar4 + 2) == pcVar7[2] &&
             ((uVar2 == 0xffffffff ||
              (bVar9 = *(byte *)((int)ppppbVar4 + 3) < (byte)pcVar7[3],
              *(byte *)((int)ppppbVar4 + 3) == pcVar7[3])))))))))))) goto LAB_004387da;
      uVar3 = -(uint)bVar9 | 1;
    }
    bVar9 = false;
    if (uVar3 == 0) goto LAB_004387e0;
  }
  if (bVar9) {
    *(undefined1 *)(local_ec + 0x14) = 1;
  }
LAB_00438809:
  if (local_ed != '\0') {
    local_e8 = (int *)0x0;
    local_e4 = 0;
    local_e8 = (int *)FUN_0042c230();
    local_c._0_1_ = 9;
    ppppbVar4 = (byte ****)FUN_00438d40((void *)(local_ec + 0xc),(byte *)local_c8);
    if (ppppbVar4 != local_b0) {
      FUN_004024b0(ppppbVar4,(int *)local_b0,0,0xffffffff);
    }
    if (*(int *)(local_ec + 0x10) == 3) {
      FUN_00427da0(0x40,"notify cookies");
      local_6c = 0xf;
      local_70 = 0;
      local_80[0] = (void *)((uint)local_80[0] & 0xffffff00);
      FUN_00402820(local_80,(int *)"passToken",9);
      local_c._0_1_ = 10;
      local_84 = 0xf;
      local_88 = 0;
      local_98[0] = (void *)((uint)local_98[0] & 0xffffff00);
      FUN_00402820(local_98,(int *)"userId",6);
      local_c._0_1_ = 0xb;
      local_cc = 0xf;
      local_d0 = 0;
      local_e0 = (undefined **)((uint)local_e0 & 0xffffff00);
      FUN_00402820(&local_e0,(int *)"deviceId",8);
      local_c = CONCAT31(local_c._1_3_,0xc);
      pbVar8 = FUN_0042b520((void *)(local_ec + 0xc),(byte *)local_80);
      pbVar6 = FUN_0042b520((void *)(local_ec + 0xc),(byte *)local_98);
      pbVar5 = FUN_0042b520((void *)(local_ec + 0xc),(byte *)&local_e0);
      FUN_00438a80((int *)pbVar5,(int *)pbVar6,(int *)pbVar8);
      if (0xf < local_cc) {
        FID_conflict__free(local_e0);
      }
      local_cc = 0xf;
      local_d0 = 0;
      local_e0 = (undefined **)((uint)local_e0 & 0xffffff00);
      if (0xf < local_84) {
        FID_conflict__free(local_98[0]);
      }
      local_c._0_1_ = 9;
      local_84 = 0xf;
      local_88 = 0;
      local_98[0] = (void *)((uint)local_98[0] & 0xffffff00);
      if (0xf < local_6c) {
        FID_conflict__free(local_80[0]);
      }
      FUN_0042c1b0(*(int **)(*(int *)(local_ec + 0xc) + 4));
      *(int *)(*(int *)(local_ec + 0xc) + 4) = *(int *)(local_ec + 0xc);
      *(undefined4 *)*(undefined4 *)(local_ec + 0xc) = *(undefined4 *)(local_ec + 0xc);
      *(int *)(*(int *)(local_ec + 0xc) + 8) = *(int *)(local_ec + 0xc);
      *(undefined4 *)(local_ec + 0x10) = 0;
    }
    FUN_0042bab0(&local_e8,&local_ec,(int *)*local_e8,local_e8);
    FID_conflict__free(local_e8);
  }
  local_c = CONCAT31(local_c._1_3_,5);
  _eh_vector_destructor_iterator_(local_68,0x18,3,FUN_00402990);
  if (0xf < local_9c) {
    FID_conflict__free(local_b0[0]);
  }
  local_9c = 0xf;
  local_a0 = 0;
  local_b0[0] = (byte ***)((uint)local_b0[0] & 0xffffff00);
  if (0xf < local_b4) {
    FID_conflict__free(local_c8[0]);
  }
  ExceptionList = local_14;
  FUN_004906e9(local_1c ^ (uint)auStack_f4);
  return;
}


