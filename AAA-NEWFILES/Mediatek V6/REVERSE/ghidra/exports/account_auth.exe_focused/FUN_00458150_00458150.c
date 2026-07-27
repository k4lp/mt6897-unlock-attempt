// PROGRAM: account_auth.exe
// FUNCTION: FUN_00458150 @ 00458150
// DIRECT CALL TARGETS:
//   00458175 -> FUN_00496fd9 @ 00496fd9


void __fastcall FUN_00458150(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_3;
  iVar2 = 0;
  if (0 < param_3) {
    do {
      FUN_00496fd9((char *)&param_3,&DAT_004def20);
      *(undefined2 *)(param_2 + iVar2 * 2) = (undefined2)param_3;
      iVar2 = iVar2 + 1;
    } while (iVar2 < iVar1);
  }
  return;
}


