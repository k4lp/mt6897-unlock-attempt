// PROGRAM: account_auth.exe
// FUNCTION: FUN_004458e0 @ 004458e0
// DIRECT CALL TARGETS:
//   0044594c -> FUN_00402b40 @ 00402b40
//   00445965 -> FUN_004301f0 @ 004301f0
//   0044597b -> FID_conflict:_free @ 00495d46
//   004459a5 -> FUN_00402b40 @ 00402b40
//   004459b8 -> FUN_00445f40 @ 00445f40
//   004459cc -> FUN_00402860 @ 00402860
//   004459da -> FID_conflict:_free @ 00495d46
//   004459e8 -> FUN_00402490 @ 00402490
//   004459f6 -> FID_conflict:_free @ 00495d46
//   00445a13 -> FUN_0049558e @ 0049558e


void __thiscall FUN_004458e0(void *this,void *param_1)

{
  int iVar1;
  int *piVar2;
  byte *pbVar3;
  int local_4c;
  char local_45;
  void *local_44 [4];
  undefined4 local_34;
  uint local_30;
  void *local_2c [4];
  undefined4 local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c0ba0;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_30 = 0xf;
  local_34 = 0;
  local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
  local_8 = 0;
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  FUN_00402b40(local_2c,(int *)"unlockApi",9);
  iVar1 = *(int *)((int)this + 0x110);
  piVar2 = (int *)FUN_004301f0((void *)((int)this + 0x110),&local_4c,(byte *)local_2c);
  local_45 = *piVar2 == iVar1;
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  if (local_45 == '\0') {
    local_18 = 0xf;
    local_1c = 0;
    local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
    FUN_00402b40(local_2c,(int *)"unlockApi",9);
    local_8 = CONCAT31(local_8._1_3_,1);
    pbVar3 = FUN_00445f40((void *)((int)this + 0x110),(byte *)local_2c);
    if (local_44 != (void **)(pbVar3 + 0x48)) {
      FUN_00402860(local_44,(int *)(pbVar3 + 0x48),0,0xffffffff);
    }
    if (0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
  }
  FUN_00402490(param_1,(undefined8 *)local_44);
  if (0xf < local_30) {
    FID_conflict__free(local_44[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


