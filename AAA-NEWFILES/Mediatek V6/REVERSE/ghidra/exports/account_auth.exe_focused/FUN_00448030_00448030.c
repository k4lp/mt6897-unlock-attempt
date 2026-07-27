// PROGRAM: account_auth.exe
// FUNCTION: FUN_00448030 @ 00448030
// DIRECT CALL TARGETS:
//   0044809a -> curl_easy_init @ EXTERNAL:00000168
//   004480ac -> FUN_00402570 @ 00402570
//   004480be -> curl_easy_setopt @ EXTERNAL:00000169
//   004480d0 -> curl_easy_setopt @ EXTERNAL:00000169
//   004480e6 -> curl_easy_setopt @ EXTERNAL:00000169
//   004480f7 -> curl_easy_setopt @ EXTERNAL:00000169
//   00448109 -> curl_easy_setopt @ EXTERNAL:00000169
//   00448121 -> FUN_00402570 @ 00402570
//   0044812d -> curl_easy_setopt @ EXTERNAL:00000169
//   00448142 -> curl_easy_setopt @ EXTERNAL:00000169
//   00448154 -> curl_easy_setopt @ EXTERNAL:00000169
//   0044815b -> curl_easy_setopt @ EXTERNAL:00000169
//   00448168 -> curl_easy_setopt @ EXTERNAL:00000169
//   00448174 -> curl_easy_setopt @ EXTERNAL:00000169
//   0044817b -> curl_easy_setopt @ EXTERNAL:00000169
//   0044817e -> curl_easy_perform @ EXTERNAL:0000016a
//   00448193 -> FUN_0043cda0 @ 0043cda0
//   004481b0 -> curl_easy_getinfo @ EXTERNAL:0000016b
//   004481bc -> curl_easy_getinfo @ EXTERNAL:0000016b
//   004481cd -> FUN_0040a870 @ 0040a870
//   004481e0 -> FID_conflict:_free @ 00495d46
//   00448208 -> FUN_004955a0 @ 004955a0
//   00448242 -> FID_conflict:_free @ 00495d46
//   0044824b -> curl_easy_cleanup @ EXTERNAL:0000016c
//   0044827b -> FID_conflict:_free @ 00495d46
//   00448298 -> FUN_0049558e @ 0049558e


/* WARNING: Type propagation algorithm not settling */

void __fastcall
FUN_00448030(undefined4 *param_1,undefined4 *param_2,undefined4 param_3,undefined8 *param_4)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined8 *puVar4;
  uint local_4c [2];
  void *local_44 [5];
  uint local_30;
  void *local_2c [4];
  undefined4 local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004c0ee8;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  local_8 = 0;
  local_4c[0] = 0;
  local_4c[1] = 0;
  if ((param_1[4] == 0) || (iVar1 = curl_easy_init(local_14), iVar1 == 0)) goto LAB_00448254;
  puVar2 = FUN_00402570(param_1);
  iVar3 = curl_easy_setopt(iVar1,0x2712,puVar2);
  if (((iVar3 == 0) &&
      (((iVar3 = curl_easy_setopt(iVar1,0x2a,1), iVar3 == 0 &&
        (iVar3 = curl_easy_setopt(iVar1,0x2727,param_3), iVar3 == 0)) &&
       (iVar3 = curl_easy_setopt(iVar1,0x2c,0), iVar3 == 0)))) &&
     (iVar3 = curl_easy_setopt(iVar1,0x2f,1), iVar3 == 0)) {
    if (param_2[4] != 0) {
      puVar2 = FUN_00402570(param_2);
      iVar3 = curl_easy_setopt(iVar1,0x271f,puVar2);
      if (iVar3 != 0) goto LAB_0044824a;
    }
    iVar3 = curl_easy_setopt(iVar1,0xd,30000);
    if (iVar3 == 0) {
      curl_easy_setopt(iVar1,0x44,0xffffffff);
      curl_easy_setopt(iVar1,0x34,1);
      curl_easy_setopt(iVar1,0x4e2b,FUN_00447af0);
      curl_easy_setopt(iVar1,0x2711,local_2c);
      curl_easy_setopt(iVar1,0x40,0);
      iVar3 = curl_easy_perform(iVar1);
      if (iVar3 == 0) {
        curl_easy_getinfo(iVar1,0x200002,local_4c + 1);
        curl_easy_getinfo(iVar1,0x20000b,local_4c);
        puVar4 = (undefined8 *)FUN_0040a870(local_2c,(undefined1 *)local_44,local_4c[0],0xffffffff);
        if (param_4 != puVar4) {
          if (0xf < *(uint *)((int)param_4 + 0x14)) {
            FID_conflict__free(*(void **)param_4);
          }
          *(undefined4 *)((int)param_4 + 0x14) = 0xf;
          *(undefined4 *)(param_4 + 2) = 0;
          *(undefined1 *)param_4 = 0;
          if (*(uint *)((int)puVar4 + 0x14) < 0x10) {
            if (*(int *)(puVar4 + 2) + 1U != 0) {
              FUN_004955a0(param_4,puVar4,*(int *)(puVar4 + 2) + 1U);
            }
          }
          else {
            *(undefined4 *)param_4 = *(undefined4 *)puVar4;
            *(undefined4 *)puVar4 = 0;
          }
          *(undefined4 *)(param_4 + 2) = *(undefined4 *)(puVar4 + 2);
          *(undefined4 *)((int)param_4 + 0x14) = *(undefined4 *)((int)puVar4 + 0x14);
          *(undefined4 *)((int)puVar4 + 0x14) = 0xf;
          *(undefined4 *)(puVar4 + 2) = 0;
          *(undefined1 *)puVar4 = 0;
        }
        if (0xf < local_30) {
          FID_conflict__free(local_44[0]);
        }
      }
      else {
        FUN_0043cda0(2,L"http post error code[curl]:%d");
      }
    }
  }
LAB_0044824a:
  curl_easy_cleanup(iVar1);
LAB_00448254:
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


