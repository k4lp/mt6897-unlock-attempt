// PROGRAM: account_auth.exe
// FUNCTION: FUN_0040dda0 @ 0040dda0
// REFERENCED STRINGS:
//   \\.\Pipe\loginpro


void __fastcall FUN_0040dda0(int *param_1)

{
  undefined4 *puVar1;
  char cVar2;
  int *piVar3;
  LONG LVar4;
  BOOL BVar5;
  undefined *puVar6;
  int *piVar7;
  char *pcVar8;
  int iVar9;
  undefined4 *****pppppuVar10;
  uint uVar11;
  int *extraout_EDX;
  undefined4 *puVar12;
  LONG *Addend;
  undefined4 *puVar13;
  int *piVar14;
  int *piVar15;
  wchar_t *pwVar16;
  undefined1 auStack_57c [7];
  char cStack_575;
  int *local_574;
  ulonglong local_570;
  undefined4 auStack_568 [2];
  uint uStack_560;
  undefined4 uStack_55c;
  undefined4 uStack_558;
  undefined4 uStack_554;
  undefined4 *apuStack_54c [2];
  DWORD DStack_544;
  char *pcStack_540;
  char *pcStack_53c;
  undefined4 uStack_538;
  undefined4 uStack_534;
  undefined1 auStack_528 [16];
  undefined4 uStack_518;
  undefined4 uStack_514;
  undefined1 auStack_510 [16];
  undefined4 uStack_500;
  undefined4 uStack_4fc;
  char acStack_4f8 [16];
  undefined4 uStack_4e8;
  undefined4 uStack_4e4;
  undefined1 auStack_4e0 [16];
  undefined4 uStack_4d0;
  undefined4 uStack_4cc;
  undefined1 auStack_4c8 [16];
  undefined4 uStack_4b8;
  undefined4 uStack_4b4;
  int aiStack_4b0 [6];
  undefined4 auStack_498 [10];
  undefined4 ****appppuStack_470 [4];
  int iStack_460;
  uint uStack_45c;
  undefined1 auStack_420 [1028];
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_004bb7fe;
  local_14 = ExceptionList;
  local_1c = DAT_004f6920 ^ (uint)auStack_57c;
  ExceptionList = &local_14;
  local_570 = local_570 & 0xffffffff00000000;
  piVar3 = FUN_00406f10(param_1,(int *)&local_574);
  local_c = 0;
  cVar2 = (**(code **)(*(int *)*piVar3 + 4))();
  cStack_575 = cVar2 == '\0';
  local_c = 0xffffffff;
  if (local_574 != (int *)0x0) {
    LVar4 = InterlockedExchangeAdd(local_574 + 1,-1);
    if (LVar4 == 1) {
      if (local_574 + 1 == (LONG *)0x0) {
        local_574 = (int *)0x0;
      }
      (**(code **)(*local_574 + 0xc))();
    }
  }
  if (cStack_575 != '\0') {
    local_574 = param_1;
    FUN_0040ea90(apuStack_54c,(int *)&local_574,FUN_0040dda0,0);
    uStack_534 = FUN_00417cc0();
    local_c = 1;
    local_570 = 0;
    pcStack_540 = "LoginMgr::StartWebLogin";
    pcStack_53c = "login_mgr.cpp";
    uStack_538 = 0xf7;
    FUN_00425f80(*(void **)(param_1[6] + 0xa0),(uint *)&pcStack_540,extraout_EDX,1,0,0);
    puVar13 = apuStack_54c[0];
    local_c = 0xffffffff;
    if (apuStack_54c[0] != (undefined4 *)0x0) {
      Addend = apuStack_54c[0] + 1;
      LVar4 = InterlockedExchangeAdd(Addend,-1);
      if (((LVar4 == 1) && (Addend != (LONG *)0x0)) && (puVar13 != (undefined4 *)0x0)) {
        (**(code **)*puVar13)();
      }
    }
    goto LAB_0040e42b;
  }
  auStack_420[0] = 0;
  FUN_0049a840((uint *)(auStack_420 + 1),0,0x3ff);
  piVar3 = CreateNamedPipeW(L"\\\\.\\Pipe\\loginpro",3,6,0xff,0,0,0xffffffff,
                            (LPSECURITY_ATTRIBUTES)0x0);
  local_574 = piVar3;
  if (piVar3 == (int *)0xffffffff) goto LAB_0040e42b;
  BVar5 = ConnectNamedPipe(piVar3,(LPOVERLAPPED)0x0);
  if (BVar5 != 0) {
    ReadFile(piVar3,auStack_420,0x400,&DStack_544,(LPOVERLAPPED)0x0);
    FUN_00402430(aiStack_4b0,(int *)auStack_420);
    uStack_4fc = 0xf;
    uStack_500 = 0;
    auStack_510[0] = 0;
    uStack_4cc = 0xf;
    uStack_4d0 = 0;
    auStack_4e0[0] = 0;
    uStack_4b4 = 0xf;
    uStack_4b8 = 0;
    auStack_4c8[0] = 0;
    uStack_4e4 = 0xf;
    uStack_4e8 = 0;
    acStack_4f8[0] = '\0';
    uStack_514 = 0xf;
    uStack_518 = 0;
    auStack_528[0] = 0;
    local_c._0_1_ = 0xb;
    local_c._1_3_ = 0;
    FUN_00434840(auStack_498);
    uStack_560 = uStack_560 & 0xfffffe00;
    uStack_55c = 0;
    uStack_558 = 0;
    uStack_554 = 0;
    local_c = CONCAT31(local_c._1_3_,0xe);
    FUN_00402860(appppuStack_470,aiStack_4b0,0,0xffffffff);
    pppppuVar10 = appppuStack_470;
    if (0xf < uStack_45c) {
      pppppuVar10 = (undefined4 *****)appppuStack_470[0];
    }
    cVar2 = FUN_004349b0(auStack_498,pppppuVar10,iStack_460 + (int)pppppuVar10,auStack_568);
    if (cVar2 != '\0') {
      puVar6 = FUN_00432f60(auStack_568,"userid");
      if ((puVar6 == PTR_DAT_004dcf58) ||
         (piVar7 = FUN_00432d90(auStack_568,"userid"), (char)piVar7[2] != '\x04')) {
        pwVar16 = L"missing userid in json";
LAB_0040e470:
        FUN_0043cda0(4,pwVar16);
        VMProtectEnd();
      }
      else {
        piVar7 = FUN_00432d90(auStack_568,"userid");
        pcVar8 = FUN_00432380(piVar7,(char *)&pcStack_540);
        FUN_00404810(auStack_510,(undefined8 *)pcVar8);
        FUN_00402500(&pcStack_540);
        puVar6 = FUN_00432f60(auStack_568,"token");
        if ((puVar6 == PTR_DAT_004dcf58) ||
           (piVar7 = FUN_00432d90(auStack_568,"token"), (char)piVar7[2] != '\x04')) {
          pwVar16 = L"missing token in json";
          goto LAB_0040e470;
        }
        piVar7 = FUN_00432d90(auStack_568,"token");
        pcVar8 = FUN_00432380(piVar7,(char *)&pcStack_540);
        FUN_00404810(auStack_4e0,(undefined8 *)pcVar8);
        FUN_00402500(&pcStack_540);
        puVar6 = FUN_00432f60(auStack_568,"userIcon");
        if ((puVar6 == PTR_DAT_004dcf58) ||
           (piVar7 = FUN_00432d90(auStack_568,"userIcon"), (char)piVar7[2] != '\x04')) {
          pwVar16 = L"missing userIcon in json";
          goto LAB_0040e470;
        }
        piVar7 = FUN_00432d90(auStack_568,"userIcon");
        pcVar8 = FUN_00432380(piVar7,(char *)&pcStack_540);
        FUN_00404810(acStack_4f8,(undefined8 *)pcVar8);
        FUN_00402500(&pcStack_540);
        puVar6 = FUN_00432f60(auStack_568,"devid");
        if ((puVar6 == PTR_DAT_004dcf58) ||
           (piVar7 = FUN_00432d90(auStack_568,"devid"), (char)piVar7[2] != '\x04')) {
          pwVar16 = L"missing devid in json";
          goto LAB_0040e470;
        }
        piVar7 = FUN_00432d90(auStack_568,"devid");
        pcVar8 = FUN_00432380(piVar7,(char *)&pcStack_540);
        FUN_00404810(auStack_4c8,(undefined8 *)pcVar8);
        FUN_00402500(&pcStack_540);
        puVar6 = FUN_00432f60(auStack_568,"nick");
        if ((puVar6 == PTR_DAT_004dcf58) ||
           (piVar7 = FUN_00432d90(auStack_568,"nick"), (char)piVar7[2] != '\x04')) {
          pwVar16 = L"missing nick in json";
          goto LAB_0040e470;
        }
        piVar7 = FUN_00432d90(auStack_568,"nick");
        pcVar8 = FUN_00432380(piVar7,(char *)&pcStack_540);
        FUN_00404810(auStack_528,(undefined8 *)pcVar8);
        FUN_00402500(&pcStack_540);
        puVar6 = FUN_0043ea20();
        if (puVar6 + 0x148 != auStack_528) {
          FUN_00402860(puVar6 + 0x148,(int *)auStack_528,0,0xffffffff);
        }
        piVar7 = (int *)auStack_4e0;
        piVar15 = (int *)auStack_510;
        piVar14 = (int *)auStack_4c8;
        puVar6 = FUN_0043ea20();
        FUN_0043fc00(puVar6,piVar14,piVar15,piVar7);
        puVar6 = FUN_0043ea20();
        iVar9 = FUN_004421d0(puVar6);
        puVar13 = (undefined4 *)param_1[0x1c];
        local_570 = CONCAT44(local_570._4_4_,iVar9);
        if (iVar9 == 0) {
          iVar9 = 0;
          uVar11 = (uint)(param_1[0x1d] + (3 - (int)puVar13)) >> 2;
          if ((undefined4 *)param_1[0x1d] < puVar13) {
            uVar11 = 0;
          }
          local_570 = CONCAT44(local_570._4_4_,uVar11);
          if (uVar11 != 0) {
            do {
              piVar3 = (int *)*puVar13;
              FUN_00438bb0((undefined2 *)&stack0xfffffa5c,acStack_4f8);
              (**(code **)(*piVar3 + 4))();
              iVar9 = iVar9 + 1;
              puVar13 = puVar13 + 1;
              piVar3 = local_574;
            } while (iVar9 != (int)local_570);
          }
          goto LAB_0040e3b8;
        }
        puVar12 = (undefined4 *)0x0;
        apuStack_54c[0] = (undefined4 *)((uint)(param_1[0x1d] + (3 - (int)puVar13)) >> 2);
        if ((undefined4 *)param_1[0x1d] < puVar13) {
          apuStack_54c[0] = (undefined4 *)0x0;
        }
        if (apuStack_54c[0] != (undefined4 *)0x0) {
          do {
            puVar1 = (undefined4 *)*puVar13;
            FUN_0043cda0(2,L"Fail to GetUserIdRegion code=%d");
            (**(code **)*puVar1)();
            puVar13 = puVar13 + 1;
            puVar12 = (undefined4 *)((int)puVar12 + 1);
            piVar3 = local_574;
          } while (puVar12 != apuStack_54c[0]);
        }
        FUN_00496e84((byte *)"Close pipe.\n");
        CloseHandle(piVar3);
      }
      local_c = CONCAT31(local_c._1_3_,0xc);
      FUN_00432130(auStack_568);
      FUN_0040e4f0(auStack_498);
      FUN_00402500((undefined4 *)auStack_528);
      FUN_00402500((undefined4 *)acStack_4f8);
      FUN_00402500((undefined4 *)auStack_4c8);
      FUN_00402500((undefined4 *)auStack_4e0);
      FUN_00402500((undefined4 *)auStack_510);
      FUN_00402500(aiStack_4b0);
      goto LAB_0040e42b;
    }
LAB_0040e3b8:
    local_c = CONCAT31(local_c._1_3_,0xc);
    FUN_00432130(auStack_568);
    FUN_0040e4f0(auStack_498);
    FUN_00402500((undefined4 *)auStack_528);
    FUN_00402500((undefined4 *)acStack_4f8);
    FUN_00402500((undefined4 *)auStack_4c8);
    FUN_00402500((undefined4 *)auStack_4e0);
    FUN_00402500((undefined4 *)auStack_510);
    FUN_00402500(aiStack_4b0);
    FUN_00496e84((byte *)"Close pipe.\n");
  }
  CloseHandle(piVar3);
LAB_0040e42b:
  ExceptionList = local_14;
  FUN_0049558e(local_1c ^ (uint)auStack_57c);
  return;
}


