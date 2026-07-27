// PROGRAM: SPFlashToolV6.exe
// FUNCTION: FUN_00419460 @ 00419460
// DIRECT CALL TARGETS:
//   00419470 -> flashtool_get_last_error_msg @ EXTERNAL:00000001
//   00419484 -> strlen @ 004c0428
//   00419490 -> fromAscii_helper @ EXTERNAL:000000ca


undefined4 * FUN_00419460(undefined4 *param_1,undefined4 param_2)

{
  char *_Str;
  size_t sVar1;
  undefined4 uVar2;
  
  _Str = (char *)flashtool_get_last_error_msg(param_2);
  sVar1 = 0xffffffff;
  if (_Str != (char *)0x0) {
    sVar1 = strlen(_Str);
  }
  uVar2 = QString::fromAscii_helper(_Str,sVar1);
  *param_1 = uVar2;
  return param_1;
}


