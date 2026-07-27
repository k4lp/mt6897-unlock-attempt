// PROGRAM: account_auth.exe
// FUNCTION: FUN_00448590 @ 00448590
// DIRECT CALL TARGETS:
//   0044860e -> Ordinal_501 @ EXTERNAL:00000173
//   0044865c -> FUN_00402860 @ 00402860
//   0044866e -> FUN_00402fc0 @ 00402fc0
//   004486c1 -> FUN_00421750 @ 00421750
//   004486eb -> FUN_004955a0 @ 004955a0
//   00448701 -> FUN_00448733 @ 00448733
//   00448713 -> FUN_00448733 @ 00448733


void __fastcall FUN_00448590(uint *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  undefined4 ****ppppuVar2;
  undefined4 ****ppppuVar3;
  undefined4 ****ppppuVar4;
  undefined4 ******ppppppuVar5;
  uint uStack_64;
  undefined4 *****local_50;
  uint local_4c;
  uint *local_48;
  undefined4 *****local_44 [4];
  uint local_34;
  uint local_30;
  undefined4 ****local_2c;
  undefined4 ****ppppuStack_28;
  undefined4 ****ppppuStack_24;
  undefined4 ****ppppuStack_20;
  undefined1 uStack_1c;
  undefined2 uStack_1b;
  undefined1 uStack_19;
  uint local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c0f88;
  local_10 = ExceptionList;
  uStack_64 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_64;
  ExceptionList = &local_10;
  local_30 = 0xf;
  local_34 = 0;
  local_44[0] = (undefined4 *****)((uint)local_44[0] & 0xffffff00);
  local_8 = 1;
  puVar1 = param_2 + 4;
  local_2c = (undefined4 *****)0x0;
  ppppuStack_28 = (undefined4 *****)0x0;
  ppppuStack_24 = (undefined4 *****)0x0;
  ppppuStack_20 = (undefined4 *****)0x0;
  uStack_1c = 0;
  uStack_1b = 0;
  uStack_19 = 0;
  if (0xf < (uint)param_2[5]) {
    param_2 = (undefined4 *)*param_2;
  }
  local_48 = param_1;
  local_18 = uStack_64;
  Ordinal_501(param_2,*puVar1,&local_2c);
  ppppppuVar5 = local_44;
  if (0xf < local_30) {
    ppppppuVar5 = (undefined4 ******)local_44[0];
  }
  if (ppppppuVar5 <= &local_2c) {
    ppppppuVar5 = local_44;
    if (0xf < local_30) {
      ppppppuVar5 = (undefined4 ******)local_44[0];
    }
    if (&local_2c < (undefined4 *****)((int)ppppppuVar5 + local_34)) {
      ppppppuVar5 = local_44;
      if (0xf < local_30) {
        ppppppuVar5 = (undefined4 ******)local_44[0];
      }
      FUN_00402860(local_44,(int *)local_44,(int)&local_2c - (int)ppppppuVar5,0x14);
      goto LAB_004486a7;
    }
  }
  if (local_30 < 0x14) {
    FUN_00402fc0(local_44,0x14,local_34);
  }
  ppppuVar4 = ppppuStack_20;
  ppppuVar3 = ppppuStack_24;
  ppppuVar2 = ppppuStack_28;
  ppppppuVar5 = local_44;
  if (0xf < local_30) {
    ppppppuVar5 = (undefined4 ******)local_44[0];
  }
  *ppppppuVar5 = (undefined4 *****)local_2c;
  ppppppuVar5[1] = (undefined4 *****)ppppuVar2;
  ppppppuVar5[2] = (undefined4 *****)ppppuVar3;
  ppppppuVar5[3] = (undefined4 *****)ppppuVar4;
  ppppppuVar5[4] = (undefined4 *****)CONCAT13(uStack_19,CONCAT21(uStack_1b,uStack_1c));
  local_34 = 0x14;
  ppppppuVar5 = local_44;
  if (0xf < local_30) {
    ppppppuVar5 = (undefined4 ******)local_44[0];
  }
  *(undefined1 *)(ppppppuVar5 + 5) = 0;
LAB_004486a7:
  local_50 = local_44;
  if (0xf < local_30) {
    local_50 = local_44[0];
  }
  local_4c = local_34;
  FUN_00421750((int *)&local_50,local_44);
  param_1[5] = 0xf;
  param_1[4] = 0;
  *(undefined1 *)param_1 = 0;
  if (local_30 < 0x10) {
    if (local_34 + 1 != 0) {
      FUN_004955a0((undefined8 *)param_1,(undefined8 *)local_44,local_34 + 1);
      param_1[4] = local_34;
      param_1[5] = local_30;
      FUN_00448733();
      return;
    }
  }
  else {
    *param_1 = (uint)local_44[0];
  }
  param_1[4] = local_34;
  param_1[5] = local_30;
  FUN_00448733();
  return;
}


