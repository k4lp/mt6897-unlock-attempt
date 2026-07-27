// PROGRAM: account_auth.exe
// FUNCTION: FUN_00410cc0 @ 00410cc0
// REFERENCED STRINGS:
//   https://account.xiaomi.com/pass/register?&_locale=zh_CN
//   https://account.xiaomi.com/pass/register?&_locale=en
//   https://account.xiaomi.com/pass/forgetPassword?&_locale=zh_CN
//   https://account.xiaomi.com/pass/forgetPassword?&_locale=en


void __thiscall FUN_00410cc0(void *this,int param_1)

{
  bool bVar1;
  void *pvVar2;
  byte *pbVar3;
  LPCWSTR **lpFile;
  void **ppvVar4;
  wchar_t *pwVar5;
  void *local_48 [5];
  uint local_34;
  LPCWSTR *local_30 [4];
  int local_20;
  uint local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_004bbd18;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_1c = 7;
  local_20 = 0;
  local_30[0] = (LPCWSTR *)((uint)local_30[0] & 0xffff0000);
  local_8 = 0;
  if (*(int *)(param_1 + 0x108) == *(int *)((int)this + 0x5c)) {
    ppvVar4 = local_48;
    pvVar2 = (void *)FUN_00401f40();
    pbVar3 = FUN_004123e0(pvVar2,(undefined1 *)ppvVar4);
    local_8._0_1_ = 1;
    bVar1 = FUN_00404a30(pbVar3,&DAT_004d9ed8);
    local_8 = (uint)local_8._1_3_ << 8;
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
    if (bVar1) {
      FUN_00402e70(local_30,(int *)L"https://account.xiaomi.com/pass/register?&_locale=zh_CN",0x37);
    }
    else {
      FUN_00402e70(local_30,(int *)L"https://account.xiaomi.com/pass/register?&_locale=en",0x34);
    }
  }
  else {
    if (*(int *)(param_1 + 0x108) != *(int *)((int)this + 0x58)) goto LAB_00410df6;
    ppvVar4 = local_48;
    pvVar2 = (void *)FUN_00401f40();
    pbVar3 = FUN_004123e0(pvVar2,(undefined1 *)ppvVar4);
    local_8._0_1_ = 2;
    bVar1 = FUN_00404a30(pbVar3,&DAT_004d9ed8);
    local_8 = (uint)local_8._1_3_ << 8;
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
    if (bVar1) {
      pwVar5 = L"https://account.xiaomi.com/pass/forgetPassword?&_locale=zh_CN";
    }
    else {
      pwVar5 = L"https://account.xiaomi.com/pass/forgetPassword?&_locale=en";
    }
    FUN_00406760(local_30,(int *)pwVar5);
  }
  if (local_20 != 0) {
    lpFile = local_30;
    if (7 < local_1c) {
      lpFile = (LPCWSTR **)local_30[0];
    }
    ShellExecuteW((HWND)0x0,L"open",(LPCWSTR)lpFile,(LPCWSTR)0x0,(LPCWSTR)0x0,1);
  }
  if (7 < local_1c) {
    FID_conflict__free(local_30[0]);
  }
LAB_00410df6:
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


