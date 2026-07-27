// PROGRAM: LoginPro.exe
// FUNCTION: FUN_00437df0 @ 00437df0
// REFERENCED STRINGS:
//   unlock.update.miui.com/sts
//   //account.xiaomi.com/pass/serviceLogin
//   //logout.account.xiaomi.com/pass/logout


void __thiscall FUN_00437df0(void *this,undefined4 param_1,byte *param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined *puVar4;
  undefined1 *puVar5;
  byte *pbVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar7;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  bool bVar8;
  undefined4 *puVar9;
  undefined1 auStack_5c [7];
  char local_55;
  void *local_54;
  undefined4 local_50;
  undefined4 local_4c [6];
  undefined4 local_34 [6];
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_004b98b9;
  local_14 = ExceptionList;
  local_1c = DAT_004e54c0 ^ (uint)auStack_5c;
  ExceptionList = &local_14;
  local_50 = 0;
  uVar2 = *(uint *)(param_2 + 0x10);
  pbVar6 = param_2;
  if (0xf < *(uint *)(param_2 + 0x14)) {
    pbVar6 = *(byte **)param_2;
  }
  uVar1 = 0xb;
  if (uVar2 < 0xb) {
    uVar1 = uVar2;
  }
  local_54 = this;
  uVar1 = FUN_00404480(pbVar6,(byte *)"about:blank",uVar1);
  bVar8 = false;
  if (uVar1 == 0) {
    if (uVar2 < 0xb) {
      uVar2 = 0xffffffff;
    }
    else {
      uVar2 = (uint)(uVar2 != 0xb);
    }
    bVar8 = uVar2 == 0;
  }
  if (bVar8) goto LAB_00437fc7;
  iVar3 = FUN_00413a70(param_2,(int *)"unlock.update.miui.com/sts",extraout_ECX,0x1a);
  uVar7 = extraout_ECX_00;
  if (iVar3 != -1) {
    if ((param_3 & 0x1000000) != 0) {
      FUN_00427e30(0x40,L"ignore monitor for forward or backup");
      goto LAB_00437fc7;
    }
    puVar9 = local_34;
    puVar4 = FUN_004299f0();
    puVar5 = FUN_0042b4e0(puVar4,(undefined1 *)puVar9);
    local_c = 0;
    bVar8 = false;
    local_50 = 1;
    if (*(int *)(puVar5 + 0x10) == 0) {
      puVar9 = local_4c;
      puVar4 = FUN_004299f0();
      puVar5 = FUN_0042b4a0(puVar4,(undefined1 *)puVar9);
      bVar8 = true;
      if ((*(int *)(puVar5 + 0x10) != 0) ||
         (local_55 = '\x01', *(char *)((int)local_54 + 0x30) != '\0')) goto LAB_00437f19;
    }
    else {
LAB_00437f19:
      local_55 = '\0';
    }
    if (bVar8) {
      FUN_00402990(local_4c);
    }
    local_c = 0xffffffff;
    FUN_00402990(local_34);
    this = local_54;
    if (local_55 == '\0') {
      FUN_00427e30(0x40,L"account already ");
      uVar7 = extraout_ECX_02;
      this = local_54;
    }
    else {
      (**(code **)(**(int **)((int)local_54 + 4) + 0x10))();
      uVar7 = extraout_ECX_01;
    }
  }
  iVar3 = FUN_00413a70(param_2,(int *)"//logout.account.xiaomi.com/pass/logout",uVar7,0x27);
  uVar7 = extraout_ECX_03;
  if ((((iVar3 != -1) ||
       (iVar3 = FUN_00413a70(param_2,(int *)"//logout.account.xiaomi.com/pass/logout",
                             extraout_ECX_03,0x27), uVar7 = extraout_ECX_04, iVar3 != -1)) &&
      (param_3 == 0)) && (*(char *)((int)this + 0x30) == '\0')) {
    (**(code **)(**(int **)((int)this + 4) + 0x18))();
    uVar7 = extraout_ECX_05;
  }
  iVar3 = FUN_00413a70(param_2,(int *)"//account.xiaomi.com/pass/serviceLogin",uVar7,0x26);
  *(bool *)(*(int *)((int)this + 0x28) + 0x70) = iVar3 == -1;
LAB_00437fc7:
  ExceptionList = local_14;
  FUN_004906e9(local_1c ^ (uint)auStack_5c);
  return;
}


