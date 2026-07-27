// PROGRAM: account_auth.exe
// FUNCTION: FUN_004c6060 @ 004c6060
// DIRECT CALL TARGETS:
//   004c6077 -> FUN_00402d40 @ 00402d40
//   004c6084 -> FUN_00403500 @ 00403500
//   004c608c -> FUN_00402d40 @ 00402d40
//   004c6092 -> FID_conflict:_free @ 00495d46


void FUN_004c6060(void)

{
  void *_Memory;
  undefined1 local_5;
  
  _Memory = DAT_004f81a0;
  if (0xf < DAT_004f81b4) {
    FUN_00402d40(&local_5);
    FUN_00403500();
    FUN_00402d40(&local_5);
    FID_conflict__free(_Memory);
  }
  DAT_004f81b4 = 0xf;
  DAT_004f81b0 = 0;
  DAT_004f81a0 = (void *)((uint)DAT_004f81a0 & 0xffffff00);
  return;
}


