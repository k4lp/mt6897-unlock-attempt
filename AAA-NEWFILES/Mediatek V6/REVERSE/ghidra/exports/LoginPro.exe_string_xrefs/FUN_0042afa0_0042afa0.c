// PROGRAM: LoginPro.exe
// FUNCTION: FUN_0042afa0 @ 0042afa0
// REFERENCED STRINGS:
//   http://api.account.xiaomi.com/pass/usersCard


void __fastcall FUN_0042afa0(void *param_1)

{
  char cVar1;
  void *pvVar2;
  int *piVar3;
  undefined *puVar4;
  int iVar5;
  int *this;
  undefined4 ****ppppuVar6;
  char *pcVar7;
  char *this_00;
  char *pcVar8;
  uint in_stack_fffffe64;
  uint local_184;
  undefined4 *in_stack_fffffe84;
  undefined4 local_154 [2];
  uint local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  char *local_13c;
  void *local_138;
  uint local_134;
  int *local_130;
  undefined4 local_12c [10];
  undefined4 ***local_104 [4];
  int local_f4;
  uint local_f0;
  undefined4 local_b0;
  void *local_ac;
  undefined4 local_9c;
  uint local_98;
  void *local_94 [4];
  undefined4 local_84;
  uint local_80;
  void *local_7c [5];
  uint local_68;
  void *local_64 [3];
  undefined **local_58;
  undefined4 local_54;
  uint local_50;
  void *local_4c [4];
  undefined4 local_3c;
  uint local_38;
  void *local_34 [4];
  undefined4 local_24;
  uint local_20;
  int *local_1c;
  undefined4 local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004b87e2;
  local_10 = ExceptionList;
  local_14 = DAT_004e54c0 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_38 = 0xf;
  local_3c = 0;
  local_4c[0] = (void *)((uint)local_4c[0] & 0xffffff00);
  local_20 = 0xf;
  local_24 = 0;
  local_34[0] = (void *)((uint)local_34[0] & 0xffffff00);
  local_8 = 1;
  local_1c = (int *)0x0;
  local_18 = 0;
  local_138 = param_1;
  local_1c = (int *)FUN_0042c230();
  local_8 = 2;
  FUN_00402820(local_4c,(int *)"http://api.account.xiaomi.com/pass/usersCard",0x2c);
  local_184 = 0x42b03c;
  FUN_0042b4e0(param_1,&stack0xfffffe84);
  pvVar2 = (void *)FUN_00431820(local_7c,in_stack_fffffe84);
  local_8._0_1_ = 3;
  local_184 = 0x42b056;
  piVar3 = FUN_00427930((int *)local_64,(int *)"?ids=",pvVar2);
  local_8 = CONCAT31(local_8._1_3_,4);
  FUN_00406b00(local_4c,piVar3,0,0xffffffff);
  if (0xf < local_50) {
    FID_conflict__free(local_64[0]);
  }
  local_50 = 0xf;
  local_54 = 0;
  local_64[0] = (void *)((uint)local_64[0] & 0xffffff00);
  if (0xf < local_68) {
    FID_conflict__free(local_7c[0]);
  }
  local_b0 = 0;
  local_98 = 0xf;
  local_9c = 0;
  local_ac = (void *)((uint)local_ac & 0xffffff00);
  local_80 = 0xf;
  local_84 = 0;
  local_94[0] = (void *)((uint)local_94[0] & 0xffffff00);
  local_130 = (int *)&stack0xfffffe64;
  local_8._0_1_ = 5;
  in_stack_fffffe64 = in_stack_fffffe64 & 0xffffff00;
  FUN_004024b0(&stack0xfffffe64,(int *)local_4c,0,0xffffffff);
  local_8._0_1_ = 6;
  local_184 = local_184 & 0xffffff00;
  FUN_004024b0(&local_184,(int *)local_34,0,0xffffffff);
  local_8._0_1_ = 7;
  FUN_0042b850(&stack0xfffffe94,(int *)&local_1c);
  local_8._0_1_ = 5;
  local_134 = 10000000;
  local_130 = (int *)0x0;
  cVar1 = FUN_00429a50(&local_134,(int)&local_b0,in_stack_fffffe64);
  if (cVar1 != '\0') {
    local_14c = local_14c & 0xfffffe00;
    local_148 = 0;
    local_144 = 0;
    local_140 = 0;
    local_8._0_1_ = 9;
    FUN_0043b3c0(local_12c);
    local_8 = CONCAT31(local_8._1_3_,10);
    FUN_004024b0(local_104,(int *)local_94,0,0xffffffff);
    ppppuVar6 = local_104;
    if (0xf < local_f0) {
      ppppuVar6 = (undefined4 ****)local_104[0];
    }
    cVar1 = FUN_0043b530(local_12c,ppppuVar6,local_f4 + (int)ppppuVar6,local_154);
    if (cVar1 != '\0') {
      piVar3 = FUN_004249b0(local_154,"data");
      puVar4 = FUN_00424b70(piVar3,"list");
      if ((puVar4 != PTR_DAT_004d1f74) &&
         (piVar3 = FUN_004249b0(piVar3,"list"), local_130 = piVar3, (char)piVar3[2] == '\x06')) {
        pcVar8 = (char *)0x0;
        iVar5 = FUN_004246e0(piVar3);
        if (0 < iVar5) {
          do {
            if ((int)pcVar8 < 0) {
              local_130 = (int *)0x4d2b68;
              std::exception::exception((exception *)&local_58,(char **)&local_130);
              local_58 = std::runtime_error::vftable;
                    /* WARNING: Subroutine does not return */
              FUN_0049aa4a((int *)&local_58,&DAT_004e256c);
            }
            piVar3 = FUN_00424750(piVar3,pcVar8);
            puVar4 = FUN_00424b70(piVar3,"miliaoNick");
            if (puVar4 != PTR_DAT_004d1f74) {
              this = FUN_004249b0(piVar3,"miliaoNick");
              local_13c = FUN_004241b0(this,(char *)local_7c);
              pvVar2 = local_138;
              pcVar7 = (char *)((int)local_138 + 0x148);
              if (pcVar7 != local_13c) {
                if (0xf < *(uint *)((int)local_138 + 0x15c)) {
                  FID_conflict__free(*(void **)pcVar7);
                }
                *(undefined4 *)((int)pvVar2 + 0x15c) = 0xf;
                *(undefined4 *)((int)pvVar2 + 0x158) = 0;
                *pcVar7 = '\0';
                FUN_00406aa0(pcVar7,(undefined8 *)local_13c);
              }
              if (0xf < local_68) {
                FID_conflict__free(local_7c[0]);
              }
            }
            puVar4 = FUN_00424b70(piVar3,"miliaoIcon");
            if (puVar4 != PTR_DAT_004d1f74) {
              piVar3 = FUN_004249b0(piVar3,"miliaoIcon");
              pcVar7 = FUN_004241b0(piVar3,(char *)local_7c);
              pvVar2 = local_138;
              this_00 = (char *)((int)local_138 + 0x160);
              if (this_00 != pcVar7) {
                if (0xf < *(uint *)((int)local_138 + 0x174)) {
                  FID_conflict__free(*(void **)this_00);
                }
                *(undefined4 *)((int)pvVar2 + 0x174) = 0xf;
                *(undefined4 *)((int)pvVar2 + 0x170) = 0;
                *this_00 = '\0';
                FUN_00406aa0(this_00,(undefined8 *)pcVar7);
              }
              if (0xf < local_68) {
                FID_conflict__free(local_7c[0]);
              }
            }
            piVar3 = local_130;
            pcVar8 = pcVar8 + 1;
            iVar5 = FUN_004246e0(local_130);
          } while ((int)pcVar8 < iVar5);
        }
      }
    }
    FUN_0042a1b0(local_12c);
    local_8._0_1_ = 5;
    FUN_00424070(local_154);
  }
  if (0xf < local_80) {
    FID_conflict__free(local_94[0]);
  }
  local_80 = 0xf;
  local_84 = 0;
  local_94[0] = (void *)((uint)local_94[0] & 0xffffff00);
  if (0xf < local_98) {
    FID_conflict__free(local_ac);
  }
  local_98 = 0xf;
  local_9c = 0;
  local_ac = (void *)((uint)local_ac & 0xffffff00);
  FUN_0042bab0(&local_1c,&local_130,(int *)*local_1c,local_1c);
  FID_conflict__free(local_1c);
  if (0xf < local_20) {
    FID_conflict__free(local_34[0]);
  }
  local_20 = 0xf;
  local_24 = 0;
  local_34[0] = (void *)((uint)local_34[0] & 0xffffff00);
  if (0xf < local_38) {
    FID_conflict__free(local_4c[0]);
  }
  ExceptionList = local_10;
  FUN_004906e9(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


