// PROGRAM: account_auth.exe
// FUNCTION: FUN_00413b50 @ 00413b50
// DIRECT CALL TARGETS:
//   00413b66 -> __alloca_probe @ 0049d9c0
//   00413bb9 -> FUN_0049a840 @ 0049a840
//   00413bcc -> FUN_00413a40 @ 00413a40
//   00413bf6 -> _malloc @ 00496120
//   00413c17 -> FUN_00413a40 @ 00413a40
//   00413c28 -> FID_conflict:_free @ 004960e8
//   00413c4e -> FUN_0043cd10 @ 0043cd10
//   00413c5d -> FUN_0043cd10 @ 0043cd10
//   00413c6d -> FUN_00414320 @ 00414320
//   00413cb2 -> FUN_00402860 @ 00402860
//   00413ccd -> FUN_0043cd10 @ 0043cd10
//   00413cfd -> FUN_00402b40 @ 00402b40
//   00413d03 -> FID_conflict:_free @ 004960e8
//   00413d37 -> FUN_00405070 @ 00405070
//   00413d48 -> FUN_00421750 @ 00421750
//   00413d69 -> FUN_0043cd10 @ 0043cd10
//   00413db4 -> FUN_00401f40 @ 00401f40
//   00413dbb -> FUN_004123e0 @ 004123e0
//   00413dcb -> FUN_00404a30 @ 00404a30
//   00413ddc -> FUN_00402500 @ 00402500
//   00413df7 -> FUN_00406760 @ 00406760
//   00413e02 -> FUN_00447420 @ 00447420
//   00413e24 -> FUN_00452e90 @ 00452e90
//   00413e38 -> FUN_00402500 @ 00402500
//   00413e49 -> FUN_00417fa0 @ 00417fa0
//   00413e76 -> FUN_0043cd10 @ 0043cd10
//   00413e84 -> FUN_00402500 @ 00402500
//   00413eb6 -> FUN_004145a0 @ 004145a0
//   00413ec7 -> FUN_00421980 @ 00421980
//   00413ed6 -> FUN_00407ed0 @ 00407ed0
//   00413eee -> FUN_00407e60 @ 00407e60
//   00413f09 -> FUN_00402b40 @ 00402b40
//   00413f2a -> FUN_0043cd10 @ 0043cd10
//   00413f5b -> FUN_0049a950 @ 0049a950
//   00413f70 -> FUN_00407ed0 @ 00407ed0
//   00413f92 -> FUN_00406e40 @ 00406e40
//   00413f9b -> FUN_00405890 @ 00405890
//   00413faf -> FUN_0043cd10 @ 0043cd10
//   00413fc7 -> FUN_00413ad0 @ 00413ad0
//   00413fe1 -> FUN_0043cd10 @ 0043cd10
//   00413ff1 -> FUN_00402610 @ 00402610
//   00413ffc -> FUN_00402500 @ 00402500
//   00414007 -> FUN_00402500 @ 00402500
//   00414012 -> FUN_00402500 @ 00402500
//   0041402b -> InterlockedExchangeAdd @ EXTERNAL:00000006
//   0041403f -> FUN_004051b0 @ 004051b0
//   00414045 -> FID_conflict:_free @ 00495d46
//   00414062 -> FUN_0049558e @ 0049558e


/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */

void __thiscall FUN_00413b50(void *this,LPOVERLAPPED param_1,undefined4 *param_2,char param_3)

{
  size_t sVar1;
  bool bVar2;
  uint uVar3;
  int *piVar4;
  void *this_00;
  byte *pbVar5;
  undefined4 uVar6;
  undefined8 ****ppppuVar7;
  uint uVar8;
  LONG LVar9;
  ushort *puVar10;
  int *piVar11;
  char *pcVar12;
  size_t local_1094;
  undefined4 local_1090 [4];
  undefined4 local_1080;
  undefined4 local_107c;
  undefined4 ***local_1078 [4];
  undefined4 local_1068;
  undefined4 local_1064;
  ushort local_1060 [8];
  undefined4 local_1050;
  undefined4 local_104c;
  int local_1048 [3];
  int *local_103c;
  int *local_1038;
  int *local_1034;
  undefined8 ***local_1030 [4];
  uint local_1020;
  uint local_101c;
  undefined1 local_1018 [4];
  undefined8 local_1014 [511];
  uint local_18;
  undefined4 uStack_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004bc225;
  local_10 = ExceptionList;
  uStack_14 = 0x413b6b;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_8 = 0;
  local_1094 = 0;
  local_1018 = (undefined1  [4])((uint)local_1018 & 0xffffff00);
  FUN_0049a840((uint *)(local_1018 + 1),0,0xfff);
  uVar3 = FUN_00413a40(this,(int)&local_1094,4,param_1);
  sVar1 = local_1094;
  if (((uVar3 < 4) || (local_1094 == 0)) || (piVar4 = _malloc(local_1094), piVar4 == (int *)0x0))
  goto LAB_00414017;
  uVar3 = FUN_00413a40(this,(int)piVar4,sVar1,param_1);
  if (uVar3 < local_1094) {
    FID_conflict__free(piVar4);
    goto LAB_00414017;
  }
  if (param_3 == '\0') {
    pcVar12 = "is_DA = false";
  }
  else {
    pcVar12 = "is_DA = true";
  }
  FUN_0043cd10(0x40,pcVar12);
  FUN_0043cd10(0x40,"account_auth receive token:");
  FUN_00414320(piVar4,local_1094);
  if ((local_1094 == 0x2a) || (local_1094 == 0x3a)) {
    piVar11 = &DAT_004f7fa8;
  }
  else {
    piVar11 = &DAT_004f7fc0;
  }
  FUN_00402860(&DAT_004f81b8,piVar11,0,0xffffffff);
  FUN_0043cd10(0x40,"clientId = %s");
  local_107c = 0xf;
  local_1080 = 0;
  local_1090[0]._0_1_ = 0;
  FUN_00402b40(local_1090,piVar4,local_1094);
  FID_conflict__free(piVar4);
  local_1064 = 0xf;
  local_1068 = 0;
  local_1078[0] = (undefined4 ***)((uint)local_1078[0] & 0xffffff00);
  local_8._0_1_ = 2;
  FUN_00405070(&local_1038,local_1090);
  FUN_00421750((int *)&local_1038,local_1078);
  FUN_0043cd10(0x40,"Base64Encode token:%s");
  local_101c = 0xf;
  local_1020 = 0;
  local_1030[0] = (undefined8 ***)((uint)local_1030[0] & 0xffffff00);
  local_104c = 7;
  local_1050 = 0;
  local_1060[0] = 0;
  piVar4 = local_1048;
  local_8._0_1_ = 4;
  this_00 = (void *)FUN_00401f40();
  pbVar5 = FUN_004123e0(this_00,(undefined1 *)piVar4);
  local_8._0_1_ = 5;
  bVar2 = FUN_00404a30(pbVar5,&DAT_004d9ed8);
  local_8._0_1_ = 4;
  FUN_00402500(local_1048);
  if (bVar2) {
    piVar4 = (int *)&DAT_004da228;
  }
  else {
    piVar4 = (int *)&DAT_004da230;
  }
  FUN_00406760(local_1060,piVar4);
  pcVar12 = (char *)FUN_00447420(local_1048);
  local_8._0_1_ = 6;
  piVar4 = (int *)FUN_00452e90(pcVar12,(char *)local_1078,local_1030,local_1060,param_3);
  local_8._0_1_ = 4;
  FUN_00402500(local_1048);
  FUN_00417fa0(local_1048,local_1060);
  puVar10 = (ushort *)0x413e7b;
  FUN_0043cd10(0x40,"QueryAuthSignature code = %d,result_data = %s, msg = %s");
  FUN_00402500(local_1048);
  if (piVar4 == (int *)0x0) {
    local_8._0_1_ = 7;
    local_103c = piVar4;
    local_1038 = piVar4;
    local_1034 = piVar4;
    FUN_004145a0(&local_103c,local_1020 >> 1);
    uVar6 = FUN_00421980(local_1030,&local_103c);
    if ((char)uVar6 != '\0') {
      FUN_00407e60(local_1030,(int *)&DAT_004da2dd);
      FUN_00402b40(local_1030,local_103c,(int)local_1038 - (int)local_103c);
      FUN_0043cd10(0x40,"QueryAuthSignature raw result_data = %s");
      uVar3 = local_1020;
      local_1018 = (undefined1  [4])local_1020;
      ppppuVar7 = local_1030;
      if (0xf < local_101c) {
        ppppuVar7 = (undefined8 ****)local_1030[0];
      }
      FUN_0049a950(local_1014,(undefined8 *)ppppuVar7,local_1020);
      local_8._0_1_ = 4;
      uVar3 = uVar3 + 4;
      FUN_00407ed0(&local_103c);
      goto LAB_00413f86;
    }
    FUN_00407ed0(&local_103c);
  }
  else {
    local_1018 = (undefined1  [4])0x0;
    uVar3 = 4;
LAB_00413f86:
    FUN_00406e40(&stack0xffffef38,(int *)local_1060);
    FUN_00405890(param_2,(int)piVar4,puVar10);
    FUN_0043cd10(0x40,"SLA_Challenge start LoopWrite sign_len = %d, sign_data = %s");
    uVar8 = FUN_00413ad0(this,(int)local_1018,uVar3,param_1);
    if (uVar3 <= uVar8) {
      FUN_0043cd10(0x40,"SLA_Challenge LoopWrite end");
    }
  }
  FUN_00402610((undefined4 *)local_1060);
  FUN_00402500(local_1030);
  FUN_00402500(local_1078);
  FUN_00402500(local_1090);
LAB_00414017:
  local_8 = 0xffffffff;
  if (param_2 != (undefined4 *)0x0) {
    LVar9 = InterlockedExchangeAdd(param_2 + 1,-1);
    if (((LVar9 == 1) && (param_2 + 1 != (LONG *)0x0)) && (param_2 != (undefined4 *)0x0)) {
      FUN_004051b0(param_2);
      FID_conflict__free(param_2);
    }
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


