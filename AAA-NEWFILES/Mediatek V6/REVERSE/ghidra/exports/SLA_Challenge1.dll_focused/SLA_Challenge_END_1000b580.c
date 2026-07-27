// PROGRAM: SLA_Challenge1.dll
// FUNCTION: SLA_Challenge_END @ 1000b580
// DIRECT CALL TARGETS:
//   1000b59b -> FUN_10009640 @ 10009640
//   1000b5ad -> FID_conflict:_free @ 1000c077


undefined4 SLA_Challenge_END(undefined4 param_1,void *param_2)

{
                    /* 0xb580  2  SLA_Challenge_END */
  FUN_10009640();
  if (param_2 != (void *)0x0) {
    FID_conflict__free(param_2);
  }
  return 0;
}


