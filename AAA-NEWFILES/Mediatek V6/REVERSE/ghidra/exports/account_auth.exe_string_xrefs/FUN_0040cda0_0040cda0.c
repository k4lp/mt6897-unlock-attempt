// PROGRAM: account_auth.exe
// FUNCTION: FUN_0040cda0 @ 0040cda0
// REFERENCED STRINGS:
//   LoginMgr::LoginByPasstoken
//   login with passtoken


void __thiscall FUN_0040cda0(void *this,LPCRITICAL_SECTION param_1,LPCRITICAL_SECTION param_2)

{
  undefined4 *puVar1;
  char cVar2;
  int *piVar3;
  LONG LVar4;
  int *piVar5;
  LPCRITICAL_SECTION p_Var6;
  char *pcVar7;
  undefined *puVar8;
  int iVar9;
  uint uVar10;
  int *extraout_EDX;
  uint uVar11;
  LONG *pLVar12;
  undefined4 *puVar13;
  LPCRITICAL_SECTION p_Var14;
  uint uStack_bc;
  void **ppvVar15;
  LPCRITICAL_SECTION local_94;
  ulonglong local_90;
  LPCRITICAL_SECTION local_88 [2];
  char cStack_7d;
  char *pcStack_7c;
  char *pcStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  int iStack_6c;
  uint uStack_68;
  void *apvStack_64 [4];
  undefined4 uStack_54;
  uint uStack_50;
  char *apcStack_4c [5];
  uint uStack_38;
  void *apvStack_34 [5];
  uint uStack_20;
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_004bb5d8;
  local_14 = ExceptionList;
  local_1c = DAT_004f6920 ^ (uint)&local_94;
  ExceptionList = &local_14;
  local_88[0] = param_2;
  local_94 = param_1;
  local_90 = local_90 & 0xffffffff00000000;
  piVar3 = FUN_00406f10(this,(int *)&local_90);
  local_c = 0;
  cVar2 = (**(code **)(*(int *)*piVar3 + 4))();
  cStack_7d = cVar2 == '\0';
  local_c = 0xffffffff;
  piVar3 = (int *)local_90;
  if ((int *)local_90 != (int *)0x0) {
    pLVar12 = (int *)local_90 + 1;
    LVar4 = InterlockedExchangeAdd(pLVar12,-1);
    param_1 = local_94;
    if (LVar4 == 1) {
      if (pLVar12 == (LONG *)0x0) {
        piVar3 = (int *)0x0;
      }
      (**(code **)(*piVar3 + 0xc))();
      param_1 = local_94;
    }
  }
  if (cStack_7d != '\0') {
    local_90 = CONCAT44(local_90._4_4_,this);
    FUN_0040e950(local_88,(undefined4 *)&local_90,(int *)param_1,(int *)local_88[0],FUN_0040cda0,0);
    uStack_70 = FUN_00417cc0();
    local_c = 1;
    local_90 = 0;
    pcStack_7c = "LoginMgr::LoginByPasstoken";
    pcStack_78 = "login_mgr.cpp";
    uStack_74 = 0x36;
    uStack_bc = 0x40ced7;
    FUN_00425f80(*(void **)(*(int *)((int)this + 0x18) + 0xa0),(uint *)&pcStack_7c,extraout_EDX,1,0,
                 0);
    p_Var6 = local_88[0];
    local_c = 0xffffffff;
    if (local_88[0] != (LPCRITICAL_SECTION)0x0) {
      pLVar12 = &local_88[0]->LockCount;
      LVar4 = InterlockedExchangeAdd(pLVar12,-1);
      if (((LVar4 == 1) && (pLVar12 != (LONG *)0x0)) && (p_Var6 != (LPCRITICAL_SECTION)0x0)) {
        (**(code **)p_Var6->DebugInfo)();
      }
    }
    goto LAB_0040d364;
  }
  FUN_0043cda0(0x10,L"login with passtoken");
  piVar3 = FUN_00417fa0((int *)apvStack_34,(ushort *)local_88[0]);
  local_c = 6;
  piVar5 = FUN_00417fa0((int *)&pcStack_7c,(ushort *)local_94);
  if ((DAT_004fe390 & 1) == 0) {
    DAT_004fe390 = DAT_004fe390 | 1;
    local_c._0_1_ = 8;
    FUN_0043e200();
    FUN_00495d0f(&LAB_004c5e60);
  }
  local_c = CONCAT31(local_c._1_3_,7);
  p_Var6 = (LPCRITICAL_SECTION)FUN_00441700(&DAT_004fe398,piVar5,piVar3);
  local_88[0] = p_Var6;
  if (0xf < uStack_68) {
    FID_conflict__free(pcStack_7c);
  }
  local_c = 0xffffffff;
  uStack_68 = 0xf;
  iStack_6c = 0;
  pcStack_7c = (char *)((uint)pcStack_7c & 0xffffff00);
  if (0xf < uStack_20) {
    FID_conflict__free(apvStack_34[0]);
  }
  if (p_Var6 == (LPCRITICAL_SECTION)0xbc9) {
    FUN_0043cda0(0x10,L"should login with verify code");
    if ((DAT_004fe390 & 1) == 0) {
      DAT_004fe390 = DAT_004fe390 | 1;
      local_c = 9;
      FUN_0043e200();
      FUN_00495d0f(&LAB_004c5e60);
      local_c = 0xffffffff;
    }
    FUN_00445490(&DAT_004fe398,(undefined1 *)&pcStack_7c);
    local_c = 10;
    if (iStack_6c != 0) {
      FUN_0040dc80((int)this);
    }
    p_Var6 = (LPCRITICAL_SECTION)((int)this + 0x58);
    local_88[0] = p_Var6;
    EnterCriticalSection(p_Var6);
    local_c = CONCAT31(local_c._1_3_,0xb);
    puVar13 = *(undefined4 **)((int)this + 0x70);
    uVar11 = 0;
    uVar10 = (uint)((int)*(undefined4 **)((int)this + 0x74) + (3 - (int)puVar13)) >> 2;
    if (*(undefined4 **)((int)this + 0x74) < puVar13) {
      uVar10 = 0;
    }
    if (uVar10 != 0) {
      do {
        (*(code *)**(undefined4 **)*puVar13)();
        uVar11 = uVar11 + 1;
        puVar13 = puVar13 + 1;
        p_Var6 = local_88[0];
      } while (uVar11 != uVar10);
    }
    LeaveCriticalSection(p_Var6);
    apcStack_4c[0] = pcStack_7c;
    if (uStack_68 < 0x10) goto LAB_0040d364;
  }
  else {
    if (p_Var6 != (LPCRITICAL_SECTION)0x0) {
      p_Var6 = (LPCRITICAL_SECTION)((int)this + 0x58);
      local_94 = p_Var6;
      EnterCriticalSection(p_Var6);
      local_c = 0xc;
      puVar13 = *(undefined4 **)((int)this + 0x70);
      uVar11 = 0;
      uVar10 = (uint)((int)*(undefined4 **)((int)this + 0x74) + (3 - (int)puVar13)) >> 2;
      if (*(undefined4 **)((int)this + 0x74) < puVar13) {
        uVar10 = 0;
      }
      if (uVar10 != 0) {
        do {
          (*(code *)**(undefined4 **)*puVar13)();
          uVar11 = uVar11 + 1;
          puVar13 = puVar13 + 1;
          p_Var6 = local_94;
        } while (uVar11 != uVar10);
      }
      LeaveCriticalSection(p_Var6);
      goto LAB_0040d364;
    }
    FUN_0043cda0(0x10,L"Login success and get user detail");
    pcVar7 = FUN_0043ea20();
    cVar2 = FUN_00444bc0(pcVar7);
    if (cVar2 == '\0') {
      FUN_0043cda0(2,L"Fail to get user detail information.");
      FUN_0043cda0(2,L"Logout and wait user trying again.");
      puVar8 = FUN_0043ea20();
      FUN_00442f20(puVar8);
      p_Var6 = (LPCRITICAL_SECTION)((int)this + 0x58);
      local_88[0] = p_Var6;
      EnterCriticalSection(p_Var6);
      local_c = 0xd;
      puVar13 = *(undefined4 **)((int)this + 0x70);
      uVar11 = 0;
      uVar10 = (uint)((int)*(undefined4 **)((int)this + 0x74) + (3 - (int)puVar13)) >> 2;
      if (*(undefined4 **)((int)this + 0x74) < puVar13) {
        uVar10 = 0;
      }
      if (uVar10 != 0) {
        do {
          (*(code *)**(undefined4 **)*puVar13)();
          uVar11 = uVar11 + 1;
          puVar13 = puVar13 + 1;
          p_Var6 = local_88[0];
        } while (uVar11 != uVar10);
      }
      LeaveCriticalSection(p_Var6);
      goto LAB_0040d364;
    }
    FUN_0043c1d0((int *)apcStack_4c);
    ppvVar15 = apvStack_64;
    local_c = 0xe;
    puVar8 = FUN_0043ea20();
    FUN_0040c9c0(puVar8,(undefined1 *)ppvVar15);
    local_c = CONCAT31(local_c._1_3_,0xf);
    cVar2 = FUN_00448e40(apvStack_64,(LPCWSTR)apcStack_4c,3000000,0);
    if (cVar2 == '\0') {
      FUN_0043cda0(2,L"Fail to download user icon.");
    }
    puVar8 = FUN_0043ea20();
    iVar9 = FUN_004421d0(puVar8);
    local_90 = CONCAT44(local_90._4_4_,iVar9);
    p_Var6 = (LPCRITICAL_SECTION)((int)this + 0x58);
    local_94 = p_Var6;
    if (iVar9 == 0) {
      EnterCriticalSection(p_Var6);
      local_c = CONCAT31(local_c._1_3_,0x11);
      puVar13 = *(undefined4 **)((int)this + 0x70);
      local_88[0] = (LPCRITICAL_SECTION)0x0;
      p_Var14 = (LPCRITICAL_SECTION)((*(int *)((int)this + 0x74) - (int)puVar13) + 3U >> 2);
      if (*(undefined4 **)((int)this + 0x74) < puVar13) {
        p_Var14 = (LPCRITICAL_SECTION)0x0;
      }
      if (p_Var14 != (LPCRITICAL_SECTION)0x0) {
        do {
          piVar3 = (int *)*puVar13;
          uStack_bc = uStack_bc & 0xffff0000;
          FUN_00402d50(&uStack_bc,(int *)apcStack_4c,0,0xffffffff);
          (**(code **)(*piVar3 + 4))();
          puVar13 = puVar13 + 1;
          local_88[0] = (LPCRITICAL_SECTION)((int)&local_88[0]->DebugInfo + 1);
          p_Var6 = local_94;
        } while (local_88[0] != p_Var14);
      }
    }
    else {
      EnterCriticalSection(p_Var6);
      local_c = CONCAT31(local_c._1_3_,0x10);
      puVar13 = *(undefined4 **)((int)this + 0x70);
      local_88[0] = (LPCRITICAL_SECTION)((*(int *)((int)this + 0x74) - (int)puVar13) + 3U >> 2);
      if (*(undefined4 **)((int)this + 0x74) < puVar13) {
        local_88[0] = (LPCRITICAL_SECTION)0x0;
      }
      if (local_88[0] != (LPCRITICAL_SECTION)0x0) {
        p_Var14 = (LPCRITICAL_SECTION)0x0;
        do {
          puVar1 = (undefined4 *)*puVar13;
          FUN_0043cda0(2,L"Fail to GetUserIdRegion code=%d");
          (**(code **)*puVar1)();
          p_Var14 = (LPCRITICAL_SECTION)((int)&p_Var14->DebugInfo + 1);
          puVar13 = puVar13 + 1;
          p_Var6 = local_94;
        } while (p_Var14 != local_88[0]);
      }
    }
    LeaveCriticalSection(p_Var6);
    if (0xf < uStack_50) {
      FID_conflict__free(apvStack_64[0]);
    }
    uStack_50 = 0xf;
    uStack_54 = 0;
    apvStack_64[0] = (void *)((uint)apvStack_64[0] & 0xffffff00);
    if (uStack_38 < 8) goto LAB_0040d364;
  }
  FID_conflict__free(apcStack_4c[0]);
LAB_0040d364:
  ExceptionList = local_14;
  FUN_0049558e(local_1c ^ (uint)&local_94);
  return;
}


