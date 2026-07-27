// PROGRAM: account_auth.exe
// FUNCTION: FUN_00448a60 @ 00448a60
// DIRECT CALL TARGETS:
//   00448ad0 -> FUN_00402b40 @ 00402b40
//   00448af0 -> FUN_0040b6e0 @ 0040b6e0
//   00448b32 -> FUN_00402860 @ 00402860
//   00448b58 -> FUN_00402860 @ 00402860
//   00448b6e -> FUN_004490e0 @ 004490e0
//   00448b81 -> FUN_00402860 @ 00402860
//   00448b93 -> FID_conflict:_free @ 00495d46
//   00448bb9 -> FID_conflict:_free @ 00495d46
//   00448bec -> FUN_00402770 @ 00402770
//   00448bfd -> FUN_00448750 @ 00448750
//   00448c19 -> FUN_00402770 @ 00402770
//   00448c2c -> FUN_004026b0 @ 004026b0
//   00448c6d -> FUN_00402860 @ 00402860
//   00448c93 -> FUN_00402860 @ 00402860
//   00448cc0 -> FUN_00418410 @ 00418410
//   00448cd4 -> FUN_004026b0 @ 004026b0
//   00448ce8 -> FID_conflict:_free @ 00495d46
//   00448cfd -> FID_conflict:_free @ 00495d46
//   00448d20 -> FID_conflict:_free @ 00495d46
//   00448d7a -> FUN_00402770 @ 00402770
//   00448d8b -> FUN_004026b0 @ 004026b0
//   00448d9b -> FUN_00448590 @ 00448590
//   00448daf -> FID_conflict:_free @ 00495d46
//   00448ddb -> FID_conflict:_free @ 00495d46
//   00448e0b -> FUN_0040b390 @ 0040b390
//   00448e16 -> FID_conflict:_free @ 00495d46
//   00448e33 -> FUN_0049558e @ 0049558e


void __thiscall FUN_00448a60(void *this,int *param_1,int *param_2,undefined4 *param_3)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  void **this_00;
  undefined4 *puVar5;
  int *piVar6;
  uint *local_cc;
  int *local_c8;
  undefined4 local_c4;
  void *local_c0 [5];
  uint local_ac;
  void *local_a8 [4];
  int local_98;
  uint local_94;
  void *local_90 [4];
  undefined4 local_80;
  uint local_7c;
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
  uint local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c107f;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_cc = this;
  if (param_3[4] == 0) {
    *(undefined4 *)((int)this + 0x14) = 0xf;
    *(undefined4 *)((int)this + 0x10) = 0;
    *(undefined1 *)this = 0;
    FUN_00402b40(this,(int *)&DAT_004da2dd,0);
  }
  else {
    local_c8 = (int *)0x0;
    local_c4 = 0;
    local_c8 = (int *)FUN_0040b6e0();
    local_8 = 0;
    piVar2 = (int *)param_2[1];
    for (piVar6 = (int *)*param_2; piVar6 != piVar2; piVar6 = piVar6 + 0xc) {
      local_7c = 0xf;
      local_80 = 0;
      local_90[0] = (void *)((uint)local_90[0] & 0xffffff00);
      FUN_00402860(local_90,piVar6,0,0xffffffff);
      local_8._0_1_ = 1;
      local_64 = 0xf;
      local_68 = 0;
      local_78[0] = (void *)((uint)local_78[0] & 0xffffff00);
      FUN_00402860(local_78,piVar6 + 6,0,0xffffffff);
      local_8 = CONCAT31(local_8._1_3_,2);
      this_00 = (void **)FUN_004490e0(&local_c8,(byte *)local_90);
      if (this_00 != local_78) {
        FUN_00402860(this_00,(int *)local_78,0,0xffffffff);
      }
      local_8 = local_8 & 0xffffff00;
      if (0xf < local_64) {
        FID_conflict__free(local_78[0]);
      }
      local_64 = 0xf;
      local_68 = 0;
      local_78[0] = (void *)((uint)local_78[0] & 0xffffff00);
      if (0xf < local_7c) {
        FID_conflict__free(local_90[0]);
      }
    }
    local_1c = 0xf;
    local_20 = 0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    local_8._1_3_ = (undefined3)(local_8 >> 8);
    local_8._0_1_ = 3;
    FUN_00402770(local_30,(int *)&DAT_004dec74,4);
    FUN_00448750((undefined8 *)local_a8,param_1);
    local_8 = CONCAT31(local_8._1_3_,4);
    if (local_98 != 0) {
      FUN_00402770(local_30,(int *)&DAT_004dec1c,1);
      FUN_004026b0(local_30,local_a8,0,0xffffffff);
    }
    piVar6 = local_c8;
    if (*param_2 != param_2[1]) {
      piVar2 = (int *)*local_c8;
      while (piVar2 != piVar6) {
        local_4c = 0xf;
        local_50 = 0;
        local_60[0] = (void *)((uint)local_60[0] & 0xffffff00);
        FUN_00402860(local_60,piVar2 + 4,0,0xffffffff);
        local_8._0_1_ = 5;
        local_34 = 0xf;
        local_38 = 0;
        local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
        FUN_00402860(local_48,piVar2 + 10,0,0xffffffff);
        local_8._0_1_ = 6;
        puVar5 = (undefined4 *)FUN_00418410((undefined1 *)local_c0,0x4dec88);
        local_8 = CONCAT31(local_8._1_3_,7);
        FUN_004026b0(local_30,puVar5,0,0xffffffff);
        if (0xf < local_ac) {
          FID_conflict__free(local_c0[0]);
        }
        local_8 = CONCAT31(local_8._1_3_,4);
        if (0xf < local_34) {
          FID_conflict__free(local_48[0]);
        }
        local_34 = 0xf;
        local_38 = 0;
        local_48[0] = (void *)((uint)local_48[0] & 0xffffff00);
        if (0xf < local_4c) {
          FID_conflict__free(local_60[0]);
        }
        if (*(char *)((int)piVar2 + 0xd) == '\0') {
          piVar3 = (int *)piVar2[2];
          if (*(char *)((int)piVar3 + 0xd) == '\0') {
            cVar1 = *(char *)(*piVar3 + 0xd);
            piVar2 = piVar3;
            piVar3 = (int *)*piVar3;
            while (cVar1 == '\0') {
              cVar1 = *(char *)(*piVar3 + 0xd);
              piVar2 = piVar3;
              piVar3 = (int *)*piVar3;
            }
          }
          else {
            cVar1 = *(char *)(piVar2[1] + 0xd);
            piVar4 = (int *)piVar2[1];
            piVar3 = piVar2;
            while ((piVar2 = piVar4, cVar1 == '\0' && (piVar3 == (int *)piVar2[2]))) {
              cVar1 = *(char *)(piVar2[1] + 0xd);
              piVar4 = (int *)piVar2[1];
              piVar3 = piVar2;
            }
          }
        }
      }
    }
    piVar6 = FUN_00402770(local_30,(int *)&DAT_004dec1c,1);
    FUN_004026b0(piVar6,param_3,0,0xffffffff);
    FUN_00448590(local_cc,local_30);
    if (0xf < local_94) {
      FID_conflict__free(local_a8[0]);
    }
    local_94 = 0xf;
    local_98 = 0;
    local_a8[0] = (void *)((uint)local_a8[0] & 0xffffff00);
    if (0xf < local_1c) {
      FID_conflict__free(local_30[0]);
    }
    local_1c = 0xf;
    local_20 = 0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
    FUN_0040b390(&local_c8,&local_cc,(int *)*local_c8,local_c8);
    FID_conflict__free(local_c8);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


