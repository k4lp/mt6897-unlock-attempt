// PROGRAM: flash.dll
// FUNCTION: FUN_10009a40 @ 10009a40
// REFERENCED STRINGS:
//   brom.arg.signature_offset
//   brom.arg.signature_length


void __thiscall FUN_10009a40(void *this,undefined4 param_1,undefined4 *param_2)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  void *pvVar5;
  uint ****ppppuVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  int *piVar7;
  undefined1 local_190 [156];
  int local_f4 [6];
  undefined1 local_dc [12];
  undefined4 *local_d0;
  int local_cc;
  uint local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  void *local_b4 [5];
  uint local_a0;
  void *local_9c [5];
  uint local_88;
  void *local_84 [4];
  undefined4 local_74;
  uint local_70;
  void *local_6c [4];
  undefined4 local_5c;
  uint local_58;
  void *local_54 [4];
  undefined4 local_44;
  uint local_40;
  undefined8 local_3c;
  uint ***local_34 [4];
  undefined4 local_24;
  uint local_20;
  int local_1c;
  int *piStack_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_100c559d;
  local_10 = ExceptionList;
  local_14 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_d0 = param_2;
  FUN_10036520(local_b4,(uint *)"brom.arg.at_address");
  local_8 = 0;
  FUN_10036520(local_84,(uint *)"brom.arg.jmp_address");
  local_8._0_1_ = 1;
  FUN_10036520(local_6c,(uint *)"brom.arg.signature_offset");
  local_8._0_1_ = 2;
  FUN_10036520(local_54,(uint *)"brom.arg.signature_length");
  local_8._0_1_ = 3;
  FUN_10036520(local_9c,(uint *)"brom.arg.source_file");
  local_8._0_1_ = 4;
  FUN_1000af10(local_34,(uint *)local_9c);
  local_8._0_1_ = 5;
  ppppuVar6 = local_34;
  if (0xf < local_20) {
    ppppuVar6 = (uint ****)local_34[0];
  }
  local_3c = 0;
  FUN_10035b60((undefined4 *)&local_3c,(uint *)ppppuVar6);
  local_8._0_1_ = 6;
  piVar7 = (int *)local_3c;
  ppppuVar6 = local_34;
  if (0xf < local_20) {
    ppppuVar6 = (uint ****)local_34[0];
  }
  iVar2 = (**(code **)(*(int *)local_3c + 0xc))(ppppuVar6,0);
  if (iVar2 < 0) {
    local_d0 = FUN_1000ac80(local_34);
    puVar4 = FUN_1000f060(local_190,(uint *)"Open da file failed. %s");
    piVar7 = local_f4;
    local_8._0_1_ = 7;
    pvVar5 = (void *)FUN_10010380(puVar4,(uint)&local_d0);
    puVar4 = (undefined4 *)FUN_1000f1c0(pvVar5,piVar7);
    puVar4 = FUN_1000ac80(puVar4);
    iVar2 = FUN_10002520(local_dc,puVar4);
    local_8._0_1_ = 9;
    FUN_1000fa90(iVar2,
                 "void __thiscall BootRom::function_run_program(class MTXml::XmlDom &,const struct callback_transfer_t *)"
                 ,extraout_ECX,0x5ea);
LAB_10009e58:
    iVar2 = FUN_10002520(local_dc,"BROM command send_data_to error.");
    local_8._0_1_ = 0xb;
    FUN_1000fa90(iVar2,
                 "void __thiscall BootRom::function_run_program(class MTXml::XmlDom &,const struct callback_transfer_t *)"
                 ,extraout_ECX_00,0x5fd);
  }
  else {
    uVar3 = (**(code **)(*piVar7 + 0x14))();
    _local_1c = 0;
    FUN_100103b0(&local_1c,uVar3);
    local_8._0_1_ = 10;
    (**(code **)(*piVar7 + 0x1c))(local_1c,uVar3);
    local_cc = local_1c;
    local_c8 = uVar3;
    local_c4 = FUN_100033c0((char *)local_b4);
    local_c0 = FUN_100033c0((char *)local_84);
    local_bc = FUN_100033c0((char *)local_6c);
    local_b8 = FUN_100033c0((char *)local_54);
    iVar2 = (**(code **)(*(int *)this + 0xc))(&local_cc,local_d0);
    if (iVar2 != 0) goto LAB_10009e58;
    iVar2 = (**(code **)(*(int *)this + 0x10))(local_c0);
    if (iVar2 == 0) {
      piVar7 = piStack_18;
      if (piStack_18 != (int *)0x0) {
        local_8._0_1_ = 0xd;
        piVar1 = piStack_18 + 1;
        LOCK();
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*piStack_18 + 4))();
          piVar1 = piVar7 + 2;
          LOCK();
          iVar2 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar2 == 1) {
            (**(code **)(*piVar7 + 8))();
          }
        }
      }
      local_8 = CONCAT31(local_8._1_3_,0xe);
      piVar7 = local_3c._4_4_;
      if (local_3c._4_4_ != (int *)0x0) {
        LOCK();
        iVar2 = local_3c._4_4_[1] + -1;
        local_3c._4_4_[1] = iVar2;
        UNLOCK();
        if (iVar2 == 0) {
          (**(code **)*local_3c._4_4_)();
          LOCK();
          piVar1 = piVar7 + 2;
          iVar2 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar2 == 1) {
            (**(code **)(*piVar7 + 4))();
          }
        }
      }
      if (0xf < local_20) {
        ppppuVar6 = (uint ****)local_34[0];
        if (0xfff < local_20 + 1) {
          ppppuVar6 = (uint ****)local_34[0][-1];
          if (0x1f < (uint)((int)local_34[0] + (-4 - (int)ppppuVar6))) goto LAB_10009ea4;
        }
        FUN_1004ecc3(ppppuVar6);
      }
      local_24 = 0;
      local_20 = 0xf;
      local_34[0] = (uint ***)((uint)local_34[0] & 0xffffff00);
      if (0xf < local_88) {
        pvVar5 = local_9c[0];
        if (0xfff < local_88 + 1) {
          pvVar5 = *(void **)((int)local_9c[0] + -4);
          if (0x1f < (uint)((int)local_9c[0] + (-4 - (int)pvVar5))) {
                    /* WARNING: Subroutine does not return */
            FUN_100916ee();
          }
        }
        FUN_1004ecc3(pvVar5);
      }
      if (0xf < local_40) {
        pvVar5 = local_54[0];
        if (0xfff < local_40 + 1) {
          pvVar5 = *(void **)((int)local_54[0] + -4);
          if (0x1f < (uint)((int)local_54[0] + (-4 - (int)pvVar5))) {
                    /* WARNING: Subroutine does not return */
            FUN_100916ee();
          }
        }
        FUN_1004ecc3(pvVar5);
      }
      local_44 = 0;
      local_40 = 0xf;
      local_54[0] = (void *)((uint)local_54[0] & 0xffffff00);
      if (0xf < local_58) {
        pvVar5 = local_6c[0];
        if (0xfff < local_58 + 1) {
          pvVar5 = *(void **)((int)local_6c[0] + -4);
          if (0x1f < (uint)((int)local_6c[0] + (-4 - (int)pvVar5))) {
                    /* WARNING: Subroutine does not return */
            FUN_100916ee();
          }
        }
        FUN_1004ecc3(pvVar5);
      }
      local_5c = 0;
      local_58 = 0xf;
      local_6c[0] = (void *)((uint)local_6c[0] & 0xffffff00);
      if (0xf < local_70) {
        pvVar5 = local_84[0];
        if (0xfff < local_70 + 1) {
          pvVar5 = *(void **)((int)local_84[0] + -4);
          if (0x1f < (uint)((int)local_84[0] + (-4 - (int)pvVar5))) {
                    /* WARNING: Subroutine does not return */
            FUN_100916ee();
          }
        }
        FUN_1004ecc3(pvVar5);
      }
      local_74 = 0;
      local_70 = 0xf;
      local_84[0] = (void *)((uint)local_84[0] & 0xffffff00);
      if (0xf < local_a0) {
        pvVar5 = local_b4[0];
        if (0xfff < local_a0 + 1) {
          pvVar5 = *(void **)((int)local_b4[0] + -4);
          if (0x1f < (uint)((int)local_b4[0] + (-4 - (int)pvVar5))) {
                    /* WARNING: Subroutine does not return */
            FUN_100916ee();
          }
        }
        FUN_1004ecc3(pvVar5);
      }
      ExceptionList = local_10;
      __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
      return;
    }
  }
  iVar2 = FUN_10002520(local_dc,"BROM command jump_to error.");
  local_8 = CONCAT31(local_8._1_3_,0xc);
  FUN_1000fa90(iVar2,
               "void __thiscall BootRom::function_run_program(class MTXml::XmlDom &,const struct callback_transfer_t *)"
               ,extraout_ECX_01,0x602);
LAB_10009ea4:
                    /* WARNING: Subroutine does not return */
  FUN_100916ee();
}


