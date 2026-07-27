// PROGRAM: account_auth.exe
// FUNCTION: FUN_00451210 @ 00451210
// REFERENCED STRINGS:
//   nonce
//   without nonce for code:%d
//   clientId
//   /api/v2/flash/userStatus


void __fastcall FUN_00451210(char *param_1,char *param_2,uint *param_3)

{
  uint *puVar1;
  int iVar2;
  uint *puVar3;
  int *piVar4;
  LPCWSTR pWVar5;
  char *pcVar6;
  undefined4 *puVar7;
  uint uVar8;
  uint ****ppppuVar9;
  double *pdVar10;
  uint uVar11;
  undefined *puVar12;
  void *this;
  uint ****_Memory;
  uint in_stack_fffffe90;
  void *pvVar13;
  undefined4 local_148 [2];
  uint local_140;
  uint *local_13c;
  uint *local_138;
  uint *local_134;
  undefined4 local_130 [2];
  uint local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  char *local_118;
  uint *local_114;
  undefined4 *local_110;
  undefined4 local_10c;
  undefined8 *local_108 [2];
  uint local_100;
  uint *local_fc;
  uint *local_f8;
  uint *local_f4;
  void *local_f0 [4];
  int local_e0;
  uint local_dc;
  void *local_d8 [4];
  undefined4 local_c8;
  uint local_c4;
  void *local_c0 [4];
  undefined4 local_b0;
  uint local_ac;
  undefined4 ***local_a8 [4];
  undefined4 local_98;
  uint local_94;
  uint ***local_90 [4];
  int local_80;
  uint local_7c;
  void *local_78 [4];
  undefined4 local_68;
  undefined4 local_64;
  undefined1 local_60 [16];
  undefined4 local_50;
  undefined4 local_4c;
  void *local_48 [5];
  uint local_34;
  void *local_30 [4];
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = -1;
  puStack_c = &LAB_004c1c89;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_114 = param_3;
  pvVar13 = (void *)(in_stack_fffffe90 & 0xffffff00);
  local_118 = param_2;
  FUN_00402b40(&stack0xfffffe90,(int *)&DAT_004de87c,2);
  iVar2 = FUN_004549f0(this,pvVar13);
  if (iVar2 == 0) {
    local_dc = 0xf;
    local_f0[0] = (void *)((uint)local_f0[0] & 0xffffff00);
    local_e0 = iVar2;
    local_8 = iVar2;
    puVar3 = (uint *)FUN_004508f0((char *)local_f0);
    if (puVar3 == (uint *)0x0) {
      local_140 = local_140 & 0xfffffe00;
      local_8._0_1_ = 2;
      puVar1 = (uint *)(param_1 + 0x10);
      local_100 = CONCAT31(local_100._1_3_,4);
      local_100 = local_100 | 0x100;
      if (0xf < *(uint *)(param_1 + 0x14)) {
        param_1 = *(char **)param_1;
      }
      local_13c = puVar3;
      local_138 = puVar3;
      local_134 = puVar3;
      local_fc = puVar3;
      local_f8 = puVar3;
      local_f4 = puVar3;
      local_108[0] = FUN_00431d60(param_1,*puVar1);
      local_8._0_1_ = 3;
      piVar4 = FUN_00432d90(local_148,"pcId");
      local_8._0_1_ = 2;
      FUN_004321b0(piVar4,local_108);
      FUN_00432130(local_108);
      pWVar5 = (LPCWSTR)FUN_0043c7b0((undefined8 *)local_48);
      local_8._0_1_ = 4;
      pcVar6 = FUN_00454cd0((undefined1 *)local_30,pWVar5);
      local_8._0_1_ = 5;
      puVar3 = (uint *)(pcVar6 + 0x10);
      local_100 = CONCAT31(local_100._1_3_,4);
      local_100 = local_100 | 0x100;
      local_fc = (uint *)0x0;
      local_f8 = (uint *)0x0;
      local_f4 = (uint *)0x0;
      if (0xf < *(uint *)(pcVar6 + 0x14)) {
        pcVar6 = *(char **)pcVar6;
      }
      local_108[0] = FUN_00431d60(pcVar6,*puVar3);
      local_8._0_1_ = 6;
      piVar4 = FUN_00432d90(local_148,"clientVersion");
      local_8 = CONCAT31(local_8._1_3_,5);
      FUN_004321b0(piVar4,local_108);
      FUN_00432130(local_108);
      if (0xf < local_1c) {
        FID_conflict__free(local_30[0]);
      }
      local_8._0_1_ = 2;
      local_1c = 0xf;
      local_20 = 0;
      local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
      if (7 < local_34) {
        FID_conflict__free(local_48[0]);
      }
      local_100 = CONCAT31(local_100._1_3_,4);
      local_100 = local_100 | 0x100;
      local_fc = (uint *)0x0;
      pcVar6 = (char *)&DAT_004f81b8;
      if (0xf < DAT_004f81cc) {
        pcVar6 = DAT_004f81b8;
      }
      local_f8 = (uint *)0x0;
      local_f4 = (uint *)0x0;
      local_108[0] = FUN_00431d60(pcVar6,DAT_004f81c8);
      local_8._0_1_ = 7;
      piVar4 = FUN_00432d90(local_148,"clientId");
      local_8._0_1_ = 2;
      FUN_004321b0(piVar4,local_108);
      FUN_00432130(local_108);
      local_94 = 0xf;
      local_98 = 0;
      local_a8[0] = (undefined4 ***)((uint)local_a8[0] & 0xffffff00);
      local_8._0_1_ = 8;
      puVar7 = (undefined4 *)FUN_00433470(local_148,(undefined1 *)local_48);
      local_8 = CONCAT31(local_8._1_3_,9);
      local_110 = puVar7;
      if (0xf < (uint)puVar7[5]) {
        local_110 = (undefined4 *)*puVar7;
      }
      local_10c = puVar7[4];
      FUN_00421750((int *)&local_110,local_a8);
      if (0xf < local_34) {
        FID_conflict__free(local_48[0]);
      }
      local_fc = (uint *)0x0;
      local_f8 = (uint *)0x0;
      local_f4 = (uint *)0x0;
      local_8._0_1_ = 10;
      FUN_00402430(local_48,(int *)"miui_unlocktool_client");
      local_8._0_1_ = 0xb;
      FUN_00402430(local_30,(int *)&DAT_004de5a4);
      local_8._0_1_ = 0xc;
      local_64 = 0xf;
      local_68 = 0;
      local_78[0]._0_1_ = 0;
      FUN_00402860(local_78,(int *)local_30,0,0xffffffff);
      local_8._0_1_ = 0xd;
      local_4c = 0xf;
      local_50 = 0;
      local_60[0] = 0;
      FUN_00402860(local_60,(int *)local_48,0,0xffffffff);
      local_8 = CONCAT31(local_8._1_3_,0xe);
      FUN_00453b00(&local_fc,local_78);
      FUN_0040a160(local_78);
      if (0xf < local_1c) {
        FID_conflict__free(local_30[0]);
      }
      local_8._0_1_ = 10;
      local_1c = 0xf;
      local_20 = 0;
      local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
      if (0xf < local_34) {
        FID_conflict__free(local_48[0]);
      }
      FUN_00402430(local_48,(int *)&DAT_004de7b8);
      local_8._0_1_ = 0xf;
      local_64 = 0xf;
      local_68 = 0;
      local_78[0]._0_1_ = 0;
      FUN_00402860(local_78,(int *)local_48,0,0xffffffff);
      local_8._0_1_ = 0x10;
      local_4c = 0xf;
      local_50 = 0;
      local_60[0] = 0;
      FUN_00402860(local_60,(int *)local_a8,0,0xffffffff);
      local_8._0_1_ = 0x11;
      FUN_00453b00(&local_fc,local_78);
      FUN_0040a160(local_78);
      local_8._0_1_ = 10;
      if (0xf < local_34) {
        FID_conflict__free(local_48[0]);
      }
      FUN_00402430(local_48,(int *)"nonce");
      local_8._0_1_ = 0x12;
      local_64 = 0xf;
      local_68 = 0;
      local_78[0]._0_1_ = 0;
      FUN_00402860(local_78,(int *)local_48,0,0xffffffff);
      local_8._0_1_ = 0x13;
      local_4c = 0xf;
      local_50 = 0;
      local_60[0] = 0;
      FUN_00402860(local_60,(int *)local_f0,0,0xffffffff);
      local_8._0_1_ = 0x14;
      FUN_00453b00(&local_fc,local_78);
      FUN_0040a160(local_78);
      local_8._0_1_ = 10;
      if (0xf < local_34) {
        FID_conflict__free(local_48[0]);
      }
      FUN_00402430(local_30,(int *)"/api/v2/flash/userStatus");
      local_8._0_1_ = 0x15;
      FUN_00450720(local_d8,local_30,(int *)&local_fc);
      local_8._0_1_ = 0x17;
      if (0xf < local_1c) {
        FID_conflict__free(local_30[0]);
      }
      local_1c = 0xf;
      local_20 = 0;
      local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
      FUN_00402430(local_48,(int *)&DAT_004df598);
      local_8._0_1_ = 0x18;
      local_64 = 0xf;
      local_68 = 0;
      local_78[0]._0_1_ = 0;
      FUN_00402860(local_78,(int *)local_48,0,0xffffffff);
      local_8._0_1_ = 0x19;
      local_4c = 0xf;
      local_50 = 0;
      local_60[0] = 0;
      FUN_00402860(local_60,(int *)local_d8,0,0xffffffff);
      local_8._0_1_ = 0x1a;
      FUN_00453b00(&local_fc,local_78);
      FUN_0040a160(local_78);
      local_8._0_1_ = 0x17;
      if (0xf < local_34) {
        FID_conflict__free(local_48[0]);
      }
      FUN_00450640(local_90);
      uVar11 = local_7c;
      _Memory = (uint ****)local_90[0];
      local_8._0_1_ = 0x1b;
      ppppuVar9 = local_90;
      if (0xf < local_7c) {
        ppppuVar9 = (uint ****)local_90[0];
      }
      uVar8 = FUN_00403510((byte *)ppppuVar9,&DAT_004da2dd,0);
      if (uVar8 != 0 || local_80 != 0) {
        ppppuVar9 = local_90;
        if (0xf < uVar11) {
          ppppuVar9 = _Memory;
        }
        puVar3 = (uint *)&DAT_004dd6bc;
        FUN_00418410((undefined1 *)local_c0,0x4dd6bc);
        local_128 = local_128 & 0xfffffe00;
        local_124 = 0;
        local_120 = 0;
        local_11c = 0;
        local_8._0_1_ = 0x1e;
        FUN_00448ff0(&stack0xfffffe9c,(int *)&local_fc);
        iVar2 = FUN_004540c0((int *)local_c0,local_130,puVar3,(uint *)ppppuVar9);
        if (iVar2 == 0) {
          pdVar10 = (double *)FUN_00432d90(local_130,"code");
          uVar11 = FUN_00432490(pdVar10);
          if (uVar11 == 0) {
            puVar12 = FUN_00432f60(local_130,"data");
            if ((puVar12 == PTR_DAT_004dcf58) ||
               (piVar4 = FUN_00432d90(local_130,"data"), (char)piVar4[2] != '\a')) {
              FUN_0043cda0(2,L"invalid data field (MUST objectValue type)");
            }
            else {
              piVar4 = FUN_00432d90(local_130,"data");
              FUN_00431fc0(local_30,piVar4);
              local_8 = CONCAT31(local_8._1_3_,0x1f);
              puVar12 = FUN_00432f60(local_30,"certifiedUser");
              if ((puVar12 == PTR_DAT_004dcf58) ||
                 (piVar4 = FUN_00432d90(local_30,"certifiedUser"), (char)piVar4[2] != '\x05')) {
                FUN_0043cda0(2,L"invalid certifiedUser field (MUST booleanValue type)");
                local_8._0_1_ = 0x1e;
                FUN_00432130(local_30);
              }
              else {
                pdVar10 = (double *)FUN_00432d90(local_30,"certifiedUser");
                uVar11 = FUN_00432820(pdVar10);
                pcVar6 = local_118;
                *local_118 = (char)uVar11;
                puVar12 = FUN_00432f60(local_30,"bindStatus");
                if ((puVar12 == PTR_DAT_004dcf58) ||
                   (piVar4 = FUN_00432d90(local_30,"bindStatus"), (char)piVar4[2] != '\x01')) {
                  FUN_0043cda0(2,L"invalid binded field (MUST intValue type)");
                }
                pdVar10 = (double *)FUN_00432d90(local_30,"bindStatus");
                uVar8 = FUN_00432490(pdVar10);
                local_8._0_1_ = 0x1e;
                uVar11 = 5;
                if (*pcVar6 != '\0') {
                  uVar11 = uVar8;
                }
                *local_114 = uVar11;
                FUN_00432130(local_30);
              }
            }
          }
          else {
            FUN_0043cda0(2,L"without nonce for code:%d");
          }
        }
        local_8._0_1_ = 0x1c;
        FUN_00432130(local_130);
        if (0xf < local_ac) {
          FID_conflict__free(local_c0[0]);
        }
        local_ac = 0xf;
        local_b0 = 0;
        local_c0[0] = (void *)((uint)local_c0[0] & 0xffffff00);
        uVar11 = local_7c;
        _Memory = (uint ****)local_90[0];
      }
      if (0xf < uVar11) {
        FID_conflict__free(_Memory);
      }
      local_7c = 0xf;
      local_80 = 0;
      local_90[0] = (uint ***)((uint)local_90[0] & 0xffffff00);
      if (0xf < local_c4) {
        FID_conflict__free(local_d8[0]);
      }
      puVar3 = local_fc;
      local_c4 = 0xf;
      local_c8 = 0;
      local_d8[0] = (void *)((uint)local_d8[0] & 0xffffff00);
      if (local_fc != (uint *)0x0) {
        FUN_00449400(local_fc,local_f8);
        FID_conflict__free(puVar3);
      }
      if (0xf < local_94) {
        FID_conflict__free(local_a8[0]);
      }
      local_94 = 0xf;
      local_98 = 0;
      local_a8[0] = (undefined4 ***)((uint)local_a8[0] & 0xffffff00);
      local_8 = (uint)local_8._1_3_ << 8;
      FUN_00432130(local_148);
    }
    if (0xf < local_dc) {
      FID_conflict__free(local_f0[0]);
    }
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


