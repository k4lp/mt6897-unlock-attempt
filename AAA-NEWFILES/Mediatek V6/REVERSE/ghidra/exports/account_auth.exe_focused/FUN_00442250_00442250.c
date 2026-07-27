// PROGRAM: account_auth.exe
// FUNCTION: FUN_00442250 @ 00442250
// DIRECT CALL TARGETS:
//   0044228a -> FUN_00445a60 @ 00445a60
//   0044229f -> FUN_00445a20 @ 00445a20
//   004422d4 -> FUN_00402860 @ 00402860
//   0044231e -> FUN_0040b6e0 @ 0040b6e0
//   00442361 -> FUN_00402b40 @ 00402b40
//   00442386 -> FUN_00402b40 @ 00402b40
//   00442399 -> FUN_00417e30 @ 00417e30
//   004423b1 -> FUN_00446840 @ 00446840
//   004423d4 -> FID_conflict:_free @ 00495d46
//   004423fe -> FUN_00402650 @ 00402650
//   0044240c -> FID_conflict:_free @ 00495d46
//   0044242f -> FID_conflict:_free @ 00495d46
//   00442452 -> FID_conflict:_free @ 00495d46
//   00442479 -> FID_conflict:_free @ 00495d46
//   0044248a -> FUN_004460a0 @ 004460a0
//   004424a2 -> FUN_00437230 @ 00437230
//   004424b8 -> FUN_00417de0 @ 00417de0
//   004424d0 -> FUN_00446840 @ 00446840
//   004424e6 -> FUN_00417de0 @ 00417de0
//   004424ff -> FUN_00417720 @ 00417720
//   0044250c -> FUN_0041eee0 @ 0041eee0
//   00442515 -> FUN_0041eee0 @ 0041eee0
//   00442523 -> FID_conflict:_free @ 00495d46
//   00442546 -> FID_conflict:_free @ 00495d46
//   00442569 -> FID_conflict:_free @ 00495d46
//   00442590 -> FID_conflict:_free @ 00495d46
//   004425a2 -> FUN_00446200 @ 00446200
//   004425bf -> FID_conflict:_free @ 00495d46
//   004425e6 -> FUN_00402650 @ 00402650
//   004425f4 -> FID_conflict:_free @ 00495d46
//   0044265e -> FUN_0043fb60 @ 0043fb60
//   00442683 -> FUN_0043ea80 @ 0043ea80
//   0044269e -> FUN_00441380 @ 00441380
//   004426ce -> FUN_0043cd10 @ 0043cd10
//   004426e5 -> FUN_00402860 @ 00402860
//   004426f9 -> FID_conflict:_free @ 00495d46
//   0044272b -> FID_conflict:_free @ 00495d46
//   00442758 -> FUN_00446150 @ 00446150
//   0044276e -> _Ios_base_dtor @ 00495033
//   0044277c -> FUN_0043ef20 @ 0043ef20
//   00442790 -> FID_conflict:_free @ 00495d46
//   004427c2 -> FID_conflict:_free @ 00495d46
//   004427f4 -> FID_conflict:_free @ 00495d46
//   00442811 -> FUN_0049558e @ 0049558e


void __thiscall FUN_00442250(void *this,int *param_1)

{
  char cVar1;
  void *pvVar2;
  void **ppvVar3;
  undefined4 *puVar4;
  int *piVar5;
  undefined4 in_stack_fffffdb8;
  int local_200 [4];
  int local_1f0 [22];
  undefined **local_198 [18];
  uint local_150 [3];
  undefined1 local_144;
  undefined4 local_134;
  undefined4 local_130;
  void *local_12c [4];
  undefined4 local_11c;
  uint local_118;
  void *local_114 [5];
  uint local_100;
  int local_fc;
  void *local_f8;
  undefined4 local_e8;
  uint local_e4;
  void *local_e0;
  undefined4 local_d0;
  uint local_cc;
  void *local_c8 [4];
  undefined4 local_b8;
  uint local_b4;
  void *local_b0 [4];
  undefined4 local_a0;
  uint local_9c;
  void *local_98 [4];
  undefined4 local_88;
  uint local_84;
  undefined4 local_80;
  undefined4 local_7c;
  void *local_78 [4];
  undefined4 local_68;
  uint local_64;
  void *local_60 [4];
  undefined4 local_50;
  uint local_4c;
  void *local_48 [4];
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
  puStack_c = &LAB_004c0693;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  FUN_00445a60(this,(undefined1 *)local_114);
  local_8 = 0;
  FUN_00445a20(this,(undefined1 *)local_12c);
  local_8._0_1_ = 1;
  local_b4 = 0xf;
  local_b8 = 0;
  local_c8[0] = (void *)((uint)local_c8[0] & 0xffffff00);
  FUN_00402860(local_c8,(int *)((int)this + 0x130),0,0xffffffff);
  local_9c = 0xf;
  local_a0 = 0;
  local_b0[0] = (void *)((uint)local_b0[0] & 0xffffff00);
  local_84 = 0xf;
  local_88 = 0;
  local_98[0] = (void *)((uint)local_98[0] & 0xffffff00);
  local_8._0_1_ = 4;
  local_80 = 0;
  local_7c = 0;
  local_80 = FUN_0040b6e0();
  local_130 = 0xf;
  local_134 = 0;
  local_144 = 0;
  local_8._0_1_ = 6;
  local_4c = 0xf;
  local_50 = 0;
  local_60[0] = (void *)((uint)local_60[0] & 0xffffff00);
  FUN_00402b40(local_60,(int *)"?userId=",8);
  local_8._0_1_ = 7;
  local_34 = 0xf;
  local_38 = 0;
  local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
  FUN_00402b40(local_48,(int *)"https://account.xiaomi.com/pass/user/login/region",0x31);
  local_8._0_1_ = 8;
  pvVar2 = FUN_00417e30(local_30,(undefined8 *)local_48,local_60);
  local_8 = CONCAT31(local_8._1_3_,9);
  ppvVar3 = FUN_00446840(local_78,pvVar2,local_114);
  if (local_b0 != ppvVar3) {
    if (0xf < local_9c) {
      FID_conflict__free(local_b0[0]);
    }
    local_9c = 0xf;
    local_a0 = 0;
    local_b0[0] = (void *)((uint)local_b0[0] & 0xffffff00);
    FUN_00402650(local_b0,(undefined8 *)ppvVar3);
  }
  if (0xf < local_64) {
    FID_conflict__free(local_78[0]);
  }
  local_64 = 0xf;
  local_68 = 0;
  local_78[0] = (void *)((uint)local_78[0] & 0xffffff00);
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = 0xf;
  local_20 = 0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  local_8._0_1_ = 6;
  local_34 = 0xf;
  local_38 = 0;
  local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
  if (0xf < local_4c) {
    FID_conflict__free(local_60[0]);
  }
  FUN_004460a0(local_200);
  local_8._0_1_ = 10;
  puVar4 = FUN_00437230(local_48,(int *)"; userId=",local_114);
  local_8._0_1_ = 0xb;
  pvVar2 = FUN_00417de0(local_60,puVar4,(int *)"; deviceId=");
  local_8._0_1_ = 0xc;
  pvVar2 = FUN_00446840(local_78,pvVar2,local_c8);
  local_8._0_1_ = 0xd;
  puVar4 = FUN_00417de0(local_30,pvVar2,(int *)&DAT_004de668);
  local_8 = CONCAT31(local_8._1_3_,0xe);
  piVar5 = FUN_00417720(local_1f0,"Cookie: passToken=");
  piVar5 = FUN_0041eee0(piVar5,local_12c);
  FUN_0041eee0(piVar5,puVar4);
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = 0xf;
  local_20 = 0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  if (0xf < local_64) {
    FID_conflict__free(local_78[0]);
  }
  local_64 = 0xf;
  local_68 = 0;
  local_78[0] = (void *)((uint)local_78[0] & 0xffffff00);
  if (0xf < local_4c) {
    FID_conflict__free(local_60[0]);
  }
  local_8 = CONCAT31(local_8._1_3_,10);
  local_4c = 0xf;
  local_50 = 0;
  local_60[0] = (void *)((uint)local_60[0] & 0xffffff00);
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  ppvVar3 = FUN_00446200(local_200,local_30);
  if (local_98 != ppvVar3) {
    if (0xf < local_84) {
      FID_conflict__free(local_98[0]);
    }
    local_84 = 0xf;
    local_88 = 0;
    local_98[0] = (void *)((uint)local_98[0] & 0xffffff00);
    FUN_00402650(local_98,(undefined8 *)ppvVar3);
  }
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = 0xf;
  local_20 = 0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  local_fc = 0;
  local_e4 = 0xf;
  local_e8 = 0;
  local_f8 = (void *)((uint)local_f8 & 0xffffff00);
  local_cc = 0xf;
  local_d0 = 0;
  local_e0 = (void *)((uint)local_e0 & 0xffffff00);
  local_8 = CONCAT31(local_8._1_3_,0x10);
  FUN_0043fb60(&stack0xfffffdb8,(int *)local_b0);
  local_150[0] = 10000000;
  local_150[1] = 0;
  cVar1 = FUN_0043ea80(local_150,(int)&local_fc,in_stack_fffffdb8);
  if (cVar1 != '\0') {
    FUN_00441380(&local_fc,param_1);
    FUN_0043cd10(0x40,"USER=%s REGION = %s");
    if ((int *)((int)this + 0x1b4) != param_1) {
      FUN_00402860((int *)((int)this + 0x1b4),param_1,0,0xffffffff);
    }
  }
  if (0xf < local_cc) {
    FID_conflict__free(local_e0);
  }
  local_cc = 0xf;
  local_d0 = 0;
  local_e0 = (void *)((uint)local_e0 & 0xffffff00);
  if (0xf < local_e4) {
    FID_conflict__free(local_f8);
  }
  local_e4 = 0xf;
  local_e8 = 0;
  local_f8 = (void *)((uint)local_f8 & 0xffffff00);
  local_8 = CONCAT31(local_8._1_3_,6);
  FUN_00446150((int)local_198);
  local_198[0] = std::ios_base::vftable;
  std::ios_base::_Ios_base_dtor((ios_base *)local_198);
  FUN_0043ef20(local_b0);
  if (0xf < local_b4) {
    FID_conflict__free(local_c8[0]);
  }
  local_b4 = 0xf;
  local_b8 = 0;
  local_c8[0] = (void *)((uint)local_c8[0] & 0xffffff00);
  if (0xf < local_118) {
    FID_conflict__free(local_12c[0]);
  }
  local_118 = 0xf;
  local_11c = 0;
  local_12c[0] = (void *)((uint)local_12c[0] & 0xffffff00);
  if (0xf < local_100) {
    FID_conflict__free(local_114[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


