// PROGRAM: flash.dll
// FUNCTION: flashtool_create_session @ 100020f0
// DIRECT CALL TARGETS:
//   10002111 -> FUN_10040330 @ 10040330
//   10002120 -> __security_check_cookie @ 1004e91f
//   10002143 -> __security_check_cookie @ 1004e91f


void flashtool_create_session(void)

{
  undefined1 local_c [4];
  uint local_8;
  
                    /* 0x20f0  3  flashtool_create_session */
  local_8 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  if (DAT_1010bd98 == (int *)0x0) {
    FUN_10040330(4,"Main log module is null.");
    __security_check_cookie(local_8 ^ (uint)&stack0xfffffffc);
    return;
  }
  (**(code **)(*DAT_1010bd98 + 0xc))(local_c);
  __security_check_cookie(local_8 ^ (uint)&stack0xfffffffc);
  return;
}


