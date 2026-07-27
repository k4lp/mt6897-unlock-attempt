// PROGRAM: account_auth.exe
// FUNCTION: FUN_00445a60 @ 00445a60
// DIRECT CALL TARGETS:
//   00445a8a -> FUN_00402860 @ 00402860


undefined1 * __thiscall FUN_00445a60(void *this,undefined1 *param_1)

{
  *(undefined4 *)(param_1 + 0x14) = 0xf;
  *(undefined4 *)(param_1 + 0x10) = 0;
  *param_1 = 0;
  FUN_00402860(param_1,(int *)((int)this + 0x20),0,0xffffffff);
  return param_1;
}


