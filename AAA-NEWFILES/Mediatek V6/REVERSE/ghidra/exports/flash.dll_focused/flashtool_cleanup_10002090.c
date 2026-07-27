// PROGRAM: flash.dll
// FUNCTION: flashtool_cleanup @ 10002090
// DIRECT CALL TARGETS:


void flashtool_cleanup(void)

{
                    /* 0x2090  1  flashtool_cleanup */
  if (DAT_1010bd98 != (int *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x1000209c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*DAT_1010bd98 + 4))();
    return;
  }
  return;
}


