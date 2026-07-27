// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_00418c90 @ 00418c90
// DIRECT CALL TARGETS:
//   00418cfc -> toUtf8_helper @ EXTERNAL:000000c2
//   00418d27 -> reallocData @ EXTERNAL:00000019
//   00418d67 -> flashtool_connect_device @ EXTERNAL:00000004
//   00418dc2 -> deallocate @ EXTERNAL:00000015
//   00418e06 -> deallocate @ EXTERNAL:00000015
//   00418e1e -> toUtf8_helper @ EXTERNAL:000000c2
//   00418e48 -> reallocData @ EXTERNAL:00000019
//   00418e82 -> toUtf8_helper @ EXTERNAL:000000c2
//   00418eac -> reallocData @ EXTERNAL:00000019
//   00418eda -> toUtf8_helper @ EXTERNAL:000000c2
//   00418f04 -> reallocData @ EXTERNAL:00000019
//   00418f57 -> deallocate @ EXTERNAL:00000015
//   00418f9a -> deallocate @ EXTERNAL:00000015


undefined4
FUN_00418c90(undefined4 param_1,int *param_2,int *param_3,int *param_4,int *param_5,
            undefined4 param_6)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  QArrayData *pQVar6;
  undefined4 uVar7;
  uint uVar8;
  QArrayData *pQVar9;
  QArrayData *local_3c;
  QArrayData *local_38;
  QArrayData *local_2c;
  QArrayData *local_28;
  QArrayData *local_24;
  QArrayData *local_20 [4];
  
  bVar5 = false;
  local_38 = (QArrayData *)0x0;
  if (*(int *)(*param_5 + 4) != 0) {
    QString::toUtf8_helper((QString *)local_20);
    if ((*(uint *)local_20[0] < 2) && (*(uint *)(local_20[0] + 0xc) == 0x10)) {
      uVar8 = 0x10;
    }
    else {
      QByteArray::reallocData
                (*(uint *)(local_20[0] + 4) + 1,(uint)(int)(char)local_20[0][0xb] >> 0x1f);
      uVar8 = *(uint *)(local_20[0] + 0xc);
    }
    local_38 = local_20[0] + uVar8;
    bVar5 = true;
  }
  bVar4 = false;
  local_3c = (QArrayData *)0x0;
  if (*(int *)(*param_4 + 4) == 0) {
    iVar1 = *(int *)(*param_3 + 4);
  }
  else {
    QString::toUtf8_helper((QString *)&local_24);
    if ((*(uint *)local_24 < 2) && (*(uint *)(local_24 + 0xc) == 0x10)) {
      uVar8 = 0x10;
    }
    else {
      QByteArray::reallocData(*(uint *)(local_24 + 4) + 1,(uint)(int)(char)local_24[0xb] >> 0x1f);
      uVar8 = *(uint *)(local_24 + 0xc);
    }
    local_3c = local_24 + uVar8;
    bVar4 = true;
    iVar1 = *(int *)(*param_3 + 4);
  }
  bVar3 = false;
  pQVar9 = (QArrayData *)0x0;
  if (iVar1 != 0) {
    QString::toUtf8_helper((QString *)&local_28);
    if ((*(uint *)local_28 < 2) && (*(uint *)(local_28 + 0xc) == 0x10)) {
      uVar8 = 0x10;
    }
    else {
      QByteArray::reallocData(*(uint *)(local_28 + 4) + 1,(uint)(int)(char)local_28[0xb] >> 0x1f);
      uVar8 = *(uint *)(local_28 + 0xc);
    }
    pQVar9 = local_28 + uVar8;
    bVar3 = true;
  }
  if (*(int *)(*param_2 + 4) == 0) {
    bVar2 = false;
    pQVar6 = (QArrayData *)0x0;
  }
  else {
    QString::toUtf8_helper((QString *)&local_2c);
    if ((*(uint *)local_2c < 2) && (*(uint *)(local_2c + 0xc) == 0x10)) {
      uVar8 = 0x10;
    }
    else {
      QByteArray::reallocData(*(uint *)(local_2c + 4) + 1,(uint)(int)(char)local_2c[0xb] >> 0x1f);
      uVar8 = *(uint *)(local_2c + 0xc);
    }
    pQVar6 = local_2c + uVar8;
    bVar2 = true;
  }
  uVar7 = flashtool_connect_device(param_1,pQVar6,pQVar9,local_3c,local_38,param_6);
  if (bVar2) {
    if (*(int *)local_2c == 0) {
LAB_00418f84:
      QArrayData::deallocate(local_2c,1,4);
    }
    else if (*(int *)local_2c != -1) {
      LOCK();
      *(int *)local_2c = *(int *)local_2c + -1;
      UNLOCK();
      if (*(int *)local_2c == 0) goto LAB_00418f84;
    }
  }
  if (bVar3) {
    if (*(int *)local_28 == 0) {
LAB_00418f41:
      QArrayData::deallocate(local_28,1,4);
    }
    else if (*(int *)local_28 != -1) {
      LOCK();
      *(int *)local_28 = *(int *)local_28 + -1;
      UNLOCK();
      if (*(int *)local_28 == 0) goto LAB_00418f41;
    }
  }
  if (bVar4) {
    if (*(int *)local_24 == 0) {
LAB_00418df0:
      QArrayData::deallocate(local_24,1,4);
    }
    else if (*(int *)local_24 != -1) {
      LOCK();
      *(int *)local_24 = *(int *)local_24 + -1;
      UNLOCK();
      if (*(int *)local_24 == 0) goto LAB_00418df0;
    }
  }
  if (bVar5) {
    if (*(int *)local_20[0] == 0) {
LAB_00418dac:
      QArrayData::deallocate(local_20[0],1,4);
      return uVar7;
    }
    if (*(int *)local_20[0] != -1) {
      LOCK();
      *(int *)local_20[0] = *(int *)local_20[0] + -1;
      UNLOCK();
      if (*(int *)local_20[0] == 0) goto LAB_00418dac;
    }
  }
  return uVar7;
}


