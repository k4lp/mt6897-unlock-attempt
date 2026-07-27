// PROGRAM: account_auth.exe
// FUNCTION: FUN_004508f0 @ 004508f0
// DIRECT CALL TARGETS:
//   00450967 -> FUN_00402b40 @ 00402b40
//   0045098c -> FUN_00402b40 @ 00402b40
//   004509b8 -> FUN_00402860 @ 00402860
//   004509de -> FUN_00402860 @ 00402860
//   004509f4 -> FUN_00453b00 @ 00453b00
//   00450a02 -> FID_conflict:_free @ 00495d46
//   00450a28 -> FID_conflict:_free @ 00495d46
//   00450a4e -> FID_conflict:_free @ 00495d46
//   00450a75 -> FID_conflict:_free @ 00495d46
//   00450a99 -> FUN_00402b40 @ 00402b40
//   00450aa5 -> FUN_0042e700 @ 0042e700
//   00450ad3 -> FUN_00402860 @ 00402860
//   00450af6 -> FUN_00402860 @ 00402860
//   00450b0c -> FUN_00453b00 @ 00453b00
//   00450b1a -> FID_conflict:_free @ 00495d46
//   00450b40 -> FID_conflict:_free @ 00495d46
//   00450b66 -> FID_conflict:_free @ 00495d46
//   00450b8d -> FID_conflict:_free @ 00495d46
//   00450bb1 -> FUN_00402b40 @ 00402b40
//   00450bcc -> FUN_00453f90 @ 00453f90
//   00450be1 -> FID_conflict:_free @ 00495d46
//   00450c17 -> FUN_00402b40 @ 00402b40
//   00450c43 -> FUN_00402860 @ 00402860
//   00450c6c -> FUN_00402860 @ 00402860
//   00450c82 -> FUN_00453b00 @ 00453b00
//   00450c90 -> FID_conflict:_free @ 00495d46
//   00450cb6 -> FID_conflict:_free @ 00495d46
//   00450ce0 -> FID_conflict:_free @ 00495d46
//   00450cf1 -> FUN_00448900 @ 00448900
//   00450d18 -> FUN_00449400 @ 00449400
//   00450d1e -> FID_conflict:_free @ 00495d46
//   00450d7c -> FUN_00449400 @ 00449400
//   00450d84 -> FID_conflict:_free @ 00495d46
//   00450d8f -> FUN_00450640 @ 00450640
//   00450db2 -> FID_conflict:_free @ 00495d46
//   00450ddb -> FID_conflict:_free @ 00495d46
//   00450e0a -> FUN_00449400 @ 00449400
//   00450e10 -> FID_conflict:_free @ 00495d46
//   00450e3d -> FUN_00418410 @ 00418410
//   00450e80 -> FUN_00448ff0 @ 00448ff0
//   00450e8d -> FUN_004540c0 @ 004540c0
//   00450ea9 -> FUN_00432130 @ 00432130
//   00450ebd -> FID_conflict:_free @ 00495d46
//   00450ee9 -> FID_conflict:_free @ 00495d46
//   00450f12 -> FID_conflict:_free @ 00495d46
//   00450f49 -> FUN_00449400 @ 00449400
//   00450f4f -> FID_conflict:_free @ 00495d46
//   00450f68 -> FUN_00432d90 @ 00432d90
//   00450f6f -> FUN_00432490 @ 00432490
//   00450f82 -> FUN_0043cda0 @ 0043cda0
//   00450fb5 -> exception @ 0049729e
//   00450fca -> FUN_0049fee2 @ 0049fee2
//   00450fe9 -> FUN_00433a50 @ 00433a50
//   00450ffe -> FUN_00433ad0 @ 00433ad0
//   0045104b -> FUN_00432d90 @ 00432d90
//   00451066 -> FUN_00432d90 @ 00432d90
//   00451071 -> FUN_00432380 @ 00432380
//   00451084 -> FID_conflict:_free @ 00495d46
//   004510a0 -> FUN_00402650 @ 00402650
//   004510ae -> FID_conflict:_free @ 00495d46
//   004510c2 -> FUN_00432130 @ 00432130
//   004510d6 -> FID_conflict:_free @ 00495d46
//   004510fe -> FID_conflict:_free @ 00495d46
//   00451123 -> FID_conflict:_free @ 00495d46
//   0045113d -> FUN_0043cda0 @ 0043cda0
//   00451154 -> FUN_00432130 @ 00432130
//   00451168 -> FID_conflict:_free @ 00495d46
//   00451194 -> FID_conflict:_free @ 00495d46
//   004511bd -> FID_conflict:_free @ 00495d46
//   004511e6 -> FUN_004490a0 @ 004490a0
//   00451200 -> FUN_0049558e @ 0049558e


void __fastcall FUN_004508f0(char *param_1)

{
  undefined4 *puVar1;
  uint *puVar2;
  bool bVar3;
  int *piVar4;
  uint **ppuVar5;
  uint ****ppppuVar6;
  int iVar7;
  double *pdVar8;
  uint uVar9;
  undefined4 *puVar10;
  char *pcVar11;
  char *this;
  uint *puVar12;
  int *local_ec [2];
  uint local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  char *local_d0;
  uint *local_cc;
  uint *local_c8;
  uint *local_c4;
  uint *local_c0;
  void *local_bc [4];
  undefined4 local_ac;
  uint local_a8;
  void *local_a4 [4];
  undefined4 local_94;
  uint local_90;
  void *local_8c [4];
  undefined4 local_7c;
  uint local_78;
  void *local_74 [4];
  undefined4 local_64;
  uint local_60;
  uint ***local_5c [4];
  int local_4c;
  uint local_48;
  void *local_44 [3];
  undefined **local_38;
  undefined4 local_34;
  uint local_30;
  void *local_2c [3];
  uint *local_20;
  uint *local_1c;
  undefined4 *local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  puStack_c = &LAB_004c1b4e;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_cc = (uint *)0x0;
  local_c8 = (uint *)0x0;
  local_c4 = (uint *)0x0;
  local_8 = 0;
  local_18 = (undefined4 *)0xf;
  local_1c = (uint *)0x0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  local_d0 = param_1;
  FUN_00402b40(local_2c,(int *)"miui_unlocktool_client",0x16);
  local_8._0_1_ = 1;
  local_30 = 0xf;
  local_34 = 0;
  local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
  FUN_00402b40(local_44,(int *)&DAT_004de5a4,3);
  local_8._0_1_ = 2;
  local_78 = 0xf;
  local_7c = 0;
  local_8c[0] = (void *)((uint)local_8c[0] & 0xffffff00);
  FUN_00402860(local_8c,(int *)local_44,0,0xffffffff);
  local_8._0_1_ = 3;
  local_60 = 0xf;
  local_64 = 0;
  local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
  FUN_00402860(local_74,(int *)local_2c,0,0xffffffff);
  local_8 = CONCAT31(local_8._1_3_,4);
  FUN_00453b00(&local_cc,local_8c);
  if (0xf < local_60) {
    FID_conflict__free(local_74[0]);
  }
  local_60 = 0xf;
  local_64 = 0;
  local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
  if (0xf < local_78) {
    FID_conflict__free(local_8c[0]);
  }
  local_78 = 0xf;
  local_7c = 0;
  local_8c[0] = (void *)((uint)local_8c[0] & 0xffffff00);
  if (0xf < local_30) {
    FID_conflict__free(local_44[0]);
  }
  local_8 = local_8 & 0xffffff00;
  local_30 = 0xf;
  local_34 = 0;
  local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  local_30 = 0xf;
  local_34 = 0;
  local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
  FUN_00402b40(local_44,(int *)&DAT_004df4d0,1);
  local_8._0_1_ = 5;
  piVar4 = (int *)FUN_0042e700((undefined1 *)local_2c);
  local_8._0_1_ = 6;
  local_78 = 0xf;
  local_7c = 0;
  local_8c[0] = (void *)((uint)local_8c[0] & 0xffffff00);
  FUN_00402860(local_8c,(int *)local_44,0,0xffffffff);
  local_8._0_1_ = 7;
  local_60 = 0xf;
  local_64 = 0;
  local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
  FUN_00402860(local_74,piVar4,0,0xffffffff);
  local_8 = CONCAT31(local_8._1_3_,8);
  FUN_00453b00(&local_cc,local_8c);
  if (0xf < local_60) {
    FID_conflict__free(local_74[0]);
  }
  local_60 = 0xf;
  local_64 = 0;
  local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
  if (0xf < local_78) {
    FID_conflict__free(local_8c[0]);
  }
  local_78 = 0xf;
  local_7c = 0;
  local_8c[0] = (void *)((uint)local_8c[0] & 0xffffff00);
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  local_8 = local_8 & 0xffffff00;
  local_18 = (undefined4 *)0xf;
  local_1c = (uint *)0x0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  if (0xf < local_30) {
    FID_conflict__free(local_44[0]);
  }
  local_30 = 0xf;
  local_34 = 0;
  local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
  FUN_00402b40(local_44,(int *)"/api/v2/nonce",0xd);
  local_8._0_1_ = 9;
  FUN_00453f90(local_a4,local_44,(int *)&local_cc);
  local_8._0_1_ = 0xb;
  if (0xf < local_30) {
    FID_conflict__free(local_44[0]);
  }
  local_30 = 0xf;
  local_34 = 0;
  local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
  local_18 = (undefined4 *)0xf;
  local_1c = (uint *)0x0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  FUN_00402b40(local_2c,(int *)&DAT_004df598,4);
  local_8._0_1_ = 0xc;
  local_78 = 0xf;
  local_7c = 0;
  local_8c[0] = (void *)((uint)local_8c[0] & 0xffffff00);
  FUN_00402860(local_8c,(int *)local_2c,0,0xffffffff);
  local_8._0_1_ = 0xd;
  local_60 = 0xf;
  local_64 = 0;
  local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
  FUN_00402860(local_74,(int *)local_a4,0,0xffffffff);
  local_8 = CONCAT31(local_8._1_3_,0xe);
  FUN_00453b00(&local_cc,local_8c);
  if (0xf < local_60) {
    FID_conflict__free(local_74[0]);
  }
  local_60 = 0xf;
  local_64 = 0;
  local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
  if (0xf < local_78) {
    FID_conflict__free(local_8c[0]);
  }
  local_8 = CONCAT31(local_8._1_3_,0xb);
  local_78 = 0xf;
  local_7c = 0;
  local_8c[0] = (void *)((uint)local_8c[0] & 0xffffff00);
  if ((undefined4 *)0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  ppuVar5 = (uint **)FUN_00448900(&local_20,(int *)&local_cc);
  puVar2 = local_cc;
  if (&local_cc != ppuVar5) {
    if (local_cc != (uint *)0x0) {
      FUN_00449400(local_cc,local_c8);
      FID_conflict__free(puVar2);
    }
    local_c8 = ppuVar5[1];
    local_cc = *ppuVar5;
    local_c4 = ppuVar5[2];
    *ppuVar5 = (uint *)0x0;
    ppuVar5[1] = (uint *)0x0;
    ppuVar5[2] = (uint *)0x0;
  }
  puVar12 = local_c8;
  puVar2 = local_cc;
  local_8._0_1_ = 0xb;
  local_c0 = local_c8;
  if (local_20 != (uint *)0x0) {
    FUN_00449400(local_20,local_1c);
    FID_conflict__free(local_20);
  }
  FUN_00450640(local_5c);
  local_8._0_1_ = 0x10;
  if (local_4c == 0) {
    if (0xf < local_48) {
      FID_conflict__free(local_5c[0]);
    }
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = (uint ***)((uint)local_5c[0] & 0xffffff00);
    if (0xf < local_90) {
      FID_conflict__free(local_a4[0]);
    }
    local_90 = 0xf;
    local_94 = 0;
    local_a4[0] = (void *)((uint)local_a4[0] & 0xffffff00);
    if (puVar2 != (uint *)0x0) {
      FUN_00449400(puVar2,puVar12);
      FID_conflict__free(puVar2);
    }
    goto LAB_004511ed;
  }
  ppppuVar6 = local_5c;
  if (0xf < local_48) {
    ppppuVar6 = (uint ****)local_5c[0];
  }
  puVar12 = (uint *)&DAT_004dd6bc;
  FUN_00418410((undefined1 *)local_bc,0x4dd6bc);
  local_e4 = local_e4 & 0xfffffe00;
  local_e0 = 0;
  local_dc = 0;
  local_d8 = 0;
  local_8 = CONCAT31(local_8._1_3_,0x13);
  FUN_00448ff0(&stack0xfffffef8,(int *)&local_cc);
  iVar7 = FUN_004540c0((int *)local_bc,local_ec,puVar12,(uint *)ppppuVar6);
  if (iVar7 == 0) {
    pdVar8 = (double *)FUN_00432d90(local_ec,"code");
    uVar9 = FUN_00432490(pdVar8);
    if (uVar9 != 0) {
      FUN_0043cda0(2,L"without nonce for code:%d");
      goto LAB_00450e9f;
    }
    puVar10 = (undefined4 *)PTR_DAT_004dcf58;
    this = param_1;
    if ((char)local_e4 != '\0') {
      if ((char)local_e4 != '\a') {
        local_d0 = "in Json::Value::operator[](char const*)const: requires objectValue";
        std::exception::exception((exception *)&local_38,&local_d0);
        local_38 = std::runtime_error::vftable;
                    /* WARNING: Subroutine does not return */
        FUN_0049fee2((int *)&local_38,&DAT_004f3220);
      }
      local_1c = (uint *)0x4de674;
      local_18 = (undefined4 *)0x0;
      puVar10 = FUN_00433a50(local_ec[0],&local_1c);
      puVar1 = (undefined4 *)*local_ec[0];
      if ((puVar10 == puVar1) ||
         (bVar3 = FUN_00433ad0(&local_1c,puVar10 + 4), local_18 = puVar10, bVar3)) {
        local_18 = puVar1;
      }
      puVar10 = (undefined4 *)PTR_DAT_004dcf58;
      this = local_d0;
      if (local_18 != puVar1) {
        puVar10 = local_18 + 6;
      }
    }
    if ((puVar10 == (undefined4 *)PTR_DAT_004dcf58) ||
       (piVar4 = FUN_00432d90(local_ec,"nonce"), (char)piVar4[2] != '\x04')) {
      FUN_0043cda0(2,L"invalid nonce field (MUST stringValue type)");
      local_8._0_1_ = 0x11;
      FUN_00432130(local_ec);
      if (0xf < local_a8) {
        FID_conflict__free(local_bc[0]);
      }
      local_a8 = 0xf;
      local_ac = 0;
      local_bc[0] = (void *)((uint)local_bc[0] & 0xffffff00);
      if (0xf < local_48) {
        FID_conflict__free(local_5c[0]);
      }
      local_48 = 0xf;
      local_4c = 0;
      local_5c[0] = (uint ***)((uint)local_5c[0] & 0xffffff00);
      if (0xf < local_90) {
        FID_conflict__free(local_a4[0]);
      }
      local_90 = 0xf;
      local_94 = 0;
      local_a4[0] = (void *)((uint)local_a4[0] & 0xffffff00);
      FUN_004490a0(&local_cc);
      goto LAB_004511ed;
    }
    piVar4 = FUN_00432d90(local_ec,"nonce");
    pcVar11 = FUN_00432380(piVar4,(char *)local_44);
    if (this != pcVar11) {
      if (0xf < *(uint *)(this + 0x14)) {
        FID_conflict__free(*(void **)this);
      }
      this[0x14] = '\x0f';
      this[0x15] = '\0';
      this[0x16] = '\0';
      this[0x17] = '\0';
      this[0x10] = '\0';
      this[0x11] = '\0';
      this[0x12] = '\0';
      this[0x13] = '\0';
      *this = '\0';
      FUN_00402650(this,(undefined8 *)pcVar11);
    }
    if (0xf < local_30) {
      FID_conflict__free(local_44[0]);
    }
    local_8._0_1_ = 0x11;
    FUN_00432130(local_ec);
    if (0xf < local_a8) {
      FID_conflict__free(local_bc[0]);
    }
    local_a8 = 0xf;
    local_ac = 0;
    local_bc[0] = (void *)((uint)local_bc[0] & 0xffffff00);
    if (0xf < local_48) {
      FID_conflict__free(local_5c[0]);
    }
    local_48 = 0xf;
    local_4c = 0;
    local_5c[0] = (uint ***)((uint)local_5c[0] & 0xffffff00);
    if (0xf < local_90) {
      FID_conflict__free(local_a4[0]);
    }
  }
  else {
LAB_00450e9f:
    local_8._0_1_ = 0x11;
    FUN_00432130(local_ec);
    if (0xf < local_a8) {
      FID_conflict__free(local_bc[0]);
    }
    local_bc[0] = (void *)((uint)local_bc[0] & 0xffffff00);
    local_ac = 0;
    local_a8 = 0xf;
    if (0xf < local_48) {
      FID_conflict__free(local_5c[0]);
    }
    local_5c[0] = (uint ***)((uint)local_5c[0] & 0xffffff00);
    local_4c = 0;
    local_48 = 0xf;
    if (0xf < local_90) {
      FID_conflict__free(local_a4[0]);
    }
  }
  local_94 = 0;
  local_90 = 0xf;
  local_a4[0] = (void *)((uint)local_a4[0] & 0xffffff00);
  if (puVar2 != (uint *)0x0) {
    FUN_00449400(puVar2,local_c0);
    FID_conflict__free(puVar2);
  }
LAB_004511ed:
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


