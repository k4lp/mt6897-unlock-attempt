// PROGRAM: SLA_Challenge1.dll
// FUNCTION: DA_SLA_Challenge_END @ 1000b240
// DIRECT CALL TARGETS:
//   1000b25b -> FUN_10009640 @ 10009640
//   1000b26d -> FID_conflict:_free @ 1000c077


undefined4 DA_SLA_Challenge_END(undefined4 param_1,void *param_2)

{
                    /* 0xb240  5  DA_SLA_Challenge_END */
  FUN_10009640();
  if (param_2 != (void *)0x0) {
    FID_conflict__free(param_2);
  }
  return 0;
}


