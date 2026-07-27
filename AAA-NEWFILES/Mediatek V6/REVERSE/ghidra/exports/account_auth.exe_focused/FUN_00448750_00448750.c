// PROGRAM: account_auth.exe
// FUNCTION: FUN_00448750 @ 00448750
// DIRECT CALL TARGETS:
//   004487a3 -> FUN_00402860 @ 00402860
//   004487c1 -> FUN_0040ad40 @ 0040ad40
//   004487d5 -> FUN_0040a870 @ 0040a870
//   004487e8 -> FID_conflict:_free @ 00495d46
//   00448804 -> FUN_00402650 @ 00402650
//   00448812 -> FID_conflict:_free @ 00495d46
//   00448825 -> FUN_0040ad40 @ 0040ad40
//   00448839 -> FUN_0040a870 @ 0040a870
//   0044884c -> FID_conflict:_free @ 00495d46
//   00448868 -> FUN_00402650 @ 00402650
//   00448876 -> FID_conflict:_free @ 00495d46
//   00448889 -> FUN_0040ad40 @ 0040ad40
//   0044889c -> FUN_0040a870 @ 0040a870
//   004488af -> FID_conflict:_free @ 00495d46
//   004488cb -> FUN_00402650 @ 00402650
//   004488d9 -> FID_conflict:_free @ 00495d46
//   004488f5 -> FUN_0049558e @ 0049558e


void __fastcall FUN_00448750(undefined8 *param_1,int *param_2)

{
  uint uVar1;
  undefined8 *puVar2;
  void *local_2c [5];
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c0fc9;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_8 = 0;
  *(undefined4 *)((int)param_1 + 0x14) = 0xf;
  *(undefined4 *)(param_1 + 2) = 0;
  *(undefined1 *)param_1 = 0;
  FUN_00402860(param_1,param_2,0,0xffffffff);
  local_8 = 0;
  uVar1 = FUN_0040ad40(param_1,(byte *)"http://",0,7);
  if (uVar1 != 0xffffffff) {
    puVar2 = (undefined8 *)FUN_0040a870(param_1,(undefined1 *)local_2c,7,0xffffffff);
    if (param_1 != puVar2) {
      if (0xf < *(uint *)((int)param_1 + 0x14)) {
        FID_conflict__free(*(void **)param_1);
      }
      *(undefined4 *)((int)param_1 + 0x14) = 0xf;
      *(undefined4 *)(param_1 + 2) = 0;
      *(undefined1 *)param_1 = 0;
      FUN_00402650(param_1,puVar2);
    }
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
  }
  uVar1 = FUN_0040ad40(param_1,(byte *)"https://",0,8);
  if (uVar1 != 0xffffffff) {
    puVar2 = (undefined8 *)FUN_0040a870(param_1,(undefined1 *)local_2c,8,0xffffffff);
    if (param_1 != puVar2) {
      if (0xf < *(uint *)((int)param_1 + 0x14)) {
        FID_conflict__free(*(void **)param_1);
      }
      *(undefined4 *)((int)param_1 + 0x14) = 0xf;
      *(undefined4 *)(param_1 + 2) = 0;
      *(undefined1 *)param_1 = 0;
      FUN_00402650(param_1,puVar2);
    }
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
  }
  uVar1 = FUN_0040ad40(param_1,&DAT_004dec84,0,1);
  if (uVar1 != 0xffffffff) {
    puVar2 = (undefined8 *)FUN_0040a870(param_1,(undefined1 *)local_2c,uVar1,0xffffffff);
    if (param_1 != puVar2) {
      if (0xf < *(uint *)((int)param_1 + 0x14)) {
        FID_conflict__free(*(void **)param_1);
      }
      *(undefined4 *)((int)param_1 + 0x14) = 0xf;
      *(undefined4 *)(param_1 + 2) = 0;
      *(undefined1 *)param_1 = 0;
      FUN_00402650(param_1,puVar2);
    }
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


