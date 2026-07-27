// PROGRAM: flash.dll
// FUNCTION: FUN_10008ed0 @ 10008ed0
// DIRECT CALL TARGETS:
//   10008ee2 -> FUN_10006ca0 @ 10006ca0
//   10008ef2 -> FUN_10040330 @ 10040330
//   10008f0b -> FUN_10040330 @ 10040330
//   10008f15 -> FUN_10008a60 @ 10008a60
//   10008f36 -> FUN_10040330 @ 10040330
//   10008f57 -> FUN_10040330 @ 10040330
//   10008f66 -> FUN_100070d0 @ 100070d0
//   10008f7e -> FUN_10040330 @ 10040330
//   10008f95 -> FUN_10040330 @ 10040330
//   10008fa4 -> FUN_10006e90 @ 10006e90
//   10008fcf -> FUN_10040330 @ 10040330
//   10008fde -> FUN_10007430 @ 10007430
//   10008fee -> FUN_10006e90 @ 10006e90
//   1000900d -> FUN_10008400 @ 10008400
//   1000902a -> FUN_1000c8c0 @ 1000c8c0
//   1000903a -> FUN_10040330 @ 10040330


int __thiscall FUN_10008ed0(void *this,int *param_1,int *param_2,int *param_3)

{
  int iVar1;
  char *pcVar2;
  byte local_d;
  uint auStack_c [2];
  
  iVar1 = FUN_10006ca0(this,&local_d);
  if (-1 < iVar1) {
    FUN_10040330(2,"Preloader exist. skip connection verification.");
    return 0;
  }
  FUN_10040330(2,"Print BROM log:");
  iVar1 = FUN_10008a60((int)this);
  if (iVar1 < 0) {
    if (iVar1 != -3) {
      return iVar1;
    }
    pcVar2 = "Not Support BROM LOG command.";
  }
  else {
    pcVar2 = "BROM log END.";
  }
  FUN_10040330(2,pcVar2);
  if (((param_2 == (int *)0x0) || (*param_2 == 0)) || (param_2[1] == 0)) {
    FUN_10040330(2,"No cert to send.");
  }
  else {
    FUN_10040330(2,"Send cert.");
    iVar1 = FUN_100070d0(this,*param_2,param_2[1]);
    if (iVar1 < 0) {
      return iVar1;
    }
  }
  auStack_c[0] = 0;
  FUN_10040330(2,"get security config.");
  iVar1 = FUN_10006e90(this,auStack_c);
  if ((-1 < iVar1) && ((auStack_c[0] & 6) != 0)) {
    if ((param_1 == (int *)0x0) || ((*param_1 == 0 || (param_1[1] == 0)))) {
      pcVar2 = (char *)((int)this + 0x14);
      FUN_1000c8c0(pcVar2,(uint *)"BROM said that Need AUTH file.",0x1e);
      if (0xf < *(uint *)((int)this + 0x28)) {
        pcVar2 = *(char **)pcVar2;
      }
      FUN_10040330(4,pcVar2);
      return -1;
    }
    FUN_10040330(2,"Send auth.");
    iVar1 = FUN_10007430(this,*param_1,param_1[1]);
    if ((((-1 < iVar1) && (iVar1 = FUN_10006e90(this,auStack_c), -1 < iVar1)) &&
        ((auStack_c[0] >> 1 & 1) != 0)) && (param_3 != (int *)0x0)) {
      iVar1 = FUN_10008400(this,param_3);
    }
  }
  return iVar1;
}


