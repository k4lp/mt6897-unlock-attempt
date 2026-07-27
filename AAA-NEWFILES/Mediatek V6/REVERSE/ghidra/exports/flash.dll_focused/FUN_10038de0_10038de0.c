// PROGRAM: flash.dll
// FUNCTION: FUN_10038de0 @ 10038de0
// DIRECT CALL TARGETS:
//   10038e4e -> FUN_1000c8c0 @ 1000c8c0
//   10038e7d -> FUN_10012ce0 @ 10012ce0
//   10038eae -> FUN_1000c8c0 @ 1000c8c0
//   10038ed2 -> FUN_10012ce0 @ 10012ce0
//   10038f1b -> FUN_1004ecc3 @ 1004ecc3
//   10038f55 -> FUN_1004ecc3 @ 1004ecc3
//   10038f71 -> FUN_100393d0 @ 100393d0
//   10038fb0 -> FUN_1000c8c0 @ 1000c8c0
//   10038fcf -> FUN_10012ce0 @ 10012ce0
//   10039002 -> FUN_1004ecc3 @ 1004ecc3
//   10039018 -> FUN_10039100 @ 10039100
//   1003905e -> FUN_1000c8c0 @ 1000c8c0
//   1003907d -> FUN_10012ce0 @ 10012ce0
//   100390ab -> FUN_1004ecc3 @ 1004ecc3
//   100390c5 -> FUN_10040330 @ 10040330
//   100390e2 -> FUN_100916ee @ 100916ee
//   100390e7 -> FUN_100916ee @ 100916ee
//   100390ec -> FUN_100916ee @ 100916ee
//   100390f1 -> FUN_100916ee @ 100916ee


undefined4 __fastcall
FUN_10038de0(undefined4 param_1,uint *param_2,uint *param_3,undefined4 param_4,undefined4 param_5)

{
  byte ***pppbVar1;
  uint uVar2;
  byte ****ppppbVar3;
  undefined4 uVar4;
  uint uVar5;
  byte ****ppppbVar6;
  uint *puVar7;
  char *pcVar8;
  byte ***local_5c [4];
  uint local_4c;
  uint local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  uint *local_34;
  uint local_30;
  byte ***local_2c [4];
  uint local_1c;
  uint local_18;
  char local_11;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_100c91c9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  local_34 = param_3;
  local_3c = 0;
  local_44 = param_4;
  local_40 = param_5;
  local_1c = 0;
  local_18 = 0xf;
  local_2c[0] = (byte ***)((uint)local_2c[0] & 0xffffff00);
  puVar7 = param_2;
  do {
    uVar2 = *puVar7;
    puVar7 = (uint *)((int)puVar7 + 1);
  } while ((char)uVar2 != '\0');
  local_38 = param_1;
  FUN_1000c8c0(local_2c,param_2,(int)puVar7 - ((int)param_2 + 1));
  pppbVar1 = local_2c[0];
  local_8 = 0;
  local_30 = 1;
  local_3c = 1;
  ppppbVar6 = local_2c;
  if (0xf < local_18) {
    ppppbVar6 = (byte ****)local_2c[0];
  }
  uVar2 = FUN_10012ce0((byte *)ppppbVar6,local_1c,(byte *)"FLASH-MODE-DA",0xd);
  ppppbVar6 = (byte ****)local_5c[0];
  if ((char)uVar2 == '\0') {
    local_4c = 0;
    local_48 = 0xf;
    local_5c[0] = (byte ***)((uint)local_5c[0] & 0xffffff00);
    puVar7 = param_2;
    do {
      uVar2 = *puVar7;
      puVar7 = (uint *)((int)puVar7 + 1);
    } while ((char)uVar2 != '\0');
    FUN_1000c8c0(local_5c,param_2,(int)puVar7 - ((int)param_2 + 1));
    ppppbVar6 = (byte ****)local_5c[0];
    ppppbVar3 = local_5c;
    if (0xf < local_48) {
      ppppbVar3 = (byte ****)local_5c[0];
    }
    local_30 = 3;
    uVar2 = FUN_10012ce0((byte *)ppppbVar3,local_4c,(byte *)"FLASH-MODE-DA-SRAM",0x12);
    if ((char)uVar2 == '\0') {
      local_11 = '\0';
      goto LAB_10038eea;
    }
  }
  local_11 = '\x01';
LAB_10038eea:
  if (((local_30 & 2) != 0) && (0xf < local_48)) {
    ppppbVar3 = ppppbVar6;
    if ((0xfff < local_48 + 1) &&
       (ppppbVar3 = (byte ****)ppppbVar6[-1],
       (byte *)0x1f < (byte *)((int)ppppbVar6 + (-4 - (int)ppppbVar3)))) {
                    /* WARNING: Subroutine does not return */
      FUN_100916ee();
    }
    FUN_1004ecc3(ppppbVar3);
  }
  local_8 = 0xffffffff;
  if (0xf < local_18) {
    ppppbVar6 = (byte ****)pppbVar1;
    if ((0xfff < local_18 + 1) &&
       (ppppbVar6 = (byte ****)pppbVar1[-1],
       (byte *)0x1f < (byte *)((int)pppbVar1 + (-4 - (int)ppppbVar6)))) {
                    /* WARNING: Subroutine does not return */
      FUN_100916ee();
    }
    FUN_1004ecc3(ppppbVar6);
  }
  if (local_11 != '\0') {
    uVar4 = FUN_100393d0(local_38,(char *)param_2,local_34,local_44,local_40);
    ExceptionList = local_10;
    return uVar4;
  }
  local_1c = 0;
  local_18 = 0xf;
  local_2c[0] = (byte ***)((uint)local_2c[0] & 0xffffff00);
  puVar7 = param_2;
  do {
    uVar2 = *puVar7;
    puVar7 = (uint *)((int)puVar7 + 1);
  } while ((char)uVar2 != '\0');
  FUN_1000c8c0(local_2c,param_2,(int)puVar7 - ((int)param_2 + 1));
  uVar2 = local_18;
  pppbVar1 = local_2c[0];
  ppppbVar6 = local_2c;
  if (0xf < local_18) {
    ppppbVar6 = (byte ****)local_2c[0];
  }
  uVar5 = FUN_10012ce0((byte *)ppppbVar6,local_1c,(byte *)"FLASH-MODE-XFLASH",0x11);
  local_11 = (char)uVar5;
  if (0xf < uVar2) {
    ppppbVar6 = (byte ****)pppbVar1;
    if ((0xfff < uVar2 + 1) &&
       (ppppbVar6 = (byte ****)pppbVar1[-1],
       (byte *)0x1f < (byte *)((int)pppbVar1 + (-4 - (int)ppppbVar6)))) {
                    /* WARNING: Subroutine does not return */
      FUN_100916ee();
    }
    FUN_1004ecc3(ppppbVar6);
  }
  if (local_11 != '\0') {
    uVar4 = FUN_10039100(local_34);
    ExceptionList = local_10;
    return uVar4;
  }
  local_1c = 0;
  local_18 = 0xf;
  local_2c[0] = (byte ***)((uint)local_2c[0] & 0xffffff00);
  puVar7 = param_2;
  do {
    uVar2 = *puVar7;
    puVar7 = (uint *)((int)puVar7 + 1);
  } while ((char)uVar2 != '\0');
  FUN_1000c8c0(local_2c,param_2,(int)puVar7 - ((int)param_2 + 1));
  uVar2 = local_18;
  pppbVar1 = local_2c[0];
  ppppbVar6 = local_2c;
  if (0xf < local_18) {
    ppppbVar6 = (byte ****)local_2c[0];
  }
  uVar5 = FUN_10012ce0((byte *)ppppbVar6,local_1c,(byte *)"FASTBOOT",8);
  if (0xf < uVar2) {
    ppppbVar6 = (byte ****)pppbVar1;
    if ((0xfff < uVar2 + 1) &&
       (ppppbVar6 = (byte ****)pppbVar1[-1],
       (byte *)0x1f < (byte *)((int)pppbVar1 + (-4 - (int)ppppbVar6)))) {
                    /* WARNING: Subroutine does not return */
      FUN_100916ee();
    }
    FUN_1004ecc3(ppppbVar6);
  }
  if ((char)uVar5 == '\0') {
    pcVar8 = "Unknown flash mode.";
  }
  else {
    pcVar8 = "NO implementation.";
  }
  FUN_10040330(4,pcVar8);
  ExceptionList = local_10;
  return 0xffffffff;
}


