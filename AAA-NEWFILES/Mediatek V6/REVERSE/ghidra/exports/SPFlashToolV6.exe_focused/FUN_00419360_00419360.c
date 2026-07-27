// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_00419360 @ 00419360
// DIRECT CALL TARGETS:
//   00419389 -> flashtool_execute_command @ EXTERNAL:00000002
//   004193aa -> toUtf8_helper @ EXTERNAL:000000c2
//   004193d0 -> reallocData @ EXTERNAL:00000019
//   004193f2 -> flashtool_execute_command @ EXTERNAL:00000002
//   00419425 -> deallocate @ EXTERNAL:00000015


undefined4 FUN_00419360(undefined4 param_1,int *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  uint uVar2;
  QArrayData *local_10;
  
  if (*(int *)(*param_2 + 4) == 0) {
    uVar1 = flashtool_execute_command(param_1,0,param_3);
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
    uVar1 = flashtool_execute_command(param_1,local_10 + uVar2,param_3);
    if (*(int *)local_10 == 0) {
LAB_0041940f:
      QArrayData::deallocate(local_10,1,4);
      return uVar1;
    }
    if (*(int *)local_10 != -1) {
      LOCK();
      *(int *)local_10 = *(int *)local_10 + -1;
      UNLOCK();
      if (*(int *)local_10 == 0) goto LAB_0041940f;
    }
  }
  return uVar1;
}


