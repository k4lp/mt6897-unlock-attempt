// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_00405be0 @ 00405be0
// DIRECT CALL TARGETS:
//   00405c2a -> FUN_00408540 @ 00408540
//   00405c3f -> toUtf8_helper @ EXTERNAL:000000c2
//   00405c59 -> FUN_004054c0 @ 004054c0
//   00405c8c -> FUN_00408530 @ 00408530
//   00405c9b -> toUtf8_helper @ EXTERNAL:000000c2
//   00405cb8 -> FUN_004054c0 @ 004054c0
//   00405cf6 -> FUN_00408550 @ 00408550
//   00405d0b -> toUtf8_helper @ EXTERNAL:000000c2
//   00405d2b -> FUN_004054c0 @ 004054c0
//   00405d84 -> FUN_0041bb00 @ 0041bb00
//   00405d93 -> operator.delete @ 004ba8d8
//   00405dca -> operator.delete @ 004ba8d8
//   00405ddc -> operator.delete @ 004ba8d8
//   00405de4 -> FUN_00408540 @ 00408540
//   00405dee -> FUN_00408530 @ 00408530
//   00405dfe -> FUN_00408550 @ 00408550
//   00405e12 -> strlen @ 004c0428
//   00405e24 -> fromAscii_helper @ EXTERNAL:000000ca
//   00405e50 -> FUN_00418c90 @ 00418c90
//   00405ec3 -> FUN_0041bb00 @ 0041bb00
//   00405ee3 -> deallocate @ EXTERNAL:00000015
//   00405f03 -> deallocate @ EXTERNAL:00000015
//   00405f23 -> deallocate @ EXTERNAL:00000015
//   00405f43 -> deallocate @ EXTERNAL:00000015
//   00405f63 -> deallocate @ EXTERNAL:00000015
//   00405f83 -> deallocate @ EXTERNAL:00000015
//   00405f9b -> FUN_00419460 @ 00419460
//   00405fdf -> toLocal8Bit_helper @ EXTERNAL:000000cc
//   00406001 -> FUN_0041bb00 @ 0041bb00
//   00406009 -> FUN_004c1080 @ 004c1080
//   00406015 -> __cxa_allocate_exception @ 004ba8c0
//   00406040 -> FUN_00418520 @ 00418520
//   0040605b -> __cxa_throw @ 004ba878
//   00406065 -> FUN_004ef5f0 @ 004ef5f0
//   0040606d -> _Unwind_Resume @ 004bab38


void __fastcall FUN_00405be0(int param_1)

{
  QArrayData *pQVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  size_t sVar4;
  int iVar5;
  QArrayData *pQVar6;
  QArrayData *local_98;
  QArrayData *local_94;
  undefined4 local_90;
  char *local_8c;
  char *local_88;
  undefined4 local_84;
  QArrayData *local_80 [2];
  QArrayData local_78 [16];
  QArrayData *local_68 [2];
  QArrayData local_60 [16];
  QArrayData *local_50;
  char *local_4c;
  char *local_48;
  undefined4 local_44;
  undefined1 local_38 [40];
  
  (**(code **)(**(int **)(param_1 + 0x14) + 0x30))(local_38);
  local_90 = 2;
  local_8c = "conn_brom";
  local_88 = "../SP_Flash_Tool_src_6.2136/Conn/Connection.cpp";
  local_84 = 0x65;
  FUN_00408540();
  QString::toUtf8_helper((QString *)local_68);
  local_50 = (QArrayData *)&local_48;
  FUN_004054c0(local_68[0] + *(int *)(local_68[0] + 0xc),
               local_68[0] + *(int *)(local_68[0] + 0xc) + *(int *)(local_68[0] + 4));
  if (*(int *)local_68[0] == 0) {
LAB_00405ed0:
    QArrayData::deallocate(local_68[0],1,4);
  }
  else if (*(int *)local_68[0] != -1) {
    LOCK();
    *(int *)local_68[0] = *(int *)local_68[0] + -1;
    UNLOCK();
    if (*(int *)local_68[0] == 0) goto LAB_00405ed0;
  }
  pQVar6 = local_50;
  FUN_00408530();
  QString::toUtf8_helper((QString *)local_80);
  local_68[0] = local_60;
  FUN_004054c0(local_80[0] + *(int *)(local_80[0] + 0xc),
               local_80[0] + *(int *)(local_80[0] + 0xc) + *(int *)(local_80[0] + 4));
  if (*(int *)local_80[0] == 0) {
LAB_00405ef0:
    QArrayData::deallocate(local_80[0],1,4);
  }
  else if (*(int *)local_80[0] != -1) {
    LOCK();
    *(int *)local_80[0] = *(int *)local_80[0] + -1;
    UNLOCK();
    if (*(int *)local_80[0] == 0) goto LAB_00405ef0;
  }
  pQVar1 = local_68[0];
  FUN_00408550(*(undefined4 *)(param_1 + 0xc));
  QString::toUtf8_helper((QString *)&local_94);
  local_80[0] = local_78;
  FUN_004054c0(local_94 + *(int *)(local_94 + 0xc),
               local_94 + *(int *)(local_94 + 0xc) + *(int *)(local_94 + 4));
  if (*(int *)local_94 == 0) {
LAB_00405f70:
    QArrayData::deallocate(local_94,1,4);
  }
  else if (*(int *)local_94 != -1) {
    LOCK();
    *(int *)local_94 = *(int *)local_94 + -1;
    UNLOCK();
    if (*(int *)local_94 == 0) goto LAB_00405f70;
  }
  FUN_0041bb00(&local_90,
               "connect brom START, connection options: %s,\tauth file: %s,\tcert file: %s.",
               local_80[0],pQVar1,pQVar6);
  if (local_80[0] != local_78) {
    operator_delete(local_80[0]);
  }
  if (*(int *)local_98 == 0) {
LAB_00405f50:
    QArrayData::deallocate(local_98,2,4);
  }
  else if (*(int *)local_98 != -1) {
    LOCK();
    *(int *)local_98 = *(int *)local_98 + -1;
    UNLOCK();
    if (*(int *)local_98 == 0) goto LAB_00405f50;
  }
  if (local_68[0] != local_60) {
    operator_delete(local_68[0]);
  }
  if (local_50 != (QArrayData *)&local_48) {
    operator_delete(local_50);
  }
  uVar2 = FUN_00408540();
  uVar3 = FUN_00408530();
  FUN_00408550(*(undefined4 *)(param_1 + 0xc));
  sVar4 = strlen((char *)(param_1 + 0x30));
  local_50 = (QArrayData *)QString::fromAscii_helper((char *)(param_1 + 0x30),sVar4);
  iVar5 = FUN_00418c90(*(undefined4 *)(param_1 + 0x2c),&local_50,local_68,uVar3,uVar2,local_38);
  if (*(int *)local_50 == 0) {
LAB_00405f30:
    QArrayData::deallocate(local_50,2,4);
  }
  else if (*(int *)local_50 != -1) {
    LOCK();
    *(int *)local_50 = *(int *)local_50 + -1;
    UNLOCK();
    if (*(int *)local_50 == 0) goto LAB_00405f30;
  }
  if (*(int *)local_68[0] != 0) {
    if (*(int *)local_68[0] == -1) goto LAB_00405e91;
    LOCK();
    *(int *)local_68[0] = *(int *)local_68[0] + -1;
    UNLOCK();
    if (*(int *)local_68[0] != 0) goto LAB_00405e91;
  }
  QArrayData::deallocate(local_68[0],2,4);
LAB_00405e91:
  if (-1 < iVar5) {
    local_50 = (QArrayData *)0x2;
    local_4c = "conn_brom";
    local_48 = "../SP_Flash_Tool_src_6.2136/Conn/Connection.cpp";
    local_44 = 0x75;
    FUN_0041bb00(&local_50,"connect brom successed.");
    return;
  }
  FUN_00419460(local_80,*(undefined4 *)(param_1 + 0x2c));
  local_50 = (QArrayData *)0x4;
  local_4c = "conn_brom";
  local_48 = "../SP_Flash_Tool_src_6.2136/Conn/Connection.cpp";
  local_44 = 0x71;
  if (local_80[0] == (QArrayData *)shared_null_exref) goto LAB_00406072;
  pQVar6 = local_80[0] + *(int *)(local_80[0] + 0xc);
  do {
    QString::toLocal8Bit_helper((QChar *)local_68,(int)pQVar6);
    FUN_0041bb00(&local_50,"connect brom failed, error code: %d, error msg: %s.",iVar5,
                 local_68[0] + *(int *)(local_68[0] + 0xc));
    FUN_004c1080();
    uVar2 = __cxa_allocate_exception(0x18);
    FUN_00418520(iVar5,local_80,"conn_brom","../SP_Flash_Tool_src_6.2136/Conn/Connection.cpp",0x73);
    uVar2 = __cxa_throw(uVar2,&PTR_PTR_vtable_0070134c,&LAB_004184d0);
    FUN_004ef5f0();
    _Unwind_Resume(uVar2);
LAB_00406072:
    pQVar6 = (QArrayData *)0x0;
  } while( true );
}


