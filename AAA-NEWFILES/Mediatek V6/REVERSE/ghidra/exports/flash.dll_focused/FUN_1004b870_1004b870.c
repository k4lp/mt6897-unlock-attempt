// PROGRAM: flash.dll
// FUNCTION: FUN_1004b870 @ 1004b870
// DIRECT CALL TARGETS:
//   1004b8ef -> ReadFile @ EXTERNAL:0000000d
//   1004b8f9 -> GetLastError @ EXTERNAL:00000011
//   1004b914 -> WaitForMultipleObjects @ EXTERNAL:0000001c
//   1004b92a -> FUN_10040330 @ 10040330
//   1004b935 -> CancelIo @ EXTERNAL:0000001a
//   1004b95c -> ClearCommError @ EXTERNAL:00000022
//   1004b969 -> FUN_10040330 @ 10040330
//   1004b98d -> CancelIo @ EXTERNAL:0000001a
//   1004b99f -> GetLastError @ EXTERNAL:00000011
//   1004b9ad -> GetLastError @ EXTERNAL:00000011
//   1004b9bb -> FUN_10040330 @ 10040330
//   1004b9d6 -> FUN_10040330 @ 10040330
//   1004b9e6 -> FUN_1004ac60 @ 1004ac60
//   1004ba05 -> FUN_10040330 @ 10040330
//   1004ba35 -> FUN_1004ecc3 @ 1004ecc3
//   1004ba52 -> __security_check_cookie @ 1004e91f
//   1004ba5d -> FUN_100916ee @ 100916ee


void __thiscall FUN_1004b870(void *this,uint *param_1,uint param_2,DWORD param_3)

{
  BOOL BVar1;
  DWORD DVar2;
  void *pvVar3;
  uint uVar4;
  undefined4 uVar5;
  char *pcVar6;
  void *local_4c [5];
  uint local_38;
  uint local_34;
  uint *local_30;
  _OVERLAPPED local_2c;
  DWORD local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_100cace8;
  local_10 = ExceptionList;
  local_14 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  uVar4 = 0;
  local_30 = param_1;
  local_34 = param_2;
  if (0 < (int)param_2) {
    do {
      local_2c.Internal = 0;
      local_2c.InternalHigh = 0;
      local_2c.u.s.Offset = 0;
      local_2c.u.s.OffsetHigh = 0;
      local_2c.hEvent = (HANDLE)**(undefined4 **)((int)this + 8);
      BVar1 = ReadFile(*(HANDLE *)((int)this + 4),(LPVOID)((int)local_30 + uVar4),
                       (-(uint)((local_34 - uVar4 & 0xffffc000) != 0) & 0xffff8001) + 0x3fff &
                       local_34 - uVar4,(LPDWORD)0x0,&local_2c);
      if (BVar1 == 0) {
        DVar2 = GetLastError();
        if (DVar2 == 0x3e5) {
          DVar2 = WaitForMultipleObjects(2,*(HANDLE **)((int)this + 8),0,param_3);
          if (DVar2 == 0) goto LAB_1004b971;
          if (DVar2 == 1) {
            FUN_10040330(2,"Rx abort.");
            CancelIo(*(HANDLE *)((int)this + 4));
            goto LAB_1004ba40;
          }
          if (DVar2 != 0x102) {
            GetLastError();
            pcVar6 = "Rx WaitForMultipleObjects error: 0x%x";
            goto LAB_1004b9b9;
          }
          CancelIo(*(HANDLE *)((int)this + 4));
          pcVar6 = "Rx timeout in %dms.";
          uVar5 = 3;
        }
        else {
          GetLastError();
          pcVar6 = "Rx ReadFile error. code: 0x%x";
LAB_1004b9b9:
          uVar5 = 4;
        }
        FUN_10040330(uVar5,pcVar6);
        break;
      }
      if (local_2c.Internal == 0x103) {
        local_18 = 0;
        ClearCommError(*(HANDLE *)((int)this + 4),&local_18,(LPCOMSTAT)0x0);
        FUN_10040330(3,"Rx Clear COM error");
      }
LAB_1004b971:
      uVar4 = uVar4 + local_2c.InternalHigh;
    } while ((int)uVar4 < (int)local_34);
  }
  if (uVar4 == local_34) {
    FUN_1004ac60(local_4c,local_30,local_34);
    local_8 = 0;
    FUN_10040330(1,"\t\t\t<-Rx: %s");
    if (0xf < local_38) {
      pvVar3 = local_4c[0];
      if ((0xfff < local_38 + 1) &&
         (pvVar3 = *(void **)((int)local_4c[0] + -4),
         0x1f < (uint)((int)local_4c[0] + (-4 - (int)pvVar3)))) {
                    /* WARNING: Subroutine does not return */
        FUN_100916ee();
      }
      FUN_1004ecc3(pvVar3);
    }
  }
  else {
    FUN_10040330(3,"Rx xferd length[0x%x] != expected length[0x%x]");
  }
LAB_1004ba40:
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


