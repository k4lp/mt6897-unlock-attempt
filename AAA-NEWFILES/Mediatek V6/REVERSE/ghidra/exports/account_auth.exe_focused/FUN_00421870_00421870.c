// PROGRAM: account_auth.exe
// FUNCTION: FUN_00421870 @ 00421870
// DIRECT CALL TARGETS:
//   004218d5 -> FUN_00402a90 @ 00402a90
//   004218ea -> FUN_0042f7b0 @ 0042f7b0
//   00421920 -> FUN_00402a90 @ 00402a90
//   0042192f -> FUN_00420780 @ 00420780
//   00421957 -> FID_conflict:_free @ 00495d46
//   00421974 -> FUN_0049558e @ 0049558e


void __fastcall FUN_00421870(undefined4 *param_1,uint ****param_2)

{
  uint ***pppuVar1;
  uint uVar2;
  uint ***pppuVar3;
  uint *****pppppuVar4;
  uint ****local_2c [4];
  uint ***local_1c;
  uint ***local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004bd668;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_18 = (uint ***)0xf;
  local_1c = (uint ***)0x0;
  local_2c[0] = (uint ****)((uint)local_2c[0] & 0xffffff00);
  local_8 = 0;
  uVar2 = ((uint)param_1[1] >> 2) * 3 + 2;
  if (uVar2 == 0) {
                    /* WARNING: Ignoring partial resolution of indirect */
    local_2c[0]._0_1_ = 0;
    local_1c = (uint ***)0x0;
  }
  else {
    FUN_00402a90(local_2c,uVar2,0);
  }
  pppppuVar4 = local_2c;
  if ((uint ***)0xf < local_18) {
    pppppuVar4 = (uint *****)local_2c[0];
  }
  pppuVar3 = (uint ***)FUN_0042f7b0((uint *)pppppuVar4,(uint *)*param_1,param_1[1]);
  if (pppuVar3 != (uint ***)0xffffffff) {
    if (local_1c < pppuVar3) {
      FUN_00402a90(local_2c,(int)pppuVar3 - (int)local_1c,0);
    }
    else {
      pppppuVar4 = local_2c;
      if ((uint ***)0xf < local_18) {
        pppppuVar4 = (uint *****)local_2c[0];
      }
      local_1c = pppuVar3;
      *(undefined1 *)((int)pppppuVar4 + (int)pppuVar3) = 0;
    }
    if ((uint *****)param_2 != local_2c) {
      FUN_00420780(param_2,(undefined8 *)local_2c);
      pppuVar3 = param_2[4];
      param_2[4] = local_1c;
      pppuVar1 = param_2[5];
      param_2[5] = local_18;
      local_1c = pppuVar3;
      local_18 = pppuVar1;
    }
  }
  if ((uint ***)0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


