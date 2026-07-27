// PROGRAM: account_auth.exe
// FUNCTION: FUN_00444bc0 @ 00444bc0
// REFERENCED STRINGS:
//   http://api.account.xiaomi.com/pass/usersCard


void __fastcall FUN_00444bc0(char *param_1)

{
  char cVar1;
  void *pvVar2;
  undefined4 *puVar3;
  int *piVar4;
  undefined *puVar5;
  int iVar6;
  int *piVar7;
  int *this;
  char *pcVar8;
  undefined4 ****ppppuVar9;
  char *pcVar10;
  undefined4 in_stack_fffffe6c;
  undefined4 *in_stack_fffffe8c;
  undefined4 local_14c [2];
  uint local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  char *local_130;
  undefined4 local_12c [10];
  undefined4 ***local_104 [4];
  int local_f4;
  uint local_f0;
  int local_b0 [4];
  undefined4 local_a0;
  undefined4 local_9c;
  undefined1 local_98;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  void *local_74;
  undefined4 local_64;
  uint local_60;
  void *local_5c [4];
  undefined4 local_4c;
  uint local_48;
  void *local_44 [5];
  uint local_30;
  void *local_2c [3];
  undefined **local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c0aaf;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_9c = 0xf;
  local_a0 = 0;
  local_b0[0]._0_1_ = 0;
  local_84 = 0xf;
  local_88 = 0;
  local_98 = 0;
  local_8 = 1;
  local_80 = 0;
  local_7c = 0;
  local_130 = param_1;
  local_80 = FUN_0040b6e0();
  local_8 = 2;
  FUN_00402b40(local_b0,(int *)"http://api.account.xiaomi.com/pass/usersCard",0x2c);
  FUN_00445a60(param_1,&stack0xfffffe8c);
  pvVar2 = (void *)FUN_0044c240(local_44,in_stack_fffffe8c);
  local_8._0_1_ = 3;
  puVar3 = FUN_004371e0(local_2c,(int *)"?ids=",pvVar2);
  local_8 = CONCAT31(local_8._1_3_,4);
  FUN_004026b0(local_b0,puVar3,0,0xffffffff);
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  if (0xf < local_30) {
    FID_conflict__free(local_44[0]);
  }
  local_78 = 0;
  local_60 = 0xf;
  local_64 = 0;
  local_74 = (void *)((uint)local_74 & 0xffffff00);
  local_48 = 0xf;
  local_4c = 0;
  local_5c[0] = (void *)((uint)local_5c[0] & 0xffffff00);
  local_8._0_1_ = 5;
  FUN_0043fb60(&stack0xfffffe6c,local_b0);
  local_1c = 10000000;
  local_18 = 0;
  cVar1 = FUN_0043ea80(&local_1c,(int)&local_78,in_stack_fffffe6c);
  if (cVar1 != '\0') {
    local_144 = local_144 & 0xfffffe00;
    local_140 = 0;
    local_13c = 0;
    local_138 = 0;
    local_8._0_1_ = 7;
    FUN_00434840(local_12c);
    local_8 = CONCAT31(local_8._1_3_,8);
    FUN_00402860(local_104,(int *)local_5c,0,0xffffffff);
    ppppuVar9 = local_104;
    if (0xf < local_f0) {
      ppppuVar9 = (undefined4 ****)local_104[0];
    }
    cVar1 = FUN_004349b0(local_12c,ppppuVar9,local_f4 + (int)ppppuVar9,local_14c);
    if (cVar1 != '\0') {
      piVar4 = FUN_00432d90(local_14c,"data");
      puVar5 = FUN_00432f60(piVar4,"list");
      if ((puVar5 != PTR_DAT_004dcf58) &&
         (piVar4 = FUN_00432d90(piVar4,"list"), (char)piVar4[2] == '\x06')) {
        pcVar10 = (char *)0x0;
        iVar6 = FUN_004328b0(piVar4);
        if (0 < iVar6) {
          do {
            if ((int)pcVar10 < 0) {
              local_130 = "in Json::Value::operator[](int index): index cannot be negative";
              std::exception::exception((exception *)&local_20,&local_130);
              local_20 = std::runtime_error::vftable;
                    /* WARNING: Subroutine does not return */
              FUN_0049fee2((int *)&local_20,&DAT_004f3220);
            }
            piVar7 = FUN_00432b20(piVar4,pcVar10);
            puVar5 = FUN_00432f60(piVar7,"miliaoNick");
            if (puVar5 != PTR_DAT_004dcf58) {
              this = FUN_00432d90(piVar7,"miliaoNick");
              pcVar8 = FUN_00432380(this,(char *)local_44);
              FUN_00404810(local_130 + 0x148,(undefined8 *)pcVar8);
              if (0xf < local_30) {
                FID_conflict__free(local_44[0]);
              }
            }
            puVar5 = FUN_00432f60(piVar7,"miliaoIcon");
            if (puVar5 != PTR_DAT_004dcf58) {
              piVar7 = FUN_00432d90(piVar7,"miliaoIcon");
              pcVar8 = FUN_00432380(piVar7,(char *)local_44);
              FUN_00404810(local_130 + 0x160,(undefined8 *)pcVar8);
              if (0xf < local_30) {
                FID_conflict__free(local_44[0]);
              }
            }
            pcVar10 = pcVar10 + 1;
            iVar6 = FUN_004328b0(piVar4);
          } while ((int)pcVar10 < iVar6);
        }
      }
    }
    FUN_0040e4f0(local_12c);
    local_8._0_1_ = 5;
    FUN_00432130(local_14c);
  }
  if (0xf < local_48) {
    FID_conflict__free(local_5c[0]);
  }
  local_48 = 0xf;
  local_4c = 0;
  local_5c[0] = (void *)((uint)local_5c[0] & 0xffffff00);
  if (0xf < local_60) {
    FID_conflict__free(local_74);
  }
  local_60 = 0xf;
  local_64 = 0;
  local_74 = (void *)((uint)local_74 & 0xffffff00);
  FUN_0043ef20(local_b0);
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


