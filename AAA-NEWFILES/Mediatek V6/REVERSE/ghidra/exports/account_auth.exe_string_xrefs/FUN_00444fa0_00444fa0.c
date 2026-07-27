// PROGRAM: account_auth.exe
// FUNCTION: FUN_00444fa0 @ 00444fa0
// REFERENCED STRINGS:
//   https://account.xiaomi.com/pass/getCode?icodeType?=login?


void __thiscall FUN_00444fa0(void *this,LPCWSTR param_1)

{
  uint uVar1;
  char ***_Filename;
  errno_t eVar2;
  int iVar3;
  undefined4 ***pppuVar4;
  int iVar5;
  undefined8 *puVar6;
  uint uVar7;
  FILE *local_ac;
  undefined1 local_a8;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90 [6];
  void *local_78 [5];
  uint local_64;
  undefined4 **local_60 [4];
  int local_50;
  uint local_4c;
  char **local_48 [4];
  undefined4 local_38;
  uint local_34;
  void *local_30 [4];
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c0b0b;
  local_10 = ExceptionList;
  uVar1 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_18 = uVar1;
  FUN_00445490(this,(undefined1 *)local_60);
  local_8 = 0;
  if (local_50 == 0) {
    FUN_00402b40(local_60,(int *)"https://account.xiaomi.com/pass/getCode?icodeType?=login?",0x39);
  }
  local_1c = 0xf;
  local_20 = 0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  local_8._0_1_ = 1;
  local_ac = (FILE *)0x0;
  FUN_00454cd0((undefined1 *)local_48,param_1);
  local_94 = 0xf;
  local_98 = 0;
  local_a8 = 0;
  local_8 = CONCAT31(local_8._1_3_,3);
  curl_global_init(3,uVar1);
  _Filename = local_48;
  if (0xf < local_34) {
    _Filename = (char ***)local_48[0];
  }
  eVar2 = _fopen_s(&local_ac,(char *)_Filename,"wb");
  if ((eVar2 == 0) && (iVar3 = curl_easy_init(), iVar3 != 0)) {
    curl_easy_setopt(iVar3,0x40,0);
    pppuVar4 = local_60;
    if (0xf < local_4c) {
      pppuVar4 = (undefined4 ***)local_60[0];
    }
    iVar5 = curl_easy_setopt(iVar3,0x2712,pppuVar4);
    if ((iVar5 == 0) && (iVar5 = curl_easy_setopt(iVar3,0x2727,0), iVar5 == 0)) {
      curl_easy_setopt(iVar3,0x34,1);
      iVar5 = curl_easy_setopt(iVar3,0xd,3);
      if (iVar5 == 0) {
        curl_easy_setopt(iVar3,0x4e6f,FUN_00447af0);
        curl_easy_setopt(iVar3,0x272d,local_30);
        curl_easy_setopt(iVar3,0x4e2b,FUN_00447c10);
        curl_easy_setopt(iVar3,0x2711,local_ac);
        curl_easy_perform(iVar3);
        curl_slist_free_all(0);
        curl_easy_cleanup(iVar3);
      }
    }
    if (local_ac != (FILE *)0x0) {
      _fclose(local_ac);
    }
    FUN_00402430(local_78,(int *)&DAT_004da2dd);
    local_8 = CONCAT31(local_8._1_3_,4);
    uVar1 = FUN_0040ad40(local_30,&DAT_004deadc,0,4);
    if (uVar1 != 0xffffffff) {
      uVar7 = 0xffffffff;
      uVar1 = FUN_00410e90(local_30,&DAT_004deadc);
      puVar6 = (undefined8 *)FUN_0040a870(local_30,(undefined1 *)local_90,uVar1,uVar7);
      FUN_00404810(local_30,puVar6);
      FUN_00402500(local_90);
      iVar3 = FUN_00410e90(local_30,&DAT_004de668);
      puVar6 = (undefined8 *)FUN_0040a870(local_30,(undefined1 *)local_90,4,iVar3 - 4);
      FUN_00404810(local_78,puVar6);
      FUN_00402500(local_90);
      if ((void **)((int)this + 0x80) != local_78) {
        FUN_00402860((void **)((int)this + 0x80),(int *)local_78,0,0xffffffff);
      }
    }
    if (0xf < local_64) {
      FID_conflict__free(local_78[0]);
    }
  }
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  local_34 = 0xf;
  local_38 = 0;
  local_48[0] = (char **)((uint)local_48[0] & 0xffffff00);
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = 0xf;
  local_20 = 0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  if (0xf < local_4c) {
    FID_conflict__free(local_60[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


