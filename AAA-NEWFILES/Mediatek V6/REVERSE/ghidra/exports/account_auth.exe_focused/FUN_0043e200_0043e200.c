// PROGRAM: account_auth.exe
// FUNCTION: FUN_0043e200 @ 0043e200
// DIRECT CALL TARGETS:
//   0043e235 -> FUN_0043e3e0 @ 0043e3e0
//   0043e255 -> FUN_004467f0 @ 004467f0
//   0043e331 -> FUN_00402b40 @ 00402b40
//   0043e358 -> FUN_0043ef90 @ 0043ef90
//   0043e376 -> FID_conflict:_free @ 00495d46
//   0043e39f -> FUN_00402650 @ 00402650
//   0043e3ad -> FID_conflict:_free @ 00495d46
//   0043e3cb -> FUN_0049558e @ 0049558e


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0043e200(void)

{
  undefined8 *puVar1;
  undefined4 *local_2c [5];
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c00d6;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  FUN_0043e3e0(&DAT_004fe398);
  local_8 = 0;
  DAT_004fe4a8 = 0;
  _DAT_004fe4ac = 0;
  DAT_004fe4a8 = FUN_004467f0();
  DAT_004fe4c4 = 0xf;
  _DAT_004fe4c0 = 0;
  DAT_004fe4b0._0_1_ = 0;
  DAT_004fe4dc = 0xf;
  _DAT_004fe4d8 = 0;
  DAT_004fe4c8 = (void *)((uint)DAT_004fe4c8 & 0xffffff00);
  DAT_004fe4f4 = 0xf;
  _DAT_004fe4f0 = 0;
  DAT_004fe4e0._0_1_ = 0;
  DAT_004fe50c = 0xf;
  _DAT_004fe508 = 0;
  DAT_004fe4f8._0_1_ = 0;
  DAT_004fe524 = 7;
  _DAT_004fe520 = 0;
  DAT_004fe510._0_2_ = 0;
  DAT_004fe528 = 0;
  _DAT_004fe52c = 0;
  _DAT_004fe530 = 0;
  local_8._0_1_ = 7;
  _DAT_004fe538 = 0;
  _DAT_004fe540 = 0;
  DAT_004fe548 = 0;
  DAT_004fe560 = 0xf;
  _DAT_004fe55c = 0;
  DAT_004fe54c._0_1_ = 0;
  FUN_00402b40(&DAT_004fe54c,(int *)&DAT_004da2dd,0);
  DAT_004fe578 = 0xf;
  _DAT_004fe574 = 0;
  DAT_004fe564._0_1_ = 0;
  local_8 = CONCAT31(local_8._1_3_,9);
  puVar1 = (undefined8 *)FUN_0043ef90(local_2c);
  if ((void **)puVar1 != &DAT_004fe4c8) {
    if (0xf < DAT_004fe4dc) {
      FID_conflict__free(DAT_004fe4c8);
    }
    DAT_004fe4dc = 0xf;
    _DAT_004fe4d8 = 0;
    DAT_004fe4c8 = (void *)((uint)DAT_004fe4c8 & 0xffffff00);
    FUN_00402650(&DAT_004fe4c8,puVar1);
  }
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


