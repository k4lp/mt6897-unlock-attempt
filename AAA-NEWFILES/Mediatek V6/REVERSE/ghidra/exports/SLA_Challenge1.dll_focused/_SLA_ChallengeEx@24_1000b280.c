// PROGRAM: SLA_Challenge1.dll
// FUNCTION: _SLA_ChallengeEx@24 @ 1000b280
// DIRECT CALL TARGETS:
//   1000b29f -> CreateMutexW @ EXTERNAL:00000011
//   1000b2b2 -> WaitForSingleObject @ EXTERNAL:00000012
//   1000b2bc -> FUN_100097d0 @ 100097d0
//   1000b2d6 -> FUN_10009fd0 @ 10009fd0
//   1000b2e4 -> FUN_10009c40 @ 10009c40
//   1000b30b -> FUN_10009640 @ 10009640
//   1000b31a -> ReleaseMutex @ EXTERNAL:00000013
//   1000b32b -> basic_string<> @ 10002bf0
//   1000b343 -> FUN_10009ac0 @ 10009ac0
//   1000b34f -> FUN_10002cb0 @ 10002cb0
//   1000b357 -> ~basic_string<> @ 10002d60
//   1000b35f -> FUN_10002f10 @ 10002f10
//   1000b36a -> FUN_10002ef0 @ 10002ef0
//   1000b384 -> FUN_10009640 @ 10009640
//   1000b3b3 -> FUN_10009d50 @ 10009d50
//   1000b3d8 -> FUN_10009d50 @ 10009d50
//   1000b400 -> FUN_10002f10 @ 10002f10
//   1000b409 -> FUN_10002ef0 @ 10002ef0
//   1000b414 -> FUN_10009d50 @ 10009d50
//   1000b43d -> FUN_10009d50 @ 10009d50
//   1000b462 -> FUN_10009cd0 @ 10009cd0
//   1000b494 -> _malloc @ 1000d7de
//   1000b4bd -> FUN_10009cd0 @ 10009cd0
//   1000b4ea -> FUN_10009870 @ 10009870
//   1000b519 -> FUN_10009640 @ 10009640
//   1000b531 -> FID_conflict:_free @ 1000c077
//   1000b552 -> ReleaseMutex @ EXTERNAL:00000013
//   1000b561 -> ~basic_string<> @ 10002d60
//   1000b56e -> FUN_1000bdde @ 1000bdde


void _SLA_ChallengeEx_24(undefined4 param_1,int param_2,uint param_3,undefined4 *param_4,
                        size_t *param_5)

{
  bool bVar1;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined3 extraout_var_02;
  undefined4 local_48;
  size_t local_44;
  void *local_40;
  int local_3c;
  undefined1 local_38 [24];
  _String_val<std::_Simple_types<char>_> local_20 [24];
  uint local_8;
  undefined3 extraout_var_01;
  
                    /* 0xb280  6  _SLA_ChallengeEx@24 */
  local_8 = DAT_10041280 ^ (uint)&stack0xfffffffc;
  if (DAT_10043614 == (HANDLE)0x0) {
    DAT_10043614 = CreateMutexW((LPSECURITY_ATTRIBUTES)0x0,0,(LPCWSTR)0x0);
  }
  WaitForSingleObject(DAT_10043614,0xffffffff);
  FUN_100097d0(param_3);
  *param_5 = 0;
  *param_4 = 0;
  FUN_10009fd0();
  if (DAT_10042414 == (HANDLE)0xffffffff) {
    DAT_10042414 = FUN_10009c40();
  }
  if (DAT_10042414 == (HANDLE)0xffffffff) {
    FUN_10009640();
    ReleaseMutex(DAT_10043614);
  }
  else {
    basic_string<>(local_20);
    if (DAT_10042410 != '\0') {
      pbVar2 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
               FUN_10009ac0(local_38,param_2);
      FUN_10002cb0(local_20,pbVar2);
      ~basic_string<>(local_38);
      param_3 = FUN_10002f10((int)local_20);
      FUN_10002ef0(local_20);
      FUN_10009640();
    }
    local_3c = -2;
    local_44 = 0;
    local_40 = (void *)0x0;
    local_48 = 0;
    bVar1 = FUN_10009d50(&DAT_10042414,(int)&local_48,4);
    iVar4 = local_3c;
    if (CONCAT31(extraout_var,bVar1) != 0) {
      local_3c = local_3c + -1;
      bVar1 = FUN_10009d50(&DAT_10042414,(int)&param_3,4);
      iVar4 = local_3c;
      if (CONCAT31(extraout_var_00,bVar1) != 0) {
        local_3c = local_3c + -1;
        if (DAT_10042410 == '\0') {
          bVar1 = FUN_10009d50(&DAT_10042414,param_2,param_3);
          iVar5 = CONCAT31(extraout_var_02,bVar1);
        }
        else {
          uVar3 = FUN_10002f10((int)local_20);
          iVar4 = FUN_10002ef0(local_20);
          bVar1 = FUN_10009d50(&DAT_10042414,iVar4,uVar3);
          iVar5 = CONCAT31(extraout_var_01,bVar1);
        }
        iVar4 = local_3c;
        if (iVar5 != 0) {
          local_3c = local_3c + -1;
          bVar1 = FUN_10009cd0(&DAT_10042414,(int)&local_44,4);
          iVar4 = local_3c;
          if ((bVar1) && (iVar4 = local_3c + -1, local_44 != 0)) {
            local_3c = local_3c + -2;
            local_40 = _malloc(local_44);
            iVar4 = local_3c;
            if (local_40 != (void *)0x0) {
              local_3c = local_3c + -1;
              bVar1 = FUN_10009cd0(&DAT_10042414,(int)local_40,local_44);
              iVar4 = local_3c;
              if (bVar1) {
                local_3c = local_3c + -1;
                if (DAT_10042410 != '\0') {
                  FUN_10009870((int)local_40,local_44);
                }
                local_3c = 0;
                iVar4 = local_3c;
              }
            }
          }
        }
      }
    }
    local_3c = iVar4;
    FUN_10009640();
    if (local_3c == 0) {
      *param_5 = local_44;
      *param_4 = local_40;
    }
    else if (local_40 != (void *)0x0) {
      FID_conflict__free(local_40);
    }
    ReleaseMutex(DAT_10043614);
    ~basic_string<>(local_20);
  }
  FUN_1000bdde(local_8 ^ (uint)&stack0xfffffffc);
  return;
}


