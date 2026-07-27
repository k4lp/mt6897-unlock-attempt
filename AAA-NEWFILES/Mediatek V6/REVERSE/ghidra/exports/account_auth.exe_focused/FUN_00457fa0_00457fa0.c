// PROGRAM: account_auth.exe
// FUNCTION: FUN_00457fa0 @ 00457fa0
// DIRECT CALL TARGETS:
//   00457fd7 -> __stricmp @ 0049e7e8
//   00457fe3 -> Ordinal_3313 @ EXTERNAL:00000184
//   00457ff8 -> __stricmp @ 0049e7e8
//   00458004 -> Ordinal_3315 @ EXTERNAL:00000183
//   00458019 -> __stricmp @ 0049e7e8
//   00458025 -> Ordinal_333 @ EXTERNAL:00000182
//   00458037 -> __stricmp @ 0049e7e8
//   00458043 -> Ordinal_323 @ EXTERNAL:00000172
//   00458055 -> __stricmp @ 0049e7e8
//   00458061 -> Ordinal_3314 @ EXTERNAL:0000016f
//   00458073 -> __stricmp @ 0049e7e8
//   0045807f -> Ordinal_3312 @ EXTERNAL:00000180
//   00458091 -> __stricmp @ 0049e7e8
//   004580a1 -> Ordinal_332 @ EXTERNAL:0000017f
//   004580ab -> _malloc @ 00496120
//   004580b9 -> Ordinal_2747 @ EXTERNAL:0000017e
//   004580cd -> Ordinal_2572 @ EXTERNAL:0000017d
//   004580e3 -> Ordinal_964 @ EXTERNAL:0000017c
//   004580f8 -> Ordinal_965 @ EXTERNAL:0000017b
//   00458105 -> Ordinal_2784 @ EXTERNAL:0000017a
//   00458118 -> FUN_0049558e @ 0049558e
//   0045812d -> FUN_0043cd10 @ 0043cd10
//   00458140 -> FUN_0049558e @ 0049558e


void __fastcall
FUN_00457fa0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 *param_6,undefined4 param_7)

{
  int iVar1;
  undefined4 uVar2;
  void *pvVar3;
  undefined1 local_e0 [212];
  uint local_c;
  
  local_c = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  iVar1 = __stricmp("sha512","sha1");
  if (iVar1 == 0) {
    uVar2 = Ordinal_3313();
  }
  else {
    iVar1 = __stricmp("sha256","sha1");
    if (iVar1 == 0) {
      uVar2 = Ordinal_3315();
    }
    else {
      iVar1 = __stricmp("sha1","sha1");
      if (iVar1 == 0) {
        uVar2 = Ordinal_333();
      }
      else {
        iVar1 = __stricmp("md5","sha1");
        if (iVar1 == 0) {
          uVar2 = Ordinal_323();
        }
        else {
          iVar1 = __stricmp("sha224","sha1");
          if (iVar1 == 0) {
            uVar2 = Ordinal_3314();
          }
          else {
            iVar1 = __stricmp("sha384","sha1");
            if (iVar1 == 0) {
              uVar2 = Ordinal_3312();
            }
            else {
              iVar1 = __stricmp("sha","sha1");
              if (iVar1 != 0) {
                FUN_0043cd10(2,"Algorithm %s is not supported by this program!");
                FUN_0049558e(local_c ^ (uint)&stack0xfffffffc);
                return;
              }
              uVar2 = Ordinal_332();
            }
          }
        }
      }
    }
  }
  pvVar3 = _malloc(0x40);
  *param_6 = pvVar3;
  Ordinal_2747(local_e0);
  Ordinal_2572(local_e0,param_2,param_3,uVar2,0);
  Ordinal_964(local_e0,param_4,param_5);
  Ordinal_965(local_e0,*param_6,param_7);
  Ordinal_2784(local_e0);
  FUN_0049558e(local_c ^ (uint)&stack0xfffffffc);
  return;
}


