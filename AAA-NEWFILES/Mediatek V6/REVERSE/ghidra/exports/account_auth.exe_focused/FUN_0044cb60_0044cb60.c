// PROGRAM: account_auth.exe
// FUNCTION: FUN_0044cb60 @ 0044cb60
// DIRECT CALL TARGETS:
//   0044cbe6 -> Ordinal_961 @ EXTERNAL:00000174
//   0044cc0b -> FUN_0044ca90 @ 0044ca90
//   0044cc37 -> _malloc @ 00496120
//   0044cc4b -> FUN_0049a840 @ 0049a840
//   0044cc53 -> Ordinal_2927 @ EXTERNAL:00000186
//   0044cc7f -> Ordinal_2894 @ EXTERNAL:00000175
//   0044cca6 -> Ordinal_276 @ EXTERNAL:00000177
//   0044ccc6 -> Ordinal_2660 @ EXTERNAL:00000179
//   0044ccf1 -> FUN_00447a90 @ 00447a90
//   0044cd0e -> FUN_0044d080 @ 0044d080
//   0044cd24 -> FID_conflict:_free @ 00495d46
//   0044cd40 -> FUN_00402650 @ 00402650
//   0044cd52 -> FID_conflict:_free @ 00495d46
//   0044cd5a -> FUN_0044ce36 @ 0044ce36
//   0044cd7b -> FUN_0044ca90 @ 0044ca90
//   0044cda5 -> Ordinal_3067 @ EXTERNAL:00000181
//   0044cdca -> Ordinal_266 @ EXTERNAL:00000170
//   0044cdea -> Ordinal_264 @ EXTERNAL:00000185
//   0044ce0a -> FUN_00407e60 @ 00407e60
//   0044ce1a -> FID_conflict:_free @ 004960e8
//   0044ce22 -> FUN_0044ce36 @ 0044ce36


void __fastcall FUN_0044cb60(undefined8 *param_1,undefined4 param_2,int param_3,undefined4 *param_4)

{
  int iVar1;
  uint *_Memory;
  undefined4 uVar2;
  undefined4 **ppuVar3;
  undefined8 *puVar4;
  undefined4 *puVar5;
  size_t sVar6;
  size_t in_stack_00000018;
  uint in_stack_0000001c;
  undefined4 *in_stack_00000020;
  size_t in_stack_00000030;
  uint in_stack_00000034;
  uint uStack_100;
  uint *local_e4;
  undefined4 local_e0;
  size_t local_dc;
  void *local_d8;
  int local_d4;
  void *local_d0;
  int local_cc;
  undefined1 local_c8 [148];
  void *local_34 [5];
  uint local_20;
  uint local_1c;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c1692;
  local_10 = ExceptionList;
  uStack_100 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_100;
  ExceptionList = &local_10;
  local_8 = 2;
  *(undefined4 *)((int)param_1 + 0x14) = 0xf;
  *(undefined4 *)(param_1 + 2) = 0;
  *(undefined1 *)param_1 = 0;
  local_d0 = (void *)0x0;
  local_d8 = (void *)0x0;
  local_e0 = param_2;
  local_1c = uStack_100;
  Ordinal_961(local_c8);
  puVar5 = &stack0x00000020;
  if (0xf < in_stack_00000034) {
    puVar5 = in_stack_00000020;
  }
  iVar1 = FUN_0044ca90((int)puVar5,in_stack_00000030,&local_d0,(int *)&local_e4);
  if (iVar1 == 0) {
    local_8 = CONCAT31(local_8._1_3_,3);
    sVar6 = (((int)(((int)in_stack_00000018 >> 0x1f & 0xfU) + in_stack_00000018) >> 4) + 1) * 0x10;
    local_dc = sVar6;
    _Memory = _malloc(sVar6);
    local_e4 = _Memory;
    FUN_0049a840(_Memory,0,sVar6);
    uVar2 = Ordinal_2927();
    if (param_3 == 1) {
      Ordinal_2894(local_c8,uVar2,0,local_d0,local_e0);
      ppuVar3 = &param_4;
      if (0xf < in_stack_0000001c) {
        ppuVar3 = (undefined4 **)param_4;
      }
      Ordinal_276(local_c8,_Memory,&local_cc,ppuVar3,in_stack_00000018);
      Ordinal_2660(local_c8,local_cc + (int)_Memory,&local_d4);
      if ((int)sVar6 < local_d4 + local_cc) {
        FUN_00447a90();
      }
      puVar4 = (undefined8 *)FUN_0044d080((undefined1 *)local_34,(int)_Memory,local_d4 + local_cc);
      if (param_1 != puVar4) {
        if (0xf < *(uint *)((int)param_1 + 0x14)) {
          FID_conflict__free(*(void **)param_1);
        }
        *(undefined4 *)((int)param_1 + 0x14) = 0xf;
        *(undefined4 *)(param_1 + 2) = 0;
        *(undefined1 *)param_1 = 0;
        FUN_00402650(param_1,puVar4);
      }
      if (0xf < local_20) {
        FID_conflict__free(local_34[0]);
        FUN_0044ce36();
        return;
      }
    }
    else {
      ppuVar3 = &param_4;
      if (0xf < in_stack_0000001c) {
        ppuVar3 = (undefined4 **)param_4;
      }
      iVar1 = FUN_0044ca90((int)ppuVar3,in_stack_00000018,&local_d8,(int *)&local_dc);
      if (iVar1 == 0) {
        Ordinal_3067(local_c8,uVar2,0,local_d0,local_e0);
        sVar6 = local_dc;
        Ordinal_266(local_c8,_Memory,&local_cc,local_d8,local_dc);
        Ordinal_264(local_c8,local_cc + (int)_Memory,&local_d4);
        if (local_d4 + local_cc < (int)sVar6) {
          *(undefined1 *)(local_d4 + local_cc + (int)_Memory) = 0;
        }
        FUN_00407e60(param_1,(int *)_Memory);
        if (local_d8 != (void *)0x0) {
          FID_conflict__free(local_d8);
          FUN_0044ce36();
          return;
        }
      }
    }
    if (local_d0 != (void *)0x0) {
      FID_conflict__free(local_d0);
    }
    if (_Memory != (uint *)0x0) {
      FID_conflict__free(_Memory);
    }
  }
  Ordinal_256(local_c8);
  if (0xf < in_stack_0000001c) {
    FID_conflict__free(param_4);
  }
  in_stack_0000001c = 0xf;
  in_stack_00000018 = 0;
  param_4 = (undefined4 *)((uint)param_4 & 0xffffff00);
  if (0xf < in_stack_00000034) {
    FID_conflict__free(in_stack_00000020);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_1c ^ (uint)&stack0xfffffffc);
  return;
}


