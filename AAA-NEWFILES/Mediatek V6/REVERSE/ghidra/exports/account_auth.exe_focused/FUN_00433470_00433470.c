// PROGRAM: account_auth.exe
// FUNCTION: FUN_00433470 @ 00433470
// DIRECT CALL TARGETS:
//   00433501 -> FUN_00437b00 @ 00437b00
//   00433509 -> FUN_00431ca0 @ 00431ca0
//   00433521 -> FUN_0049558e @ 0049558e


void __thiscall FUN_00433470(void *this,undefined1 *param_1)

{
  undefined **local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined1 local_54;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 local_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004bf0a8;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_64 = Json::StyledWriter::vftable;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_40 = 0xf;
  local_44 = 0;
  local_54 = 0;
  local_28 = 0xf;
  local_2c = 0;
  local_3c = 0;
  local_24 = 0x4a;
  local_20 = 3;
  local_1c = 0;
  local_8 = 0;
  FUN_00437b00(&local_64,param_1,this);
  FUN_00431ca0(&local_64);
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


