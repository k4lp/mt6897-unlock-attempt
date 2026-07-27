// PROGRAM: account_auth.exe
// FUNCTION: FUN_004482b0 @ 004482b0
// DIRECT CALL TARGETS:
//   004482ef -> FUN_004460a0 @ 004460a0
//   00448302 -> curl_slist_append @ EXTERNAL:00000167
//   00448319 -> FUN_00417720 @ 00417720
//   00448322 -> FUN_0041eee0 @ 0041eee0
//   0044832e -> FUN_00417720 @ 00417720
//   00448337 -> FUN_0041eee0 @ 0041eee0
//   00448343 -> FUN_00417720 @ 00417720
//   0044834d -> FUN_0041eee0 @ 0041eee0
//   00448359 -> FUN_00417720 @ 00417720
//   00448363 -> FUN_0041eee0 @ 0041eee0
//   0044836f -> FUN_00417720 @ 00417720
//   00448379 -> FUN_0041eee0 @ 0041eee0
//   00448385 -> FUN_00417720 @ 00417720
//   0044838f -> FUN_0041eee0 @ 0041eee0
//   0044839b -> FUN_00417720 @ 00417720
//   004483aa -> FUN_00446200 @ 00446200
//   004483bb -> curl_slist_append @ EXTERNAL:00000167
//   004483cf -> FID_conflict:_free @ 00495d46
//   004483f3 -> FUN_00446150 @ 00446150
//   00448403 -> _Ios_base_dtor @ 00495033
//   00448420 -> FUN_0049558e @ 0049558e


void __fastcall FUN_004482b0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  uint uVar1;
  int *piVar2;
  undefined4 *puVar3;
  int local_e8 [4];
  int local_d8 [22];
  undefined **local_80 [18];
  undefined4 *local_38;
  undefined4 local_34;
  void *local_30 [4];
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c0f1b;
  local_10 = ExceptionList;
  uVar1 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_38 = param_1;
  local_18 = uVar1;
  FUN_004460a0(local_e8);
  local_8 = 0;
  local_34 = curl_slist_append(0,"User-Agent: XiaomiPCSuite",uVar1);
  piVar2 = FUN_00417720(local_d8,"Cookie: serviceToken=");
  piVar2 = FUN_0041eee0(piVar2,param_3);
  piVar2 = FUN_00417720(piVar2,";userId=");
  piVar2 = FUN_0041eee0(piVar2,param_2);
  piVar2 = FUN_00417720(piVar2,";");
  piVar2 = FUN_0041eee0(piVar2,local_38);
  piVar2 = FUN_00417720(piVar2,"_slh=");
  piVar2 = FUN_0041eee0(piVar2,param_3 + 0xc);
  piVar2 = FUN_00417720(piVar2,";");
  piVar2 = FUN_0041eee0(piVar2,local_38);
  piVar2 = FUN_00417720(piVar2,"_ph=");
  piVar2 = FUN_0041eee0(piVar2,param_3 + 0x12);
  FUN_00417720(piVar2,";");
  puVar3 = FUN_00446200(local_e8,local_30);
  if (0xf < (uint)puVar3[5]) {
    puVar3 = (undefined4 *)*puVar3;
  }
  curl_slist_append(local_34,puVar3);
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = 0xf;
  local_20 = 0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  local_8 = 0xffffffff;
  FUN_00446150((int)local_80);
  local_80[0] = std::ios_base::vftable;
  std::ios_base::_Ios_base_dtor((ios_base *)local_80);
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


