// PROGRAM: account_auth.exe
// FUNCTION: FUN_00452e90 @ 00452e90
// REFERENCED STRINGS:
//   nonce
//   clientId
//   flashToken
//   /api/v1/flash/ahaFlash
//   /api/v1/mtk/flash/ahaFlash
//   unlock signature request fail:%d reason:%s


void __fastcall FUN_00452e90(char *param_1,char *param_2,void *param_3,ushort *param_4,char param_5)

{
  ushort uVar1;
  byte *pbVar2;
  int iVar3;
  int *piVar4;
  LPCWSTR pWVar5;
  char *pcVar6;
  byte *pbVar7;
  int ****ppppiVar8;
  uint uVar9;
  uint ****ppppuVar10;
  double *pdVar11;
  ushort *puVar12;
  undefined *puVar13;
  undefined4 ****ppppuVar14;
  undefined8 *puVar15;
  void *this;
  ushort *puVar16;
  uint ****_Memory;
  bool bVar17;
  uint in_stack_fffffe48;
  void *pvVar18;
  uint *puVar19;
  uint uVar20;
  undefined4 local_188 [2];
  uint local_180;
  int local_17c;
  int local_178;
  int local_174;
  undefined4 local_170 [2];
  uint local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  uint *local_154;
  uint *local_150;
  undefined4 local_14c;
  byte *local_148;
  byte *local_144;
  undefined4 local_140;
  undefined1 local_139;
  void *local_138 [4];
  undefined4 local_128;
  uint local_124;
  void *local_120 [4];
  int local_110;
  uint local_10c;
  void *local_108 [4];
  undefined4 local_f8;
  uint local_f4;
  undefined4 ***local_f0 [4];
  uint local_e0;
  uint local_dc;
  undefined4 ***local_d8 [4];
  undefined4 local_c8;
  uint local_c4;
  uint ***local_c0 [4];
  int local_b0;
  uint local_ac;
  int ***local_a8 [4];
  undefined4 local_98;
  uint local_94;
  void *local_90 [4];
  undefined4 local_80;
  uint local_7c;
  void *local_78 [4];
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60 [4];
  undefined4 local_50;
  undefined4 local_4c;
  void *local_48 [5];
  uint local_34;
  undefined8 *local_30 [2];
  uint local_28;
  int iStack_24;
  int iStack_20;
  uint uStack_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = -1;
  puStack_c = &LAB_004c20cd;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  pvVar18 = (void *)(in_stack_fffffe48 & 0xffffff00);
  FUN_00402b40(&stack0xfffffe48,(int *)&DAT_004de87c,2);
  iVar3 = FUN_004549f0(this,pvVar18);
  if (iVar3 != 0) goto LAB_00453ae2;
  local_10c = 0xf;
  local_120[0] = (void *)((uint)local_120[0] & 0xffffff00);
  local_110 = iVar3;
  local_8 = iVar3;
  iVar3 = FUN_004508f0((char *)local_120);
  if (iVar3 == 0) {
    local_180 = local_180 & 0xfffffe00;
    local_8._0_1_ = 2;
    puVar19 = (uint *)(param_1 + 0x10);
    local_28 = CONCAT31(local_28._1_3_,4);
    local_28 = local_28 | 0x100;
    if (0xf < *(uint *)(param_1 + 0x14)) {
      param_1 = *(char **)param_1;
    }
    local_17c = iVar3;
    local_178 = iVar3;
    local_174 = iVar3;
    iStack_24 = iVar3;
    iStack_20 = iVar3;
    uStack_1c = iVar3;
    local_30[0] = FUN_00431d60(param_1,*puVar19);
    local_8._0_1_ = 3;
    piVar4 = FUN_00432d90(local_188,"pcId");
    local_8._0_1_ = 2;
    FUN_004321b0(piVar4,local_30);
    FUN_00432130(local_30);
    local_28 = CONCAT31(local_28._1_3_,4);
    local_28 = local_28 | 0x100;
    iStack_24 = 0;
    puVar19 = (uint *)(param_2 + 0x10);
    iStack_20 = 0;
    uStack_1c = 0;
    if (0xf < *(uint *)(param_2 + 0x14)) {
      param_2 = *(char **)param_2;
    }
    local_30[0] = FUN_00431d60(param_2,*puVar19);
    local_8._0_1_ = 4;
    piVar4 = FUN_00432d90(local_188,"flashToken");
    local_8._0_1_ = 2;
    FUN_004321b0(piVar4,local_30);
    FUN_00432130(local_30);
    pWVar5 = (LPCWSTR)FUN_0043c7b0((undefined8 *)local_48);
    local_8._0_1_ = 5;
    pcVar6 = FUN_00454cd0((undefined1 *)local_90,pWVar5);
    local_8._0_1_ = 6;
    puVar19 = (uint *)(pcVar6 + 0x10);
    local_28 = CONCAT31(local_28._1_3_,4);
    local_28 = local_28 | 0x100;
    iStack_24 = 0;
    iStack_20 = 0;
    uStack_1c = 0;
    if (0xf < *(uint *)(pcVar6 + 0x14)) {
      pcVar6 = *(char **)pcVar6;
    }
    local_30[0] = FUN_00431d60(pcVar6,*puVar19);
    local_8._0_1_ = 7;
    piVar4 = FUN_00432d90(local_188,"clientVersion");
    local_8 = CONCAT31(local_8._1_3_,6);
    FUN_004321b0(piVar4,local_30);
    FUN_00432130(local_30);
    if (0xf < local_7c) {
      FID_conflict__free(local_90[0]);
    }
    local_8._0_1_ = 2;
    local_7c = 0xf;
    local_80 = 0;
    local_90[0] = (void *)((uint)local_90[0] & 0xffffff00);
    if (7 < local_34) {
      FID_conflict__free(local_48[0]);
    }
    local_28 = CONCAT31(local_28._1_3_,4);
    local_28 = local_28 | 0x100;
    iStack_24 = 0;
    pcVar6 = (char *)&DAT_004f81b8;
    if (0xf < DAT_004f81cc) {
      pcVar6 = DAT_004f81b8;
    }
    iStack_20 = 0;
    uStack_1c = 0;
    local_30[0] = FUN_00431d60(pcVar6,DAT_004f81c8);
    local_8._0_1_ = 8;
    piVar4 = FUN_00432d90(local_188,"clientId");
    local_8._0_1_ = 2;
    FUN_004321b0(piVar4,local_30);
    FUN_00432130(local_30);
    local_c4 = 0xf;
    local_c8 = 0;
    local_d8[0] = (undefined4 ***)((uint)local_d8[0] & 0xffffff00);
    local_8._0_1_ = 9;
    pbVar7 = (byte *)FUN_00433470(local_188,(undefined1 *)local_48);
    local_8._0_1_ = 10;
    local_144 = pbVar7;
    if (0xf < *(uint *)(pbVar7 + 0x14)) {
      local_144 = *(byte **)pbVar7;
    }
    local_140 = *(undefined4 *)(pbVar7 + 0x10);
    FUN_00421750((int *)&local_144,local_d8);
    local_8 = CONCAT31(local_8._1_3_,9);
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
    FUN_00433470(local_188,(undefined1 *)local_48);
    FUN_0043cd10(0x40,"request:%s");
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
    local_154 = (uint *)0x0;
    local_150 = (uint *)0x0;
    local_14c = 0;
    local_8._0_1_ = 0xb;
    FUN_00402430(local_48,(int *)"miui_unlocktool_client");
    local_8._0_1_ = 0xc;
    FUN_00402430(local_30,(int *)&DAT_004de5a4);
    local_8._0_1_ = 0xd;
    local_64 = 0xf;
    local_68 = 0;
    local_78[0]._0_1_ = 0;
    FUN_00402860(local_78,(int *)local_30,0,0xffffffff);
    local_8._0_1_ = 0xe;
    local_4c = 0xf;
    local_50 = 0;
    local_60[0]._0_1_ = 0;
    FUN_00402860(local_60,(int *)local_48,0,0xffffffff);
    local_8 = CONCAT31(local_8._1_3_,0xf);
    FUN_00453b00(&local_154,local_78);
    FUN_0040a160(local_78);
    if (0xf < uStack_1c) {
      FID_conflict__free(local_30[0]);
    }
    local_8._0_1_ = 0xb;
    uStack_1c = 0xf;
    iStack_20 = 0;
    local_30[0] = (undefined8 *)((uint)local_30[0] & 0xffffff00);
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
    FUN_00402430(local_48,(int *)&DAT_004de7b8);
    local_8._0_1_ = 0x10;
    local_64 = 0xf;
    local_68 = 0;
    local_78[0]._0_1_ = 0;
    FUN_00402860(local_78,(int *)local_48,0,0xffffffff);
    local_8._0_1_ = 0x11;
    local_4c = 0xf;
    local_50 = 0;
    local_60[0]._0_1_ = 0;
    FUN_00402860(local_60,(int *)local_d8,0,0xffffffff);
    local_8._0_1_ = 0x12;
    FUN_00453b00(&local_154,local_78);
    FUN_0040a160(local_78);
    local_8._0_1_ = 0xb;
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
    FUN_00402430(local_48,(int *)"nonce");
    local_8._0_1_ = 0x13;
    local_64 = 0xf;
    local_68 = 0;
    local_78[0]._0_1_ = 0;
    FUN_00402860(local_78,(int *)local_48,0,0xffffffff);
    local_8._0_1_ = 0x14;
    local_4c = 0xf;
    local_50 = 0;
    local_60[0]._0_1_ = 0;
    FUN_00402860(local_60,(int *)local_120,0,0xffffffff);
    local_8._0_1_ = 0x15;
    FUN_00453b00(&local_154,local_78);
    FUN_0040a160(local_78);
    local_8._0_1_ = 0xb;
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
    FUN_00402430(local_a8,(int *)&DAT_004da2dd);
    local_8._0_1_ = 0x16;
    if (param_5 == '\0') {
      uVar20 = 0x16;
      pcVar6 = "/api/v1/flash/ahaFlash";
    }
    else {
      uVar20 = 0x1a;
      pcVar6 = "/api/v1/mtk/flash/ahaFlash";
    }
    FUN_00402b40(local_a8,(int *)pcVar6,uVar20);
    ppppiVar8 = local_a8;
    if (0xf < local_94) {
      ppppiVar8 = (int ****)local_a8[0];
    }
    FUN_00402430(local_30,(int *)ppppiVar8);
    local_8._0_1_ = 0x17;
    FUN_00450720(local_138,local_30,(int *)&local_154);
    local_8._0_1_ = 0x19;
    if (0xf < uStack_1c) {
      FID_conflict__free(local_30[0]);
    }
    uStack_1c = 0xf;
    iStack_20 = 0;
    local_30[0] = (undefined8 *)((uint)local_30[0] & 0xffffff00);
    FUN_00402430(local_48,(int *)&DAT_004df598);
    local_8._0_1_ = 0x1a;
    local_64 = 0xf;
    local_68 = 0;
    local_78[0]._0_1_ = 0;
    FUN_00402860(local_78,(int *)local_48,0,0xffffffff);
    local_8._0_1_ = 0x1b;
    local_4c = 0xf;
    local_50 = 0;
    local_60[0]._0_1_ = 0;
    FUN_00402860(local_60,(int *)local_138,0,0xffffffff);
    local_8._0_1_ = 0x1c;
    FUN_00453b00(&local_154,local_78);
    FUN_0040a160(local_78);
    local_8._0_1_ = 0x19;
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
    FUN_00450640(local_c0);
    uVar20 = local_ac;
    _Memory = (uint ****)local_c0[0];
    local_8._0_1_ = 0x1d;
    ppppuVar10 = local_c0;
    if (0xf < local_ac) {
      ppppuVar10 = (uint ****)local_c0[0];
    }
    uVar9 = FUN_00403510((byte *)ppppuVar10,&DAT_004da2dd,0);
    if (uVar9 != 0 || local_b0 != 0) {
      ppppuVar10 = local_c0;
      if (0xf < uVar20) {
        ppppuVar10 = _Memory;
      }
      puVar19 = (uint *)&DAT_004dd6bc;
      FUN_00418410((undefined1 *)local_108,0x4dd6bc);
      local_168 = local_168 & 0xfffffe00;
      local_164 = 0;
      local_160 = 0;
      local_15c = 0;
      local_8._0_1_ = 0x20;
      FUN_00448ff0(&stack0xfffffe54,(int *)&local_154);
      iVar3 = FUN_004540c0((int *)local_108,local_170,puVar19,(uint *)ppppuVar10);
      if (iVar3 == 0) {
        pdVar11 = (double *)FUN_00432d90(local_170,"code");
        uVar20 = FUN_00432490(pdVar11);
        if (uVar20 == 0) {
          puVar13 = FUN_00432f60(local_170,"data");
          if ((puVar13 == PTR_DAT_004dcf58) ||
             (piVar4 = FUN_00432d90(local_170,"data"), (char)piVar4[2] != '\a')) {
            FUN_0043cda0(2,L"invalid data field (MUST objectValue type)");
          }
          else {
            piVar4 = FUN_00432d90(local_170,"data");
            FUN_00431fc0(local_48,piVar4);
            local_8._0_1_ = 0x23;
            puVar13 = FUN_00432f60(local_48,"result");
            if ((puVar13 == PTR_DAT_004dcf58) ||
               (piVar4 = FUN_00432d90(local_48,"result"), (char)piVar4[2] != '\x04')) {
              FUN_0043cda0(2,L"invalid result unbind (MUST stringValue type)");
              local_8._0_1_ = 0x20;
              FUN_00432130(local_48);
            }
            else {
              piVar4 = FUN_00432d90(local_48,"result");
              FUN_00432380(piVar4,(char *)local_f0);
              local_148 = (byte *)0x0;
              local_144 = (byte *)0x0;
              local_140 = 0;
              local_8._0_1_ = 0x25;
              uVar20 = 0;
              if (local_e0 != 0) {
                do {
                  ppppuVar14 = local_f0;
                  if (0xf < local_dc) {
                    ppppuVar14 = (undefined4 ****)local_f0[0];
                  }
                  local_139 = *(undefined1 *)((int)ppppuVar14 + uVar20);
                  FUN_00421a40(&local_148,&local_139);
                  uVar20 = uVar20 + 1;
                } while (uVar20 < local_e0);
              }
              pbVar2 = local_144;
              pbVar7 = local_148;
              uVar20 = (int)local_144 - (int)local_148;
              if (uVar20 == local_e0) {
                FUN_00453dc0(param_3,local_148,local_144);
              }
              else {
                FUN_0043cd10(2,"HexStringToBytes Error, out = %s, output len = %d");
                FUN_00402430(local_90,(int *)&DAT_004da2dd);
                uVar9 = 0;
                local_8._0_1_ = 0x26;
                if (pbVar2 != pbVar7) {
                  do {
                    local_28 = 0;
                    iStack_24 = 0;
                    iStack_20 = 0;
                    uStack_1c = 0;
                    FUN_00496fd9((char *)&local_28,&DAT_004df938);
                    puVar15 = (undefined8 *)FUN_00403410(local_60,local_90,(int *)&local_28);
                    FUN_00404810(local_90,puVar15);
                    FUN_00402500(local_60);
                    uVar9 = uVar9 + 1;
                  } while (uVar9 < uVar20);
                }
                FUN_0043cd10(2,"output:%s");
                FUN_00402500(local_90);
              }
              FUN_00407ed0(&local_148);
              FUN_00402500(local_f0);
              local_8._0_1_ = 0x20;
              FUN_00432130(local_48);
            }
          }
        }
        else {
          puVar12 = param_4;
          if (7 < *(uint *)(param_4 + 10)) {
            puVar12 = *(ushort **)param_4;
          }
          puVar16 = &DAT_004da228;
          do {
            uVar1 = *puVar12;
            bVar17 = uVar1 < *puVar16;
            if (uVar1 != *puVar16) {
LAB_00453639:
              uVar20 = -(uint)bVar17 | 1;
              goto LAB_0045363e;
            }
            if (uVar1 == 0) break;
            uVar1 = puVar12[1];
            bVar17 = uVar1 < puVar16[1];
            if (uVar1 != puVar16[1]) goto LAB_00453639;
            puVar12 = puVar12 + 2;
            puVar16 = puVar16 + 2;
          } while (uVar1 != 0);
          uVar20 = 0;
LAB_0045363e:
          if (uVar20 == 0) {
            puVar13 = FUN_00432f60(local_170,"descCN");
            if ((puVar13 != PTR_DAT_004dcf58) &&
               (piVar4 = FUN_00432d90(local_170,"descCN"), (char)piVar4[2] == '\x04')) {
              piVar4 = FUN_00432d90(local_170,"descCN");
              pcVar6 = FUN_00432380(piVar4,(char *)local_90);
              local_8._0_1_ = 0x21;
LAB_004536ea:
              FUN_00405070(&local_144,(undefined4 *)pcVar6);
              piVar4 = FUN_004180c0((int *)local_48,&local_144);
              FUN_00406720(param_4,(undefined8 *)piVar4);
              FUN_00402610(local_48);
              FUN_00402500(local_90);
            }
          }
          else {
            puVar13 = FUN_00432f60(local_170,"descEN");
            if ((puVar13 != PTR_DAT_004dcf58) &&
               (piVar4 = FUN_00432d90(local_170,"descEN"), (char)piVar4[2] == '\x04')) {
              piVar4 = FUN_00432d90(local_170,"descEN");
              pcVar6 = FUN_00432380(piVar4,(char *)local_90);
              local_8._0_1_ = 0x22;
              goto LAB_004536ea;
            }
          }
          FUN_0043cda0(2,L"unlock signature request fail:%d reason:%s");
        }
      }
      local_8._0_1_ = 0x1e;
      FUN_00432130(local_170);
      if (0xf < local_f4) {
        FID_conflict__free(local_108[0]);
      }
      local_f4 = 0xf;
      local_f8 = 0;
      local_108[0] = (void *)((uint)local_108[0] & 0xffffff00);
      _Memory = (uint ****)local_c0[0];
    }
    if (0xf < local_ac) {
      FID_conflict__free(_Memory);
    }
    local_ac = 0xf;
    local_b0 = 0;
    local_c0[0] = (uint ***)((uint)local_c0[0] & 0xffffff00);
    if (0xf < local_124) {
      FID_conflict__free(local_138[0]);
    }
    local_124 = 0xf;
    local_128 = 0;
    local_138[0] = (void *)((uint)local_138[0] & 0xffffff00);
    if (0xf < local_94) {
      FID_conflict__free(local_a8[0]);
    }
    puVar19 = local_154;
    local_94 = 0xf;
    local_98 = 0;
    local_a8[0] = (int ***)((uint)local_a8[0] & 0xffffff00);
    if (local_154 != (uint *)0x0) {
      FUN_00449400(local_154,local_150);
      FID_conflict__free(puVar19);
    }
    if (0xf < local_c4) {
      FID_conflict__free(local_d8[0]);
    }
    local_c4 = 0xf;
    local_c8 = 0;
    local_d8[0] = (undefined4 ***)((uint)local_d8[0] & 0xffffff00);
    local_8 = (uint)local_8._1_3_ << 8;
    FUN_00432130(local_188);
  }
  if (0xf < local_10c) {
    FID_conflict__free(local_120[0]);
  }
LAB_00453ae2:
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


