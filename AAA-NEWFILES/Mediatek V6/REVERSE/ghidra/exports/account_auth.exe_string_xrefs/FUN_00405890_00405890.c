// PROGRAM: account_auth.exe
// FUNCTION: FUN_00405890 @ 00405890
// REFERENCED STRINGS:
//   CheckFrame::OnQueryAuthSignature


void __thiscall FUN_00405890(void *this,int param_1,ushort *param_2)

{
  ushort uVar1;
  uint uVar2;
  DWORD *pDVar3;
  LPVOID pvVar4;
  LONG LVar5;
  void **ppvVar6;
  int *this_00;
  ushort *puVar7;
  uint uVar8;
  ushort **ppuVar9;
  int *piVar10;
  void *this_01;
  undefined4 *puVar11;
  int *extraout_ECX;
  bool bVar12;
  uint in_stack_0000001c;
  int iVar13;
  TypeDescriptor *pTVar14;
  TypeDescriptor *pTVar15;
  int iVar16;
  undefined4 *local_58;
  undefined4 local_54;
  int local_50;
  void *local_4c;
  void *local_48 [5];
  uint local_34;
  void *local_30 [2];
  char *local_28;
  char *local_24;
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  puStack_c = &LAB_004baac0;
  local_10 = ExceptionList;
  uVar2 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_4c = (void *)param_1;
  local_50 = param_1;
  local_54 = 0;
  local_8 = 0;
  local_18 = uVar2;
  pDVar3 = (DWORD *)FUN_0041e4a0();
  pvVar4 = TlsGetValue(*pDVar3);
  if (pvVar4 != DAT_004fdcbc) {
    local_4c = this;
    FUN_00406ba0(&local_58,&local_4c,&local_50,(int *)&param_2,FUN_00405890,0);
    local_8._0_1_ = 1;
    local_1c = FUN_00417cc0();
    local_28 = "CheckFrame::OnQueryAuthSignature";
    local_24 = "check_frame.cpp";
    local_20 = 100;
    FUN_0041cf00(DAT_004fdcbc,(uint *)&local_28,extraout_ECX);
    local_8 = (uint)local_8._1_3_ << 8;
    if (local_58 != (undefined4 *)0x0) {
      LVar5 = InterlockedExchangeAdd(local_58 + 1,-1);
      if (((LVar5 == 1) && (local_58 + 1 != (LONG *)0x0)) && (local_58 != (undefined4 *)0x0)) {
        (**(code **)*local_58)(1);
      }
    }
    goto LAB_00405ad8;
  }
  if (*(int *)((int)this + 0x60) == 0) goto LAB_00405ad8;
  iVar16 = 0;
  pTVar15 = &DuiLib::CLabelUI::RTTI_Type_Descriptor;
  pTVar14 = &DuiLib::CControlUI::RTTI_Type_Descriptor;
  iVar13 = 0;
  ppvVar6 = (void **)FUN_0045a7f6((void *)(*(int *)((int)this + 8) + 0x2c),L"bind_status");
  this_00 = (int *)FUN_004b970a(ppvVar6,iVar13,(int)pTVar14,(int)pTVar15,iVar16);
  if (param_1 == 0) goto LAB_00405ad8;
  puVar7 = &DAT_004da228;
  ppuVar9 = &param_2;
  if (7 < in_stack_0000001c) {
    ppuVar9 = (ushort **)param_2;
  }
  do {
    uVar1 = *(ushort *)ppuVar9;
    bVar12 = uVar1 < *puVar7;
    if (uVar1 != *puVar7) {
LAB_004059f6:
      uVar8 = -(uint)bVar12 | 1;
      goto LAB_004059fb;
    }
    if (uVar1 == 0) break;
    uVar1 = *(ushort *)((int)ppuVar9 + 2);
    bVar12 = uVar1 < puVar7[1];
    if (uVar1 != puVar7[1]) goto LAB_004059f6;
    ppuVar9 = ppuVar9 + 1;
    puVar7 = puVar7 + 2;
  } while (uVar1 != 0);
  uVar8 = 0;
LAB_004059fb:
  if (uVar8 == 0) {
LAB_00405a52:
    piVar10 = (int *)FUN_00414ba0((undefined1 *)local_48,(int)local_4c);
    local_8._0_1_ = 2;
    if (0xf < (uint)piVar10[5]) {
      piVar10 = (int *)*piVar10;
    }
    ppvVar6 = local_30;
    this_01 = (void *)FUN_00401f40();
    puVar11 = (undefined4 *)FUN_00412420(this_01,(LPWSTR)ppvVar6,piVar10);
    local_8 = CONCAT31(local_8._1_3_,3);
    if (7 < (uint)puVar11[5]) {
      puVar11 = (undefined4 *)*puVar11;
    }
    (**(code **)(*this_00 + 0x3c))(puVar11);
    if (7 < local_1c) {
      FID_conflict__free(local_30[0]);
    }
    local_1c = 7;
    local_8 = local_8 & 0xffffff00;
    local_20 = 0;
    local_30[0] = (void *)((uint)local_30[0] & 0xffff0000);
    if (0xf < local_34) {
      FID_conflict__free(local_48[0]);
    }
  }
  else {
    ppuVar9 = &param_2;
    if (7 < in_stack_0000001c) {
      ppuVar9 = (ushort **)param_2;
    }
    puVar7 = &DAT_004da230;
    do {
      uVar1 = *(ushort *)ppuVar9;
      bVar12 = uVar1 < *puVar7;
      if (uVar1 != *puVar7) {
LAB_00405a36:
        uVar8 = -(uint)bVar12 | 1;
        goto LAB_00405a3b;
      }
      if (uVar1 == 0) break;
      uVar1 = *(ushort *)((int)ppuVar9 + 2);
      bVar12 = uVar1 < puVar7[1];
      if (uVar1 != puVar7[1]) goto LAB_00405a36;
      ppuVar9 = ppuVar9 + 1;
      puVar7 = puVar7 + 2;
    } while (uVar1 != 0);
    uVar8 = 0;
LAB_00405a3b:
    if (uVar8 == 0) goto LAB_00405a52;
    ppuVar9 = &param_2;
    if (7 < in_stack_0000001c) {
      ppuVar9 = (ushort **)param_2;
    }
    (**(code **)(*this_00 + 0x3c))(ppuVar9,uVar2);
  }
  FUN_00461936(this_00,-0x10000);
LAB_00405ad8:
  if (7 < in_stack_0000001c) {
    FID_conflict__free(param_2);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


