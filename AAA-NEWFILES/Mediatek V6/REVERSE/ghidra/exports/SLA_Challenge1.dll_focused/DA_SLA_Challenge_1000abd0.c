// PROGRAM: SLA_Challenge1.dll
// FUNCTION: DA_SLA_Challenge @ 1000abd0
// DIRECT CALL TARGETS:
//   1000abd8 -> __alloca_probe @ 10013510
//   1000abf6 -> CreateMutexW @ EXTERNAL:00000011
//   1000ac09 -> WaitForSingleObject @ EXTERNAL:00000012
//   1000ac27 -> FUN_10009640 @ 10009640
//   1000ac4e -> FUN_10014a90 @ 10014a90
//   1000ac9c -> FUN_1000e3ab @ 1000e3ab
//   1000acbc -> FUN_10009640 @ 10009640
//   1000acd8 -> FUN_10009640 @ 10009640
//   1000aceb -> basic_string<> @ 10002c20
//   1000ad22 -> FUN_10014a90 @ 10014a90
//   1000ad40 -> FUN_1000e3ab @ 1000e3ab
//   1000ad5a -> FUN_1000bc20 @ 1000bc20
//   1000ad69 -> FUN_10002cb0 @ 10002cb0
//   1000ad74 -> ~basic_string<> @ 10002d60
//   1000ad81 -> FUN_10002ef0 @ 10002ef0
//   1000ad96 -> FUN_10009640 @ 10009640
//   1000adb0 -> FUN_10009fd0 @ 10009fd0
//   1000adbe -> FUN_10009c40 @ 10009c40
//   1000ade5 -> FUN_10009640 @ 10009640
//   1000adf3 -> ReleaseMutex @ EXTERNAL:00000013
//   1000ae09 -> ~basic_string<> @ 10002d60
//   1000ae31 -> FUN_10009640 @ 10009640
//   1000ae6f -> FUN_10009d50 @ 10009d50
//   1000aea3 -> FUN_10009640 @ 10009640
//   1000aeb6 -> FUN_10009d50 @ 10009d50
//   1000aeea -> FUN_10009640 @ 10009640
//   1000aeff -> FUN_10009d50 @ 10009d50
//   1000af33 -> FUN_10009640 @ 10009640
//   1000af49 -> FUN_10009cd0 @ 10009cd0
//   1000af87 -> FUN_10009640 @ 10009640
//   1000afb3 -> _malloc @ 1000d7de
//   1000afee -> FUN_10009cd0 @ 10009cd0
//   1000b029 -> FUN_10009640 @ 10009640
//   1000b05e -> FUN_10009640 @ 10009640
//   1000b07f -> FID_conflict:_free @ 1000c077
//   1000b0b6 -> FUN_10009640 @ 10009640
//   1000b0dd -> FUN_10014a90 @ 10014a90
//   1000b0fa -> FUN_10014a90 @ 10014a90
//   1000b148 -> FUN_1000e3ab @ 1000e3ab
//   1000b168 -> FUN_10009640 @ 10009640
//   1000b184 -> FUN_10009640 @ 10009640
//   1000b1d7 -> FUN_1000e3ab @ 1000e3ab
//   1000b1f7 -> FUN_10009640 @ 10009640
//   1000b206 -> ReleaseMutex @ EXTERNAL:00000013
//   1000b21e -> ~basic_string<> @ 10002d60
//   1000b22e -> FUN_1000bdde @ 1000bdde


/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */
/* WARNING: Type propagation algorithm not settling */

void DA_SLA_Challenge(undefined4 param_1,int param_2,uint param_3,undefined4 *param_4,uint *param_5)

{
  bool bVar1;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined4 local_3090;
  void *local_308c;
  uint local_3088;
  uint local_3084;
  uint local_3080;
  int local_307c;
  undefined1 local_3078 [24];
  basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> local_3060 [24];
  char local_3048 [4096];
  char local_2048 [4096];
  char local_1048 [4096];
  char local_48;
  uint local_47 [15];
  uint local_8;
  
                    /* 0xabd0  4  DA_SLA_Challenge */
  local_8 = DAT_10041280 ^ (uint)&stack0xfffffffc;
  if (DAT_10043614 == (HANDLE)0x0) {
    DAT_10043614 = CreateMutexW((LPSECURITY_ATTRIBUTES)0x0,0,(LPCWSTR)0x0);
  }
  WaitForSingleObject(DAT_10043614,0xffffffff);
  FUN_10009640();
  local_3084 = 0;
  local_3048[0] = '\0';
  FUN_10014a90((uint *)((int)local_3048 + 1),0,0xfff);
  for (local_3084 = 0; local_3084 < param_3; local_3084 = local_3084 + 1) {
    FUN_1000e3ab(local_3048 + local_3084 * 2,&DAT_1003d9f8);
  }
  FUN_10009640();
  FUN_10009640();
  basic_string<>(local_3060,"");
  for (local_3084 = 0; local_3084 < param_3; local_3084 = local_3084 + 1) {
    local_48 = '\0';
    FUN_10014a90(local_47,0,0x3f);
    FUN_1000e3ab(&local_48,&DAT_1003da6c);
    pbVar2 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
             FUN_1000bc20(local_3078,local_3060,&local_48);
    FUN_10002cb0(local_3060,pbVar2);
    ~basic_string<>(local_3078);
  }
  FUN_10002ef0((_String_val<std::_Simple_types<char>_> *)local_3060);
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
    ~basic_string<>(local_3060);
  }
  else {
    FUN_10009640();
    local_307c = -2;
    local_3088 = 0;
    local_308c = (void *)0x0;
    local_3090 = 1;
    bVar1 = FUN_10009d50(&DAT_10042414,(int)&local_3090,4);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      local_307c = local_307c + -1;
      FUN_10009640();
      bVar1 = FUN_10009d50(&DAT_10042414,(int)&param_3,4);
      if (CONCAT31(extraout_var_00,bVar1) != 0) {
        local_307c = local_307c + -1;
        FUN_10009640();
        bVar1 = FUN_10009d50(&DAT_10042414,param_2,param_3);
        if (CONCAT31(extraout_var_01,bVar1) != 0) {
          local_307c = local_307c + -1;
          FUN_10009640();
          bVar1 = FUN_10009cd0(&DAT_10042414,(int)&local_3088,4);
          if (bVar1) {
            local_307c = local_307c + -1;
            FUN_10009640();
            if (local_3088 != 0) {
              local_307c = local_307c + -1;
              local_308c = _malloc(local_3088);
              if (local_308c != (void *)0x0) {
                local_307c = local_307c + -1;
                bVar1 = FUN_10009cd0(&DAT_10042414,(int)local_308c,local_3088);
                if (bVar1) {
                  local_307c = local_307c + -1;
                  FUN_10009640();
                  local_307c = 0;
                }
              }
            }
          }
        }
      }
    }
    FUN_10009640();
    if (local_307c == 0) {
      *param_5 = local_3088;
      *param_4 = local_308c;
      FUN_10009640();
      local_3080 = 0;
      local_2048[0] = '\0';
      FUN_10014a90((uint *)((int)local_2048 + 1),0,0xfff);
      local_1048[0] = '\0';
      FUN_10014a90((uint *)((int)local_1048 + 1),0,0xfff);
      for (local_3080 = 0; local_3080 < param_3; local_3080 = local_3080 + 1) {
        FUN_1000e3ab(local_2048 + local_3080 * 2,&DAT_1003dcc0);
      }
      FUN_10009640();
      FUN_10009640();
      for (local_3080 = 0; local_3080 < *param_5; local_3080 = local_3080 + 1) {
        FUN_1000e3ab(local_1048 + local_3080 * 2,&DAT_1003dd20);
      }
      FUN_10009640();
    }
    else if (local_308c != (void *)0x0) {
      FID_conflict__free(local_308c);
    }
    ReleaseMutex(DAT_10043614);
    ~basic_string<>(local_3060);
  }
  FUN_1000bdde(local_8 ^ (uint)&stack0xfffffffc);
  return;
}


