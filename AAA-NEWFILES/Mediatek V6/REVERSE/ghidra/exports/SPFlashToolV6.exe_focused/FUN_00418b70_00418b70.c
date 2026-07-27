// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_00418b70 @ 00418b70
// DIRECT CALL TARGETS:
//   00418b8e -> toUtf8_helper @ EXTERNAL:000000c2
//   00418bb8 -> reallocData @ EXTERNAL:00000019
//   00418bf3 -> flashtool_scan_device @ EXTERNAL:00000007
//   00418c31 -> deallocate @ EXTERNAL:00000015


undefined4
FUN_00418b70(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5)

{
  bool bVar1;
  QArrayData *pQVar2;
  undefined4 uVar3;
  uint uVar4;
  QArrayData *local_10;
  
  if (*(int *)(*param_1 + 4) == 0) {
    bVar1 = false;
    pQVar2 = (QArrayData *)0x0;
  }
  else {
    QString::toUtf8_helper((QString *)&local_10);
    if ((*(uint *)local_10 < 2) && (*(uint *)(local_10 + 0xc) == 0x10)) {
      uVar4 = 0x10;
    }
    else {
      QByteArray::reallocData(*(uint *)(local_10 + 4) + 1,(uint)(int)(char)local_10[0xb] >> 0x1f);
      uVar4 = *(uint *)(local_10 + 0xc);
    }
    pQVar2 = local_10 + uVar4;
    bVar1 = true;
  }
  uVar3 = flashtool_scan_device(pQVar2,param_2,param_3,param_4,param_5);
  if (bVar1) {
    if (*(int *)local_10 == 0) {
LAB_00418c1b:
      QArrayData::deallocate(local_10,1,4);
      return uVar3;
    }
    if (*(int *)local_10 != -1) {
      LOCK();
      *(int *)local_10 = *(int *)local_10 + -1;
      UNLOCK();
      if (*(int *)local_10 == 0) goto LAB_00418c1b;
    }
  }
  return uVar3;
}


