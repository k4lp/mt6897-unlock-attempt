// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_00408550 @ 00408550
// DIRECT CALL TARGETS:
//   0040859b -> append @ EXTERNAL:000000cf
//   004085ce -> deallocate @ EXTERNAL:00000015


undefined4 * __thiscall FUN_00408550(undefined4 *param_1,int param_2)

{
  int *piVar1;
  QArrayData *local_20 [4];
  
  piVar1 = *(int **)(param_2 + 0x1c);
  if (*(char *)(param_2 + 0x14) == '\x02') {
    local_20[0] = (QArrayData *)&DAT_00529238;
    *param_1 = piVar1;
    if (1 < *piVar1 + 1U) {
      LOCK();
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    QString::append((QString *)local_20);
    if (*(int *)local_20[0] == 0) {
LAB_004085bb:
      QArrayData::deallocate(local_20[0],2,4);
      return param_1;
    }
    if (*(int *)local_20[0] != -1) {
      LOCK();
      *(int *)local_20[0] = *(int *)local_20[0] + -1;
      UNLOCK();
      if (*(int *)local_20[0] == 0) goto LAB_004085bb;
    }
  }
  else {
    *param_1 = piVar1;
    if (1 < *piVar1 + 1U) {
      LOCK();
      *piVar1 = *piVar1 + 1;
      UNLOCK();
      return param_1;
    }
  }
  return param_1;
}


