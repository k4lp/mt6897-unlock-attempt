// PROGRAM: account_auth.exe
// FUNCTION: FUN_00440790 @ 00440790
// REFERENCED STRINGS:
//   https://account.xiaomi.com/
//   ssecurity
//   nonce
//   passToken=
//   passToken


/* WARNING: Type propagation algorithm not settling */

void __fastcall FUN_00440790(int *param_1,void *param_2)

{
  int iVar1;
  char cVar2;
  bool bVar3;
  uint uVar4;
  undefined8 *puVar5;
  undefined *puVar6;
  int *piVar7;
  char *pcVar8;
  double *pdVar9;
  void **ppvVar10;
  byte *pbVar11;
  byte *pbVar12;
  int *piVar13;
  undefined4 *******pppppppuVar14;
  double dVar15;
  undefined4 local_11c [2];
  uint local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104 [10];
  undefined4 *******local_dc [4];
  int local_cc;
  uint local_c8;
  undefined4 local_8c [6];
  void *local_74 [4];
  undefined4 local_64;
  uint local_60;
  void *local_5c [4];
  undefined4 local_4c;
  uint local_48;
  void *local_44 [4];
  undefined4 local_34;
  uint local_30;
  void *local_2c [5];
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c0416;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  iVar1 = *param_1;
  if (((iVar1 != 0x12d) && (iVar1 != 0x12e)) && (iVar1 == 200)) {
    local_114 = local_114 & 0xfffffe00;
    local_110 = 0;
    local_10c = 0;
    local_108 = 0;
    local_8 = 1;
    FUN_00434840(local_104);
    piVar13 = param_1 + 7;
    local_60 = 0xf;
    local_64 = 0;
    local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
    local_8 = CONCAT31(local_8._1_3_,3);
    pbVar12 = (byte *)&DAT_004f8110;
    if (0xf < DAT_004f8124) {
      pbVar12 = DAT_004f8110;
    }
    uVar4 = FUN_0040ad40(piVar13,pbVar12,0,DAT_004f8120);
    if (uVar4 != 0xffffffff) {
      pbVar12 = (byte *)&DAT_004f8110;
      if (0xf < DAT_004f8124) {
        pbVar12 = DAT_004f8110;
      }
      uVar4 = FUN_0040ad40(param_1 + 7,pbVar12,0,DAT_004f8120);
      puVar5 = (undefined8 *)
               FUN_0040a870(param_1 + 7,(undefined1 *)local_2c,uVar4 + DAT_004f8120,0xffffffff);
      FUN_00404810(local_74,puVar5);
      FUN_00402500(local_2c);
      cVar2 = FUN_00434970(local_104,(int *)local_74,local_11c);
      if (cVar2 != '\0') {
        puVar6 = FUN_00432f60(local_11c,"ssecurity");
        if ((puVar6 != PTR_DAT_004dcf58) &&
           (piVar7 = FUN_00432d90(local_11c,"ssecurity"), (char)piVar7[2] == '\x04')) {
          piVar7 = FUN_00432d90(local_11c,"ssecurity");
          pcVar8 = FUN_00432380(piVar7,(char *)local_2c);
          FUN_00404810(param_2,(undefined8 *)pcVar8);
          FUN_00402500(local_2c);
        }
        puVar6 = FUN_00432f60(local_11c,"nonce");
        if (puVar6 != PTR_DAT_004dcf58) {
          pdVar9 = (double *)FUN_00432d90(local_11c,"nonce");
          dVar15 = FUN_004325a0(pdVar9);
          *(double *)((int)param_2 + 0x18) = dVar15;
        }
      }
    }
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = (void *)((uint)local_5c[0] & 0xffffff00);
    local_8 = CONCAT31(local_8._1_3_,4);
    pbVar12 = (byte *)&DAT_004f8128;
    if (0xf < DAT_004f813c) {
      pbVar12 = DAT_004f8128;
    }
    piVar7 = param_1 + 1;
    uVar4 = FUN_0040ad40(piVar7,pbVar12,0,DAT_004f8138);
    if (uVar4 != 0xffffffff) {
      pbVar12 = (byte *)&DAT_004f8128;
      if (0xf < DAT_004f813c) {
        pbVar12 = DAT_004f8128;
      }
      uVar4 = FUN_0040ad40(piVar7,pbVar12,0,DAT_004f8138);
      puVar5 = (undefined8 *)FUN_0040a870(piVar7,(undefined1 *)local_2c,uVar4,0xffffffff);
      FUN_00404810(local_5c,puVar5);
      FUN_00402500(local_2c);
    }
    while( true ) {
      pbVar12 = (byte *)&DAT_004f8128;
      if (0xf < DAT_004f813c) {
        pbVar12 = DAT_004f8128;
      }
      uVar4 = FUN_0040ad40(local_5c,pbVar12,0,DAT_004f8138);
      if (uVar4 == 0xffffffff) break;
      pbVar12 = (byte *)&DAT_004f8128;
      if (0xf < DAT_004f813c) {
        pbVar12 = DAT_004f8128;
      }
      uVar4 = FUN_0040ad40(local_5c,pbVar12,0,DAT_004f8138);
      ppvVar10 = (void **)FUN_0040a870(local_5c,(undefined1 *)local_2c,uVar4 + DAT_004f8138 + 2,
                                       0xffffffff);
      if (local_5c != ppvVar10) {
        if (0xf < local_48) {
          FID_conflict__free(local_5c[0]);
        }
        local_48 = 0xf;
        local_4c = 0;
        local_5c[0] = (void *)((uint)local_5c[0] & 0xffffff00);
        FUN_00402650(local_5c,(undefined8 *)ppvVar10);
      }
      if (0xf < local_18) {
        FID_conflict__free(local_2c[0]);
      }
      uVar4 = FUN_0040ad40(local_5c,&DAT_004da680,0,2);
      FUN_0040a870(local_5c,(undefined1 *)local_44,0,uVar4);
      local_8 = CONCAT31(local_8._1_3_,5);
      uVar4 = FUN_0040ad40(local_44,(byte *)"passToken=",0,10);
      if (uVar4 == 0xffffffff) {
LAB_00440c13:
        uVar4 = FUN_0040ad40(local_44,(byte *)"userId=",0,7);
        if (uVar4 != 0xffffffff) {
          ppvVar10 = (void **)FUN_0040a870(local_44,(undefined1 *)local_2c,uVar4 + 7,0xffffffff);
          if (local_44 != ppvVar10) {
            if (0xf < local_30) {
              FID_conflict__free(local_44[0]);
            }
            local_30 = 0xf;
            local_34 = 0;
            local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
            FUN_00402650(local_44,(undefined8 *)ppvVar10);
          }
          if (0xf < local_18) {
            FID_conflict__free(local_2c[0]);
          }
          uVar4 = FUN_0040ad40(local_44,&DAT_004de668,0,1);
          if (uVar4 != 0xffffffff) {
            puVar5 = (undefined8 *)FUN_0040a870(local_44,(undefined1 *)local_2c,0,uVar4);
            pbVar12 = (byte *)((int)param_2 + 0x20);
            FUN_00404810(pbVar12,puVar5);
            goto LAB_00440bc2;
          }
        }
        uVar4 = FUN_0040ad40(local_44,(byte *)"step1Token=",0,0xb);
        if (uVar4 != 0xffffffff) {
          ppvVar10 = (void **)FUN_0040a870(local_44,(undefined1 *)local_2c,uVar4 + 0xb,0xffffffff);
          if (local_44 != ppvVar10) {
            if (0xf < local_30) {
              FID_conflict__free(local_44[0]);
            }
            local_30 = 0xf;
            local_34 = 0;
            local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
            FUN_00402650(local_44,(undefined8 *)ppvVar10);
          }
          if (0xf < local_18) {
            FID_conflict__free(local_2c[0]);
          }
          uVar4 = FUN_0040ad40(local_44,&DAT_004de668,0,1);
          if (uVar4 != 0xffffffff) {
            puVar5 = (undefined8 *)FUN_0040a870(local_44,(undefined1 *)local_2c,0,uVar4);
            FUN_00404810((void *)((int)param_2 + 0xf8),puVar5);
            if (0xf < local_18) {
              FID_conflict__free(local_2c[0]);
            }
          }
        }
      }
      else {
        ppvVar10 = (void **)FUN_0040a870(local_44,(undefined1 *)local_2c,uVar4 + 10,0xffffffff);
        if (local_44 != ppvVar10) {
          if (0xf < local_30) {
            FID_conflict__free(local_44[0]);
          }
          local_30 = 0xf;
          local_34 = 0;
          local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
          FUN_00402650(local_44,(undefined8 *)ppvVar10);
        }
        if (0xf < local_18) {
          FID_conflict__free(local_2c[0]);
        }
        uVar4 = FUN_0040ad40(local_44,&DAT_004de668,0,1);
        if (uVar4 == 0xffffffff) goto LAB_00440c13;
        pbVar11 = FUN_0040a870(local_44,(undefined1 *)local_2c,0,uVar4);
        pbVar12 = (byte *)((int)param_2 + 0x38);
        if (pbVar12 != pbVar11) {
          if (0xf < *(uint *)((int)param_2 + 0x4c)) {
            FID_conflict__free(*(void **)pbVar12);
          }
          *(undefined4 *)((int)param_2 + 0x4c) = 0xf;
          *(undefined4 *)((int)param_2 + 0x48) = 0;
          *pbVar12 = 0;
          FUN_00402650(pbVar12,(undefined8 *)pbVar11);
        }
LAB_00440bc2:
        if (0xf < local_18) {
          FID_conflict__free(local_2c[0]);
        }
        bVar3 = FUN_00404a30(pbVar12,(byte *)"EXPIRED");
        if (bVar3) {
          pbVar12[0x10] = 0;
          pbVar12[0x11] = 0;
          pbVar12[0x12] = 0;
          pbVar12[0x13] = 0;
          if (0xf < *(uint *)(pbVar12 + 0x14)) {
            pbVar12 = *(byte **)pbVar12;
          }
          *pbVar12 = 0;
        }
      }
      local_8 = CONCAT31(local_8._1_3_,4);
      if (0xf < local_30) {
        FID_conflict__free(local_44[0]);
      }
    }
    pbVar12 = (byte *)&DAT_004f80f8;
    if (0xf < DAT_004f810c) {
      pbVar12 = DAT_004f80f8;
    }
    uVar4 = FUN_0040ad40(piVar13,pbVar12,0,DAT_004f8108);
    if (uVar4 != 0xffffffff) {
      pbVar12 = (byte *)&DAT_004f80f8;
      if (0xf < DAT_004f810c) {
        pbVar12 = DAT_004f80f8;
      }
      uVar4 = FUN_0040ad40(piVar13,pbVar12,0,DAT_004f8108);
      puVar5 = (undefined8 *)
               FUN_0040a870(piVar13,(undefined1 *)local_2c,uVar4 + DAT_004f8108,0xffffffff);
      FUN_00404810(local_74,puVar5);
      FUN_00402500(local_2c);
    }
    FUN_00402860(local_dc,(int *)local_74,0,0xffffffff);
    pppppppuVar14 = local_dc;
    if (0xf < local_c8) {
      pppppppuVar14 = local_dc[0];
    }
    cVar2 = FUN_004349b0(local_104,pppppppuVar14,local_cc + (int)pppppppuVar14,local_11c);
    if (cVar2 != '\0') {
      puVar6 = FUN_00432f60(local_11c,"code");
      if (puVar6 != PTR_DAT_004dcf58) {
        pdVar9 = (double *)FUN_00432d90(local_11c,"code");
        uVar4 = FUN_004331e0(pdVar9);
        if ((char)uVar4 != '\0') {
          pdVar9 = (double *)FUN_00432d90(local_11c,"code");
          FUN_00432490(pdVar9);
        }
      }
      puVar6 = FUN_00432f60(local_11c,"userId");
      if (puVar6 != PTR_DAT_004dcf58) {
        piVar13 = FUN_00432d90(local_11c,"userId");
        pcVar8 = FUN_00432380(piVar13,(char *)local_2c);
        FUN_00404810((void *)((int)param_2 + 0x20),(undefined8 *)pcVar8);
        FUN_00402500(local_2c);
        bVar3 = FUN_00404a30((byte *)((int)param_2 + 0x20),(byte *)"EXPIRED");
        if (bVar3) {
          FUN_00418510((undefined4 *)((int)param_2 + 0x20));
        }
      }
      puVar6 = FUN_00432f60(local_11c,"location");
      if ((puVar6 != PTR_DAT_004dcf58) &&
         (piVar13 = FUN_00432d90(local_11c,"location"), (char)piVar13[2] == '\x04')) {
        piVar13 = FUN_00432d90(local_11c,"location");
        pcVar8 = FUN_00432380(piVar13,(char *)local_2c);
        FUN_00404810((void *)((int)param_2 + 0x50),(undefined8 *)pcVar8);
        FUN_00402500(local_2c);
        puVar5 = (undefined8 *)FUN_004452a0((undefined1 *)local_2c,(int *)((int)param_2 + 0x50));
        FUN_00404810((void *)((int)param_2 + 0x50),puVar5);
        FUN_00402500(local_2c);
      }
      puVar6 = FUN_00432f60(local_11c,"captchaUrl");
      if ((puVar6 != PTR_DAT_004dcf58) &&
         (piVar13 = FUN_00432d90(local_11c,"captchaUrl"), (char)piVar13[2] == '\x04')) {
        piVar13 = FUN_00432d90(local_11c,"captchaUrl");
        pcVar8 = FUN_00432380(piVar13,(char *)local_2c);
        FUN_00404810((void *)((int)param_2 + 0x68),(undefined8 *)pcVar8);
        FUN_00402500(local_2c);
        puVar5 = (undefined8 *)FUN_004452a0((undefined1 *)local_2c,(int *)((int)param_2 + 0x68));
        FUN_00404810((void *)((int)param_2 + 0x68),puVar5);
        FUN_00402500(local_2c);
      }
      puVar6 = FUN_00432f60(local_11c,"callback");
      if ((puVar6 != PTR_DAT_004dcf58) &&
         (piVar13 = FUN_00432d90(local_11c,"callback"), (char)piVar13[2] == '\x04')) {
        piVar13 = FUN_00432d90(local_11c,"callback");
        pcVar8 = FUN_00432380(piVar13,(char *)local_2c);
        FUN_00404810((void *)((int)param_2 + 0x98),(undefined8 *)pcVar8);
        FUN_00402500(local_2c);
      }
      puVar6 = FUN_00432f60(local_11c,"_sign");
      if ((puVar6 != PTR_DAT_004dcf58) &&
         (piVar13 = FUN_00432d90(local_11c,"_sign"), (char)piVar13[2] == '\x04')) {
        piVar13 = FUN_00432d90(local_11c,"_sign");
        pcVar8 = FUN_00432380(piVar13,(char *)local_2c);
        FUN_00404810((void *)((int)param_2 + 0xb0),(undefined8 *)pcVar8);
        FUN_00402500(local_2c);
      }
      puVar6 = FUN_00432f60(local_11c,"qs");
      if ((puVar6 != PTR_DAT_004dcf58) &&
         (piVar13 = FUN_00432d90(local_11c,"qs"), (char)piVar13[2] == '\x04')) {
        piVar13 = FUN_00432d90(local_11c,"qs");
        pcVar8 = FUN_00432380(piVar13,(char *)local_2c);
        FUN_00404810((void *)((int)param_2 + 200),(undefined8 *)pcVar8);
        FUN_00402500(local_2c);
      }
      puVar6 = FUN_00432f60(local_11c,"passToken");
      if ((puVar6 != PTR_DAT_004dcf58) &&
         (piVar13 = FUN_00432d90(local_11c,"passToken"), (char)piVar13[2] == '\x04')) {
        piVar13 = FUN_00432d90(local_11c,"passToken");
        pcVar8 = FUN_00432380(piVar13,(char *)local_2c);
        FUN_00404810((void *)((int)param_2 + 0x38),(undefined8 *)pcVar8);
        FUN_00402500(local_2c);
        bVar3 = FUN_00404a30((byte *)((int)param_2 + 0x38),(byte *)"EXPIRED");
        if (bVar3) {
          FUN_00418510((undefined4 *)((int)param_2 + 0x38));
        }
      }
      puVar6 = FUN_00432f60(local_11c,"ssecurity");
      if ((puVar6 != PTR_DAT_004dcf58) &&
         (piVar13 = FUN_00432d90(local_11c,"ssecurity"), (char)piVar13[2] == '\x04')) {
        piVar13 = FUN_00432d90(local_11c,"ssecurity");
        pcVar8 = FUN_00432380(piVar13,(char *)local_2c);
        FUN_00404810(param_2,(undefined8 *)pcVar8);
        FUN_00402500(local_2c);
      }
      puVar6 = FUN_00432f60(local_11c,"nonce");
      if (puVar6 != PTR_DAT_004dcf58) {
        pdVar9 = (double *)FUN_00432d90(local_11c,"nonce");
        dVar15 = FUN_004325a0(pdVar9);
        *(double *)((int)param_2 + 0x18) = dVar15;
      }
      puVar6 = FUN_00432f60(local_11c,"notificationUrl");
      if ((puVar6 != PTR_DAT_004dcf58) &&
         (piVar13 = FUN_00432d90(local_11c,"notificationUrl"), (char)piVar13[2] == '\x04')) {
        piVar13 = FUN_00432d90(local_11c,"notificationUrl");
        pcVar8 = FUN_00432380(piVar13,(char *)local_2c);
        piVar13 = (int *)((int)param_2 + 0xe0);
        FUN_00404810(piVar13,(undefined8 *)pcVar8);
        FUN_00402500(local_2c);
        if (*(int *)((int)param_2 + 0xf0) != 0) {
          FUN_00402430(local_2c,(int *)"https://account.xiaomi.com/");
          local_8 = CONCAT31(local_8._1_3_,6);
          puVar5 = (undefined8 *)FUN_0044c360((undefined1 *)local_8c,(int *)local_2c,piVar13);
          FUN_00404810(piVar13,puVar5);
          FUN_00402500(local_8c);
          FUN_00402500(local_2c);
        }
      }
    }
    if (0xf < local_48) {
      FID_conflict__free(local_5c[0]);
    }
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = (void *)((uint)local_5c[0] & 0xffffff00);
    if (0xf < local_60) {
      FID_conflict__free(local_74[0]);
    }
    local_60 = 0xf;
    local_64 = 0;
    local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
    FUN_0040e4f0(local_104);
    local_8 = 0xffffffff;
    FUN_00432130(local_11c);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


