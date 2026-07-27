// PROGRAM: account_auth.exe
// FUNCTION: FUN_00451b60 @ 00451b60
// REFERENCED STRINGS:
//   nonce
//   clientId
//   /api/v1/flash/applyBind


void __fastcall FUN_00451b60(char *param_1,int param_2)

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
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c [2];
  uint local_124;
  uint *local_120;
  uint *local_11c;
  uint *local_118;
  undefined4 *local_110;
  undefined4 local_10c;
  uint local_108;
  undefined8 *local_104 [2];
  uint local_fc;
  uint *local_f8;
  uint *local_f4;
  uint *local_f0;
  void *local_ec [4];
  int local_dc;
  uint local_d8;
  void *local_d4 [4];
  undefined4 local_c4;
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
  void *local_44 [5];
  uint local_30;
  void *local_2c [4];
  undefined4 local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = -1;
  puStack_c = &LAB_004c1dfe;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_108 = 0;
  pvVar14 = (void *)(in_stack_fffffe94 & 0xffffff00);
  FUN_00402b40(&stack0xfffffe94,(int *)&DAT_004de87c,2);
  iVar3 = FUN_004549f0(this,pvVar14);
  if (iVar3 != 0) goto LAB_0045254c;
  local_d8 = 0xf;
  local_ec[0] = (void *)((uint)local_ec[0] & 0xffffff00);
  local_dc = iVar3;
  local_8 = iVar3;
  puVar4 = (uint *)FUN_004508f0((char *)local_ec);
  if (puVar4 == (uint *)0x0) {
    local_124 = local_124 & 0xfffffe00;
    local_8._0_1_ = 2;
    puVar1 = (uint *)(param_1 + 0x10);
    local_fc = CONCAT31(local_fc._1_3_,4);
    local_fc = local_fc | 0x100;
    if (0xf < *(uint *)(param_1 + 0x14)) {
      param_1 = *(char **)param_1;
    }
    local_120 = puVar4;
    local_11c = puVar4;
    local_118 = puVar4;
    local_f8 = puVar4;
    local_f4 = puVar4;
    local_f0 = puVar4;
    local_104[0] = FUN_00431d60(param_1,*puVar1);
    local_8._0_1_ = 3;
    piVar5 = FUN_00432d90(local_12c,"pcId");
    local_8._0_1_ = 2;
    FUN_004321b0(piVar5,local_104);
    FUN_00432130(local_104);
    pcVar7 = (char *)(param_2 + 0x18);
    local_fc = CONCAT31(local_fc._1_3_,4);
    local_fc = local_fc | 0x100;
    local_f8 = (uint *)0x0;
    local_f4 = (uint *)0x0;
    local_f0 = (uint *)0x0;
    if (0xf < *(uint *)(param_2 + 0x2c)) {
      pcVar7 = *(char **)pcVar7;
    }
    local_104[0] = FUN_00431d60(pcVar7,*(uint *)(param_2 + 0x28));
    local_8._0_1_ = 4;
    piVar5 = FUN_00432d90(local_12c,"shopAddress");
    local_8._0_1_ = 2;
    FUN_004321b0(piVar5,local_104);
    FUN_00432130(local_104);
    pcVar7 = (char *)(param_2 + 0x30);
    local_fc = CONCAT31(local_fc._1_3_,4);
    local_fc = local_fc | 0x100;
    local_f8 = (uint *)0x0;
    local_f4 = (uint *)0x0;
    local_f0 = (uint *)0x0;
    if (0xf < *(uint *)(param_2 + 0x44)) {
      pcVar7 = *(char **)pcVar7;
    }
    local_104[0] = FUN_00431d60(pcVar7,*(uint *)(param_2 + 0x40));
    local_8._0_1_ = 5;
    piVar5 = FUN_00432d90(local_12c,"shopPhone");
    local_8._0_1_ = 2;
    FUN_004321b0(piVar5,local_104);
    FUN_00432130(local_104);
    pWVar6 = (LPCWSTR)FUN_0043c7b0((undefined8 *)local_44);
    local_8._0_1_ = 6;
    pcVar7 = FUN_00454cd0((undefined1 *)local_2c,pWVar6);
    local_8._0_1_ = 7;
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
    local_8._0_1_ = 8;
    piVar5 = FUN_00432d90(local_12c,"clientVersion");
    local_8 = CONCAT31(local_8._1_3_,7);
    FUN_004321b0(piVar5,local_104);
    FUN_00432130(local_104);
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
    local_8._0_1_ = 2;
    local_18 = 0xf;
    local_1c = 0;
    local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
    if (7 < local_30) {
      FID_conflict__free(local_44[0]);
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
    local_8._0_1_ = 9;
    piVar5 = FUN_00432d90(local_12c,"clientId");
    local_8._0_1_ = 2;
    FUN_004321b0(piVar5,local_104);
    FUN_00432130(local_104);
    local_90 = 0xf;
    local_94 = 0;
    local_a4[0] = (undefined4 ***)((uint)local_a4[0] & 0xffffff00);
    local_8._0_1_ = 10;
    puVar8 = (undefined4 *)FUN_00433470(local_12c,(undefined1 *)local_44);
    local_8 = CONCAT31(local_8._1_3_,0xb);
    local_110 = puVar8;
    if (0xf < (uint)puVar8[5]) {
      local_110 = (undefined4 *)*puVar8;
    }
    local_10c = puVar8[4];
    FUN_00421750((int *)&local_110,local_a4);
    if (0xf < local_30) {
      FID_conflict__free(local_44[0]);
    }
    local_f8 = (uint *)0x0;
    local_f4 = (uint *)0x0;
    local_f0 = (uint *)0x0;
    local_8._0_1_ = 0xc;
    FUN_00402430(local_44,(int *)"miui_unlocktool_client");
    local_8._0_1_ = 0xd;
    FUN_00402430(local_2c,(int *)&DAT_004de5a4);
    local_8._0_1_ = 0xe;
    local_60 = 0xf;
    local_64 = 0;
    local_74[0]._0_1_ = 0;
    FUN_00402860(local_74,(int *)local_2c,0,0xffffffff);
    local_8._0_1_ = 0xf;
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = 0;
    FUN_00402860(local_5c,(int *)local_44,0,0xffffffff);
    local_8 = CONCAT31(local_8._1_3_,0x10);
    FUN_00453b00(&local_f8,local_74);
    FUN_0040a160(local_74);
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
    local_8._0_1_ = 0xc;
    local_18 = 0xf;
    local_1c = 0;
    local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
    if (0xf < local_30) {
      FID_conflict__free(local_44[0]);
    }
    FUN_00402430(local_44,(int *)&DAT_004de7b8);
    local_8._0_1_ = 0x11;
    local_60 = 0xf;
    local_64 = 0;
    local_74[0]._0_1_ = 0;
    FUN_00402860(local_74,(int *)local_44,0,0xffffffff);
    local_8._0_1_ = 0x12;
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = 0;
    FUN_00402860(local_5c,(int *)local_a4,0,0xffffffff);
    local_8._0_1_ = 0x13;
    FUN_00453b00(&local_f8,local_74);
    FUN_0040a160(local_74);
    local_8._0_1_ = 0xc;
    if (0xf < local_30) {
      FID_conflict__free(local_44[0]);
    }
    FUN_00402430(local_44,(int *)"nonce");
    local_8._0_1_ = 0x14;
    local_60 = 0xf;
    local_64 = 0;
    local_74[0]._0_1_ = 0;
    FUN_00402860(local_74,(int *)local_44,0,0xffffffff);
    local_8._0_1_ = 0x15;
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = 0;
    FUN_00402860(local_5c,(int *)local_ec,0,0xffffffff);
    local_8._0_1_ = 0x16;
    FUN_00453b00(&local_f8,local_74);
    FUN_0040a160(local_74);
    local_8._0_1_ = 0xc;
    if (0xf < local_30) {
      FID_conflict__free(local_44[0]);
    }
    FUN_00402430(local_2c,(int *)"/api/v1/flash/applyBind");
    local_8._0_1_ = 0x17;
    FUN_00450720(local_d4,local_2c,(int *)&local_f8);
    local_8._0_1_ = 0x19;
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
    local_18 = 0xf;
    local_1c = 0;
    local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
    FUN_00402430(local_44,(int *)&DAT_004df598);
    local_8._0_1_ = 0x1a;
    local_60 = 0xf;
    local_64 = 0;
    local_74[0]._0_1_ = 0;
    FUN_00402860(local_74,(int *)local_44,0,0xffffffff);
    local_8._0_1_ = 0x1b;
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = 0;
    FUN_00402860(local_5c,(int *)local_d4,0,0xffffffff);
    local_8._0_1_ = 0x1c;
    FUN_00453b00(&local_f8,local_74);
    FUN_0040a160(local_74);
    local_8._0_1_ = 0x19;
    if (0xf < local_30) {
      FID_conflict__free(local_44[0]);
    }
    FUN_00450640(local_8c);
    uVar12 = local_78;
    _Memory = (uint ****)local_8c[0];
    local_8._0_1_ = 0x1d;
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
      local_13c = local_13c & 0xfffffe00;
      local_138 = 0;
      local_134 = 0;
      local_130 = 0;
      local_8._0_1_ = 0x20;
      FUN_00448ff0(&stack0xfffffea0,(int *)&local_f8);
      iVar3 = FUN_004540c0((int *)local_bc,local_144,puVar4,(uint *)ppppuVar10);
      if (iVar3 == 0) {
        pdVar11 = (double *)FUN_00432d90(local_144,"code");
        uVar12 = FUN_00432490(pdVar11);
        if (uVar12 == 0) {
          puVar13 = FUN_00432f60(local_144,"data");
          if ((puVar13 == PTR_DAT_004dcf58) ||
             (piVar5 = FUN_00432d90(local_144,"data"), (char)piVar5[2] != '\a')) {
            FUN_0043cda0(2,L"invalid data field (MUST objectValue type)");
          }
          else {
            piVar5 = FUN_00432d90(local_144,"data");
            FUN_00431fc0(local_2c,piVar5);
            local_8._0_1_ = 0x21;
            puVar13 = FUN_00432f60(local_2c,"apply");
            if ((puVar13 == PTR_DAT_004dcf58) ||
               (piVar5 = FUN_00432d90(local_2c,"apply"), (char)piVar5[2] != '\x04')) {
LAB_004523c8:
              bVar2 = true;
            }
            else {
              FUN_00431f30(local_44);
              local_8 = CONCAT31(local_8._1_3_,0x22);
              local_108 = 1;
              piVar5 = FUN_00432d90(local_2c,"apply");
              uVar12 = FUN_00432230(piVar5,(double *)local_44);
              if ((char)uVar12 == '\0') goto LAB_004523c8;
              bVar2 = false;
            }
            local_8 = 0x21;
            if ((local_108 & 1) != 0) {
              FUN_00432130(local_44);
            }
            if (bVar2) {
              FUN_0043cda0(2,L"invalid apply field (MUST booleanValue type)");
              local_8._0_1_ = 0x20;
              FUN_00432130(local_2c);
            }
            else {
              local_8._0_1_ = 0x20;
              FUN_00432130(local_2c);
            }
          }
        }
        else {
          FUN_0043cd10(2,"bind fail :%d");
        }
      }
      local_8._0_1_ = 0x1e;
      FUN_00432130(local_144);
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
    if (0xf < local_c0) {
      FID_conflict__free(local_d4[0]);
    }
    puVar4 = local_f8;
    local_c0 = 0xf;
    local_c4 = 0;
    local_d4[0] = (void *)((uint)local_d4[0] & 0xffffff00);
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
    FUN_00432130(local_12c);
  }
  if (0xf < local_d8) {
    FID_conflict__free(local_ec[0]);
  }
LAB_0045254c:
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


