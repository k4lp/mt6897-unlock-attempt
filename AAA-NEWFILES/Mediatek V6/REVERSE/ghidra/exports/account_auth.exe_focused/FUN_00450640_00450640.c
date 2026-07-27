// PROGRAM: account_auth.exe
// FUNCTION: FUN_00450640 @ 00450640
// DIRECT CALL TARGETS:
//   0045068a -> FUN_0043e200 @ 0043e200
//   00450694 -> FUN_00495d0f @ 00495d0f
//   004506ac -> FUN_00445aa0 @ 00445aa0
//   004506d6 -> FUN_00402860 @ 00402860
//   004506dd -> FUN_00443560 @ 00443560
//   004506ee -> FID_conflict:_free @ 00495d46
//   00450709 -> FUN_0049558e @ 0049558e


void __fastcall FUN_00450640(void *param_1)

{
  uint in_stack_ffffffac;
  byte *pbVar1;
  void *local_2c [5];
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c1a36;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  if ((DAT_004fe390 & 1) == 0) {
    DAT_004fe390 = DAT_004fe390 | 1;
    local_8 = 0;
    FUN_0043e200();
    FUN_00495d0f(&LAB_004c5e60);
  }
  local_8 = 0xffffffff;
  FUN_00445aa0(&DAT_004fe398,(undefined1 *)local_2c);
  local_8 = 1;
  pbVar1 = (byte *)(in_stack_ffffffac & 0xffffff00);
  FUN_00402860(&stack0xffffffac,(int *)local_2c,0,0xffffffff);
  FUN_00443560(param_1,pbVar1);
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


