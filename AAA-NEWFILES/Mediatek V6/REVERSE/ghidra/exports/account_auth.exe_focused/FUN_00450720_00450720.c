// PROGRAM: account_auth.exe
// FUNCTION: FUN_00450720 @ 00450720
// DIRECT CALL TARGETS:
//   00450770 -> FUN_00418410 @ 00418410
//   00450781 -> FUN_00448900 @ 00448900
//   00450792 -> FUN_00447d40 @ 00447d40
//   004507a6 -> FUN_004026b0 @ 004026b0
//   004507b8 -> FID_conflict:_free @ 00495d46
//   004507d3 -> FUN_0043cd10 @ 0043cd10
//   004507e1 -> FUN_004581a0 @ 004581a0
//   004507f7 -> FUN_00449400 @ 00449400
//   004507ff -> FID_conflict:_free @ 00495d46
//   00450825 -> FID_conflict:_free @ 00495d46
//   00450841 -> FUN_0049558e @ 0049558e


void __thiscall FUN_00450720(void *this,int param_1,int *param_2)

{
  undefined4 *puVar1;
  uint *local_54;
  uint *local_50;
  undefined4 local_4c;
  void *local_48 [5];
  uint local_34;
  void *local_30 [5];
  uint local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c1a78;
  local_10 = ExceptionList;
  local_18 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  FUN_00418410((undefined1 *)local_30,0x4df46c);
  local_8 = 0;
  FUN_00448900(&local_54,param_2);
  local_8._0_1_ = 1;
  puVar1 = (undefined4 *)FUN_00447d40((uint *)local_48,&local_54,'\0');
  local_8._0_1_ = 2;
  FUN_004026b0(local_30,puVar1,0,0xffffffff);
  local_8 = CONCAT31(local_8._1_3_,1);
  if (0xf < local_34) {
    FID_conflict__free(local_48[0]);
  }
  FUN_0043cd10(0x10,"joinedStr = %s");
  FUN_004581a0(this,local_30);
  if (local_54 != (uint *)0x0) {
    FUN_00449400(local_54,local_50);
    FID_conflict__free(local_54);
    local_54 = (uint *)0x0;
    local_50 = (uint *)0x0;
    local_4c = 0;
  }
  if (0xf < local_1c) {
    FID_conflict__free(local_30[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


