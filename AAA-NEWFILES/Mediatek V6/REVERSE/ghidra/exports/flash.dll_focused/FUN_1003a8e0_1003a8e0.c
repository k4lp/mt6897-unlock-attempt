// PROGRAM: flash.dll
// FUNCTION: FUN_1003a8e0 @ 1003a8e0
// DIRECT CALL TARGETS:
//   1003a91d -> _memset @ 10085730
//   1003a930 -> _memset @ 10085730
//   1003a93e -> FUN_1001bf90 @ 1001bf90
//   1003a984 -> FUN_1000eb00 @ 1000eb00
//   1003a98e -> FUN_10030cc0 @ 10030cc0
//   1003a994 -> FUN_1000eb00 @ 1000eb00
//   1003a99e -> FUN_1000b600 @ 1000b600
//   1003a9a4 -> FUN_1000eb00 @ 1000eb00
//   1003a9b9 -> FUN_1000cc40 @ 1000cc40
//   1003aa0f -> FUN_1000c8c0 @ 1000c8c0
//   1003aa44 -> FUN_10012ce0 @ 10012ce0
//   1003aa8c -> FUN_1000c8c0 @ 1000c8c0
//   1003aaa3 -> FUN_1000c8c0 @ 1000c8c0
//   1003ab08 -> FUN_1000c8c0 @ 1000c8c0
//   1003ab65 -> FUN_1002a260 @ 1002a260
//   1003ab73 -> FUN_1002a2d0 @ 1002a2d0
//   1003aba3 -> FUN_1000c8c0 @ 1000c8c0
//   1003ac12 -> FUN_10085e10 @ 10085e10
//   1003ac34 -> FUN_10010950 @ 10010950
//   1003ac55 -> FUN_10040330 @ 10040330
//   1003ac80 -> FUN_100384c0 @ 100384c0
//   1003aca0 -> FUN_10010280 @ 10010280
//   1003acaf -> FUN_1000ae10 @ 1000ae10
//   1003acea -> FUN_1004ecc3 @ 1004ecc3
//   1003ad03 -> FUN_1004df80 @ 1004df80
//   1003ad0f -> FUN_10033d00 @ 10033d00
//   1003ad64 -> FUN_1000c8c0 @ 1000c8c0
//   1003ad9a -> FUN_1000cb70 @ 1000cb70
//   1003ade8 -> FUN_1004ecc3 @ 1004ecc3
//   1003ae11 -> FUN_10029f70 @ 10029f70
//   1003ae25 -> FUN_10040330 @ 10040330
//   1003ae61 -> FUN_1004ecc3 @ 1004ecc3
//   1003ae9f -> FUN_1004ecc3 @ 1004ecc3
//   1003aec8 -> FUN_10019ae0 @ 10019ae0
//   1003af0e -> __security_check_cookie @ 1004e91f
//   1003af17 -> FUN_100916ee @ 100916ee
//   1003af1c -> FUN_100916ee @ 100916ee
//   1003af21 -> FUN_100916ee @ 100916ee
//   1003af26 -> FUN_100916ee @ 100916ee


void __cdecl FUN_1003a8e0(int *param_1,int *param_2)

{
  char cVar1;
  undefined1 uVar2;
  int *piVar3;
  int iVar4;
  uint ****ppppuVar5;
  uint uVar6;
  uint *puVar7;
  uint ****ppppuVar8;
  undefined4 *puVar9;
  int *piVar10;
  void *pvVar11;
  uint *puVar12;
  char *unaff_EBX;
  undefined4 unaff_ESI;
  undefined *puVar13;
  undefined4 uVar14;
  char *pcVar15;
  uint uVar16;
  uint local_368;
  undefined4 local_364;
  int *local_360;
  int *local_35c;
  int local_358 [4];
  int local_348 [2];
  undefined1 local_340 [12];
  uint local_334 [35];
  uint ***local_2a8 [4];
  uint local_298;
  uint local_294;
  void *local_290 [4];
  undefined4 local_280;
  uint local_27c;
  int local_278 [3];
  uint ***local_26c [4];
  int local_25c;
  uint local_258;
  undefined4 local_254;
  uint local_54 [16];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_100c934f;
  local_10 = ExceptionList;
  local_14 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_8 = 0;
  _memset(local_54,0,0x40);
  _memset(local_358,0,0xb0);
  FUN_1001bf90(local_358);
  local_8._0_1_ = 1;
  pcVar15 = "</target_file></arg></da>";
  uVar14 = 0x40;
  puVar13 = &DAT_100e7e3c;
  puVar12 = (uint *)((int)local_334 + *(int *)(local_348[0] + 4));
  *puVar12 = *puVar12 & 0xfffff9ff | 0x800;
  piVar3 = FUN_1000eb00(local_348,
                        "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version><command>CMD:CAN-HIGHER-USB-SPEED</command><arg><target_file>MEM://0x"
                       );
  piVar3 = FUN_10030cc0(piVar3,puVar13,uVar14);
  piVar3 = FUN_1000eb00(piVar3,pcVar15);
  piVar3 = FUN_1000b600(piVar3,unaff_ESI);
  FUN_1000eb00(piVar3,unaff_EBX);
  FUN_1000cc40(local_340,(undefined1 *)local_290);
  local_8._0_1_ = 2;
  iVar4 = (**(code **)(*(int *)param_1[10] + 0xc))();
  local_298 = 0;
  local_294 = 0xf;
  local_2a8[0] = (uint ***)((uint)local_2a8[0] & 0xffffff00);
  local_8._0_1_ = 3;
  FUN_1000c8c0(local_2a8,local_54,0x40);
  ppppuVar8 = (uint ****)local_2a8[0];
  if (iVar4 != -3) {
    ppppuVar5 = local_2a8;
    if (0xf < local_294) {
      ppppuVar5 = (uint ****)local_2a8[0];
    }
    uVar6 = FUN_10012ce0((byte *)ppppuVar5,local_298,&DAT_100e8228,3);
    if ((char)uVar6 != '\0') {
      if (iVar4 < 0) {
        local_35c = param_1;
        puVar7 = (uint *)(**(code **)(*(int *)param_1[10] + 0x10))();
        local_360 = (int *)((int)puVar7 + 1);
        puVar12 = puVar7;
        do {
          uVar6 = *puVar12;
          puVar12 = (uint *)((int)puVar12 + 1);
        } while ((char)uVar6 != '\0');
        FUN_1000c8c0(local_35c + 0x19,puVar7,(int)puVar12 - (int)local_360);
      }
      else {
        uVar14 = 0x1003aaa8;
        FUN_1000c8c0(local_290,
                     (uint *)
                     "<?xml version=\"1.0\" encoding=\"utf-8\"?><da><version>1.0</version><command>CMD:SWITCH-HIGHER-USB-SPEED</command><arg></arg></da>"
                     ,0x7e);
        iVar4 = (**(code **)(*(int *)param_1[10] + 0xc))();
        if (iVar4 < 0) {
          local_360 = param_1;
          puVar7 = (uint *)(**(code **)(*(int *)param_1[10] + 0x10))();
          local_35c = (int *)((int)puVar7 + 1);
          puVar12 = puVar7;
          do {
            uVar6 = *puVar12;
            puVar12 = (uint *)((int)puVar12 + 1);
          } while ((char)uVar6 != '\0');
          FUN_1000c8c0(local_360 + 0x19,puVar7,(int)puVar12 - (int)local_35c);
        }
        else {
          (**(code **)(*(int *)param_1[10] + 4))();
          uVar6 = 0x1003ab22;
          (**(code **)(*(int *)param_1[6] + 0x14))();
          local_278[0] = 0;
          local_278[1] = 0;
          local_278[2] = 0;
          uVar16 = 1;
          local_8._0_1_ = 7;
          FUN_1002a260((uint *)&stack0xfffffc78,(uint *)&DAT_100e7318);
          FUN_1002a2d0(local_278,param_1,(uint *)ppppuVar5,uVar14,uVar6,uVar16);
          local_25c = 0;
          local_258 = 0xf;
          local_26c[0] = (uint ***)((uint)local_26c[0] & 0xffffff00);
          FUN_1000c8c0(local_26c,(uint *)"COM://",6);
          local_8._0_1_ = 8;
          if (2 < (uint)((local_278[1] - local_278[0]) / 0x18)) {
            puVar12 = (uint *)(local_278[0] + 0x30);
            if (0xf < *(uint *)(local_278[0] + 0x44)) {
              puVar12 = *(uint **)(local_278[0] + 0x30);
            }
            uVar6 = *(uint *)(local_278[0] + 0x40);
            if (local_258 - local_25c < uVar6) {
              local_35c = (int *)((uint)local_35c & 0xffffff00);
              FUN_10010950(local_26c,uVar6,local_35c,puVar12,uVar6);
            }
            else {
              ppppuVar8 = local_26c;
              if (0xf < local_258) {
                ppppuVar8 = (uint ****)local_26c[0];
              }
              puVar7 = (uint *)((int)ppppuVar8 + local_25c);
              local_25c = local_25c + uVar6;
              FUN_10085e10(puVar7,puVar12,uVar6);
              *(undefined1 *)((int)puVar7 + uVar6) = 0;
            }
          }
          FUN_10040330(2,"Scan new COM: %s");
          ppppuVar8 = local_26c;
          if (0xf < local_258) {
            ppppuVar8 = (uint ****)local_26c[0];
          }
          iVar4 = FUN_100384c0((uint *)ppppuVar8,(int)&local_254,0x200,15000,0);
          if (iVar4 < 0) {
            piVar3 = FUN_10010280((undefined4 *)&stack0xfffffc84,(uint *)"Cannot find:",
                                  (uint *)local_26c);
            FUN_1000ae10(param_1 + 0x19,piVar3);
            if (0xf < local_368) {
              piVar10 = piVar3;
              if ((0xfff < local_368 + 1) &&
                 (piVar10 = (int *)piVar3[-1], 0x1f < (uint)((int)piVar3 + (-4 - (int)piVar10)))) {
                    /* WARNING: Subroutine does not return */
                FUN_100916ee();
              }
              FUN_1004ecc3(piVar10);
            }
          }
          else {
            puVar9 = (undefined4 *)FUN_1004df80(&local_364,&local_254);
            FUN_10033d00(param_1 + 6,puVar9);
            piVar3 = local_360;
            local_8._0_1_ = 10;
            if (local_360 != (int *)0x0) {
              LOCK();
              iVar4 = local_360[1] + -1;
              local_360[1] = iVar4;
              UNLOCK();
              if (iVar4 == 0) {
                (**(code **)*local_360)();
                LOCK();
                piVar10 = piVar3 + 2;
                iVar4 = *piVar10 + -1;
                *piVar10 = iVar4;
                UNLOCK();
                if (iVar4 == 0) {
                  (**(code **)(*piVar3 + 4))();
                }
              }
            }
            pcVar15 = (char *)&local_254;
            local_8._0_1_ = 8;
            do {
              cVar1 = *pcVar15;
              pcVar15 = pcVar15 + 1;
            } while (cVar1 != '\0');
            FUN_1000c8c0(param_1,&local_254,(int)pcVar15 - ((int)&local_254 + 1));
            iVar4 = (**(code **)(*(int *)param_1[6] + 0xc))();
            if (-1 < iVar4) {
              puVar9 = (undefined4 *)param_1[8];
              FUN_1000cb70(&stack0xfffffc80,param_1 + 6);
              (**(code **)*puVar9)();
              (*(code *)**(undefined4 **)param_1[10])();
            }
          }
          local_8._0_1_ = 7;
          if (0xf < local_258) {
            ppppuVar8 = (uint ****)local_26c[0];
            if ((0xfff < local_258 + 1) &&
               (ppppuVar8 = (uint ****)local_26c[0][-1],
               0x1f < (uint)((int)local_26c[0] + (-4 - (int)ppppuVar8)))) {
                    /* WARNING: Subroutine does not return */
              FUN_100916ee();
            }
            FUN_1004ecc3(ppppuVar8);
          }
          local_25c = 0;
          local_258 = 0xf;
          local_26c[0] = (uint ***)((uint)local_26c[0] & 0xffffff00);
          FUN_10029f70(local_278);
          ppppuVar8 = (uint ****)local_2a8[0];
        }
      }
      goto LAB_1003ae2f;
    }
  }
  FUN_10040330(2,"Device do not support USB higher speed.");
LAB_1003ae2f:
  local_8._0_1_ = 2;
  uVar2 = (undefined1)local_8;
  local_8._0_1_ = 2;
  if (0xf < local_294) {
    ppppuVar5 = ppppuVar8;
    if ((0xfff < local_294 + 1) &&
       (ppppuVar5 = (uint ****)ppppuVar8[-1],
       (byte *)0x1f < (byte *)((int)ppppuVar8 + (-4 - (int)ppppuVar5)))) {
      local_8._0_1_ = uVar2;
                    /* WARNING: Subroutine does not return */
      FUN_100916ee();
    }
    FUN_1004ecc3(ppppuVar5);
  }
  local_8 = CONCAT31(local_8._1_3_,1);
  if (0xf < local_27c) {
    pvVar11 = local_290[0];
    if ((0xfff < local_27c + 1) &&
       (pvVar11 = *(void **)((int)local_290[0] + -4),
       0x1f < (uint)((int)local_290[0] + (-4 - (int)pvVar11)))) {
                    /* WARNING: Subroutine does not return */
      FUN_100916ee();
    }
    FUN_1004ecc3(pvVar11);
  }
  local_280 = 0;
  local_27c = 0xf;
  local_290[0] = (void *)((uint)local_290[0] & 0xffffff00);
  FUN_10019ae0(local_358);
  local_8 = 0xc;
  if (param_2 != (int *)0x0) {
    LOCK();
    iVar4 = param_2[1] + -1;
    param_2[1] = iVar4;
    UNLOCK();
    if (iVar4 == 0) {
      (**(code **)*param_2)();
      LOCK();
      piVar3 = param_2 + 2;
      iVar4 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*param_2 + 4))();
      }
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


