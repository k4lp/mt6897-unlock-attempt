// PROGRAM: LoginPro.exe
// FUNCTION: FUN_0042a820 @ 0042a820
// REFERENCED STRINGS:
//   Cookie: passToken=
//   https://account.xiaomi.com/pass/user/login/region


void __thiscall FUN_0042a820(void *this,int *param_1)

{
  char cVar1;
  int *piVar2;
  void **ppvVar3;
  undefined4 *puVar4;
  int *piVar5;
  undefined4 *unaff_EBX;
  uint in_stack_fffffdc8;
  undefined **local_200 [6];
  undefined **local_1e8 [14];
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined **local_198 [18];
  uint local_150;
  undefined1 *local_14c;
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
  int local_80 [2];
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
  puStack_c = &LAB_004b8754;
  local_10 = ExceptionList;
  local_18 = DAT_004e54c0 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_14c = (undefined1 *)0x0;
  FUN_0042b4e0(this,(undefined1 *)local_114);
  local_8 = 0;
  FUN_0042b4a0(this,(undefined1 *)local_12c);
  local_8._0_1_ = 1;
  local_b4 = 0xf;
  local_b8 = 0;
  local_c8[0] = (void *)((uint)local_c8[0] & 0xffffff00);
  FUN_004024b0(local_c8,(int *)((int)this + 0x130),0,0xffffffff);
  local_9c = 0xf;
  local_a0 = 0;
  local_b0[0] = (void *)((uint)local_b0[0] & 0xffffff00);
  local_84 = 0xf;
  local_88 = 0;
  local_98[0] = (void *)((uint)local_98[0] & 0xffffff00);
  local_8._0_1_ = 4;
  local_80[0] = 0;
  local_80[1] = 0;
  local_80[0] = FUN_0042c230();
  local_130 = 0xf;
  local_134 = 0;
  local_144 = 0;
  local_8._0_1_ = 6;
  local_4c = 0xf;
  local_50 = 0;
  local_60[0] = (void *)((uint)local_60[0] & 0xffffff00);
  FUN_00402820(local_60,(int *)"?userId=",8);
  local_8._0_1_ = 7;
  local_34 = 0xf;
  local_38 = 0;
  local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
  FUN_00402820(local_48,(int *)"https://account.xiaomi.com/pass/user/login/region",0x31);
  local_8._0_1_ = 8;
  piVar2 = FUN_00409710((int *)local_30,(undefined8 *)local_48,local_60);
  local_8 = CONCAT31(local_8._1_3_,9);
  ppvVar3 = (void **)FUN_0042c2b0((int *)local_78,piVar2,local_114);
  if (local_b0 != ppvVar3) {
    if (0xf < local_9c) {
      FID_conflict__free(local_b0[0]);
    }
    local_9c = 0xf;
    local_a0 = 0;
    local_b0[0] = (void *)((uint)local_b0[0] & 0xffffff00);
    FUN_00406aa0(local_b0,(undefined8 *)ppvVar3);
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
  local_34 = 0xf;
  local_38 = 0;
  local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
  if (0xf < local_4c) {
    FID_conflict__free(local_60[0]);
  }
  local_200[0] = &PTR_004d32a0;
  local_200[4] = (undefined **)&DAT_004d3290;
  local_198[0] = std::basic_ios<char,std::char_traits<char>_>::vftable;
  local_8 = CONCAT31(local_8._1_3_,10);
  local_14c = (undefined1 *)0x1;
  FUN_0042b960(local_200,local_1e8,(int *)0x0);
  local_8 = 0xb;
  *(undefined ***)((int)local_200 + (int)local_200[0][1]) =
       std::basic_stringstream<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  *(undefined **)((int)local_1e8 + (int)(local_200[0][1] + -0x1c)) = local_200[0][1] + -0x68;
  FUN_004084c0(local_1e8);
  local_1e8[0] = std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  local_1b0 = 0;
  local_1ac = 0;
  local_8._0_1_ = 0xd;
  puVar4 = FUN_0042c330(local_48,local_114);
  local_8._0_1_ = 0xe;
  piVar2 = FUN_00409670((int *)local_60,puVar4,(int *)"; deviceId=");
  local_8._0_1_ = 0xf;
  piVar2 = FUN_0042c2b0((int *)local_78,piVar2,local_c8);
  local_8._0_1_ = 0x10;
  piVar2 = FUN_00409670((int *)local_30,piVar2,(int *)&DAT_004d30b8);
  local_8 = CONCAT31(local_8._1_3_,0x11);
  piVar5 = FUN_00407470((int *)(local_200 + 4),"Cookie: passToken=");
  piVar2 = FUN_00410d80(piVar5,piVar2);
  FUN_00410d80(piVar2,unaff_EBX);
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
  local_8 = CONCAT31(local_8._1_3_,0xd);
  local_4c = 0xf;
  local_50 = 0;
  local_60[0] = (void *)((uint)local_60[0] & 0xffffff00);
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  ppvVar3 = (void **)FUN_0042b650(local_200,(undefined8 *)local_30);
  if (local_98 != ppvVar3) {
    if (0xf < local_84) {
      FID_conflict__free(local_98[0]);
    }
    local_84 = 0xf;
    local_88 = 0;
    local_98[0] = (void *)((uint)local_98[0] & 0xffffff00);
    FUN_00406aa0(local_98,(undefined8 *)ppvVar3);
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
  local_14c = &stack0xfffffdc8;
  local_8._0_1_ = 0x13;
  in_stack_fffffdc8 = in_stack_fffffdc8 & 0xffffff00;
  FUN_004024b0(&stack0xfffffdc8,(int *)local_b0,0,0xffffffff);
  local_8._0_1_ = 0x14;
  FUN_004024b0(&stack0xfffffde0,(int *)local_98,0,0xffffffff);
  local_8._0_1_ = 0x15;
  FUN_0042b850(&stack0xfffffdf8,local_80);
  local_8 = CONCAT31(local_8._1_3_,0x13);
  local_150 = 10000000;
  local_14c = (undefined1 *)0x0;
  cVar1 = FUN_00429a50(&local_150,(int)&local_fc,in_stack_fffffdc8);
  if (cVar1 != '\0') {
    FUN_0042a490(&local_fc,param_1);
    FUN_00427da0(0x40,"USER=%s REGION = %s");
    if ((int *)((int)this + 0x1b4) != param_1) {
      FUN_004024b0((int *)((int)this + 0x1b4),param_1,0,0xffffffff);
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
  std::basic_stringstream<char,std::char_traits<char>,std::allocator<char>_>::
  ~basic_stringstream<char,std::char_traits<char>,std::allocator<char>_>
            ((basic_stringstream<char,std::char_traits<char>,std::allocator<char>_> *)local_198);
  local_198[0] = std::ios_base::vftable;
  std::ios_base::_Ios_base_dtor((ios_base *)local_198);
  FUN_00429ef0(local_b0);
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
  local_200[3] = (undefined **)0x42aed2;
  FUN_004906e9(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


