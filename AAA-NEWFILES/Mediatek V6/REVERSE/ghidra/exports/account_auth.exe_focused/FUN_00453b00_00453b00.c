// PROGRAM: account_auth.exe
// FUNCTION: FUN_00453b00 @ 00453b00
// DIRECT CALL TARGETS:
//   00453b53 -> FUN_00453c20 @ 00453c20
//   00453b90 -> FUN_00402860 @ 00402860
//   00453ba3 -> FUN_00453c20 @ 00453c20
//   00453bd4 -> FUN_00402860 @ 00402860
//   00453bf9 -> FUN_00402860 @ 00402860


void ** __thiscall FUN_00453b00(void *this,void **param_1)

{
  void **ppvVar1;
  void **ppvVar2;
  int iVar3;
  undefined1 *this_00;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c2132;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  ppvVar1 = *(void ***)((int)this + 4);
  ppvVar2 = ExceptionList;
  if ((param_1 < ppvVar1) && (ppvVar2 = *(void ***)this, ppvVar2 <= param_1)) {
    iVar3 = (int)param_1 - (int)ppvVar2;
    ppvVar2 = (void **)(iVar3 * 0x2aaaaaab);
    if (ppvVar1 == *(void ***)((int)this + 8)) {
      ppvVar2 = (void **)FUN_00453c20(this);
    }
    this_00 = *(undefined1 **)((int)this + 4);
    param_1 = (void **)((iVar3 / 0x30) * 0x30 + *(int *)this);
    local_8 = 0;
    if (this_00 == (undefined1 *)0x0) goto LAB_00453bfe;
    *(undefined4 *)(this_00 + 0x14) = 0xf;
    *(undefined4 *)(this_00 + 0x10) = 0;
    *this_00 = 0;
    FUN_00402860(this_00,(int *)param_1,0,0xffffffff);
    local_8 = CONCAT31(local_8._1_3_,1);
  }
  else {
    if (ppvVar1 == *(void ***)((int)this + 8)) {
      ppvVar2 = (void **)FUN_00453c20(this);
    }
    this_00 = *(undefined1 **)((int)this + 4);
    local_8 = 2;
    if (this_00 == (undefined1 *)0x0) goto LAB_00453bfe;
    *(undefined4 *)(this_00 + 0x14) = 0xf;
    *(undefined4 *)(this_00 + 0x10) = 0;
    *this_00 = 0;
    FUN_00402860(this_00,(int *)param_1,0,0xffffffff);
    local_8 = CONCAT31(local_8._1_3_,3);
  }
  *(undefined4 *)(this_00 + 0x2c) = 0xf;
  *(undefined4 *)(this_00 + 0x28) = 0;
  this_00[0x18] = 0;
  ppvVar2 = (void **)FUN_00402860(this_00 + 0x18,(int *)(param_1 + 6),0,0xffffffff);
LAB_00453bfe:
  *(int *)((int)this + 4) = *(int *)((int)this + 4) + 0x30;
  ExceptionList = local_10;
  return ppvVar2;
}


