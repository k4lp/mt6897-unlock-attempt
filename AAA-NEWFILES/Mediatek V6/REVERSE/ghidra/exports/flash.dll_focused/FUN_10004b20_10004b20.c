// PROGRAM: flash.dll
// FUNCTION: FUN_10004b20 @ 10004b20
// DIRECT CALL TARGETS:
//   10004b6e -> FUN_10040330 @ 10040330
//   10004ba6 -> FUN_1000c8c0 @ 1000c8c0
//   10004bb6 -> FUN_10040330 @ 10040330
//   10004bc3 -> FUN_10004dc5 @ 10004dc5
//   10004c30 -> FUN_10040330 @ 10040330
//   10004c67 -> FUN_1000f060 @ 1000f060
//   10004c89 -> FUN_10014f20 @ 10014f20
//   10004ca7 -> FUN_10014f20 @ 10014f20
//   10004cb2 -> FUN_1000f1c0 @ 1000f1c0
//   10004cc6 -> FUN_10040330 @ 10040330
//   10004cfe -> FUN_1004ecc3 @ 1004ecc3
//   10004d22 -> FUN_10004e90 @ 10004e90
//   10004d4e -> FUN_10004dc5 @ 10004dc5
//   10004dfa -> FUN_1000f060 @ 1000f060
//   10004e09 -> FUN_1000fa60 @ 1000fa60
//   10004e14 -> FUN_1000fa60 @ 1000fa60
//   10004e1f -> FUN_1000f1c0 @ 1000f1c0
//   10004e28 -> FUN_1000ae10 @ 1000ae10
//   10004e30 -> FUN_1000adc0 @ 1000adc0
//   10004e3f -> FUN_10004e90 @ 10004e90
//   10004e47 -> FUN_1000ac80 @ 1000ac80
//   10004e4f -> FUN_10040330 @ 10040330
//   10004e5f -> basic_string<char,std::char_traits<char>,std::allocator<char>_> @ 1000aed0
//   10004e68 -> FUN_100024c0 @ 100024c0
//   10004e7b -> FUN_1000fa90 @ 1000fa90


void __thiscall FUN_10004b20(void *this,undefined4 *param_1)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  int iVar4;
  int *piVar5;
  char *pcVar6;
  undefined4 *puVar7;
  void *pvVar8;
  undefined4 extraout_ECX;
  uint uVar9;
  uint uStack_120;
  int local_110 [43];
  uint *local_64;
  code *local_60;
  code *local_5c;
  void *local_58 [4];
  undefined4 local_48;
  uint local_44;
  uint *local_40;
  code *local_3c;
  code *local_38;
  undefined4 *local_34;
  void *local_30;
  uint local_2c;
  uint local_28;
  byte local_21;
  undefined1 local_20 [8];
  uint local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_100c4ad6;
  local_10 = ExceptionList;
  uStack_120 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_120;
  ExceptionList = &local_10;
  local_8 = 0;
  local_34 = param_1;
  local_21 = 0;
  local_30 = this;
  local_18 = uStack_120;
  FUN_10040330(2,"start handshake with device.");
  uVar9 = 0;
  while( true ) {
    while( true ) {
      while( true ) {
        local_28 = uVar9;
        if (3 < uVar9) {
          FUN_10004dc5();
          return;
        }
        if ((param_1 != (undefined4 *)0x0) && ((code *)param_1[1] != (code *)0x0)) {
          cVar3 = (*(code *)param_1[1])(*param_1);
          if (cVar3 != '\0') {
            pcVar6 = (char *)((int)this + 0x14);
            FUN_1000c8c0(pcVar6,(uint *)"connect brom stopped by user. abort.",0x24);
            if (0xf < *(uint *)((int)this + 0x28)) {
              pcVar6 = *(char **)pcVar6;
            }
            FUN_10040330(2,pcVar6);
            FUN_10004dc5();
            return;
          }
        }
        (**(code **)(**(int **)((int)this + 4) + 0x1c))
                  (&DAT_10103b98 + uVar9,1,*(undefined4 *)((int)this + 0xc));
        local_8._0_1_ = 1;
        iVar4 = (**(code **)(**(int **)((int)this + 4) + 0x18))(&local_21,1,0x32);
        if (-1 < iVar4) break;
        local_8 = (uint)local_8._1_3_ << 8;
      }
      local_8 = 0;
      if ((local_21 != 0x52) || (uVar9 != 0)) break;
      (**(code **)(**(int **)((int)this + 4) + 0x18))(local_20,4,*(undefined4 *)((int)this + 0xc));
      *(undefined1 *)((int)this + 0x10) = 1;
      FUN_10040330(2,"preloader exist. connect.");
      uVar9 = 0;
    }
    bVar1 = (&DAT_10103b98)[uVar9];
    if ((byte)~local_21 != bVar1) break;
    local_28 = (uint)local_21;
    local_2c = (uint)bVar1;
    piVar5 = FUN_1000f060(local_110,(uint *)"send 0x%02X. receive 0x%02X");
    local_8._0_1_ = 6;
    local_64 = &local_2c;
    local_60 = guard_check_icall;
    local_5c = FUN_10016030;
    piVar5 = FUN_10014f20(piVar5,(uint *)&local_64);
    local_40 = &local_28;
    local_3c = guard_check_icall;
    local_38 = FUN_10016030;
    piVar5 = FUN_10014f20(piVar5,(uint *)&local_40);
    pcVar6 = (char *)FUN_1000f1c0(piVar5,(int *)local_58);
    local_8._0_1_ = 7;
    if (0xf < *(uint *)(pcVar6 + 0x14)) {
      pcVar6 = *(char **)pcVar6;
    }
    FUN_10040330(2,pcVar6);
    local_8._0_1_ = 6;
    uVar2 = (undefined1)local_8;
    local_8._0_1_ = 6;
    if (0xf < local_44) {
      pvVar8 = local_58[0];
      if (0xfff < local_44 + 1) {
        pvVar8 = *(void **)((int)local_58[0] + -4);
        if (0x1f < (uint)((int)local_58[0] + (-4 - (int)pvVar8))) goto LAB_10004e80;
      }
      FUN_1004ecc3(pvVar8);
    }
    local_48 = 0;
    local_44 = 0xf;
    local_58[0] = (void *)((uint)local_58[0] & 0xffffff00);
    local_8 = (uint)local_8._1_3_ << 8;
    FUN_10004e90(local_110);
    uVar9 = uVar9 + 1;
  }
  local_2c = (uint)bVar1;
  local_28 = (uint)(byte)~local_21;
  puVar7 = FUN_1000f060(local_110,(uint *)"BRom protocol error: ACK 0x%X != 0x%X");
  local_8._0_1_ = 3;
  pvVar8 = (void *)FUN_1000fa60(puVar7,(uint)&local_28);
  pvVar8 = (void *)FUN_1000fa60(pvVar8,(uint)&local_2c);
  piVar5 = (int *)FUN_1000f1c0(pvVar8,(int *)local_58);
  FUN_1000ae10((void *)((int)this + 0x14),piVar5);
  FUN_1000adc0((int *)local_58);
  local_8._0_1_ = 0;
  FUN_10004e90(local_110);
  pcVar6 = (char *)FUN_1000ac80((undefined4 *)((int)this + 0x14));
  FUN_10040330(4,pcVar6);
  puVar7 = (undefined4 *)
           std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
           basic_string<char,std::char_traits<char>,std::allocator<char>_>
                     ((basic_string<char,std::char_traits<char>,std::allocator<char>_> *)local_58,
                      "BRom pototcol error.");
  iVar4 = FUN_100024c0(&local_40,puVar7);
  local_8._0_1_ = 5;
  FUN_1000fa90(iVar4,"long __thiscall BootRom::connect(const struct callback_transfer_t *)",
               extraout_ECX,0x74);
  uVar2 = (undefined1)local_8;
LAB_10004e80:
  local_8._0_1_ = uVar2;
                    /* WARNING: Subroutine does not return */
  FUN_100916ee();
}


