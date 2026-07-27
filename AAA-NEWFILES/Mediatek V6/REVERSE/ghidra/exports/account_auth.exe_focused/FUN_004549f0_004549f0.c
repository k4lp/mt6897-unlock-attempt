// PROGRAM: account_auth.exe
// FUNCTION: FUN_004549f0 @ 004549f0
// DIRECT CALL TARGETS:
//   00454a3d -> FUN_0043e200 @ 0043e200
//   00454a47 -> FUN_00495d0f @ 00495d0f
//   00454a61 -> FUN_00445610 @ 00445610
//   00454a73 -> FUN_00427db0 @ 00427db0
//   00454a8c -> __alldiv @ 004ad0f0
//   00454a9b -> FUN_0043cda0 @ 0043cda0
//   00454abb -> FUN_0043cda0 @ 0043cda0
//   00454ad8 -> FUN_0043e200 @ 0043e200
//   00454ae2 -> FUN_00495d0f @ 00495d0f
//   00454af7 -> FUN_00445a60 @ 00445a60
//   00454b15 -> FUN_0043e200 @ 0043e200
//   00454b1f -> FUN_00495d0f @ 00495d0f
//   00454b34 -> FUN_00445a20 @ 00445a20
//   00454b5d -> FUN_0043cd10 @ 0043cd10
//   00454b6d -> FUN_00402430 @ 00402430
//   00454b97 -> FUN_00402860 @ 00402860
//   00454bb5 -> FUN_0043e200 @ 0043e200
//   00454bbf -> FUN_00495d0f @ 00495d0f
//   00454be0 -> FUN_004439b0 @ 004439b0
//   00454bf0 -> FID_conflict:_free @ 00495d46
//   00454c08 -> FUN_0043cd10 @ 0043cd10
//   00454c19 -> FUN_0043cd10 @ 0043cd10
//   00454c2a -> FUN_0043cda0 @ 0043cda0
//   00454c40 -> FID_conflict:_free @ 00495d46
//   00454c63 -> FID_conflict:_free @ 00495d46
//   00454c86 -> FID_conflict:_free @ 00495d46
//   00454ca9 -> FID_conflict:_free @ 00495d46
//   00454cc4 -> FUN_0049558e @ 0049558e


void __thiscall FUN_004549f0(void *this,void *param_1)

{
  uint *puVar1;
  int iVar2;
  void *extraout_ECX;
  undefined8 uVar3;
  uint in_stack_00000018;
  uint in_stack_ffffff5c;
  void *pvVar4;
  int local_84 [2];
  undefined8 local_7c;
  void *local_74 [5];
  uint local_60;
  void *local_5c [4];
  int local_4c;
  uint local_48;
  void *local_44 [4];
  int local_34;
  uint local_30;
  void *local_2c [4];
  int local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_004c22e8;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  uStack_7 = 0;
  local_7c = 0;
  if ((DAT_004fe390 & 1) == 0) {
    DAT_004fe390 = DAT_004fe390 | 1;
    local_8 = 1;
    uStack_7 = 0;
    FUN_0043e200();
    FUN_00495d0f(&LAB_004c5e60);
    this = extraout_ECX;
  }
  local_8 = 0;
  FUN_00445610(&DAT_004fe398,local_5c,this,(undefined4 *)&local_7c);
  local_8 = 2;
  if (local_4c != 0) {
    puVar1 = (uint *)FUN_00427db0(local_84);
    uVar3 = __alldiv(*puVar1 - (uint)local_7c,
                     (puVar1[1] - local_7c._4_4_) - (uint)(*puVar1 < (uint)local_7c),3600000000,0);
    FUN_0043cda0(0x40,L"%d hour(s) passed for unlock service token");
    if (((int)uVar3 < 0x18) && (-1 < (int)uVar3)) goto LAB_00454c7d;
    FUN_0043cda0(0x10,L"reconnect unlock server for %d hours passed");
  }
  if ((DAT_004fe390 & 1) == 0) {
    DAT_004fe390 = DAT_004fe390 | 1;
    local_8 = 3;
    FUN_0043e200();
    FUN_00495d0f(&LAB_004c5e60);
    local_8 = 2;
  }
  FUN_00445a60(&DAT_004fe398,(undefined1 *)local_44);
  if ((DAT_004fe390 & 1) == 0) {
    DAT_004fe390 = DAT_004fe390 | 1;
    local_8 = 5;
    FUN_0043e200();
    FUN_00495d0f(&LAB_004c5e60);
  }
  local_8 = 4;
  FUN_00445a20(&DAT_004fe398,(undefined1 *)local_2c);
  local_8 = 6;
  if ((local_1c == 0) || (local_34 == 0)) {
    FUN_0043cda0(4,L"account need login first");
  }
  else {
    FUN_0043cd10(0x10,"Begin login %s");
    FUN_00402430(local_74,(int *)"unlockApi");
    local_8 = 7;
    local_7c = CONCAT44(&stack0xffffff5c,(uint)local_7c);
    pvVar4 = (void *)(in_stack_ffffff5c & 0xffffff00);
    FUN_00402860(&stack0xffffff5c,(int *)&param_1,0,0xffffffff);
    if ((DAT_004fe390 & 1) == 0) {
      DAT_004fe390 = DAT_004fe390 | 1;
      local_8 = 9;
      FUN_0043e200();
      FUN_00495d0f(&LAB_004c5e60);
    }
    local_8 = 7;
    iVar2 = FUN_004439b0(&DAT_004fe398,local_44,local_2c,(byte *)local_74,pvVar4);
    if (0xf < local_60) {
      FID_conflict__free(local_74[0]);
    }
    if (iVar2 == 0) {
      FUN_0043cd10(0x10,"End login %s");
    }
    else {
      FUN_0043cd10(2,"Fail to login %s");
    }
  }
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  if (0xf < local_30) {
    FID_conflict__free(local_44[0]);
  }
  local_30 = 0xf;
  local_34 = 0;
  local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
LAB_00454c7d:
  if (0xf < local_48) {
    FID_conflict__free(local_5c[0]);
  }
  local_48 = 0xf;
  local_4c = 0;
  local_5c[0] = (void *)((uint)local_5c[0] & 0xffffff00);
  if (0xf < in_stack_00000018) {
    FID_conflict__free(param_1);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


