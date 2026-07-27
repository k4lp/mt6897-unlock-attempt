// PROGRAM: LoginPro.exe
// FUNCTION: FUN_00437ff0 @ 00437ff0
// REFERENCED STRINGS:
//   //logout.account.xiaomi.com/pass/logout
//   //logout.account.xiaomi.com/logout
//   account.xiaomi.com


void __thiscall FUN_00437ff0(void *this,undefined4 param_1,byte *param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined *puVar4;
  int *piVar5;
  int ****ppppiVar6;
  int iVar7;
  byte *pbVar8;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int extraout_ECX_01;
  bool bVar9;
  undefined1 auStack_12c [3];
  char local_129;
  undefined **local_128;
  uint *puStack_124;
  undefined1 local_120;
  int *local_11c [2];
  void *local_114;
  undefined4 local_110 [6];
  int ***local_f8 [5];
  uint local_e4;
  undefined8 local_e0 [3];
  undefined **local_c8;
  uint local_c4 [3];
  undefined1 local_b8 [12];
  undefined1 local_ac [12];
  undefined1 local_a0 [84];
  undefined4 local_4c;
  undefined4 local_28;
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_004b9974;
  local_14 = ExceptionList;
  local_1c = DAT_004e54c0 ^ (uint)auStack_12c;
  ExceptionList = &local_14;
  uVar2 = *(uint *)(param_2 + 0x10);
  pbVar8 = param_2;
  if (0xf < *(uint *)(param_2 + 0x14)) {
    pbVar8 = *(byte **)param_2;
  }
  uVar1 = 0xb;
  if (uVar2 < 0xb) {
    uVar1 = uVar2;
  }
  local_114 = this;
  uVar1 = FUN_00404480(pbVar8,(byte *)"about:blank",uVar1);
  bVar9 = false;
  if (uVar1 == 0) {
    if (uVar2 < 0xb) {
      uVar2 = 0xffffffff;
    }
    else {
      uVar2 = (uint)(uVar2 != 0xb);
    }
    bVar9 = uVar2 == 0;
  }
  if (bVar9) goto LAB_00438430;
  FUN_00427da0(0x10,"[%d]End: %s");
  if (param_3 == 0x191) {
    local_11c[0] = *(int **)((int)this + 4);
  }
  else {
    iVar3 = FUN_00413a70(param_2,(int *)"//logout.account.xiaomi.com/pass/logout",extraout_ECX,0x27)
    ;
    if (iVar3 == -1) {
      iVar3 = FUN_00413a70(param_2,(int *)"//logout.account.xiaomi.com/logout",extraout_ECX_00,0x22)
      ;
      local_129 = '\0';
      if (iVar3 != -1) goto LAB_004380e0;
    }
    else {
LAB_004380e0:
      local_129 = '\x01';
    }
    FUN_00427da0(0x40,"++end %s ");
    if (local_129 != '\0') {
      iVar3 = *(int *)((int)this + 0x2c);
      FUN_0042c1b0(*(int **)(*(int *)(iVar3 + 0xc) + 4));
      *(int *)(*(int *)(iVar3 + 0xc) + 4) = *(int *)(iVar3 + 0xc);
      *(undefined4 *)*(undefined4 *)(iVar3 + 0xc) = *(undefined4 *)(iVar3 + 0xc);
      *(int *)(*(int *)(iVar3 + 0xc) + 8) = *(int *)(iVar3 + 0xc);
      *(undefined4 *)(iVar3 + 0x10) = 0;
      FUN_00427e30(0x10,L"account logout success");
      puVar4 = FUN_004299f0();
      FUN_0042a230(puVar4);
      (**(code **)(**(int **)((int)this + 4) + 0x1c))();
      goto LAB_00438430;
    }
    FUN_004b25c0(local_11c);
    local_c = 0;
    if (local_11c[0] != (int *)0x0) {
      local_c8 = CefStructBase<CefCookieTraits>::vftable;
      FUN_00491b40(local_c4,0,0x9c);
      local_28 = 0;
      local_c._0_1_ = 1;
      FUN_00403840(local_110,(int *)L"deviceId");
      puStack_124 = local_c4;
      local_128 = CefStringBase<CefStringTraitsUTF16>::vftable;
      local_120 = 0;
      local_c._0_1_ = 3;
      FUN_00403090(&local_128,local_110);
      FUN_00403230(&local_128);
      local_c._0_1_ = 1;
      FUN_004032f0(local_110);
      piVar5 = (int *)FUN_0043de50(local_e0);
      local_c._0_1_ = 4;
      if (0xf < (uint)piVar5[5]) {
        piVar5 = (int *)*piVar5;
      }
      FUN_00402920(local_110,piVar5);
      puStack_124 = (uint *)local_b8;
      local_128 = CefStringBase<CefStringTraitsUTF16>::vftable;
      local_120 = 0;
      local_c._0_1_ = 6;
      FUN_00438f90(&local_128,local_110);
      FUN_00403230(&local_128);
      FUN_00402990(local_110);
      local_c._0_1_ = 1;
      FUN_00402990((undefined4 *)local_e0);
      FUN_00403840(local_110,(int *)L"account.xiaomi.com");
      puStack_124 = (uint *)local_ac;
      local_128 = CefStringBase<CefStringTraitsUTF16>::vftable;
      local_120 = 0;
      local_c._0_1_ = 8;
      FUN_00403090(&local_128,local_110);
      FUN_00403230(&local_128);
      FUN_004032f0(local_110);
      puStack_124 = (uint *)local_a0;
      local_128 = CefStringBase<CefStringTraitsUTF16>::vftable;
      local_120 = 0;
      local_c._0_1_ = 9;
      FUN_00438ec0(&local_128,"/");
      local_c._0_1_ = 1;
      FUN_00403230(&local_128);
      local_4c = 0;
      FUN_00403840(local_f8,(int *)L"http://");
      local_c._0_1_ = 10;
      FUN_004127b0(local_f8,(int *)L"account.xiaomi.com");
      local_128 = (undefined **)&LAB_004397f6;
      ppppiVar6 = local_f8;
      if (7 < local_e4) {
        ppppiVar6 = (int ****)local_f8[0];
      }
      puStack_124 = (uint *)0x0;
      iVar7 = FUN_00438df0(local_110,(int *)ppppiVar6);
      local_c._0_1_ = 0xb;
      iVar3 = extraout_ECX_01;
      FUN_004390a0((undefined4 *)&stack0xfffffec0,local_11c[0],CONCAT44(puStack_124,local_128),0,
                   iVar7,(int)&local_c8);
      bVar9 = FUN_004405d0(6,iVar3);
      local_c = CONCAT31(local_c._1_3_,10);
      FUN_00403230(local_110);
      if (!bVar9) {
        FUN_00427da0(2,"set cookie deviceId err");
      }
      FUN_00427da0(0x40,"visist %s cookies");
      piVar5 = local_11c[0];
      iVar3 = *(int *)((int)local_114 + 0x2c);
      if (iVar3 != 0) {
        (*(code *)**(undefined4 **)(iVar3 + 4 + *(int *)(*(int *)(iVar3 + 4) + 4)))();
      }
      (**(code **)(*piVar5 + 4))();
      FUN_004032f0(local_f8);
      FUN_00439010(&local_c8);
    }
    local_c = 0xffffffff;
    if (local_11c[0] == (int *)0x0) goto LAB_00438430;
    local_11c[0] = (int *)((int)local_11c[0] + *(int *)(local_11c[0][1] + 4) + 4);
  }
  (**(code **)(*local_11c[0] + 4))();
LAB_00438430:
  ExceptionList = local_14;
  FUN_004906e9(local_1c ^ (uint)auStack_12c);
  return;
}


