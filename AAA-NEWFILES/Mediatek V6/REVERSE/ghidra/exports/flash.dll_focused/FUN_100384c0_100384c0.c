// PROGRAM: flash.dll
// FUNCTION: FUN_100384c0 @ 100384c0
// DIRECT CALL TARGETS:
//   1003852e -> FUN_1000c8c0 @ 1000c8c0
//   10038543 -> FUN_100358c0 @ 100358c0
//   10038554 -> FUN_10040330 @ 10040330
//   10038571 -> FUN_10035860 @ 10035860
//   10038584 -> FUN_10035860 @ 10035860
//   100385a3 -> FUN_1004e250 @ 1004e250
//   10038637 -> FUN_1004ecc3 @ 1004ecc3
//   10038679 -> FUN_1004ecc3 @ 1004ecc3
//   100386a9 -> FUN_1004ecc3 @ 1004ecc3
//   100386cb -> __security_check_cookie @ 1004e91f
//   100386d4 -> FUN_100916ee @ 100916ee
//   100386d9 -> FUN_100916ee @ 100916ee
//   100386de -> FUN_100916ee @ 100916ee


void __fastcall
FUN_100384c0(uint *param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  int *piVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  uint *puVar5;
  undefined4 ****ppppuVar6;
  uint ****ppppuVar7;
  void *pvVar8;
  uint ***local_64 [5];
  uint local_50;
  void *local_4c [4];
  undefined4 local_3c;
  uint local_38;
  undefined4 ***local_34 [4];
  int local_24;
  uint local_20;
  undefined8 local_1c;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_100c9120;
  local_10 = ExceptionList;
  local_14 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  if (((param_1 != (uint *)0x0) && (param_2 != 0)) && ((char)*param_1 != '\0')) {
    local_3c = 0;
    local_38 = 0xf;
    local_4c[0] = (void *)((uint)local_4c[0] & 0xffffff00);
    puVar5 = param_1;
    do {
      uVar2 = *puVar5;
      puVar5 = (uint *)((int)puVar5 + 1);
    } while ((char)uVar2 != '\0');
    FUN_1000c8c0(local_4c,param_1,(int)puVar5 - ((int)param_1 + 1));
    local_8 = 0;
    iVar4 = FUN_100358c0(local_4c,&DAT_100e7c68);
    if (iVar4 == -1) {
      FUN_10040330(4,"symbolic_clue not valid. format [COM://COM1]");
    }
    else {
      FUN_10035860(local_4c,(undefined1 *)local_64,0,iVar4 + 3U);
      local_8._0_1_ = 1;
      FUN_10035860(local_4c,(undefined1 *)local_34,iVar4 + 3U,0xffffffff);
      local_8._0_1_ = 2;
      ppppuVar7 = local_64;
      if (0xf < local_50) {
        ppppuVar7 = (uint ****)local_64[0];
      }
      local_1c = 0;
      FUN_1004e250(&local_1c,(uint *)ppppuVar7);
      local_8._0_1_ = 3;
      if ((int *)local_1c != (int *)0x0) {
        if (local_24 == 0) {
          ppppuVar6 = (undefined4 ****)0x0;
        }
        else {
          ppppuVar6 = local_34;
          if (0xf < local_20) {
            ppppuVar6 = (undefined4 ****)local_34[0];
          }
        }
        (**(code **)(*(int *)local_1c + 0xc))(ppppuVar6,param_2,param_3,param_4,param_5);
      }
      local_8 = CONCAT31(local_8._1_3_,5);
      piVar3 = local_1c._4_4_;
      if (local_1c._4_4_ != (int *)0x0) {
        LOCK();
        iVar4 = local_1c._4_4_[1] + -1;
        local_1c._4_4_[1] = iVar4;
        UNLOCK();
        if (iVar4 == 0) {
          (**(code **)*local_1c._4_4_)();
          LOCK();
          piVar1 = piVar3 + 2;
          iVar4 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            (**(code **)(*piVar3 + 4))();
          }
        }
      }
      if (0xf < local_20) {
        ppppuVar6 = (undefined4 ****)local_34[0];
        if ((0xfff < local_20 + 1) &&
           (ppppuVar6 = (undefined4 ****)local_34[0][-1],
           0x1f < (uint)((int)local_34[0] + (-4 - (int)ppppuVar6)))) {
                    /* WARNING: Subroutine does not return */
          FUN_100916ee();
        }
        FUN_1004ecc3(ppppuVar6);
      }
      local_24 = 0;
      local_20 = 0xf;
      local_34[0] = (undefined4 ***)((uint)local_34[0] & 0xffffff00);
      if (0xf < local_50) {
        ppppuVar7 = (uint ****)local_64[0];
        if ((0xfff < local_50 + 1) &&
           (ppppuVar7 = (uint ****)local_64[0][-1],
           0x1f < (uint)((int)local_64[0] + (-4 - (int)ppppuVar7)))) {
                    /* WARNING: Subroutine does not return */
          FUN_100916ee();
        }
        FUN_1004ecc3(ppppuVar7);
      }
    }
    if (0xf < local_38) {
      pvVar8 = local_4c[0];
      if ((0xfff < local_38 + 1) &&
         (pvVar8 = *(void **)((int)local_4c[0] + -4),
         0x1f < (uint)((int)local_4c[0] + (-4 - (int)pvVar8)))) {
                    /* WARNING: Subroutine does not return */
        FUN_100916ee();
      }
      FUN_1004ecc3(pvVar8);
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


