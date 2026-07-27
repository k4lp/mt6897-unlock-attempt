// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_00405760 @ 00405760
// DIRECT CALL TARGETS:
//   00405798 -> FUN_0041bb00 @ 0041bb00
//   004057c2 -> FUN_004086c0 @ 004086c0
//   004057dc -> toUtf8_helper @ EXTERNAL:000000c2
//   00405802 -> reallocData @ EXTERNAL:00000019
//   00405822 -> FUN_0041bb00 @ 0041bb00
//   00405868 -> FUN_00408720 @ 00408720
//   00405886 -> FUN_004087c0 @ 004087c0
//   00405896 -> FUN_004086c0 @ 004086c0
//   004058bb -> FUN_00418b70 @ 00418b70
//   004058f3 -> deallocate @ EXTERNAL:00000015
//   00405903 -> FUN_00405690 @ 00405690
//   00405923 -> deallocate @ EXTERNAL:00000015
//   00405949 -> deallocate @ EXTERNAL:00000015
//   00405952 -> FUN_00408720 @ 00408720
//   00405986 -> FUN_0041bb00 @ 0041bb00
//   00405993 -> FUN_004086c0 @ 004086c0
//   004059a5 -> toUtf8_helper @ EXTERNAL:000000c2
//   004059cb -> reallocData @ EXTERNAL:00000019
//   004059ee -> strcpy_s @ EXTERNAL:00000466
//   00405a3d -> deallocate @ EXTERNAL:00000015
//   00405a76 -> deallocate @ EXTERNAL:00000015
//   00405aa0 -> FUN_00419460 @ 00419460
//   00405ae4 -> toLocal8Bit_helper @ EXTERNAL:000000cc
//   00405b03 -> FUN_0041bb00 @ 0041bb00
//   00405b0b -> FUN_004c1080 @ 004c1080
//   00405b17 -> __cxa_allocate_exception @ 004ba8c0
//   00405b42 -> FUN_00418520 @ 00418520
//   00405b5d -> __cxa_throw @ 004ba878
//   00405b67 -> FUN_004ef5f0 @ 004ef5f0
//   00405b6f -> _Unwind_Resume @ 004bab38


void __fastcall FUN_00405760(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  code *pcVar4;
  QArrayData **ppQVar5;
  uint uVar6;
  code *local_3c;
  QArrayData *local_38;
  QArrayData *local_34 [2];
  QArrayData *local_2c;
  char *local_28;
  char *local_24;
  undefined4 local_20;
  
  ppQVar5 = &local_2c;
  local_2c = (QArrayData *)0x2;
  local_28 = "scan_com_port";
  local_24 = "../SP_Flash_Tool_src_6.2136/Conn/Connection.cpp";
  local_20 = 0x40;
  FUN_0041bb00(ppQVar5,"scan device START.");
  local_2c = (QArrayData *)0x2;
  local_28 = "scan_com_port";
  local_24 = "../SP_Flash_Tool_src_6.2136/Conn/Connection.cpp";
  local_20 = 0x41;
  FUN_004086c0(*(undefined4 *)(param_1 + 0xc));
  pcVar4 = toUtf8_helper_exref;
  QString::toUtf8_helper((QString *)local_34);
  if ((*(uint *)local_34[0] < 2) && (*(uint *)(local_34[0] + 0xc) == 0x10)) {
    uVar6 = 0x10;
  }
  else {
    QByteArray::reallocData
              (*(uint *)(local_34[0] + 4) + 1,(uint)(int)(char)local_34[0][0xb] >> 0x1f);
    uVar6 = *(uint *)(local_34[0] + 0xc);
  }
  FUN_0041bb00(ppQVar5,"com port clue: %s.",local_34[0] + uVar6);
  if (*(int *)local_34[0] == 0) {
LAB_00405910:
    QArrayData::deallocate(local_34[0],1,4);
    iVar3 = *(int *)local_38;
    if (iVar3 != 0) goto LAB_00405853;
LAB_00405936:
    QArrayData::deallocate(local_38,2,4);
    cVar1 = FUN_00408720();
  }
  else {
    if (*(int *)local_34[0] != -1) {
      LOCK();
      *(int *)local_34[0] = *(int *)local_34[0] + -1;
      UNLOCK();
      if (*(int *)local_34[0] == 0) goto LAB_00405910;
    }
    iVar3 = *(int *)local_38;
    if (iVar3 == 0) goto LAB_00405936;
LAB_00405853:
    if (iVar3 != -1) {
      LOCK();
      *(int *)local_38 = *(int *)local_38 + -1;
      UNLOCK();
      if (*(int *)local_38 == 0) goto LAB_00405936;
    }
    cVar1 = FUN_00408720();
  }
  if (cVar1 == '\x02') {
    local_2c = (QArrayData *)0x2;
    local_28 = "scan_com_port";
    local_24 = "../SP_Flash_Tool_src_6.2136/Conn/Connection.cpp";
    local_20 = 0x43;
    FUN_0041bb00(ppQVar5,"UART com port, skip scan port!");
    FUN_004086c0(*(undefined4 *)(param_1 + 0xc));
    (*pcVar4)(ppQVar5,(QString *)local_34);
    if ((*(uint *)local_2c < 2) && (*(uint *)(local_2c + 0xc) == 0x10)) {
      uVar6 = 0x10;
    }
    else {
      QByteArray::reallocData(*(uint *)(local_2c + 4) + 1,(uint)(int)(char)local_2c[0xb] >> 0x1f);
      uVar6 = *(uint *)(local_2c + 0xc);
    }
    strcpy_s((char *)(param_1 + 0x30),0x200,(char *)(local_2c + uVar6));
    if (*(int *)local_2c != 0) {
      if (*(int *)local_2c == -1) goto LAB_00405a0b;
      LOCK();
      *(int *)local_2c = *(int *)local_2c + -1;
      UNLOCK();
      if (*(int *)local_2c != 0) goto LAB_00405a0b;
    }
    QArrayData::deallocate(local_2c,1,4);
LAB_00405a0b:
    if (*(int *)local_34[0] != 0) {
      if (*(int *)local_34[0] == -1) {
        return;
      }
      LOCK();
      *(int *)local_34[0] = *(int *)local_34[0] + -1;
      UNLOCK();
      if (*(int *)local_34[0] != 0) {
        return;
      }
    }
    QArrayData::deallocate(local_34[0],2,4);
    return;
  }
  (**(code **)(**(int **)(param_1 + 0x14) + 0x3c))((QString *)local_34);
  uVar2 = FUN_004087c0();
  FUN_004086c0(*(undefined4 *)(param_1 + 0xc));
  iVar3 = FUN_00418b70(ppQVar5,param_1 + 0x30,0x200,uVar2,(QString *)local_34);
  if (*(int *)local_2c != 0) {
    if (*(int *)local_2c == -1) goto LAB_004058f9;
    LOCK();
    *(int *)local_2c = *(int *)local_2c + -1;
    UNLOCK();
    if (*(int *)local_2c != 0) goto LAB_004058f9;
  }
  QArrayData::deallocate(local_2c,2,4);
LAB_004058f9:
  if (-1 < iVar3) {
    FUN_00405690();
    return;
  }
  FUN_00419460(&local_3c,*(undefined4 *)(param_1 + 0x2c));
  local_2c = (QArrayData *)0x4;
  local_28 = "scan_com_port";
  local_24 = "../SP_Flash_Tool_src_6.2136/Conn/Connection.cpp";
  local_20 = 0x52;
  if (local_3c == shared_null_exref) goto LAB_00405b74;
  pcVar4 = local_3c + *(int *)(local_3c + 0xc);
  do {
    QString::toLocal8Bit_helper((QChar *)&local_38,(int)pcVar4);
    FUN_0041bb00(ppQVar5,"scan device com port failed, error code: %d, error msg: %s.",iVar3,
                 local_38 + *(int *)(local_38 + 0xc));
    FUN_004c1080();
    ppQVar5 = (QArrayData **)__cxa_allocate_exception(0x18);
    local_3c = (code *)0x54;
    FUN_00418520(iVar3,&local_3c,"scan_com_port","../SP_Flash_Tool_src_6.2136/Conn/Connection.cpp");
    uVar2 = __cxa_throw(ppQVar5,&PTR_PTR_vtable_0070134c,&LAB_004184d0);
    FUN_004ef5f0();
    _Unwind_Resume(uVar2);
LAB_00405b74:
    pcVar4 = (code *)0x0;
  } while( true );
}


