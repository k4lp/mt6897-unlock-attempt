// PROGRAM: account_auth.exe
// FUNCTION: FUN_00443560 @ 00443560
// REFERENCED STRINGS:
//   https://unlock.update.miui.com
//   https://ru-unlock.update.intl.miui.com
//   https://in-unlock.update.intl.miui.com
//   https://eu-unlock.update.intl.miui.com
//   https://unlock.update.intl.miui.com


void __thiscall FUN_00443560(void *this,byte *param_1)

{
  bool bVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  byte **ppbVar5;
  uint in_stack_00000014;
  uint in_stack_00000018;
  uint in_stack_ffffffbc;
  byte *pbVar6;
  char *pcVar7;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c0871;
  local_10 = ExceptionList;
  uVar3 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_8 = 1;
  *(undefined4 *)((int)this + 0x14) = 0xf;
  *(undefined4 *)((int)this + 0x10) = 0;
  *(undefined1 *)this = 0;
  ppbVar5 = &param_1;
  if (0xf < in_stack_00000018) {
    ppbVar5 = (byte **)param_1;
  }
  uVar4 = 2;
  if (in_stack_00000014 < 2) {
    uVar4 = in_stack_00000014;
  }
  uVar4 = FUN_00403510((byte *)ppbVar5,&DAT_004de87c,uVar4);
  if (((uVar4 == 0) && (1 < in_stack_00000014)) && (in_stack_00000014 == 2)) {
    FUN_00402b40(this,(int *)"https://unlock.update.miui.com",0x1e);
  }
  else {
    bVar1 = FUN_00404a30((byte *)&param_1,&DAT_004de900);
    if (bVar1) {
      FUN_00402b40(this,(int *)"https://in-unlock.update.intl.miui.com",0x26);
    }
    else {
      bVar1 = FUN_00404a30((byte *)&param_1,&DAT_004de8d4);
      if (bVar1) {
        FUN_00402b40(this,(int *)"https://ru-unlock.update.intl.miui.com",0x26);
      }
      else {
        pbVar6 = (byte *)(in_stack_ffffffbc & 0xffffff00);
        FUN_00402860(&stack0xffffffbc,(int *)&param_1,0,0xffffffff);
        cVar2 = FUN_004436c0(pbVar6);
        if (cVar2 == '\0') {
          pcVar7 = "https://unlock.update.intl.miui.com";
        }
        else {
          pcVar7 = "https://eu-unlock.update.intl.miui.com";
        }
        FUN_00407e60(this,(int *)pcVar7);
      }
    }
  }
  if (0xf < in_stack_00000018) {
    FID_conflict__free(param_1);
  }
  ExceptionList = local_10;
  FUN_0049558e(uVar3 ^ (uint)&stack0xfffffffc);
  return;
}


