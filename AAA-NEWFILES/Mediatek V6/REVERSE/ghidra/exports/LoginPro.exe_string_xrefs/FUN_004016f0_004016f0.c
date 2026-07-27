// PROGRAM: LoginPro.exe
// FUNCTION: FUN_004016f0 @ 004016f0
// REFERENCED STRINGS:
//   https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&json=false&passive=true&hidden=false&_locale=zh_CN&checkSafePhone=true
//   https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&json=false&passive=true&hidden=false&_snsDefault=facebook&_locale=en&checkSafePhone=true


void __fastcall FUN_004016f0(int param_1)

{
  void *pvVar1;
  int iVar2;
  undefined4 *puVar3;
  uint *this;
  wchar_t *extraout_ECX;
  undefined4 extraout_ECX_00;
  pair<unsigned___int64,unsigned___int64> *ppVar4;
  wchar_t *pwVar5;
  char *pcVar6;
  void **ppvVar7;
  LPCWSTR pWVar8;
  uint uVar9;
  undefined4 uVar10;
  int *piVar11;
  uint uStack_1a4;
  undefined1 auStack_198 [12];
  undefined4 uStack_18c;
  uint uStack_188;
  int iStack_184;
  int iStack_180;
  int iStack_17c;
  int iStack_178;
  int aiStack_174 [3];
  uint local_168 [80];
  uint uStack_28;
  void *pvStack_20;
  uint local_1c;
  undefined4 uStack_18;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_004b4af2;
  local_14 = ExceptionList;
  local_1c = DAT_004e54c0 ^ (uint)auStack_198;
  uStack_1a4 = DAT_004e54c0 ^ (uint)&stack0xfffffe60;
  ExceptionList = &local_14;
  FUN_00491b40(local_168,0,0x148);
  FUN_0045619b(local_168);
  piVar11 = (int *)0x0;
  local_c = 0;
  pvVar1 = (void *)(*(int *)(param_1 + 0x698) + 0x2c);
  uVar10 = 0;
  pWVar8 = (LPCWSTR)0x0;
  pwVar5 = extraout_ECX;
  FUN_00457a54(&stack0xfffffe48,L"weblogin.xml");
  iVar2 = FUN_00456908(local_168,pwVar5,pWVar8,uVar10,pvVar1,piVar11);
  if (iVar2 == 0) {
    (**(code **)(*(int *)(param_1 + 0x658) + 0x24))();
  }
  else {
    (**(code **)(*(int *)(param_1 + 0x658) + 0x14))();
    FUN_004592e0((void *)(*(int *)(param_1 + 0x698) + 0x2c),param_1 + 0x694);
    puVar3 = (undefined4 *)FUN_00490765(0x18);
    puStack_10._0_1_ = 1;
    if (puVar3 == (undefined4 *)0x0) {
      piVar11 = (int *)0x0;
    }
    else {
      *puVar3 = 0;
      puVar3[1] = 0;
      puVar3[2] = 0;
      puVar3[3] = 0;
      *(undefined8 *)(puVar3 + 4) = 0;
      piVar11 = FUN_00404ac0(puVar3,(void *)(*(int *)(param_1 + 0x698) + 0x2c));
    }
    puStack_10._0_1_ = 0;
    *(int **)(param_1 + 0x69c) = piVar11;
    this = (uint *)FUN_00490765(0x34);
    puStack_10._0_1_ = 2;
    if (this == (uint *)0x0) {
      puVar3 = (undefined4 *)0x0;
    }
    else {
      FUN_00491b40(this,0,0x34);
      puVar3 = FUN_004378a0(this,param_1 + 0x690);
    }
    puStack_10 = (undefined1 *)((uint)puStack_10._1_3_ << 8);
    *(undefined4 **)(param_1 + 0x6d8) = puVar3;
    puVar3 = (undefined4 *)(**(code **)(*(int *)**(undefined4 **)(param_1 + 0x69c) + 0x6c))();
    iStack_180 = *puVar3;
    iVar2 = (**(code **)(*(int *)**(undefined4 **)(param_1 + 0x69c) + 0x6c))();
    iStack_180 = *(int *)(iVar2 + 4);
    iStack_17c = (**(code **)(*(int *)**(undefined4 **)(param_1 + 0x69c) + 0x7c))();
    iStack_17c = iStack_17c + iStack_184;
    iStack_178 = (**(code **)(*(int *)**(undefined4 **)(param_1 + 0x69c) + 0x84))();
    iStack_178 = iStack_178 + iStack_180;
    uStack_188 = 0xf;
    uStack_18c = 0;
    uStack_18 = CONCAT31(uStack_18._1_3_,3);
    iVar2 = FUN_004021e0(&DAT_004e6a9c,(ushort *)&DAT_004d1000,extraout_ECX_00,3);
    if (iVar2 == -1) {
      uVar9 = 0x81;
      pcVar6 = 
      "https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&json=false&passive=true&hidden=false&_locale=zh_CN&checkSafePhone=true"
      ;
    }
    else {
      uVar9 = 0x93;
      pcVar6 = 
      "https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&json=false&passive=true&hidden=false&_snsDefault=facebook&_locale=en&checkSafePhone=true"
      ;
    }
    FUN_00402820(&stack0xfffffe64,(int *)pcVar6,uVar9);
    ppvVar7 = (void **)&stack0xfffffe64;
    ppVar4 = (pair<unsigned___int64,unsigned___int64> *)&iStack_184;
    uVar10 = FUN_0048280f(*(int *)(param_1 + 0x698));
    FUN_00437a90(*(void **)(param_1 + 0x6d8),uVar10,ppVar4,ppvVar7);
    if (0xf < uStack_188) {
      FID_conflict__free((void *)((uint)this & 0xffffff00));
    }
    uStack_188 = 0xf;
    uStack_18c = 0;
  }
  uStack_18 = 0xffffffff;
  thunk_FUN_0046120d(aiStack_174);
  ExceptionList = pvStack_20;
  FUN_004906e9(uStack_28 ^ (uint)&uStack_1a4);
  return;
}


