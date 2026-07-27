// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_00418a80 @ 00418a80
// DIRECT CALL TARGETS:
//   00418a9b -> flashtool_startup @ EXTERNAL:0000000a
//   00418aba -> toUtf8_helper @ EXTERNAL:000000c2
//   00418ae0 -> reallocData @ EXTERNAL:00000019
//   00418af4 -> flashtool_startup @ EXTERNAL:0000000a
//   00418b27 -> deallocate @ EXTERNAL:00000015


undefined4 FUN_00418a80(int *param_1)

{
  undefined4 uVar1;
  uint uVar2;
  QArrayData *local_10;
  
  if (*(int *)(*param_1 + 4) == 0) {
    uVar1 = flashtool_startup(0);
  }
  else {
    QString::toUtf8_helper((QString *)&local_10);
    if ((*(uint *)local_10 < 2) && (*(uint *)(local_10 + 0xc) == 0x10)) {
      uVar2 = 0x10;
    }
    else {
      QByteArray::reallocData(*(uint *)(local_10 + 4) + 1,(uint)(int)(char)local_10[0xb] >> 0x1f);
      uVar2 = *(uint *)(local_10 + 0xc);
    }
    uVar1 = flashtool_startup(local_10 + uVar2);
    if (*(int *)local_10 == 0) {
LAB_00418b11:
      QArrayData::deallocate(local_10,1,4);
      return uVar1;
    }
    if (*(int *)local_10 != -1) {
      LOCK();
      *(int *)local_10 = *(int *)local_10 + -1;
      UNLOCK();
      if (*(int *)local_10 == 0) goto LAB_00418b11;
    }
  }
  return uVar1;
}


