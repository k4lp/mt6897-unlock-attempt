// PROGRAM: account_auth.exe
// FUNCTION: FUN_00456db0 @ 00456db0
// DIRECT CALL TARGETS:
//   00456dfc -> FUN_00456a90 @ 00456a90
//   00456e0a -> FUN_00456bb0 @ 00456bb0
//   00456e14 -> FUN_00456cc0 @ 00456cc0
//   00456e21 -> FUN_0049558e @ 0049558e


void __fastcall FUN_00456db0(int *param_1,undefined4 *param_2)

{
  uint local_74 [4];
  uint local_64 [23];
  uint local_8;
  
  local_8 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  local_64[0] = 0x67452301;
  local_64[1] = 0xefcdab89;
  local_64[2] = 0x98badcfe;
  local_64[3] = 0x10325476;
  local_64[4] = 0;
  local_64[5] = 0;
  FUN_00456a90((int *)local_64,(int *)*param_2,param_2[1]);
  FUN_00456bb0(local_74,local_64);
  FUN_00456cc0(param_1,(int)local_74);
  FUN_0049558e(local_8 ^ (uint)&stack0xfffffffc);
  return;
}


