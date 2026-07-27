// PROGRAM: account_auth.exe
// FUNCTION: FUN_00401f40 @ 00401f40
// DIRECT CALL TARGETS:
//   00401f4b -> FUN_00495d96 @ 00495d96


void FUN_00401f40(void)

{
  if (DAT_004fd048 == (undefined1 *)0x0) {
    DAT_004fd048 = (undefined1 *)FUN_00495d96(0x34);
    if (DAT_004fd048 != (undefined1 *)0x0) {
      *(undefined4 *)(DAT_004fd048 + 0x14) = 0xf;
      *(undefined4 *)(DAT_004fd048 + 0x10) = 0;
      *DAT_004fd048 = 0;
      *(undefined4 *)(DAT_004fd048 + 0x18) = 0;
      *(undefined4 *)(DAT_004fd048 + 0x1c) = 0;
      *(undefined4 *)(DAT_004fd048 + 0x20) = 0;
      *(undefined4 *)(DAT_004fd048 + 0x24) = 0;
      *(undefined4 *)(DAT_004fd048 + 0x28) = 0;
      *(undefined4 *)(DAT_004fd048 + 0x2c) = 0;
      DAT_004fd048[0x30] = 0;
      return;
    }
    DAT_004fd048 = (undefined1 *)0x0;
  }
  return;
}


