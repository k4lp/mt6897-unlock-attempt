// PROGRAM: account_auth.exe
// FUNCTION: FUN_0042e700 @ 0042e700
// DIRECT CALL TARGETS:
//   0042e75a -> FUN_0042e620 @ 0042e620
//   0042e76e -> FUN_00402a90 @ 00402a90


undefined1 * __fastcall FUN_0042e700(undefined1 *param_1)

{
  int iVar1;
  undefined8 uVar2;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004ba689;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *(undefined4 *)(param_1 + 0x14) = 0xf;
  *(undefined4 *)(param_1 + 0x10) = 0;
  *param_1 = 0;
  local_8 = 0;
  iVar1 = 0x10;
  do {
    uVar2 = FUN_0042e620();
    FUN_00402a90(param_1,1,(char)uVar2 + 0x61);
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  ExceptionList = local_10;
  return param_1;
}


