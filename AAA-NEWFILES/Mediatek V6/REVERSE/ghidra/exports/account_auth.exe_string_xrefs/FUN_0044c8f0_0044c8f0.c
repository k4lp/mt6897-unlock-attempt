// PROGRAM: account_auth.exe
// FUNCTION: FUN_0044c8f0 @ 0044c8f0
// REFERENCED STRINGS:
//   nonce=


void __thiscall FUN_0044c8f0(void *this,undefined4 param_1,undefined4 param_2,void *param_3)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined8 *puVar3;
  uint in_stack_00000020;
  int local_104 [4];
  int local_f4 [22];
  undefined **local_9c [18];
  void *local_54;
  void *local_50;
  undefined4 local_4c;
  undefined4 local_48;
  void *local_44 [5];
  uint local_30;
  void *local_2c [4];
  undefined4 local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c1634;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_48 = 0;
  local_8 = 1;
  local_54 = this;
  FUN_004460a0(local_104);
  local_8._0_1_ = 2;
  piVar1 = FUN_00417720(local_f4,"nonce=");
  piVar1 = FUN_00426460(piVar1,param_1,param_2);
  piVar1 = FUN_00417720(piVar1,"&");
  FUN_0041eee0(piVar1,&param_3);
  *(undefined4 *)((int)this + 0x14) = 0xf;
  *(undefined4 *)((int)this + 0x10) = 0;
  *(undefined1 *)this = 0;
  local_48 = 1;
  puVar2 = FUN_00446200(local_104,local_44);
  local_8 = CONCAT31(local_8._1_3_,3);
  puVar3 = (undefined8 *)FUN_0044c600(local_2c,puVar2);
  if (this != puVar3) {
    if (0xf < *(uint *)((int)this + 0x14)) {
      FID_conflict__free(*(void **)this);
    }
    *(undefined4 *)((int)this + 0x14) = 0xf;
    *(undefined4 *)((int)this + 0x10) = 0;
    *(undefined1 *)this = 0;
    FUN_00402650(this,puVar3);
  }
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  local_8._0_1_ = 2;
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  if (0xf < local_30) {
    FID_conflict__free(local_44[0]);
  }
  local_50 = this;
  if (0xf < *(uint *)((int)this + 0x14)) {
    local_50 = *(void **)this;
  }
  local_4c = *(undefined4 *)((int)this + 0x10);
  FUN_00421750((int *)&local_50,this);
  local_8 = CONCAT31(local_8._1_3_,1);
  FUN_00446150((int)local_9c);
  local_9c[0] = std::ios_base::vftable;
  std::ios_base::_Ios_base_dtor((ios_base *)local_9c);
  if (0xf < in_stack_00000020) {
    FID_conflict__free(param_3);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


