// PROGRAM: account_auth.exe
// FUNCTION: FUN_0044d080 @ 0044d080
// DIRECT CALL TARGETS:
//   0044d0d2 -> FUN_0044cec0 @ 0044cec0
//   0044d0e0 -> FUN_0044cf50 @ 0044cf50
//   0044d124 -> FUN_00402770 @ 00402770
//   0044d12a -> FID_conflict:_free @ 00497a1f
//   0044d147 -> FUN_0049558e @ 0049558e


void __fastcall FUN_0044d080(undefined1 *param_1,int param_2,int param_3)

{
  int iVar1;
  int *_Memory;
  uint uVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined1 local_d8 [192];
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c16e2;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_8 = 0;
  FUN_0044cec0((int)local_d8);
  _Memory = (int *)FUN_0044cf50(local_d8,param_2,extraout_ECX,param_3);
  *(undefined4 *)(param_1 + 0x14) = 0xf;
  *(undefined4 *)(param_1 + 0x10) = 0;
  *param_1 = 0;
  local_8 = 0;
  if ((char)*_Memory == '\0') {
    uVar2 = 0;
  }
  else {
    piVar3 = _Memory;
    do {
      iVar1 = *piVar3;
      piVar3 = (int *)((int)piVar3 + 1);
    } while ((char)iVar1 != '\0');
    uVar2 = (int)piVar3 - ((int)_Memory + 1);
  }
  FUN_00402770(param_1,_Memory,uVar2);
  FID_conflict__free(_Memory);
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


