// PROGRAM: account_auth.exe
// FUNCTION: FUN_0044ca90 @ 0044ca90
// DIRECT CALL TARGETS:
//   0044cab5 -> _malloc @ 00496120
//   0044cacf -> FUN_0049a840 @ 0049a840
//   0044cad7 -> Ordinal_260 @ EXTERNAL:00000187
//   0044cae6 -> FID_conflict:_free @ 004960e8
//   0044cb18 -> FUN_00447a90 @ 00447a90


undefined4 __fastcall FUN_0044ca90(int param_1,size_t param_2,undefined4 *param_3,int *param_4)

{
  uint *_Memory;
  int iVar1;
  
  if (((param_1 == 0) || (param_2 == 0)) || (param_3 == (undefined4 *)0x0)) {
    return 10;
  }
  _Memory = _malloc(param_2);
  if (_Memory == (uint *)0x0) {
    return 0xd;
  }
  FUN_0049a840(_Memory,0,param_2);
  iVar1 = Ordinal_260(_Memory,param_1,param_2);
  if (iVar1 == -1) {
    FID_conflict__free(_Memory);
    return 10;
  }
  *param_3 = _Memory;
  if (param_4 != (int *)0x0) {
    if ((int)param_2 < 4) {
      FUN_00447a90();
    }
    iVar1 = 0;
    if ((*(char *)(param_1 + -1 + param_2) == '=') &&
       (iVar1 = 1, *(char *)(param_1 + -2 + param_2) == '=')) {
      iVar1 = 2;
    }
    *param_4 = ((int)(param_2 * 3 + ((int)(param_2 * 3) >> 0x1f & 3U)) >> 2) - iVar1;
  }
  return 0;
}


