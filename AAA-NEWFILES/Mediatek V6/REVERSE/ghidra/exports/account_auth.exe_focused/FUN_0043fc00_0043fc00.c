// PROGRAM: account_auth.exe
// FUNCTION: FUN_0043fc00 @ 0043fc00
// DIRECT CALL TARGETS:
//   0043fc1b -> FUN_00402860 @ 00402860
//   0043fc2f -> FUN_00402860 @ 00402860
//   0043fc43 -> FUN_00402860 @ 00402860
//   0043fc4b -> FUN_00427db0 @ 00427db0


void __thiscall FUN_0043fc00(void *this,int *param_1,int *param_2,int *param_3)

{
  int iVar1;
  int *piVar2;
  int local_10 [3];
  
  if ((int *)((int)this + 0x130) != param_1) {
    FUN_00402860((int *)((int)this + 0x130),param_1,0,0xffffffff);
  }
  if ((int *)((int)this + 0x20) != param_2) {
    FUN_00402860((int *)((int)this + 0x20),param_2,0,0xffffffff);
  }
  if ((int *)((int)this + 0x38) != param_3) {
    FUN_00402860((int *)((int)this + 0x38),param_3,0,0xffffffff);
  }
  piVar2 = FUN_00427db0(local_10);
  iVar1 = piVar2[1];
  *(int *)((int)this + 0x1a0) = *piVar2;
  *(int *)((int)this + 0x1a4) = iVar1;
  return;
}


