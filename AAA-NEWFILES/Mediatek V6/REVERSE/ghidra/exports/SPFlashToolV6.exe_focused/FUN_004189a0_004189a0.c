// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_004189a0 @ 004189a0
// DIRECT CALL TARGETS:
//   004189c2 -> flashtool_env_set_log @ EXTERNAL:00000008
//   004189da -> toUtf8_helper @ EXTERNAL:000000c2
//   00418a00 -> reallocData @ EXTERNAL:00000019
//   00418a1b -> flashtool_env_set_log @ EXTERNAL:00000008
//   00418a4b -> deallocate @ EXTERNAL:00000015


void FUN_004189a0(undefined4 param_1,int *param_2)

{
  uint uVar1;
  QArrayData *local_10;
  
  if (*(int *)(*param_2 + 4) == 0) {
    flashtool_env_set_log(param_1,0);
  }
  else {
    QString::toUtf8_helper((QString *)&local_10);
    if ((*(uint *)local_10 < 2) && (*(uint *)(local_10 + 0xc) == 0x10)) {
      uVar1 = 0x10;
    }
    else {
      QByteArray::reallocData(*(uint *)(local_10 + 4) + 1,(uint)(int)(char)local_10[0xb] >> 0x1f);
      uVar1 = *(uint *)(local_10 + 0xc);
    }
    flashtool_env_set_log(param_1,local_10 + uVar1);
    if (*(int *)local_10 == 0) {
LAB_00418a38:
      QArrayData::deallocate(local_10,1,4);
      return;
    }
    if (*(int *)local_10 != -1) {
      LOCK();
      *(int *)local_10 = *(int *)local_10 + -1;
      UNLOCK();
      if (*(int *)local_10 == 0) goto LAB_00418a38;
    }
  }
  return;
}


