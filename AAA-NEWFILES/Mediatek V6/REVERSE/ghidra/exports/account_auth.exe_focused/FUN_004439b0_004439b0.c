// PROGRAM: account_auth.exe
// FUNCTION: FUN_004439b0 @ 004439b0
// DIRECT CALL TARGETS:
//   00443a1c -> FUN_00402860 @ 00402860
//   00443a27 -> FUN_0044c240 @ 0044c240
//   00443a51 -> FUN_00402b40 @ 00402b40
//   00443a69 -> FUN_004371e0 @ 004371e0
//   00443a7e -> FUN_00417e30 @ 00417e30
//   00443a92 -> FUN_00417de0 @ 00417de0
//   00443aa9 -> FID_conflict:_free @ 00495d46
//   00443adb -> FID_conflict:_free @ 00495d46
//   00443b07 -> FID_conflict:_free @ 00495d46
//   00443b34 -> FID_conflict:_free @ 00495d46
//   00443b60 -> FUN_004460a0 @ 004460a0
//   00443b74 -> FUN_00417720 @ 00417720
//   00443b81 -> FUN_0041eee0 @ 0041eee0
//   00443b8d -> FUN_00417720 @ 00417720
//   00443b9a -> FUN_0041eee0 @ 0041eee0
//   00443ba6 -> FUN_00417720 @ 00417720
//   00443bb3 -> FUN_0041eee0 @ 0041eee0
//   00443c00 -> FUN_0040b6e0 @ 0040b6e0
//   00443c16 -> FUN_00446200 @ 00446200
//   00443c36 -> FID_conflict:_free @ 00495d46
//   00443c60 -> FUN_00402650 @ 00402650
//   00443c6e -> FID_conflict:_free @ 00495d46
//   00443c87 -> FUN_00402860 @ 00402860
//   00443cc7 -> FUN_0043fb60 @ 0043fb60
//   00443ce9 -> FUN_0043ea80 @ 0043ea80
//   00443d05 -> FUN_0043e3e0 @ 0043e3e0
//   00443d17 -> FUN_00440790 @ 00440790
//   00443d48 -> FUN_00402860 @ 00402860
//   00443d73 -> FUN_00402860 @ 00402860
//   00443d8a -> FUN_0044c8f0 @ 0044c8f0
//   00443db4 -> FUN_00402860 @ 00402860
//   00443dbc -> FUN_0044c240 @ 0044c240
//   00443dd8 -> FUN_00403410 @ 00403410
//   00443ded -> FUN_00417e30 @ 00417e30
//   00443e04 -> FID_conflict:_free @ 00495d46
//   00443e34 -> FID_conflict:_free @ 00495d46
//   00443e77 -> FUN_00402860 @ 00402860
//   00443e7e -> FUN_00443560 @ 00443560
//   00443e8e -> FUN_00402430 @ 00402430
//   00443e9d -> FUN_00443490 @ 00443490
//   00443eab -> FUN_0043fa90 @ 0043fa90
//   00443ec5 -> FUN_00402860 @ 00402860
//   00443f2a -> FUN_0043cd10 @ 0043cd10
//   00443f4e -> FUN_0043cd10 @ 0043cd10
//   00443f5f -> FUN_0043fb60 @ 0043fb60
//   00443f84 -> FUN_0043ea80 @ 0043ea80
//   00443f9d -> FUN_00444180 @ 00444180
//   00443fb7 -> FUN_00402860 @ 00402860
//   00443fcd -> FUN_00402860 @ 00402860
//   00443fe1 -> FUN_00444330 @ 00444330
//   00443ffd -> FUN_00445ff0 @ 00445ff0
//   00444004 -> FUN_004442b0 @ 004442b0
//   0044400f -> FUN_004441f0 @ 004441f0
//   0044401a -> FUN_0043fb10 @ 0043fb10
//   00444025 -> FUN_0043ef20 @ 0043ef20
//   00444039 -> FID_conflict:_free @ 00495d46
//   0044406b -> FID_conflict:_free @ 00495d46
//   00444094 -> FUN_0043e4f0 @ 0043e4f0
//   004440a2 -> FID_conflict:_free @ 00495d46
//   004440c5 -> FID_conflict:_free @ 00495d46
//   004440e5 -> FUN_0043ef20 @ 0043ef20
//   004440f4 -> FUN_00446150 @ 00446150
//   0044410a -> _Ios_base_dtor @ 00495033
//   00444121 -> FID_conflict:_free @ 00495d46
//   0044414d -> FID_conflict:_free @ 00495d46
//   0044416a -> FUN_0049558e @ 0049558e


void __thiscall
FUN_004439b0(void *this,undefined4 *param_1,undefined4 *param_2,byte *param_3,void *param_4)

{
  char cVar1;
  undefined4 *puVar2;
  undefined8 *puVar3;
  void *pvVar4;
  int *piVar5;
  void **ppvVar6;
  int iVar7;
  byte *pbVar8;
  uint in_stack_00000024;
  undefined4 in_stack_fffffba0;
  undefined4 uVar9;
  uint in_stack_fffffba8;
  uint in_stack_fffffbbc;
  uint in_stack_fffffbc0;
  char *pcVar10;
  int local_418 [4];
  int local_408 [22];
  undefined **local_3b0 [18];
  undefined4 *local_368;
  undefined4 *local_364;
  uint local_360;
  undefined1 *local_35c;
  int local_358 [6];
  undefined4 local_340;
  undefined4 local_33c;
  int local_338 [12];
  undefined4 local_308 [36];
  int local_278 [4];
  int local_268;
  int local_248 [6];
  undefined1 local_230 [104];
  int local_1c8 [14];
  int local_190;
  undefined1 local_18c;
  undefined4 local_17c;
  undefined4 local_178;
  undefined1 local_174;
  undefined4 local_164;
  undefined4 local_160;
  void *local_15c [4];
  undefined4 local_14c;
  uint local_148;
  void *local_144 [4];
  undefined4 local_134;
  uint local_130;
  void *local_12c [4];
  undefined4 local_11c;
  uint local_118;
  void *local_114 [4];
  undefined4 local_104;
  uint local_100;
  void *local_fc [4];
  undefined4 local_ec;
  uint local_e8;
  void *local_e4 [4];
  undefined4 local_d4;
  uint local_d0;
  void *local_cc [4];
  undefined4 local_bc;
  uint local_b8;
  int local_b4 [4];
  undefined4 local_a4;
  undefined4 local_a0;
  void *local_9c [4];
  undefined4 local_8c;
  uint local_88;
  undefined4 local_84;
  undefined4 local_80;
  int local_7c;
  void *local_78;
  undefined4 local_68;
  uint local_64;
  void *local_60;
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
  
  puStack_c = &LAB_004c09a0;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_364 = param_1;
  local_368 = param_2;
  pcVar10 = "&_json=true&passive=true&hidden=false";
  local_8 = 0;
  puVar2 = (undefined4 *)(in_stack_fffffbbc & 0xffffff00);
  FUN_00402860(&stack0xfffffbbc,(int *)param_3,0,0xffffffff);
  puVar2 = (undefined4 *)FUN_0044c240(local_114,puVar2);
  local_8._0_1_ = 1;
  local_1c = 0xf;
  local_20 = 0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  FUN_00402b40(local_30,(int *)"?sid=",5);
  local_8._0_1_ = 2;
  puVar3 = FUN_004371e0(local_15c,(int *)"https://account.xiaomi.com/pass/serviceLogin",local_30);
  local_8._0_1_ = 3;
  pvVar4 = FUN_00417e30(local_144,puVar3,puVar2);
  local_8 = CONCAT31(local_8._1_3_,4);
  FUN_00417de0(local_fc,pvVar4,(int *)pcVar10);
  if (0xf < local_130) {
    FID_conflict__free(local_144[0]);
  }
  local_130 = 0xf;
  local_134 = 0;
  local_144[0] = (void *)((uint)local_144[0] & 0xffffff00);
  if (0xf < local_148) {
    FID_conflict__free(local_15c[0]);
  }
  local_148 = 0xf;
  local_14c = 0;
  local_15c[0] = (void *)((uint)local_15c[0] & 0xffffff00);
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  local_1c = 0xf;
  local_20 = 0;
  local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
  local_8._0_1_ = 9;
  if (0xf < local_100) {
    FID_conflict__free(local_114[0]);
  }
  local_100 = 0xf;
  local_104 = 0;
  local_114[0] = (void *)((uint)local_114[0] & 0xffffff00);
  FUN_004460a0(local_418);
  local_8._0_1_ = 10;
  piVar5 = FUN_00417720(local_408,"Cookie: passToken=");
  piVar5 = FUN_0041eee0(piVar5,local_368);
  piVar5 = FUN_00417720(piVar5,"; userId=");
  piVar5 = FUN_0041eee0(piVar5,local_364);
  piVar5 = FUN_00417720(piVar5,"; deviceId=");
  FUN_0041eee0(piVar5,(undefined4 *)((int)this + 0x130));
  local_a0 = 0xf;
  local_a4 = 0;
  local_b4[0]._0_1_ = 0;
  local_88 = 0xf;
  local_8c = 0;
  local_9c[0] = (void *)((uint)local_9c[0] & 0xffffff00);
  local_8._0_1_ = 0xc;
  local_84 = 0;
  local_80 = 0;
  local_84 = FUN_0040b6e0();
  local_8 = CONCAT31(local_8._1_3_,0xd);
  ppvVar6 = FUN_00446200(local_418,local_48);
  if (local_9c != ppvVar6) {
    if (0xf < local_88) {
      FID_conflict__free(local_9c[0]);
    }
    local_88 = 0xf;
    local_8c = 0;
    local_9c[0] = (void *)((uint)local_9c[0] & 0xffffff00);
    FUN_00402650(local_9c,(undefined8 *)ppvVar6);
  }
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  FUN_00402860(local_b4,(int *)local_fc,0,0xffffffff);
  local_7c = 0;
  local_64 = 0xf;
  local_68 = 0;
  local_78 = (void *)((uint)local_78 & 0xffffff00);
  local_4c = 0xf;
  local_50 = 0;
  local_60 = (void *)((uint)local_60 & 0xffffff00);
  local_8._0_1_ = 0xe;
  FUN_0043fb60(&stack0xfffffba0,local_b4);
  local_360 = 10000000;
  local_35c = (undefined1 *)0x0;
  cVar1 = FUN_0043ea80(&local_360,(int)&local_7c,in_stack_fffffba0);
  if (cVar1 != '\0') {
    FUN_0043e3e0((undefined1 *)local_358);
    local_8._0_1_ = 0xf;
    iVar7 = FUN_00440790(&local_7c,local_358);
    if (iVar7 == 0) {
      pvVar4 = (void *)(in_stack_fffffbc0 & 0xffffff00);
      FUN_00402860(&stack0xfffffbc0,local_358,0,0xffffffff);
      FUN_0044c8f0(local_e4,local_340,local_33c,pvVar4);
      local_8._0_1_ = 0x10;
      puVar2 = (undefined4 *)((uint)pvVar4 & 0xffffff00);
      FUN_00402860(&stack0xfffffbc0,(int *)local_e4,0,0xffffffff);
      puVar2 = (undefined4 *)FUN_0044c240(local_48,puVar2);
      local_8._0_1_ = 0x11;
      puVar3 = (undefined8 *)FUN_00403410(local_12c,local_308,(int *)"&clientSign=");
      local_8 = CONCAT31(local_8._1_3_,0x12);
      FUN_00417e30(local_cc,puVar3,puVar2);
      if (0xf < local_118) {
        FID_conflict__free(local_12c[0]);
      }
      local_118 = 0xf;
      local_11c = 0;
      local_12c[0] = (void *)((uint)local_12c[0] & 0xffffff00);
      local_8._0_1_ = 0x15;
      if (0xf < local_34) {
        FID_conflict__free(local_48[0]);
      }
      local_35c = &stack0xfffffbc0;
      local_34 = 0xf;
      local_38 = 0;
      local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
      pbVar8 = (byte *)(in_stack_fffffba8 & 0xffffff00);
      FUN_00402860(&stack0xfffffba8,(int *)&param_4,0,0xffffffff);
      FUN_00443560(&stack0xfffffbc0,pbVar8);
      local_8._0_1_ = 0x16;
      uVar9 = 0x443e93;
      FUN_00402430(&stack0xfffffba8,(int *)"https://unlock.update.miui.com");
      local_8._0_1_ = 0x15;
      FUN_00443490(local_cc,pbVar8);
      FUN_0043fa90((undefined1 *)local_1c8);
      local_8._0_1_ = 0x17;
      FUN_00402860(local_1c8,(int *)local_cc,0,0xffffffff);
      local_190 = 0;
      local_178 = 0xf;
      local_17c = 0;
      local_18c = 0;
      local_160 = 0xf;
      local_164 = 0;
      local_174 = 0;
      local_8._0_1_ = 0x18;
      FUN_0043cd10(2,"2 req url %s");
      FUN_0043cd10(2,"2 req cookie %s");
      FUN_0043fb60(&stack0xfffffba0,local_1c8);
      local_360 = 10000000;
      local_35c = (undefined1 *)0x0;
      cVar1 = FUN_0043ea80(&local_360,(int)&local_190,uVar9);
      if (cVar1 != '\0') {
        FUN_00444180((undefined1 *)local_248);
        local_8._0_1_ = 0x19;
        FUN_00402860(local_248,local_358,0,0xffffffff);
        FUN_00402860(local_230,local_338,0,0xffffffff);
        iVar7 = FUN_00444330((undefined4 *)param_3,&local_190,(int)local_248);
        if (iVar7 == 0) {
          piVar5 = local_248;
          pbVar8 = FUN_00445ff0((void *)((int)this + 0x110),param_3);
          FUN_004442b0(pbVar8,piVar5);
        }
        FUN_004441f0(local_248);
      }
      FUN_0043fb10((int)&local_190);
      FUN_0043ef20(local_1c8);
      if (0xf < local_b8) {
        FID_conflict__free(local_cc[0]);
      }
      local_b8 = 0xf;
      local_bc = 0;
      local_cc[0] = (void *)((uint)local_cc[0] & 0xffffff00);
      if (0xf < local_d0) {
        FID_conflict__free(local_e4[0]);
      }
      local_d0 = 0xf;
      local_d4 = 0;
      local_e4[0] = (void *)((uint)local_e4[0] & 0xffffff00);
    }
    else if (local_268 != 0) {
      if ((int *)((int)this + 0x1cc) != local_278) {
        FUN_00402860((int *)((int)this + 0x1cc),local_278,0,0xffffffff);
      }
    }
    FUN_0043e4f0(local_358);
  }
  if (0xf < local_4c) {
    FID_conflict__free(local_60);
  }
  local_4c = 0xf;
  local_50 = 0;
  local_60 = (void *)((uint)local_60 & 0xffffff00);
  if (0xf < local_64) {
    FID_conflict__free(local_78);
  }
  local_64 = 0xf;
  local_68 = 0;
  local_78 = (void *)((uint)local_78 & 0xffffff00);
  FUN_0043ef20(local_b4);
  local_8 = CONCAT31(local_8._1_3_,9);
  FUN_00446150((int)local_3b0);
  local_3b0[0] = std::ios_base::vftable;
  std::ios_base::_Ios_base_dtor((ios_base *)local_3b0);
  if (0xf < local_e8) {
    FID_conflict__free(local_fc[0]);
  }
  local_e8 = 0xf;
  local_ec = 0;
  local_fc[0] = (void *)((uint)local_fc[0] & 0xffffff00);
  if (0xf < in_stack_00000024) {
    FID_conflict__free(param_4);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


