// PROGRAM: SLA_Challenge1.dll
// FUNCTION: can_flash @ 1000b930
// DIRECT CALL TARGETS:
//   1000b948 -> FUN_10009d50 @ 10009d50
//   1000b96b -> FUN_10009cd0 @ 10009cd0


/* __stdcall can_flash,4 */

undefined4 can_flash(void)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  undefined4 local_c;
  int local_8;
  
                    /* 0xb930  8  _can_flash@4 */
  local_c = 4;
  bVar1 = FUN_10009d50(&DAT_10042414,(int)&local_c,4);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    local_8 = 0;
    bVar1 = FUN_10009cd0(&DAT_10042414,(int)&local_8,4);
    if (bVar1) {
      if (local_8 == 0) {
        uVar2 = 0;
      }
      else if (local_8 == 1) {
        uVar2 = 1;
      }
      else {
        uVar2 = 0xfffffffd;
      }
    }
    else {
      uVar2 = 0xfffffffe;
    }
  }
  return uVar2;
}


