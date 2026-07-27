// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_004033a0 @ 004033a0
// DIRECT CALL TARGETS:
//   004033e7 -> FUN_004bab70 @ 004bab70


void FUN_004033a0(undefined4 *param_1)

{
  code *pcVar1;
  
  if (param_1 == (undefined4 *)0x0) {
    FUN_004bab70(&PTR_Rsrc_Icon_1_409_ImageData_20126__00528690,
                 L"../SP_Flash_Tool_src_6.2136/Cmd/ICmdCallBack.cpp",0x67);
  }
  pcVar1 = DA_SLA_Challenge_exref;
  param_1[2] = 0;
  param_1[3] = 0;
  *param_1 = pcVar1;
  param_1[1] = DA_SLA_Challenge_END_exref;
  return;
}


