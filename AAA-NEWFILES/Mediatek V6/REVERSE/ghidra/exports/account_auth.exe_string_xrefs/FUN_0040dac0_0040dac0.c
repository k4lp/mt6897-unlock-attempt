// PROGRAM: account_auth.exe
// FUNCTION: FUN_0040dac0 @ 0040dac0
// REFERENCED STRINGS:
//   https://account.xiaomi.com/pass/getCode?icodeType?=login?


void __fastcall FUN_0040dac0(void *param_1)

{
  LONG *Addend;
  char cVar1;
  uint uVar2;
  int *piVar3;
  LONG LVar4;
  int *extraout_EDX;
  undefined1 auStack_60 [7];
  char cStack_59;
  ulonglong local_58;
  char *pcStack_4c;
  char *pcStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 *apuStack_3c [2];
  void *apvStack_34 [4];
  undefined4 uStack_24;
  uint uStack_20;
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_004bb718;
  local_14 = ExceptionList;
  local_1c = DAT_004f6920 ^ (uint)auStack_60;
  uVar2 = DAT_004f6920 ^ (uint)&stack0xffffff98;
  ExceptionList = &local_14;
  local_58 = local_58 & 0xffffffff00000000;
  piVar3 = FUN_00406f10(param_1,(int *)&local_58);
  local_c = 0;
  cVar1 = (**(code **)(*(int *)*piVar3 + 4))(uVar2);
  cStack_59 = cVar1 == '\0';
  local_c = 0xffffffff;
  piVar3 = (int *)local_58;
  if ((int *)local_58 != (int *)0x0) {
    Addend = (int *)local_58 + 1;
    LVar4 = InterlockedExchangeAdd(Addend,-1);
    if (LVar4 == 1) {
      if (Addend == (LONG *)0x0) {
        piVar3 = (int *)0x0;
      }
      (**(code **)(*piVar3 + 0xc))();
    }
  }
  if (cStack_59 == '\0') {
    FUN_0043cda0(0x10,L"refresh verifyCode");
    uStack_20 = 0xf;
    uStack_24 = 0;
    apvStack_34[0] = (void *)((uint)apvStack_34[0] & 0xffffff00);
    FUN_00402b40(apvStack_34,(int *)"https://account.xiaomi.com/pass/getCode?icodeType?=login?",0x39
                );
    local_c = 6;
    FUN_0040dc80((int)param_1);
    if (0xf < uStack_20) {
      FID_conflict__free(apvStack_34[0]);
    }
  }
  else {
    local_58 = CONCAT44(local_58._4_4_,param_1);
    FUN_0040ea90(apuStack_3c,(int *)&local_58,FUN_0040dac0,0);
    uStack_40 = FUN_00417cc0();
    local_c = 1;
    local_58 = 0;
    pcStack_4c = "LoginMgr::RefreshVerifyCode";
    pcStack_48 = "login_mgr.cpp";
    uStack_44 = 0xd3;
    FUN_00425f80(*(void **)(*(int *)((int)param_1 + 0x18) + 0xa0),(uint *)&pcStack_4c,extraout_EDX,1
                 ,0,0);
    local_c = 0xffffffff;
    if (apuStack_3c[0] != (undefined4 *)0x0) {
      LVar4 = InterlockedExchangeAdd(apuStack_3c[0] + 1,-1);
      if (((LVar4 == 1) && (apuStack_3c[0] + 1 != (LONG *)0x0)) &&
         (apuStack_3c[0] != (undefined4 *)0x0)) {
        (**(code **)*apuStack_3c[0])(1);
      }
    }
  }
  ExceptionList = local_14;
  FUN_0049558e(local_1c ^ (uint)auStack_60);
  return;
}


