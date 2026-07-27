// PROGRAM: LoginPro.exe
// FUNCTION: FUN_00429a50 @ 00429a50
// REFERENCED STRINGS:
//   clientId:MITUNES
//   Content-Type: application/x-www-form-urlencoded


void __fastcall FUN_00429a50(uint *param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  undefined4 uVar2;
  void *pvVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  void **ppvVar7;
  int iVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  undefined8 uVar11;
  int in_stack_0000002c;
  int in_stack_00000038;
  void *local_5c [4];
  undefined4 local_4c;
  uint local_48;
  void *local_44 [4];
  undefined4 local_34;
  uint local_30;
  void *local_2c [4];
  void *local_1c;
  void *local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  puStack_c = &LAB_004b8550;
  local_10 = ExceptionList;
  uVar1 = DAT_004e54c0 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_8 = 0;
  local_14 = uVar1;
  uVar2 = curl_slist_append(0,"Accept:*/*",uVar1);
  uVar2 = curl_slist_append(uVar2,"clientId:MITUNES");
  pvVar3 = (void *)FUN_00431470((undefined8 *)local_5c);
  local_8 = CONCAT31(local_8._1_3_,1);
  piVar4 = FUN_00427930((int *)local_44,(int *)"User-Agent:",pvVar3);
  if (0xf < (uint)piVar4[5]) {
    piVar4 = (int *)*piVar4;
  }
  uVar2 = curl_slist_append(uVar2,piVar4,uVar1);
  if (0xf < local_30) {
    FID_conflict__free(local_44[0]);
  }
  local_8 = local_8 & 0xffffff00;
  local_30 = 0xf;
  local_34 = 0;
  local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
  if (0xf < local_48) {
    FID_conflict__free(local_5c[0]);
  }
  local_48 = 0xf;
  local_4c = 0;
  local_5c[0] = (void *)((uint)local_5c[0] & 0xffffff00);
  uVar2 = curl_slist_append(uVar2);
  iVar5 = curl_slist_append(uVar2,"Content-Type: application/x-www-form-urlencoded");
  if (in_stack_0000002c != 0) {
    iVar5 = curl_slist_append(iVar5);
  }
  FUN_00427da0(0x40,"Begin req:%s");
  iVar6 = curl_easy_init();
  if (iVar6 != 0) {
    curl_easy_setopt(iVar6,0x2712);
    curl_easy_setopt(iVar6,0x2a);
    curl_easy_setopt(iVar6,0x2727);
    local_18 = (void *)0xf;
    local_1c = (void *)0x0;
    local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
    local_8._0_1_ = 2;
    if (in_stack_00000038 != 0) {
      ppvVar7 = (void **)FUN_00431940((undefined1 *)local_5c,(int *)&stack0x00000034);
      if (local_2c != ppvVar7) {
        if ((void *)0xf < local_18) {
          FID_conflict__free(local_2c[0]);
        }
        local_18 = (void *)0xf;
        local_1c = (void *)0x0;
        local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
        if (ppvVar7[5] < (void *)0x10) {
          if ((int)ppvVar7[4] + 1U != 0) {
            FUN_004907c0((undefined8 *)local_2c,(undefined8 *)ppvVar7,(int)ppvVar7[4] + 1U);
          }
        }
        else {
          local_2c[0] = *ppvVar7;
          *ppvVar7 = (void *)0x0;
        }
        local_1c = ppvVar7[4];
        local_18 = ppvVar7[5];
        ppvVar7[5] = (void *)0xf;
        ppvVar7[4] = (void *)0x0;
        *(undefined1 *)ppvVar7 = 0;
      }
      if (0xf < local_48) {
        FID_conflict__free(local_5c[0]);
      }
      curl_easy_setopt(iVar6,0x271f);
    }
    curl_easy_setopt(iVar6,0x2f);
    uVar11 = __alldiv(*param_1,param_1[1],1000000,0);
    curl_easy_setopt(iVar6,0xd,uVar11);
    curl_easy_setopt(iVar6,0x40,0);
    curl_easy_setopt(iVar6,0x4e2b);
    local_30 = 0xf;
    local_34 = 0;
    local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
    local_8 = CONCAT31(local_8._1_3_,3);
    curl_easy_setopt(iVar6,0x2711);
    iVar8 = curl_easy_perform();
    if (iVar8 == 0) {
      curl_easy_getinfo(iVar6,0x200002);
      curl_easy_getinfo(iVar6,0x20000b);
      puVar9 = (undefined8 *)FUN_004133b0(local_44,(undefined1 *)local_5c,0,0);
      puVar10 = (undefined8 *)(param_2 + 4);
      if (puVar10 != puVar9) {
        if (0xf < *(uint *)(param_2 + 0x18)) {
          FID_conflict__free(*(void **)puVar10);
        }
        *(undefined4 *)(param_2 + 0x18) = 0xf;
        *(undefined4 *)(param_2 + 0x14) = 0;
        *(undefined1 *)puVar10 = 0;
        if (*(uint *)((int)puVar9 + 0x14) < 0x10) {
          if (*(int *)(puVar9 + 2) + 1U != 0) {
            FUN_004907c0(puVar10,puVar9,*(int *)(puVar9 + 2) + 1U);
          }
        }
        else {
          *(undefined4 *)puVar10 = *(undefined4 *)puVar9;
          *(undefined4 *)puVar9 = 0;
        }
        *(undefined4 *)(param_2 + 0x14) = *(undefined4 *)(puVar9 + 2);
        *(undefined4 *)(param_2 + 0x18) = *(undefined4 *)((int)puVar9 + 0x14);
        *(undefined4 *)((int)puVar9 + 0x14) = 0xf;
        *(undefined4 *)(puVar9 + 2) = 0;
        *(undefined1 *)puVar9 = 0;
      }
      if (0xf < local_48) {
        FID_conflict__free(local_5c[0]);
      }
      puVar9 = (undefined8 *)FUN_004133b0(local_44,(undefined1 *)local_5c,0,0xffffffff);
      puVar10 = (undefined8 *)(param_2 + 0x1c);
      if (puVar10 != puVar9) {
        if (0xf < *(uint *)(param_2 + 0x30)) {
          FID_conflict__free(*(void **)puVar10);
        }
        *(undefined4 *)(param_2 + 0x30) = 0xf;
        *(undefined4 *)(param_2 + 0x2c) = 0;
        *(undefined1 *)puVar10 = 0;
        if (*(uint *)((int)puVar9 + 0x14) < 0x10) {
          if (*(int *)(puVar9 + 2) + 1U != 0) {
            FUN_004907c0(puVar10,puVar9,*(int *)(puVar9 + 2) + 1U);
          }
        }
        else {
          *(undefined4 *)puVar10 = *(undefined4 *)puVar9;
          *(undefined4 *)puVar9 = 0;
        }
        *(undefined4 *)(param_2 + 0x2c) = *(undefined4 *)(puVar9 + 2);
        *(undefined4 *)(param_2 + 0x30) = *(undefined4 *)((int)puVar9 + 0x14);
        *(undefined4 *)((int)puVar9 + 0x14) = 0xf;
        *(undefined4 *)(puVar9 + 2) = 0;
        *(undefined1 *)puVar9 = 0;
      }
      if (0xf < local_48) {
        FID_conflict__free(local_5c[0]);
      }
    }
    if (0xf < local_30) {
      FID_conflict__free(local_44[0]);
    }
    local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
    local_34 = 0;
    local_30 = 0xf;
    if ((void *)0xf < local_18) {
      FID_conflict__free(local_2c[0]);
    }
    local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
    local_1c = (void *)0x0;
    local_18 = (void *)0xf;
    curl_easy_cleanup();
  }
  if (iVar5 != 0) {
    curl_slist_free_all();
  }
  FUN_00427da0(0x40,"Finish req:%s");
  FUN_00429ef0(&param_3);
  ExceptionList = local_10;
  FUN_004906e9(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


