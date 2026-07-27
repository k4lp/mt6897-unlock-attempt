// PROGRAM: account_auth.exe
// FUNCTION: FUN_00452570 @ 00452570
// REFERENCED STRINGS:
//   nonce
//   clientId
//   /api/v1/flash/unbindPc


void __fastcall FUN_00452570(char *param_1)

{
  uint *puVar1;
  bool bVar2;
  int iVar3;
  uint *puVar4;
  int *piVar5;
  LPCWSTR pWVar6;
  char *pcVar7;
  undefined4 *puVar8;
  uint uVar9;
  uint ****ppppuVar10;
  double *pdVar11;
  uint uVar12;
  undefined *puVar13;
  void *this;
  uint ****_Memory;
  uint in_stack_fffffe94;
  void *pvVar14;
  undefined4 local_144 [2];
  uint local_13c;
  uint *local_138;
  uint *local_134;
  uint *local_130;
  undefined4 local_12c [2];
  uint local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 *local_110;
  undefined4 local_10c;
  uint local_108;
  undefined8 *local_104 [2];
  uint local_fc;
  uint *local_f8;
  uint *local_f4;
  uint *local_f0;
  void *local_ec [4];
  undefined4 local_dc;
  uint local_d8;
  void *local_d4 [4];
  int local_c4;
  uint local_c0;
  void *local_bc [4];
  undefined4 local_ac;
  uint local_a8;
  undefined4 ***local_a4 [4];
  undefined4 local_94;
  uint local_90;
  uint ***local_8c [4];
  int local_7c;
  uint local_78;
  void *local_74 [4];
  undefined4 local_64;
  undefined4 local_60;
  undefined1 local_5c [16];
  undefined4 local_4c;
  undefined4 local_48;
  void *local_44 [4];
  undefined4 local_34;
  uint local_30;
  void *local_2c [5];
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = -1;
  puStack_c = &LAB_004c1f58;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_108 = 0;
  pvVar14 = (void *)(in_stack_fffffe94 & 0xffffff00);
  FUN_00402b40(&stack0xfffffe94,(int *)&DAT_004de87c,2);
  iVar3 = FUN_004549f0(this,pvVar14);
  if (iVar3 != 0) goto LAB_00452e66;
  local_c0 = 0xf;
  local_d4[0] = (void *)((uint)local_d4[0] & 0xffffff00);
  local_c4 = iVar3;
  local_8 = iVar3;
  puVar4 = (uint *)FUN_004508f0((char *)local_d4);
  if (puVar4 == (uint *)0x0) {
    local_13c = local_13c & 0xfffffe00;
    local_8._0_1_ = 2;
    puVar1 = (uint *)(param_1 + 0x10);
    local_fc = CONCAT31(local_fc._1_3_,4);
    local_fc = local_fc | 0x100;
    if (0xf < *(uint *)(param_1 + 0x14)) {
      param_1 = *(char **)param_1;
    }
    local_138 = puVar4;
    local_134 = puVar4;
    local_130 = puVar4;
    local_f8 = puVar4;
    local_f4 = puVar4;
    local_f0 = puVar4;
    local_104[0] = FUN_00431d60(param_1,*puVar1);
    local_8._0_1_ = 3;
    piVar5 = FUN_00432d90(local_144,"pcId");
    local_8._0_1_ = 2;
    FUN_004321b0(piVar5,local_104);
    FUN_00432130(local_104);
    pWVar6 = (LPCWSTR)FUN_0043c7b0((undefined8 *)local_2c);
    local_8._0_1_ = 4;
    pcVar7 = FUN_00454cd0((undefined1 *)local_44,pWVar6);
    local_8._0_1_ = 5;
    puVar4 = (uint *)(pcVar7 + 0x10);
    local_fc = CONCAT31(local_fc._1_3_,4);
    local_fc = local_fc | 0x100;
    local_f8 = (uint *)0x0;
    local_f4 = (uint *)0x0;
    local_f0 = (uint *)0x0;
    if (0xf < *(uint *)(pcVar7 + 0x14)) {
      pcVar7 = *(char **)pcVar7;
    }
    local_104[0] = FUN_00431d60(pcVar7,*puVar4);
    local_8._0_1_ = 6;
    piVar5 = FUN_00432d90(local_144,"clientVersion");
    local_8 = CONCAT31(local_8._1_3_,5);
    FUN_004321b0(piVar5,local_104);
    FUN_00432130(local_104);
    if (0xf < local_30) {
      FID_conflict__free(local_44[0]);
    }
    local_8._0_1_ = 2;
    local_30 = 0xf;
    local_34 = 0;
    local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
    if (7 < local_18) {
      FID_conflict__free(local_2c[0]);
    }
    local_fc = CONCAT31(local_fc._1_3_,4);
    local_fc = local_fc | 0x100;
    local_f8 = (uint *)0x0;
    pcVar7 = (char *)&DAT_004f81b8;
    if (0xf < DAT_004f81cc) {
      pcVar7 = DAT_004f81b8;
    }
    local_f4 = (uint *)0x0;
    local_f0 = (uint *)0x0;
    local_104[0] = FUN_00431d60(pcVar7,DAT_004f81c8);
    local_8._0_1_ = 7;
    piVar5 = FUN_00432d90(local_144,"clientId");
    local_8._0_1_ = 2;
    FUN_004321b0(piVar5,local_104);
    FUN_00432130(local_104);
    local_90 = 0xf;
    local_94 = 0;
    local_a4[0] = (undefined4 ***)((uint)local_a4[0] & 0xffffff00);
    local_8._0_1_ = 8;
    puVar8 = (undefined4 *)FUN_00433470(local_144,(undefined1 *)local_2c);
    local_8 = CONCAT31(local_8._1_3_,9);
    local_110 = puVar8;
    if (0xf < (uint)puVar8[5]) {
      local_110 = (undefined4 *)*puVar8;
    }
    local_10c = puVar8[4];
    FUN_00421750((int *)&local_110,local_a4);
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
    local_f8 = (uint *)0x0;
    local_f4 = (uint *)0x0;
    local_f0 = (uint *)0x0;
    local_8._0_1_ = 10;
    FUN_00402430(local_2c,(int *)"miui_unlocktool_client");
    local_8._0_1_ = 0xb;
    FUN_00402430(local_44,(int *)&DAT_004de5a4);
    local_8._0_1_ = 0xc;
    local_60 = 0xf;
    local_64 = 0;
    local_74[0]._0_1_ = 0;
    FUN_00402860(local_74,(int *)local_44,0,0xffffffff);
    local_8._0_1_ = 0xd;
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = 0;
    FUN_00402860(local_5c,(int *)local_2c,0,0xffffffff);
    local_8 = CONCAT31(local_8._1_3_,0xe);
    FUN_00453b00(&local_f8,local_74);
    FUN_0040a160(local_74);
    if (0xf < local_30) {
      FID_conflict__free(local_44[0]);
    }
    local_8._0_1_ = 10;
    local_30 = 0xf;
    local_34 = 0;
    local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
    FUN_00402430(local_2c,(int *)&DAT_004de7b8);
    local_8._0_1_ = 0xf;
    local_60 = 0xf;
    local_64 = 0;
    local_74[0]._0_1_ = 0;
    FUN_00402860(local_74,(int *)local_2c,0,0xffffffff);
    local_8._0_1_ = 0x10;
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = 0;
    FUN_00402860(local_5c,(int *)local_a4,0,0xffffffff);
    local_8._0_1_ = 0x11;
    FUN_00453b00(&local_f8,local_74);
    FUN_0040a160(local_74);
    local_8._0_1_ = 10;
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
    FUN_00402430(local_2c,(int *)"nonce");
    local_8._0_1_ = 0x12;
    local_60 = 0xf;
    local_64 = 0;
    local_74[0]._0_1_ = 0;
    FUN_00402860(local_74,(int *)local_2c,0,0xffffffff);
    local_8._0_1_ = 0x13;
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = 0;
    FUN_00402860(local_5c,(int *)local_d4,0,0xffffffff);
    local_8._0_1_ = 0x14;
    FUN_00453b00(&local_f8,local_74);
    FUN_0040a160(local_74);
    local_8._0_1_ = 10;
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
    FUN_00402430(local_44,(int *)"/api/v1/flash/unbindPc");
    local_8._0_1_ = 0x15;
    FUN_00450720(local_ec,local_44,(int *)&local_f8);
    local_8._0_1_ = 0x17;
    if (0xf < local_30) {
      FID_conflict__free(local_44[0]);
    }
    local_30 = 0xf;
    local_34 = 0;
    local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
    FUN_00402430(local_2c,(int *)&DAT_004df598);
    local_8._0_1_ = 0x18;
    local_60 = 0xf;
    local_64 = 0;
    local_74[0]._0_1_ = 0;
    FUN_00402860(local_74,(int *)local_2c,0,0xffffffff);
    local_8._0_1_ = 0x19;
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = 0;
    FUN_00402860(local_5c,(int *)local_ec,0,0xffffffff);
    local_8._0_1_ = 0x1a;
    FUN_00453b00(&local_f8,local_74);
    FUN_0040a160(local_74);
    local_8._0_1_ = 0x17;
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
    FUN_00450640(local_8c);
    uVar12 = local_78;
    _Memory = (uint ****)local_8c[0];
    local_8._0_1_ = 0x1b;
    ppppuVar10 = local_8c;
    if (0xf < local_78) {
      ppppuVar10 = (uint ****)local_8c[0];
    }
    uVar9 = FUN_00403510((byte *)ppppuVar10,&DAT_004da2dd,0);
    if (uVar9 != 0 || local_7c != 0) {
      ppppuVar10 = local_8c;
      if (0xf < uVar12) {
        ppppuVar10 = _Memory;
      }
      puVar4 = (uint *)&DAT_004dd6bc;
      FUN_00418410((undefined1 *)local_bc,0x4dd6bc);
      local_124 = local_124 & 0xfffffe00;
      local_120 = 0;
      local_11c = 0;
      local_118 = 0;
      local_8._0_1_ = 0x1e;
      FUN_00448ff0(&stack0xfffffea0,(int *)&local_f8);
      iVar3 = FUN_004540c0((int *)local_bc,local_12c,puVar4,(uint *)ppppuVar10);
      if (iVar3 == 0) {
        pdVar11 = (double *)FUN_00432d90(local_12c,"code");
        uVar12 = FUN_00432490(pdVar11);
        if (uVar12 == 0) {
          puVar13 = FUN_00432f60(local_12c,"data");
          if ((puVar13 == PTR_DAT_004dcf58) ||
             (piVar5 = FUN_00432d90(local_12c,"data"), (char)piVar5[2] != '\a')) {
            FUN_0043cda0(2,L"invalid data field (MUST objectValue type)");
          }
          else {
            piVar5 = FUN_00432d90(local_12c,"data");
            FUN_00431fc0(local_44,piVar5);
            local_8._0_1_ = 0x1f;
            puVar13 = FUN_00432f60(local_44,"unbind");
            if ((puVar13 == PTR_DAT_004dcf58) ||
               (piVar5 = FUN_00432d90(local_44,"unbind"), (char)piVar5[2] != '\x04')) {
LAB_00452ce2:
              bVar2 = true;
            }
            else {
              FUN_00431f30(local_2c);
              local_8 = CONCAT31(local_8._1_3_,0x20);
              local_108 = 1;
              piVar5 = FUN_00432d90(local_44,"unbind");
              uVar12 = FUN_00432230(piVar5,(double *)local_2c);
              if ((char)uVar12 == '\0') goto LAB_00452ce2;
              bVar2 = false;
            }
            local_8 = 0x1f;
            if ((local_108 & 1) != 0) {
              FUN_00432130(local_2c);
            }
            if (bVar2) {
              FUN_0043cda0(2,L"invalid result unbind (MUST stringValue type)");
              local_8._0_1_ = 0x1e;
              FUN_00432130(local_44);
            }
            else {
              local_8._0_1_ = 0x1e;
              FUN_00432130(local_44);
            }
          }
        }
        else {
          FUN_0043cd10(2,"bind fail :%d");
        }
      }
      local_8._0_1_ = 0x1c;
      FUN_00432130(local_12c);
      if (0xf < local_a8) {
        FID_conflict__free(local_bc[0]);
      }
      local_a8 = 0xf;
      local_ac = 0;
      local_bc[0] = (void *)((uint)local_bc[0] & 0xffffff00);
      uVar12 = local_78;
      _Memory = (uint ****)local_8c[0];
    }
    if (0xf < uVar12) {
      FID_conflict__free(_Memory);
    }
    local_78 = 0xf;
    local_7c = 0;
    local_8c[0] = (uint ***)((uint)local_8c[0] & 0xffffff00);
    if (0xf < local_d8) {
      FID_conflict__free(local_ec[0]);
    }
    puVar4 = local_f8;
    local_d8 = 0xf;
    local_dc = 0;
    local_ec[0] = (void *)((uint)local_ec[0] & 0xffffff00);
    if (local_f8 != (uint *)0x0) {
      FUN_00449400(local_f8,local_f4);
      FID_conflict__free(puVar4);
    }
    if (0xf < local_90) {
      FID_conflict__free(local_a4[0]);
    }
    local_90 = 0xf;
    local_94 = 0;
    local_a4[0] = (undefined4 ***)((uint)local_a4[0] & 0xffffff00);
    local_8 = (uint)local_8._1_3_ << 8;
    FUN_00432130(local_144);
  }
  if (0xf < local_c0) {
    FID_conflict__free(local_d4[0]);
  }
LAB_00452e66:
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


