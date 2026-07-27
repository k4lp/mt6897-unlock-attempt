// PROGRAM: account_auth.exe
// FUNCTION: FUN_00456cc0 @ 00456cc0
// DIRECT CALL TARGETS:
//   00456d47 -> FUN_00402a90 @ 00402a90


int * __fastcall FUN_00456cc0(int *param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c2539;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  param_1[5] = 0xf;
  param_1[4] = 0;
  *(undefined1 *)param_1 = 0;
  local_8 = 0;
  if ((uint)param_1[4] < 0x20) {
    FUN_00402a90(param_1,0x20 - param_1[4],0);
  }
  else {
    param_1[4] = 0x20;
    if ((uint)param_1[5] < 0x10) {
      *(undefined1 *)(param_1 + 8) = 0;
    }
    else {
      *(undefined1 *)(*param_1 + 0x20) = 0;
    }
  }
  iVar2 = 0;
  iVar3 = 0;
  do {
    bVar1 = *(byte *)(iVar3 + param_2);
    piVar4 = param_1;
    if (0xf < (uint)param_1[5]) {
      piVar4 = (int *)*param_1;
    }
    *(char *)((int)piVar4 + iVar2) = "0123456789abcdef"[(int)(uint)bVar1 >> 4];
    piVar4 = param_1;
    if (0xf < (uint)param_1[5]) {
      piVar4 = (int *)*param_1;
    }
    iVar3 = iVar3 + 1;
    *(char *)((int)piVar4 + iVar2 + 1) = "0123456789abcdef"[bVar1 & 0xf];
    iVar2 = iVar2 + 2;
  } while (iVar3 < 0x10);
  ExceptionList = local_10;
  return param_1;
}


