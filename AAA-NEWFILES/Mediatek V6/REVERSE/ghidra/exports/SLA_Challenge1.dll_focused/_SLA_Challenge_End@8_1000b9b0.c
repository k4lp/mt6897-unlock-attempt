// PROGRAM: SLA_Challenge1.dll
// FUNCTION: _SLA_Challenge_End@8 @ 1000b9b0
// DIRECT CALL TARGETS:
//   1000b9cb -> FUN_10009640 @ 10009640
//   1000b9dd -> FID_conflict:_free @ 1000c077


undefined4 _SLA_Challenge_End_8(undefined4 param_1,void *param_2)

{
                    /* 0xb9b0  7  _SLA_Challenge_End@8 */
  FUN_10009640();
  if (param_2 != (void *)0x0) {
    FID_conflict__free(param_2);
  }
  return 0;
}


