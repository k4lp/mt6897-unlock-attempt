// PROGRAM: LoginPro.exe
// FUNCTION: FUN_00403d30 @ 00403d30
// REFERENCED STRINGS:
//   \\.\Pipe\loginpro


void __thiscall FUN_00403d30(void *this,char *param_1)

{
  bool bVar1;
  int iVar2;
  HWND hWnd;
  LPCWSTR lpParameters;
  char *pcVar3;
  int *piVar4;
  undefined8 *puVar5;
  HANDLE hFile;
  BOOL BVar6;
  undefined4 extraout_ECX;
  char ***pppcVar7;
  undefined4 in_stack_fffffb58;
  undefined4 in_stack_fffffb5c;
  uint uVar8;
  uint *puVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  void **ppvVar12;
  undefined4 uVar13;
  void *local_480 [5];
  uint local_46c;
  undefined1 *local_468;
  DWORD local_464;
  void *local_460 [4];
  undefined4 local_450;
  uint local_44c;
  undefined4 local_448;
  undefined4 uStack_444;
  undefined4 uStack_440;
  undefined4 uStack_43c;
  undefined8 local_438;
  char **local_430 [4];
  uint local_420;
  uint local_41c;
  char local_418;
  uint local_417 [255];
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = -1;
  puStack_c = &LAB_004b4e13;
  local_10 = ExceptionList;
  local_18 = DAT_004e54c0 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  iVar2 = FUN_004021e0(&DAT_004e6a9c,(ushort *)L"assistant",this,9);
  if (iVar2 == -1) {
    iVar2 = FUN_004021e0(&DAT_004e6a9c,(ushort *)L"account_auth",extraout_ECX,0xc);
    if (iVar2 != -1) {
      puVar9 = local_417;
      local_418 = '\0';
      uVar8 = 0x403ee2;
      FUN_00491b40(puVar9,0,0x3ff);
      local_448 = 0;
      uStack_444 = 0;
      uStack_43c = 0;
      local_438 = 0;
      uStack_440 = 0;
      local_8._1_3_ = 0;
      if ((DAT_004ec260 & 1) == 0) {
        DAT_004ec260 = DAT_004ec260 | 1;
        local_8._0_1_ = 4;
        local_8._1_3_ = 0;
        FUN_00429320();
        FUN_00490f2f(&LAB_004bc4d0);
      }
      local_8._0_1_ = 3;
      FUN_00404520(&DAT_004ec268,(undefined2 *)local_460);
      local_8._0_1_ = 5;
      FUN_0042ff10((undefined1 *)local_430,(LPCWSTR)local_460);
      if ((DAT_004ec260 & 1) == 0) {
        DAT_004ec260 = DAT_004ec260 | 1;
        local_8._0_1_ = 7;
        FUN_00429320();
        FUN_00490f2f(&LAB_004bc4d0);
      }
      local_8._0_1_ = 6;
      ppvVar12 = local_480;
      uVar10 = 0x403fc2;
      pcVar3 = FUN_0042b4e0(&DAT_004ec268,(undefined1 *)ppvVar12);
      local_8._0_1_ = 8;
      if (0xf < *(uint *)(pcVar3 + 0x14)) {
        pcVar3 = *(char **)pcVar3;
      }
      local_468 = &stack0xfffffb58;
      FUN_00423e50(&stack0xfffffb58,pcVar3);
      local_8._0_1_ = 9;
      piVar4 = FUN_004249b0(&local_448,"userid");
      local_8._0_1_ = 8;
      FUN_004240f0(piVar4,in_stack_fffffb58,in_stack_fffffb5c,uVar8,puVar9,uVar10,ppvVar12);
      local_8._0_1_ = 6;
      if (0xf < local_46c) {
        FID_conflict__free(local_480[0]);
      }
      if ((DAT_004ec260 & 1) == 0) {
        DAT_004ec260 = DAT_004ec260 | 1;
        local_8._0_1_ = 10;
        FUN_00429320();
        FUN_00490f2f(&LAB_004bc4d0);
        local_8._0_1_ = 6;
      }
      ppvVar12 = local_480;
      uVar10 = 0x404056;
      pcVar3 = FUN_0042b4a0(&DAT_004ec268,(undefined1 *)ppvVar12);
      local_8._0_1_ = 0xb;
      if (0xf < *(uint *)(pcVar3 + 0x14)) {
        pcVar3 = *(char **)pcVar3;
      }
      local_468 = &stack0xfffffb58;
      FUN_00423e50(&stack0xfffffb58,pcVar3);
      local_8._0_1_ = 0xc;
      piVar4 = FUN_004249b0(&local_448,"token");
      local_8._0_1_ = 0xb;
      FUN_004240f0(piVar4,in_stack_fffffb58,in_stack_fffffb5c,uVar8,puVar9,uVar10,ppvVar12);
      local_8._0_1_ = 6;
      if (0xf < local_46c) {
        FID_conflict__free(local_480[0]);
      }
      local_468 = &stack0xfffffb58;
      uVar8 = CONCAT31((int3)(uVar8 >> 8),4) | 0x100;
      uVar10 = 0;
      uVar11 = 0;
      uVar13 = 0;
      pppcVar7 = local_430;
      if (0xf < local_41c) {
        pppcVar7 = (char ***)local_430[0];
      }
      puVar5 = FUN_00423c80((char *)pppcVar7,local_420);
      local_8._0_1_ = 0xd;
      piVar4 = FUN_004249b0(&local_448,"userIcon");
      local_8._0_1_ = 6;
      FUN_004240f0(piVar4,puVar5,in_stack_fffffb5c,uVar8,uVar10,uVar11,uVar13);
      if ((DAT_004ec260 & 1) == 0) {
        DAT_004ec260 = DAT_004ec260 | 1;
        local_8._0_1_ = 0xe;
        FUN_00429320();
        FUN_00490f2f(&LAB_004bc4d0);
        local_8._0_1_ = 6;
      }
      pcVar3 = (char *)FUN_00429f90((int *)local_480);
      local_468 = &stack0xfffffb58;
      local_8._0_1_ = 0xf;
      uVar8 = CONCAT31((int3)(uVar8 >> 8),4) | 0x100;
      uVar10 = 0;
      uVar11 = 0;
      uVar13 = 0;
      puVar9 = (uint *)(pcVar3 + 0x10);
      if (0xf < *(uint *)(pcVar3 + 0x14)) {
        pcVar3 = *(char **)pcVar3;
      }
      puVar5 = FUN_00423c80(pcVar3,*puVar9);
      local_8._0_1_ = 0x10;
      piVar4 = FUN_004249b0(&local_448,"devid");
      local_8._0_1_ = 0xf;
      FUN_004240f0(piVar4,puVar5,in_stack_fffffb5c,uVar8,uVar10,uVar11,uVar13);
      local_8._0_1_ = 6;
      if (0xf < local_46c) {
        FID_conflict__free(local_480[0]);
      }
      if ((DAT_004ec260 & 1) == 0) {
        DAT_004ec260 = DAT_004ec260 | 1;
        local_8._0_1_ = 0x11;
        FUN_00429320();
        FUN_00490f2f(&LAB_004bc4d0);
        local_8._0_1_ = 6;
      }
      pcVar3 = FUN_004044e0(&DAT_004ec268,(undefined1 *)local_480);
      local_468 = &stack0xfffffb58;
      local_8._0_1_ = 0x12;
      uVar8 = CONCAT31((int3)(uVar8 >> 8),4) | 0x100;
      uVar10 = 0;
      uVar11 = 0;
      uVar13 = 0;
      puVar9 = (uint *)(pcVar3 + 0x10);
      if (0xf < *(uint *)(pcVar3 + 0x14)) {
        pcVar3 = *(char **)pcVar3;
      }
      puVar5 = FUN_00423c80(pcVar3,*puVar9);
      local_8._0_1_ = 0x13;
      piVar4 = FUN_004249b0(&local_448,"nick");
      local_8._0_1_ = 0x12;
      FUN_004240f0(piVar4,puVar5,in_stack_fffffb5c,uVar8,uVar10,uVar11,uVar13);
      local_8 = CONCAT31(local_8._1_3_,6);
      if (0xf < local_46c) {
        FID_conflict__free(local_480[0]);
      }
      pcVar3 = (char *)FUN_00425080(&local_448,(undefined1 *)local_480);
      if (0xf < *(uint *)(pcVar3 + 0x14)) {
        pcVar3 = *(char **)pcVar3;
      }
      _strcpy_s(&local_418,0x400,pcVar3);
      if (0xf < local_46c) {
        FID_conflict__free(local_480[0]);
      }
      hFile = CreateFileW(L"\\\\.\\Pipe\\loginpro",0x40000000,0,(LPSECURITY_ATTRIBUTES)0x0,3,0x80,
                          (HANDLE)0x0);
      if (hFile != (HANDLE)0xffffffff) {
        FUN_00490f59((byte *)"Connected.\n");
        BVar6 = WriteFile(hFile,&local_418,0x400,&local_464,(LPOVERLAPPED)0x0);
        if (BVar6 != 0) {
          CloseHandle(hFile);
        }
      }
      PostMessageW(*(HWND *)((int)this + 4),0x10,0,0);
      if (0xf < local_41c) {
        FID_conflict__free(local_430[0]);
      }
      local_41c = 0xf;
      local_420 = 0;
      local_430[0] = (char **)((uint)local_430[0] & 0xffffff00);
      if (7 < local_44c) {
        FID_conflict__free(local_460[0]);
      }
      local_44c = 7;
      local_450 = 0;
      local_460[0] = (void *)((uint)local_460[0] & 0xffff0000);
      local_8 = -1;
      FUN_00424070(&local_448);
    }
  }
  else {
    local_41c = 0xf;
    local_420 = 0;
    local_430[0] = (char **)((uint)local_430[0] & 0xffffff00);
    local_8 = 0;
    if ((DAT_004ec260 & 1) == 0) {
      DAT_004ec260 = DAT_004ec260 | 1;
      local_8._0_1_ = 1;
      local_8._1_3_ = 0;
      FUN_00429320();
      FUN_00490f2f(&LAB_004bc4d0);
      local_8 = (uint)local_8._1_3_ << 8;
    }
    iVar2 = FUN_0042a820(&DAT_004ec268,(int *)local_430);
    if (iVar2 == 0) {
      bVar1 = FUN_004043d0((byte *)local_430);
      if (bVar1) {
        (**(code **)(**(int **)(*(int *)(*(int *)((int)this + 0x4b4) + 0x69c) + 0x10) + 0xe0))();
      }
      else {
        PostMessageW(*(HWND *)((int)this + 4),0x10,0,0);
        hWnd = FindWindowW(L"AsMainFram",L"小米助手");
        if (hWnd == (HWND)0x0) {
          lpParameters = FUN_0042fe30((undefined2 *)local_480,param_1);
          if (7 < *(uint *)(lpParameters + 10)) {
            lpParameters = *(LPCWSTR *)lpParameters;
          }
          ShellExecuteW((HWND)0x0,L"open",L"MiPhoneAssistant.exe",lpParameters,(LPCWSTR)0x0,5);
          FUN_004032f0(local_480);
        }
        else {
          SendMessageW(hWnd,0x112,0xf030,0);
        }
      }
    }
    else {
      PostMessageW(*(HWND *)((int)this + 4),0x10,0,0);
    }
    if (0xf < local_41c) {
      FID_conflict__free(local_430[0]);
    }
  }
  ExceptionList = local_10;
  FUN_004906e9(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


