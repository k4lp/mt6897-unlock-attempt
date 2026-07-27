// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_00419070 @ 00419070
// DIRECT CALL TARGETS:
//   004190c1 -> toUtf8_helper @ EXTERNAL:000000c2
//   004190ec -> reallocData @ EXTERNAL:00000019
//   00419124 -> flashtool_enter_mode @ EXTERNAL:00000003
//   0041917d -> deallocate @ EXTERNAL:00000015
//   004191c6 -> deallocate @ EXTERNAL:00000015
//   00419209 -> deallocate @ EXTERNAL:00000015
//   0041922a -> toUtf8_helper @ EXTERNAL:000000c2
//   00419254 -> reallocData @ EXTERNAL:00000019
//   0041928e -> toUtf8_helper @ EXTERNAL:000000c2
//   004192b4 -> reallocData @ EXTERNAL:00000019


undefined4
FUN_00419070(undefined4 param_1,int *param_2,int *param_3,int *param_4,undefined4 param_5)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  QArrayData *pQVar5;
  undefined4 uVar6;
  uint uVar7;
  QArrayData *pQVar8;
  QArrayData *local_34;
  QArrayData *local_28;
  QArrayData *local_24;
  QArrayData *local_20 [4];
  
  bVar4 = false;
  local_34 = (QArrayData *)0x0;
  if (*(int *)(*param_4 + 4) == 0) {
    iVar1 = *(int *)(*param_3 + 4);
  }
  else {
    QString::toUtf8_helper((QString *)local_20);
    if ((*(uint *)local_20[0] < 2) && (*(uint *)(local_20[0] + 0xc) == 0x10)) {
      uVar7 = 0x10;
    }
    else {
      QByteArray::reallocData
                (*(uint *)(local_20[0] + 4) + 1,(uint)(int)(char)local_20[0][0xb] >> 0x1f);
      uVar7 = *(uint *)(local_20[0] + 0xc);
    }
    local_34 = local_20[0] + uVar7;
    bVar4 = true;
    iVar1 = *(int *)(*param_3 + 4);
  }
  bVar3 = false;
  pQVar8 = (QArrayData *)0x0;
  if (iVar1 != 0) {
    QString::toUtf8_helper((QString *)&local_24);
    if ((*(uint *)local_24 < 2) && (*(uint *)(local_24 + 0xc) == 0x10)) {
      uVar7 = 0x10;
    }
    else {
      QByteArray::reallocData(*(uint *)(local_24 + 4) + 1,(uint)(int)(char)local_24[0xb] >> 0x1f);
      uVar7 = *(uint *)(local_24 + 0xc);
    }
    pQVar8 = local_24 + uVar7;
    bVar3 = true;
  }
  if (*(int *)(*param_2 + 4) == 0) {
    bVar2 = false;
    pQVar5 = (QArrayData *)0x0;
  }
  else {
    QString::toUtf8_helper((QString *)&local_28);
    if ((*(uint *)local_28 < 2) && (*(uint *)(local_28 + 0xc) == 0x10)) {
      uVar7 = 0x10;
    }
    else {
      QByteArray::reallocData(*(uint *)(local_28 + 4) + 1,(uint)(int)(char)local_28[0xb] >> 0x1f);
      uVar7 = *(uint *)(local_28 + 0xc);
    }
    pQVar5 = local_28 + uVar7;
    bVar2 = true;
  }
  uVar6 = flashtool_enter_mode(param_1,pQVar5,pQVar8,local_34,param_5);
  if (bVar2) {
    if (*(int *)local_28 == 0) {
LAB_004191f3:
      QArrayData::deallocate(local_28,1,4);
    }
    else if (*(int *)local_28 != -1) {
      LOCK();
      *(int *)local_28 = *(int *)local_28 + -1;
      UNLOCK();
      if (*(int *)local_28 == 0) goto LAB_004191f3;
    }
  }
  if (bVar3) {
    if (*(int *)local_24 == 0) {
LAB_004191b0:
      QArrayData::deallocate(local_24,1,4);
    }
    else if (*(int *)local_24 != -1) {
      LOCK();
      *(int *)local_24 = *(int *)local_24 + -1;
      UNLOCK();
      if (*(int *)local_24 == 0) goto LAB_004191b0;
    }
  }
  if (bVar4) {
    if (*(int *)local_20[0] == 0) {
LAB_00419167:
      QArrayData::deallocate(local_20[0],1,4);
      return uVar6;
    }
    if (*(int *)local_20[0] != -1) {
      LOCK();
      *(int *)local_20[0] = *(int *)local_20[0] + -1;
      UNLOCK();
      if (*(int *)local_20[0] == 0) goto LAB_00419167;
    }
  }
  return uVar6;
}


