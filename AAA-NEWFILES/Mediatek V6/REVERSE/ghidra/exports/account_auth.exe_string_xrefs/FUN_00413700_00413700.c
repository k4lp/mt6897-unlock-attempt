// PROGRAM: account_auth.exe
// FUNCTION: FUN_00413700 @ 00413700
// REFERENCED STRINGS:
//   sla_challenge_service


undefined4 FUN_00413700(undefined4 *param_1)

{
  LPCRITICAL_SECTION lpCriticalSection;
  HANDLE pvVar1;
  BOOL BVar2;
  DWORD DVar3;
  uint uVar4;
  LONG LVar5;
  int iVar6;
  code *pcVar7;
  LONG *Addend;
  undefined4 *puVar8;
  char cVar9;
  undefined4 uStack_48;
  HANDLE pvStack_44;
  DWORD DStack_40;
  uint uStack_3c;
  HANDLE pvStack_38;
  _OVERLAPPED _Stack_30;
  void *pvStack_18;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 uStack_c;
  
  uStack_c = 0xffffffff;
  puStack_10 = &LAB_004bc1a8;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  VMProtectBegin("sla_challenge_service",DAT_004f6920 ^ (uint)&stack0xffffffa8);
  _Stack_30.u.s.Offset = 0;
  _Stack_30.u.s.OffsetHigh = 0;
  pvStack_38 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,1,0,(LPCWSTR)0x0);
  DStack_40 = 0;
  _Stack_30.hEvent = pvStack_38;
  if (*(char *)(param_1 + 2) != '\0') {
    lpCriticalSection = (LPCRITICAL_SECTION)(param_1 + 3);
    pcVar7 = LeaveCriticalSection_exref;
    do {
      EnterCriticalSection(lpCriticalSection);
      if ((HANDLE)*param_1 != (HANDLE)0xffffffff) {
        CloseHandle((HANDLE)*param_1);
        *param_1 = 0xffffffff;
      }
      pvVar1 = CreateNamedPipeW(L"\\\\.\\pipe\\misignserver",0x40000003,0,1,0,0,0x96,
                                (LPSECURITY_ATTRIBUTES)0x0);
      *param_1 = pvVar1;
      if (pvVar1 == (HANDLE)0xffffffff) {
        (*pcVar7)(lpCriticalSection);
        goto LAB_0041380e;
      }
      (*pcVar7)(lpCriticalSection);
      if (*(char *)(param_1 + 2) == '\0') break;
      pvVar1 = (HANDLE)*param_1;
      pvStack_44 = pvVar1;
      BVar2 = ConnectNamedPipe(pvVar1,&_Stack_30);
      if (BVar2 == 0) {
        DVar3 = GetLastError();
        if (DVar3 == 0x3e5) {
          BVar2 = GetOverlappedResult(pvVar1,&_Stack_30,&DStack_40,1);
          pcVar7 = LeaveCriticalSection_exref;
          if (BVar2 != 0) goto LAB_00413847;
        }
        else {
          pcVar7 = LeaveCriticalSection_exref;
          if (DVar3 == 0x217) goto LAB_00413847;
        }
      }
      else {
LAB_00413847:
        pcVar7 = LeaveCriticalSection_exref;
        if (*(char *)(param_1 + 2) != '\0') {
          while( true ) {
            uStack_48 = 0;
            uVar4 = FUN_00413a40(pvVar1,(int)&uStack_48,4,&_Stack_30);
            pcVar7 = LeaveCriticalSection_exref;
            if (uVar4 < 4) break;
            FUN_0043cd10(0x40,"Read function request = %d");
            pcVar7 = LeaveCriticalSection_exref;
            switch(uStack_48) {
            case 0:
              cVar9 = '\0';
              goto LAB_0041389b;
            case 1:
              cVar9 = '\x01';
LAB_0041389b:
              puVar8 = (undefined4 *)param_1[9];
              if (puVar8 != (undefined4 *)0x0) {
                InterlockedExchangeAdd(puVar8 + 1,1);
              }
              iVar6 = FUN_00413b50(pvVar1,&_Stack_30,puVar8,cVar9);
              break;
            case 2:
              iVar6 = FUN_00414070(pvVar1,&_Stack_30);
              break;
            case 3:
              PostMessageW(*(HWND *)(param_1[9] + 0x60),0x10,0,0);
              goto LAB_00413992;
            case 4:
              puVar8 = (undefined4 *)param_1[9];
              if (puVar8 != (undefined4 *)0x0) {
                InterlockedExchangeAdd(puVar8 + 1,1);
              }
              uStack_3c = (uint)*(byte *)(puVar8 + 0x17);
              uVar4 = FUN_00413ad0(pvStack_44,(int)&uStack_3c,4,&_Stack_30);
              puStack_10 = (undefined1 *)0xffffffff;
              Addend = puVar8 + 1;
              if (uVar4 < 4) {
                LVar5 = InterlockedExchangeAdd(Addend,-1);
                if (((LVar5 == 1) && (Addend != (LONG *)0x0)) && (puVar8 != (undefined4 *)0x0)) {
                  FUN_004051b0(puVar8);
                  FID_conflict__free(puVar8);
                }
                iVar6 = -1;
                pvVar1 = pvStack_44;
              }
              else {
                LVar5 = InterlockedExchangeAdd(Addend,-1);
                if (((LVar5 == 1) && (Addend != (LONG *)0x0)) && (puVar8 != (undefined4 *)0x0)) {
                  FUN_004051b0(puVar8);
                  FID_conflict__free(puVar8);
                }
                iVar6 = 0;
                pvVar1 = pvStack_44;
              }
              break;
            default:
              goto LAB_0041380e;
            }
            pcVar7 = LeaveCriticalSection_exref;
            if (iVar6 < 0) break;
LAB_00413992:
            if (*(char *)(param_1 + 2) == '\0') goto LAB_0041381c;
          }
        }
      }
LAB_0041380e:
    } while (*(char *)(param_1 + 2) != '\0');
  }
LAB_0041381c:
  CloseHandle(pvStack_38);
  VMProtectEnd();
  ExceptionList = pvStack_18;
  return 0;
}


