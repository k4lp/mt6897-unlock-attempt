// PROGRAM: SLA_Challenge1.dll
// FUNCTION: SLA_Challenge @ 1000a6d0
// DIRECT CALL TARGETS:
//   1000a6d8 -> __alloca_probe @ 10013510
//   1000a6f6 -> CreateMutexW @ EXTERNAL:00000011
//   1000a709 -> WaitForSingleObject @ EXTERNAL:00000012
//   1000a713 -> FUN_100097d0 @ 100097d0
//   1000a72f -> FUN_10009640 @ 10009640
//   1000a756 -> FUN_10014a90 @ 10014a90
//   1000a7a4 -> FUN_1000e3ab @ 1000e3ab
//   1000a7c4 -> FUN_10009640 @ 10009640
//   1000a7de -> FUN_10009fd0 @ 10009fd0
//   1000a7ec -> FUN_10009c40 @ 10009c40
//   1000a813 -> FUN_10009640 @ 10009640
//   1000a821 -> ReleaseMutex @ EXTERNAL:00000013
//   1000a847 -> FUN_10009640 @ 10009640
//   1000a855 -> basic_string<> @ 10002bf0
//   1000a874 -> FUN_10009ac0 @ 10009ac0
//   1000a883 -> FUN_10002cb0 @ 10002cb0
//   1000a88e -> ~basic_string<> @ 10002d60
//   1000a899 -> FUN_10002f10 @ 10002f10
//   1000a8b9 -> FUN_10009640 @ 10009640
//   1000a8e0 -> FUN_10014a90 @ 10014a90
//   1000a91b -> operator[] @ 10002ed0
//   1000a937 -> FUN_1000e3ab @ 1000e3ab
//   1000a957 -> FUN_10009640 @ 10009640
//   1000a995 -> FUN_10009d50 @ 10009d50
//   1000a9c0 -> FUN_10009d50 @ 10009d50
//   1000a9f1 -> FUN_10002f10 @ 10002f10
//   1000a9fd -> FUN_10002ef0 @ 10002ef0
//   1000aa08 -> FUN_10009d50 @ 10009d50
//   1000aa37 -> FUN_10009d50 @ 10009d50
//   1000aa65 -> FUN_10009cd0 @ 10009cd0
//   1000aaac -> _malloc @ 1000d7de
//   1000aae7 -> FUN_10009cd0 @ 10009cd0
//   1000ab20 -> FUN_10009870 @ 10009870
//   1000ab55 -> FUN_10009640 @ 10009640
//   1000ab76 -> FID_conflict:_free @ 1000c077
//   1000ab9d -> ReleaseMutex @ EXTERNAL:00000013
//   1000abb5 -> ~basic_string<> @ 10002d60
//   1000abc5 -> FUN_1000bdde @ 1000bdde


/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */
/* WARNING: Type propagation algorithm not settling */

void SLA_Challenge(undefined4 param_1,int param_2,uint param_3,undefined4 *param_4,size_t *param_5)

{
  bool bVar1;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined3 extraout_var_02;
  undefined4 local_2050;
  uint local_204c;
  uint local_2048;
  size_t local_2044;
  void *local_2040;
  int local_203c;
  undefined1 local_2038 [24];
  basic_string<char,std::char_traits<char>,std::allocator<char>_> local_2020 [24];
  char local_2008 [4096];
  char local_1008 [4096];
  uint local_8;
  undefined3 extraout_var_01;
  
                    /* 0xa6d0  1  SLA_Challenge */
  local_8 = DAT_10041280 ^ (uint)&stack0xfffffffc;
  if (DAT_10043614 == (HANDLE)0x0) {
    DAT_10043614 = CreateMutexW((LPSECURITY_ATTRIBUTES)0x0,0,(LPCWSTR)0x0);
  }
  WaitForSingleObject(DAT_10043614,0xffffffff);
  FUN_100097d0(param_3);
  FUN_10009640();
  local_204c = 0;
  local_2008[0] = '\0';
  FUN_10014a90((uint *)((int)local_2008 + 1),0,0xfff);
  for (local_204c = 0; local_204c < param_3; local_204c = local_204c + 1) {
    FUN_1000e3ab(local_2008 + local_204c * 2,(byte *)"%02x ");
  }
  FUN_10009640();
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
    FUN_10009640();
    basic_string<>(local_2020);
    if (DAT_10042410 != '\0') {
      pbVar2 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
               FUN_10009ac0(local_2038,param_2);
      FUN_10002cb0(local_2020,pbVar2);
      ~basic_string<>(local_2038);
      param_3 = FUN_10002f10((int)local_2020);
      FUN_10009640();
      local_2048 = 0;
      local_1008[0] = '\0';
      FUN_10014a90((uint *)((int)local_1008 + 1),0,0xfff);
      for (local_2048 = 0; local_2048 < param_3; local_2048 = local_2048 + 1) {
        std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::operator[]
                  (local_2020,local_2048);
        FUN_1000e3ab(local_1008 + local_2048 * 2,(byte *)"%02x ");
      }
      FUN_10009640();
    }
    local_203c = -2;
    local_2044 = 0;
    local_2040 = (void *)0x0;
    local_2050 = 0;
    bVar1 = FUN_10009d50(&DAT_10042414,(int)&local_2050,4);
    iVar4 = local_203c;
    if (CONCAT31(extraout_var,bVar1) != 0) {
      local_203c = local_203c + -1;
      bVar1 = FUN_10009d50(&DAT_10042414,(int)&param_3,4);
      iVar4 = local_203c;
      if (CONCAT31(extraout_var_00,bVar1) != 0) {
        local_203c = local_203c + -1;
        if (DAT_10042410 == '\0') {
          bVar1 = FUN_10009d50(&DAT_10042414,param_2,param_3);
          iVar5 = CONCAT31(extraout_var_02,bVar1);
        }
        else {
          uVar3 = FUN_10002f10((int)local_2020);
          iVar4 = FUN_10002ef0((_String_val<std::_Simple_types<char>_> *)local_2020);
          bVar1 = FUN_10009d50(&DAT_10042414,iVar4,uVar3);
          iVar5 = CONCAT31(extraout_var_01,bVar1);
        }
        iVar4 = local_203c;
        if (iVar5 != 0) {
          local_203c = local_203c + -1;
          bVar1 = FUN_10009cd0(&DAT_10042414,(int)&local_2044,4);
          iVar4 = local_203c;
          if ((bVar1) && (iVar4 = local_203c + -1, local_2044 != 0)) {
            local_203c = local_203c + -2;
            local_2040 = _malloc(local_2044);
            iVar4 = local_203c;
            if (local_2040 != (void *)0x0) {
              local_203c = local_203c + -1;
              bVar1 = FUN_10009cd0(&DAT_10042414,(int)local_2040,local_2044);
              iVar4 = local_203c;
              if (bVar1) {
                local_203c = local_203c + -1;
                if (DAT_10042410 != '\0') {
                  FUN_10009870((int)local_2040,local_2044);
                }
                local_203c = 0;
                iVar4 = local_203c;
              }
            }
          }
        }
      }
    }
    local_203c = iVar4;
    FUN_10009640();
    if (local_203c == 0) {
      *param_5 = local_2044;
      *param_4 = local_2040;
    }
    else if (local_2040 != (void *)0x0) {
      FID_conflict__free(local_2040);
    }
    ReleaseMutex(DAT_10043614);
    ~basic_string<>(local_2020);
  }
  FUN_1000bdde(local_8 ^ (uint)&stack0xfffffffc);
  return;
}


