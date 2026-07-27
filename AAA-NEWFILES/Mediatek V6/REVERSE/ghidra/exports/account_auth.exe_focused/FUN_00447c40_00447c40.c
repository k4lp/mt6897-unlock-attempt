// PROGRAM: account_auth.exe
// FUNCTION: FUN_00447c40 @ 00447c40
// DIRECT CALL TARGETS:
//   00447c95 -> curl_easy_init @ EXTERNAL:00000168
//   00447caf -> curl_easy_escape @ EXTERNAL:00000165
//   00447cde -> FUN_00402b40 @ 00402b40
//   00447ce4 -> curl_free @ EXTERNAL:00000166
//   00447cee -> curl_easy_cleanup @ EXTERNAL:0000016c
//   00447cfd -> FUN_00402490 @ 00402490
//   00447d0b -> FID_conflict:_free @ 00495d46
//   00447d28 -> FUN_0049558e @ 0049558e


void __fastcall FUN_00447c40(void *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  int *piVar6;
  void *local_2c [4];
  undefined4 local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c0e18;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  local_8 = 0;
  if (param_2[4] != 0) {
    iVar3 = curl_easy_init(local_14);
    if (iVar3 != 0) {
      puVar1 = param_2 + 4;
      if (0xf < (uint)param_2[5]) {
        param_2 = (undefined4 *)*param_2;
      }
      piVar4 = (int *)curl_easy_escape(iVar3,param_2,*puVar1);
      if (piVar4 != (int *)0x0) {
        if ((char)*piVar4 == '\0') {
          uVar5 = 0;
        }
        else {
          piVar6 = piVar4;
          do {
            iVar2 = *piVar6;
            piVar6 = (int *)((int)piVar6 + 1);
          } while ((char)iVar2 != '\0');
          uVar5 = (int)piVar6 - ((int)piVar4 + 1);
        }
        FUN_00402b40(local_2c,piVar4,uVar5);
        curl_free(piVar4);
      }
      curl_easy_cleanup(iVar3);
    }
  }
  FUN_00402490(param_1,(undefined8 *)local_2c);
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


