// PROGRAM: account_auth.exe
// FUNCTION: FUN_00448900 @ 00448900
// DIRECT CALL TARGETS:
//   0044893a -> FUN_00448ff0 @ 00448ff0
//   0044896c -> FUN_00449200 @ 00449200


undefined4 * __fastcall FUN_00448900(undefined4 *param_1,int *param_2)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c1009;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  local_8 = 0;
  FUN_00448ff0(param_1,param_2);
  local_8 = 0;
  FUN_00449200((void **)*param_1,(void **)param_1[1],(param_1[1] - (int)*param_1) / 0x30,param_1);
  ExceptionList = local_10;
  return param_1;
}


