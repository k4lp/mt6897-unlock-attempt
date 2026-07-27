// PROGRAM: account_auth.exe
// FUNCTION: FUN_004123e0 @ 004123e0
// DIRECT CALL TARGETS:
//   00412407 -> FUN_00402860 @ 00402860


undefined1 * __thiscall FUN_004123e0(void *this,undefined1 *param_1)

{
  *(undefined4 *)(param_1 + 0x14) = 0xf;
  *(undefined4 *)(param_1 + 0x10) = 0;
  *param_1 = 0;
  FUN_00402860(param_1,this,0,0xffffffff);
  return param_1;
}


