// PROGRAM: account_auth.exe
// FUNCTION: FUN_00448430 @ 00448430
// DIRECT CALL TARGETS:
//   0044847d -> FUN_00402860 @ 00402860
//   004484a6 -> FUN_00402860 @ 00402860
//   004484bb -> FUN_0044cb60 @ 0044cb60


undefined8 * __fastcall FUN_00448430(undefined8 *param_1,int *param_2,int *param_3)

{
  uint in_stack_ffffffa8;
  undefined4 *puVar1;
  undefined1 local_40 [16];
  undefined4 local_30;
  undefined4 local_2c;
  uint uStack_28;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c0f58;
  local_10 = ExceptionList;
  uStack_28 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_2c = 0xf;
  local_30 = 0;
  local_40[0] = 0;
  FUN_00402860(local_40,param_2,0,0xffffffff);
  local_8 = 0;
  puVar1 = (undefined4 *)(in_stack_ffffffa8 & 0xffffff00);
  FUN_00402860(&stack0xffffffa8,param_3,0,0xffffffff);
  local_8 = 0xffffffff;
  FUN_0044cb60(param_1,"0102030405060708",1,puVar1);
  ExceptionList = local_10;
  return param_1;
}


