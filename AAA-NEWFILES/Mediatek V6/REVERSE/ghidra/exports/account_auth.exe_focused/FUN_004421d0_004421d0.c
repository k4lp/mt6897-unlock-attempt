// PROGRAM: account_auth.exe
// FUNCTION: FUN_004421d0 @ 004421d0
// DIRECT CALL TARGETS:
//   00442216 -> FUN_00442250 @ 00442250
//   00442226 -> FID_conflict:_free @ 00495d46
//   00442241 -> FUN_0049558e @ 0049558e


void __fastcall FUN_004421d0(void *param_1)

{
  void *local_2c [4];
  undefined4 local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004bd918;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  local_8 = 0;
  FUN_00442250(param_1,(int *)local_2c);
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


