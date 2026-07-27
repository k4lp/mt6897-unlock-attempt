// PROGRAM: account_auth.exe
// FUNCTION: FUN_00447420 @ 00447420
// DIRECT CALL TARGETS:
//   00447436 -> __alloca_probe @ 0049d9c0
//   0044748c -> FUN_00402b40 @ 00402b40
//   004474b6 -> GetAdaptersInfo @ EXTERNAL:00000121
//   004474c9 -> GetProcessHeap @ EXTERNAL:00000052
//   004474d0 -> HeapAlloc @ EXTERNAL:00000051
//   004474e8 -> GetAdaptersInfo @ EXTERNAL:00000121
//   00447507 -> FUN_0049a950 @ 0049a950
//   00447547 -> FUN_00446820 @ 00446820
//   0044755e -> FUN_00402770 @ 00402770
//   00447571 -> GetProcessHeap @ EXTERNAL:00000052
//   00447578 -> HeapFree @ EXTERNAL:00000053
//   004475ac -> FUN_00456db0 @ 00456db0
//   004475c0 -> FID_conflict:_free @ 00495d46
//   004475dd -> FUN_0049558e @ 0049558e


/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */

void __fastcall FUN_00447420(int *param_1)

{
  uint uVar1;
  int iVar2;
  HANDLE pvVar3;
  LPVOID lpMem;
  uint uVar4;
  DWORD DVar5;
  SIZE_T dwBytes;
  undefined4 **local_12c4;
  int *local_12c0;
  SIZE_T local_12bc;
  undefined4 local_12b8;
  undefined1 local_12b4 [648];
  undefined4 **local_102c [4];
  undefined4 local_101c;
  uint local_1018;
  undefined8 local_1014 [512];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c0d8b;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_1018 = 0xf;
  local_101c = 0;
  local_102c[0] = (undefined4 **)((uint)local_102c[0] & 0xffffff00);
  local_12c0 = param_1;
  FUN_00402b40(local_102c,(int *)"device0",7);
  local_8 = 0;
  local_12bc = 0;
  iVar2 = GetAdaptersInfo(local_12b4,&local_12bc);
  if (iVar2 == 0x6f) {
    DVar5 = 0;
    dwBytes = local_12bc;
    pvVar3 = GetProcessHeap();
    lpMem = HeapAlloc(pvVar3,DVar5,dwBytes);
    if (lpMem != (LPVOID)0x0) {
      iVar2 = GetAdaptersInfo(lpMem,&local_12bc);
      if (iVar2 == 0) {
        uVar1 = *(uint *)((int)lpMem + 400);
        FUN_0049a950(local_1014,(undefined8 *)((int)lpMem + 0x194),uVar1);
        uVar4 = 0;
        param_1 = local_12c0;
        if (uVar1 != 0) {
          do {
            local_12b8._0_1_ = '\0';
            local_12b8._1_2_ = 0;
            FUN_00446820((char *)&local_12b8,3,0x4de504);
            FUN_00402770(local_102c,&local_12b8,2);
            uVar4 = uVar4 + 1;
            param_1 = local_12c0;
          } while (uVar4 < uVar1);
        }
      }
      DVar5 = 0;
      pvVar3 = GetProcessHeap();
      HeapFree(pvVar3,DVar5,lpMem);
    }
  }
  local_12c4 = local_102c;
  if (0xf < local_1018) {
    local_12c4 = local_102c[0];
  }
  local_12c0 = (int *)local_101c;
  FUN_00456db0(param_1,&local_12c4);
  if (0xf < local_1018) {
    FID_conflict__free(local_102c[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


