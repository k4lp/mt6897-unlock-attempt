// PROGRAM: account_auth.exe
// FUNCTION: FUN_0043f140 @ 0043f140
// REFERENCED STRINGS:
//   https://account.xiaomi.com/pass/serviceLogin


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_0043f140(char *param_1)

{
  double dVar1;
  byte bVar2;
  uint uVar3;
  char cVar4;
  undefined4 *puVar5;
  void *pvVar6;
  undefined8 *puVar7;
  void **ppvVar8;
  uint uVar9;
  double *pdVar10;
  int *piVar11;
  undefined *puVar12;
  char *pcVar13;
  undefined4 *******pppppppuVar14;
  byte *pbVar15;
  char *pcVar16;
  byte *pbVar17;
  bool bVar18;
  float10 fVar19;
  uint in_stack_fffffe04;
  uint in_stack_fffffe20;
  char *pcVar20;
  char *local_1b0;
  undefined1 *local_1ac;
  char *local_1a8;
  undefined4 local_1a4 [10];
  undefined4 ******local_17c [4];
  int local_16c;
  uint local_168;
  undefined4 local_128;
  undefined1 local_124;
  undefined4 local_114;
  undefined4 local_110;
  undefined1 local_10c [16];
  undefined4 local_fc;
  undefined4 local_f8;
  void *local_f4 [4];
  undefined4 local_e4;
  uint local_e0;
  void *local_dc [4];
  undefined4 local_cc;
  uint local_c8;
  void *local_c4 [4];
  undefined4 local_b4;
  uint local_b0;
  undefined1 local_ac [16];
  undefined4 local_9c;
  undefined4 local_98;
  int local_94 [2];
  void *local_8c [3];
  undefined **local_80;
  undefined4 local_7c;
  uint local_78;
  void *local_74 [3];
  undefined **local_68;
  undefined8 local_64;
  void *local_5c [5];
  uint local_48;
  void *local_44 [4];
  void *local_34;
  void *local_30;
  int *local_2c [2];
  uint local_24;
  undefined4 local_20;
  undefined4 local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c024e;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_b0 = 0xf;
  local_b4 = 0;
  local_c4[0] = (void *)((uint)local_c4[0] & 0xffffff00);
  local_98 = 0xf;
  local_9c = 0;
  local_ac[0] = 0;
  local_8 = 1;
  local_94[0] = 0;
  local_94[1] = 0;
  local_1b0 = param_1;
  local_94[0] = FUN_0040b6e0();
  local_128 = 0;
  local_110 = 0xf;
  local_114 = 0;
  local_124 = 0;
  local_f8 = 0xf;
  local_fc = 0;
  local_10c[0] = 0;
  pcVar20 = "&_json=true&passive=true&hidden=false";
  local_8._0_1_ = 3;
  local_8._1_3_ = 0;
  puVar5 = (undefined4 *)(in_stack_fffffe20 & 0xffffff00);
  FUN_00402b40(&stack0xfffffe20,(int *)&DAT_004da2dd,0);
  puVar5 = (undefined4 *)FUN_0044c240(local_5c,puVar5);
  local_8._0_1_ = 4;
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (int *)((uint)local_2c[0] & 0xffffff00);
  FUN_00402b40(local_2c,(int *)"?sid=",5);
  local_8._0_1_ = 5;
  pvVar6 = FUN_004371e0(local_f4,(int *)"https://account.xiaomi.com/pass/serviceLogin",local_2c);
  local_8._0_1_ = 6;
  puVar7 = FUN_00446840(local_dc,pvVar6,(undefined4 *)param_1);
  local_8._0_1_ = 7;
  pvVar6 = FUN_00417e30(local_74,puVar7,puVar5);
  local_8 = CONCAT31(local_8._1_3_,8);
  ppvVar8 = FUN_00417de0(local_8c,pvVar6,(int *)pcVar20);
  if (local_c4 != ppvVar8) {
    if (0xf < local_b0) {
      FID_conflict__free(local_c4[0]);
    }
    local_b0 = 0xf;
    local_b4 = 0;
    local_c4[0] = (void *)((uint)local_c4[0] & 0xffffff00);
    FUN_00402650(local_c4,(undefined8 *)ppvVar8);
  }
  if (0xf < local_78) {
    FID_conflict__free(local_8c[0]);
  }
  local_78 = 0xf;
  local_7c = 0;
  local_8c[0] = (void *)((uint)local_8c[0] & 0xffffff00);
  if (0xf < local_64._4_4_) {
    FID_conflict__free(local_74[0]);
  }
  local_64 = 3.18299368644791e-313;
  local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
  if (0xf < local_c8) {
    FID_conflict__free(local_dc[0]);
  }
  local_c8 = 0xf;
  local_cc = 0;
  local_dc[0] = (void *)((uint)local_dc[0] & 0xffffff00);
  if (0xf < local_e0) {
    FID_conflict__free(local_f4[0]);
  }
  local_e0 = 0xf;
  local_e4 = 0;
  local_f4[0] = (void *)((uint)local_f4[0] & 0xffffff00);
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  local_8._0_1_ = 3;
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (int *)((uint)local_2c[0] & 0xffffff00);
  if (0xf < local_48) {
    FID_conflict__free(local_5c[0]);
  }
  local_1a8 = &stack0xfffffe04;
  in_stack_fffffe04 = in_stack_fffffe04 & 0xffffff00;
  FUN_00402860(&stack0xfffffe04,(int *)local_c4,0,0xffffffff);
  local_8._0_1_ = 9;
  FUN_00402860(&stack0xfffffe1c,(int *)local_ac,0,0xffffffff);
  local_8._0_1_ = 10;
  FUN_0040b940(&stack0xfffffe34,local_94);
  local_8._0_1_ = 3;
  local_1ac = (undefined1 *)0x989680;
  local_1a8 = (char *)0x0;
  cVar4 = FUN_0043ea80((uint *)&local_1ac,(int)&local_128,in_stack_fffffe04);
  if (cVar4 == '\0') goto LAB_0043fa56;
  local_30 = (void *)0xf;
  local_34 = (void *)0x0;
  local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
  local_8 = CONCAT31(local_8._1_3_,0xb);
  pbVar17 = (byte *)&DAT_004f80f8;
  if (0xf < DAT_004f810c) {
    pbVar17 = DAT_004f80f8;
  }
  uVar9 = FUN_0040ad40(local_10c,pbVar17,0,DAT_004f8108);
  if (uVar9 != 0xffffffff) {
    pbVar17 = (byte *)&DAT_004f80f8;
    if (0xf < DAT_004f810c) {
      pbVar17 = DAT_004f80f8;
    }
    uVar9 = FUN_0040ad40(local_10c,pbVar17,0,DAT_004f8108);
    ppvVar8 = (void **)FUN_0040a870(local_10c,(undefined1 *)local_5c,uVar9 + DAT_004f8108,0xffffffff
                                   );
    if (local_44 != ppvVar8) {
      if ((void *)0xf < local_30) {
        FID_conflict__free(local_44[0]);
      }
      local_30 = (void *)0xf;
      local_34 = (void *)0x0;
      local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
      if (ppvVar8[5] < (void *)0x10) {
        if ((int)ppvVar8[4] + 1U != 0) {
          FUN_004955a0((undefined8 *)local_44,(undefined8 *)ppvVar8,(int)ppvVar8[4] + 1U);
        }
      }
      else {
        local_44[0] = *ppvVar8;
        *ppvVar8 = (void *)0x0;
      }
      local_34 = ppvVar8[4];
      local_30 = ppvVar8[5];
      ppvVar8[5] = (void *)0xf;
      ppvVar8[4] = (void *)0x0;
      *(undefined1 *)ppvVar8 = 0;
    }
    if (0xf < local_48) {
      FID_conflict__free(local_5c[0]);
    }
  }
  FUN_00434840(local_1a4);
  local_24 = local_24 & 0xfffffe00;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_8 = CONCAT31(local_8._1_3_,0xe);
  FUN_00402860(local_17c,(int *)local_44,0,0xffffffff);
  pppppppuVar14 = local_17c;
  if (0xf < local_168) {
    pppppppuVar14 = (undefined4 *******)local_17c[0];
  }
  cVar4 = FUN_004349b0(local_1a4,pppppppuVar14,local_16c + (int)pppppppuVar14,local_2c);
  piVar11 = local_2c[0];
  pcVar20 = PTR_DAT_004dcf58;
  if (cVar4 != '\0') {
    pcVar13 = pcVar20;
    if ((char)local_24 != '\0') {
      if ((char)local_24 != '\a') {
        local_1b0 = "in Json::Value::operator[](char const*)const: requires objectValue";
        std::exception::exception((exception *)&local_68,&local_1b0);
        local_68 = std::runtime_error::vftable;
                    /* WARNING: Subroutine does not return */
        FUN_0049fee2((int *)&local_68,&DAT_004f3220);
      }
      local_1ac = &DAT_004de55c;
      local_1a8 = (char *)0x0;
      local_1a8 = (char *)FUN_00433a50(local_2c[0],&local_1ac);
      pcVar16 = (char *)*piVar11;
      if (local_1a8 == pcVar16) {
LAB_0043f6cc:
        local_1a8 = pcVar16;
      }
      else {
        pbVar17 = *(byte **)(local_1a8 + 0x10);
        pbVar15 = &DAT_004de55c;
        do {
          bVar2 = *pbVar15;
          bVar18 = bVar2 < *pbVar17;
          if (bVar2 != *pbVar17) {
LAB_0043f6b8:
            uVar9 = -(uint)bVar18 | 1;
            goto LAB_0043f6bd;
          }
          if (bVar2 == 0) break;
          bVar2 = pbVar15[1];
          bVar18 = bVar2 < pbVar17[1];
          if (bVar2 != pbVar17[1]) goto LAB_0043f6b8;
          pbVar15 = pbVar15 + 2;
          pbVar17 = pbVar17 + 2;
        } while (bVar2 != 0);
        uVar9 = 0;
LAB_0043f6bd:
        if ((int)uVar9 < 0) goto LAB_0043f6cc;
      }
      if (local_1a8 != pcVar16) {
        pcVar13 = local_1a8 + 0x18;
      }
    }
    if (pcVar13 != pcVar20) {
      pdVar10 = (double *)FUN_00432d90(local_2c,"code");
      cVar4 = *(char *)(pdVar10 + 1);
      pcVar20 = PTR_DAT_004dcf58;
      if (cVar4 == '\x01') {
        uVar3 = *(uint *)pdVar10;
        uVar9 = *(uint *)((int)pdVar10 + 4);
        if ((-2 < (int)uVar9) &&
           (((uVar9 < 0x80000000 || (0x7fffffff < uVar3)) && ((int)uVar9 < 1)))) {
          if (-1 < (int)uVar9) goto joined_r0x0043f78d;
LAB_0043f78f:
          pdVar10 = (double *)FUN_00432d90(local_2c,"code");
          FUN_00432490(pdVar10);
          pcVar20 = PTR_DAT_004dcf58;
        }
      }
      else if (cVar4 == '\x02') {
        if (*(int *)((int)pdVar10 + 4) == 0) {
          uVar3 = *(uint *)pdVar10;
joined_r0x0043f78d:
          if (uVar3 < 0x80000000) goto LAB_0043f78f;
        }
      }
      else if (((cVar4 == '\x03') && (dVar1 = *pdVar10, _DAT_004dfed0 <= dVar1)) &&
              (dVar1 <= DAT_004dfeb0)) {
        fVar19 = FUN_0049dca0(dVar1,(double *)&local_64);
        local_64 = (double)fVar19;
        pcVar20 = PTR_DAT_004dcf58;
        if (local_64 == _DAT_004dfe80) goto LAB_0043f78f;
      }
    }
    piVar11 = local_2c[0];
    pcVar13 = pcVar20;
    if ((char)local_24 != '\0') {
      if ((char)local_24 != '\a') {
        local_1a8 = "in Json::Value::operator[](char const*)const: requires objectValue";
        std::exception::exception((exception *)&local_80,&local_1a8);
        local_80 = std::runtime_error::vftable;
                    /* WARNING: Subroutine does not return */
        FUN_0049fee2((int *)&local_80,&DAT_004f3220);
      }
      local_64 = 2.52223476595831e-317;
      local_1a8 = (char *)FUN_00433a50(local_2c[0],(undefined4 *)&local_64);
      pcVar16 = (char *)*piVar11;
      if (local_1a8 == pcVar16) {
LAB_0043f845:
        local_1a8 = pcVar16;
      }
      else {
        pbVar17 = *(byte **)(local_1a8 + 0x10);
        pbVar15 = &DAT_004de5a4;
        do {
          bVar2 = *pbVar15;
          bVar18 = bVar2 < *pbVar17;
          if (bVar2 != *pbVar17) {
LAB_0043f831:
            uVar9 = -(uint)bVar18 | 1;
            goto LAB_0043f836;
          }
          if (bVar2 == 0) break;
          bVar2 = pbVar15[1];
          bVar18 = bVar2 < pbVar17[1];
          if (bVar2 != pbVar17[1]) goto LAB_0043f831;
          pbVar15 = pbVar15 + 2;
          pbVar17 = pbVar17 + 2;
        } while (bVar2 != 0);
        uVar9 = 0;
LAB_0043f836:
        if ((int)uVar9 < 0) goto LAB_0043f845;
      }
      if (local_1a8 != pcVar16) {
        pcVar13 = local_1a8 + 0x18;
      }
    }
    pcVar16 = local_1b0;
    if ((pcVar13 != pcVar20) &&
       (piVar11 = FUN_00432d90(local_2c,"sid"), pcVar16 = local_1b0, (char)piVar11[2] == '\x04')) {
      piVar11 = FUN_00432d90(local_2c,"sid");
      pcVar20 = FUN_00432380(piVar11,(char *)local_5c);
      pcVar16 = local_1b0;
      if (local_1b0 != pcVar20) {
        if (0xf < *(uint *)(local_1b0 + 0x14)) {
          FID_conflict__free(*(void **)local_1b0);
        }
        pcVar16[0x14] = '\x0f';
        pcVar16[0x15] = '\0';
        pcVar16[0x16] = '\0';
        pcVar16[0x17] = '\0';
        pcVar16[0x10] = '\0';
        pcVar16[0x11] = '\0';
        pcVar16[0x12] = '\0';
        pcVar16[0x13] = '\0';
        *pcVar16 = '\0';
        if (*(uint *)(pcVar20 + 0x14) < 0x10) {
          if (*(int *)(pcVar20 + 0x10) + 1U != 0) {
            FUN_004955a0((undefined8 *)pcVar16,(undefined8 *)pcVar20,*(int *)(pcVar20 + 0x10) + 1U);
          }
        }
        else {
          *(undefined4 *)pcVar16 = *(undefined4 *)pcVar20;
          pcVar20[0] = '\0';
          pcVar20[1] = '\0';
          pcVar20[2] = '\0';
          pcVar20[3] = '\0';
        }
        *(undefined4 *)(pcVar16 + 0x10) = *(undefined4 *)(pcVar20 + 0x10);
        *(undefined4 *)(pcVar16 + 0x14) = *(undefined4 *)(pcVar20 + 0x14);
        pcVar20[0x14] = '\x0f';
        pcVar20[0x15] = '\0';
        pcVar20[0x16] = '\0';
        pcVar20[0x17] = '\0';
        pcVar20[0x10] = '\0';
        pcVar20[0x11] = '\0';
        pcVar20[0x12] = '\0';
        pcVar20[0x13] = '\0';
        *pcVar20 = '\0';
      }
      if (0xf < local_48) {
        FID_conflict__free(local_5c[0]);
      }
    }
    puVar12 = FUN_00432f60(local_2c,"_sign");
    if ((puVar12 != PTR_DAT_004dcf58) &&
       (piVar11 = FUN_00432d90(local_2c,"_sign"), (char)piVar11[2] == '\x04')) {
      piVar11 = FUN_00432d90(local_2c,"_sign");
      pcVar13 = FUN_00432380(piVar11,(char *)local_5c);
      pcVar20 = pcVar16 + 0x18;
      if (pcVar20 != pcVar13) {
        if (0xf < *(uint *)(pcVar16 + 0x2c)) {
          FID_conflict__free(*(void **)pcVar20);
        }
        pcVar16[0x2c] = '\x0f';
        pcVar16[0x2d] = '\0';
        pcVar16[0x2e] = '\0';
        pcVar16[0x2f] = '\0';
        pcVar16[0x28] = '\0';
        pcVar16[0x29] = '\0';
        pcVar16[0x2a] = '\0';
        pcVar16[0x2b] = '\0';
        *pcVar20 = '\0';
        FUN_00402650(pcVar20,(undefined8 *)pcVar13);
      }
      if (0xf < local_48) {
        FID_conflict__free(local_5c[0]);
      }
    }
    puVar12 = FUN_00432f60(local_2c,"qs");
    if ((puVar12 != PTR_DAT_004dcf58) &&
       (piVar11 = FUN_00432d90(local_2c,"qs"), (char)piVar11[2] == '\x04')) {
      piVar11 = FUN_00432d90(local_2c,"qs");
      pcVar20 = FUN_00432380(piVar11,(char *)local_5c);
      pcVar13 = pcVar16 + 0x30;
      if (pcVar13 != pcVar20) {
        if (0xf < *(uint *)(pcVar16 + 0x44)) {
          FID_conflict__free(*(void **)pcVar13);
        }
        pcVar16[0x44] = '\x0f';
        pcVar16[0x45] = '\0';
        pcVar16[0x46] = '\0';
        pcVar16[0x47] = '\0';
        pcVar16[0x40] = '\0';
        pcVar16[0x41] = '\0';
        pcVar16[0x42] = '\0';
        pcVar16[0x43] = '\0';
        *pcVar13 = '\0';
        FUN_00402650(pcVar13,(undefined8 *)pcVar20);
      }
      if (0xf < local_48) {
        FID_conflict__free(local_5c[0]);
      }
    }
  }
  local_8._0_1_ = 0xc;
  FUN_00432130(local_2c);
  FUN_0040e4f0(local_1a4);
  if ((void *)0xf < local_30) {
    FID_conflict__free(local_44[0]);
  }
LAB_0043fa56:
  FUN_0043fb10((int)&local_128);
  FUN_0043ef20(local_c4);
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


