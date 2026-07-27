// PROGRAM: account_auth.exe
// FUNCTION: FUN_004581a0 @ 004581a0
// DIRECT CALL TARGETS:
//   004581fb -> FUN_00457fa0 @ 00457fa0
//   00458224 -> _malloc @ 00496120
//   00458233 -> FID_conflict:_free @ 004960e8
//   00458242 -> FUN_00402430 @ 00402430
//   00458251 -> FUN_0049558e @ 0049558e
//   00458260 -> FUN_0049a840 @ 0049a840
//   0045826f -> FUN_00458150 @ 00458150
//   0045827b -> FUN_00402430 @ 00402430
//   00458281 -> FID_conflict:_free @ 004960e8
//   0045828a -> FID_conflict:_free @ 004960e8
//   00458298 -> FUN_00402490 @ 00402490
//   004582a6 -> FID_conflict:_free @ 00495d46
//   004582b8 -> FUN_0049558e @ 0049558e
//   004582c8 -> FUN_0043cda0 @ 0043cda0
//   004582ea -> FUN_00402b40 @ 00402b40
//   004582f9 -> FUN_0049558e @ 0049558e


void __thiscall FUN_004581a0(void *this,undefined4 *param_1)

{
  undefined4 *puVar1;
  void *_Memory;
  int iVar2;
  uint *_Memory_00;
  undefined4 *puVar3;
  int local_2c;
  void *local_28;
  void *local_24 [5];
  uint local_10;
  uint local_c;
  
  local_c = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  puVar1 = param_1 + 4;
  local_28 = (void *)0x0;
  local_2c = 0;
  if (0xf < (uint)param_1[5]) {
    param_1 = (undefined4 *)*param_1;
  }
  puVar3 = &DAT_004f81a0;
  if (0xf < DAT_004f81b4) {
    puVar3 = DAT_004f81a0;
  }
  iVar2 = FUN_00457fa0(*puVar1,puVar3,DAT_004f81b0,param_1,*puVar1,&local_28,&local_2c);
  _Memory = local_28;
  if ((iVar2 == 0) && (local_28 != (void *)0x0)) {
    local_28 = (void *)(local_2c * 2 + 1);
    _Memory_00 = _malloc((size_t)local_28);
    if (_Memory_00 == (uint *)0x0) {
      FID_conflict__free(_Memory);
      FUN_00402430(this,(int *)&DAT_004da2dd);
      FUN_0049558e(local_c ^ (uint)&stack0xfffffffc);
      return;
    }
    FUN_0049a840(_Memory_00,0,(uint)local_28);
    FUN_00458150(_Memory,(int)_Memory_00,local_2c);
    FUN_00402430(local_24,(int *)_Memory_00);
    FID_conflict__free(_Memory_00);
    FID_conflict__free(_Memory);
    FUN_00402490(this,(undefined8 *)local_24);
    if (0xf < local_10) {
      FID_conflict__free(local_24[0]);
      FUN_0049558e(local_c ^ (uint)&stack0xfffffffc);
      return;
    }
  }
  else {
    FUN_0043cda0(2,L"Algorithm HMAC encode failed!");
    *(undefined4 *)((int)this + 0x14) = 0xf;
    *(undefined4 *)((int)this + 0x10) = 0;
    *(undefined1 *)this = 0;
    FUN_00402b40(this,(int *)&DAT_004da2dd,0);
  }
  FUN_0049558e(local_c ^ (uint)&stack0xfffffffc);
  return;
}


