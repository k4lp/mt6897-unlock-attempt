// PROGRAM: SLA_Challenge1.dll
// FUNCTION: get_user_info @ 1000b5f0
// DIRECT CALL TARGETS:
//   1000b5f6 -> FUN_10009fd0 @ 10009fd0
//   1000b604 -> FUN_10009c40 @ 10009c40
//   1000b62b -> FUN_10009640 @ 10009640
//   1000b66a -> FUN_10009d50 @ 10009d50
//   1000b696 -> FUN_10009cd0 @ 10009cd0
//   1000b6ba -> _malloc @ 1000d7de
//   1000b6ec -> FUN_10009cd0 @ 10009cd0
//   1000b727 -> FUN_10009cd0 @ 10009cd0
//   1000b74b -> _malloc @ 1000d7de
//   1000b780 -> FUN_10009cd0 @ 10009cd0
//   1000b7bc -> FUN_10009cd0 @ 10009cd0
//   1000b7da -> _malloc @ 1000d7de
//   1000b80c -> FUN_10009cd0 @ 10009cd0
//   1000b856 -> FUN_10009640 @ 10009640
//   1000b872 -> FID_conflict:_free @ 1000c077
//   1000b893 -> FID_conflict:_free @ 1000c077
//   1000b8b5 -> FID_conflict:_free @ 1000c077


/* __stdcall get_user_info,8 */

int get_user_info(undefined4 param_1,int *param_2)

{
  bool bVar1;
  undefined3 extraout_var;
  void *pvVar2;
  undefined4 local_1c;
  size_t local_18;
  uint local_14;
  uint local_10;
  int *local_c;
  int local_8;
  
                    /* 0xb5f0  10  _get_user_info@8 */
  FUN_10009fd0();
  if (DAT_10042414 == (HANDLE)0xffffffff) {
    DAT_10042414 = FUN_10009c40();
  }
  if (DAT_10042414 == (HANDLE)0xffffffff) {
    FUN_10009640();
    local_8 = -1;
  }
  else {
    local_c = param_2;
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    local_8 = -2;
    local_1c = 2;
    bVar1 = FUN_10009d50(&DAT_10042414,(int)&local_1c,4);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      local_8 = local_8 + -1;
      local_10 = 0;
      bVar1 = FUN_10009cd0(&DAT_10042414,(int)&local_10,4);
      if (bVar1) {
        local_8 = local_8 + -1;
        pvVar2 = _malloc(local_10 + 1);
        *local_c = (int)pvVar2;
        if (*local_c != 0) {
          local_8 = local_8 + -1;
          bVar1 = FUN_10009cd0(&DAT_10042414,*local_c,local_10);
          if (bVar1) {
            local_8 = local_8 + -1;
            *(undefined1 *)(*local_c + local_10) = 0;
            local_14 = 0;
            bVar1 = FUN_10009cd0(&DAT_10042414,(int)&local_14,4);
            if (bVar1) {
              local_8 = local_8 + -1;
              pvVar2 = _malloc(local_14 + 1);
              local_c[1] = (int)pvVar2;
              if (local_c[1] != 0) {
                local_8 = local_8 + -1;
                bVar1 = FUN_10009cd0(&DAT_10042414,local_c[1],local_14);
                if (bVar1) {
                  local_8 = local_8 + -1;
                  *(undefined1 *)(local_c[1] + local_14) = 0;
                  local_18 = 0;
                  bVar1 = FUN_10009cd0(&DAT_10042414,(int)&local_18,4);
                  if (bVar1) {
                    local_8 = local_8 + -1;
                    pvVar2 = _malloc(local_18);
                    local_c[2] = (int)pvVar2;
                    if (local_c[2] != 0) {
                      local_8 = local_8 + -1;
                      bVar1 = FUN_10009cd0(&DAT_10042414,local_c[2],local_18);
                      if (bVar1) {
                        local_c[3] = local_18;
                        local_8 = 0;
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    FUN_10009640();
    if (local_8 != 0) {
      if (*local_c != 0) {
        FID_conflict__free((void *)*local_c);
        *local_c = 0;
      }
      if (local_c[1] != 0) {
        FID_conflict__free((void *)local_c[1]);
        local_c[1] = 0;
      }
      if (local_c[2] != 0) {
        FID_conflict__free((void *)local_c[2]);
        local_c[2] = 0;
      }
    }
  }
  return local_8;
}


