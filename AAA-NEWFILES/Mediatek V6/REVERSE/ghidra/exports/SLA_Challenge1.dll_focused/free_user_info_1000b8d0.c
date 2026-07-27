// PROGRAM: SLA_Challenge1.dll
// FUNCTION: free_user_info @ 1000b8d0
// DIRECT CALL TARGETS:
//   1000b8e8 -> FID_conflict:_free @ 1000c077
//   1000b900 -> FID_conflict:_free @ 1000c077
//   1000b918 -> FID_conflict:_free @ 1000c077


/* __stdcall free_user_info,8 */

undefined4 free_user_info(undefined4 param_1,int *param_2)

{
                    /* 0xb8d0  9  _free_user_info@8 */
  if (*param_2 != 0) {
    FID_conflict__free((void *)*param_2);
  }
  if (param_2[1] != 0) {
    FID_conflict__free((void *)param_2[1]);
  }
  if (param_2[2] != 0) {
    FID_conflict__free((void *)param_2[2]);
  }
  return 0;
}


