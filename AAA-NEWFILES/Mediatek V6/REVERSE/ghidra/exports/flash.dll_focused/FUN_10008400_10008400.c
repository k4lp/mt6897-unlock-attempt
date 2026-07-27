// PROGRAM: flash.dll
// FUNCTION: FUN_10008400 @ 10008400
// DIRECT CALL TARGETS:
//   100084c9 -> FUN_100089b0 @ 100089b0
//   100084e5 -> FUN_100089e0 @ 100089e0
//   100084f8 -> FUN_1000fb50 @ 1000fb50
//   1000856a -> FUN_1000fb50 @ 1000fb50
//   10008597 -> FUN_10085890 @ 10085890
//   100085cf -> FUN_10008a10 @ 10008a10
//   10008625 -> FUN_100089b0 @ 100089b0
//   10008723 -> FUN_100087c4 @ 100087c4
//   100087f5 -> FUN_1000f060 @ 1000f060
//   10008804 -> FUN_1000fa60 @ 1000fa60
//   10008812 -> FUN_1000f1c0 @ 1000f1c0
//   1000881b -> FUN_100024c0 @ 100024c0
//   10008831 -> FUN_1000fa90 @ 1000fa90
//   10008847 -> FUN_1000f060 @ 1000f060
//   10008856 -> FUN_1000fa60 @ 1000fa60
//   10008864 -> FUN_1000f1c0 @ 1000f1c0
//   1000886d -> FUN_100024c0 @ 100024c0
//   10008883 -> FUN_1000fa90 @ 1000fa90
//   1000889a -> FUN_1000f060 @ 1000f060
//   100088a9 -> FUN_1000fa60 @ 1000fa60
//   100088b7 -> FUN_1000f1c0 @ 1000f1c0
//   100088c0 -> FUN_100024c0 @ 100024c0
//   100088d6 -> FUN_1000fa90 @ 1000fa90
//   100088ec -> FUN_1000f060 @ 1000f060
//   100088fb -> FUN_1000fa60 @ 1000fa60
//   10008909 -> FUN_1000f1c0 @ 1000f1c0
//   10008912 -> FUN_100024c0 @ 100024c0
//   10008928 -> FUN_1000fa90 @ 1000fa90
//   1000893d -> FUN_1000f060 @ 1000f060
//   1000894c -> FUN_1000fa60 @ 1000fa60
//   1000895a -> FUN_1000f1c0 @ 1000f1c0
//   10008963 -> FUN_100024c0 @ 100024c0
//   10008979 -> FUN_1000fa90 @ 1000fa90
//   10008986 -> FUN_10002520 @ 10002520
//   1000899c -> FUN_1000fa90 @ 1000fa90


void __thiscall FUN_10008400(void *this,int *param_1)

{
  int *piVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int *piVar6;
  uint3 uVar7;
  uint *puVar8;
  ushort uVar9;
  int iVar10;
  undefined4 *puVar11;
  void *pvVar12;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined1 *extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined1 *puVar13;
  uint uVar14;
  uint uStack_160;
  undefined1 local_150 [188];
  int local_94 [7];
  undefined1 local_78 [12];
  void *local_6c;
  int *local_68;
  uint *local_64;
  undefined1 *local_60;
  undefined4 *local_5c;
  undefined1 *local_58;
  undefined1 *local_54;
  undefined8 local_50;
  undefined8 local_48;
  uint local_40;
  undefined1 *local_3c;
  uint local_38;
  undefined1 local_34 [7];
  byte local_2d;
  uint local_2c;
  undefined1 *puStack_24;
  undefined1 *local_20;
  void *local_1c;
  undefined1 *puStack_18;
  int local_14;
  
  puStack_24 = &stack0xfffffffc;
  puStack_18 = &LAB_100c5369;
  local_1c = ExceptionList;
  uStack_160 = DAT_1010300c ^ (uint)&stack0xfffffff0;
  local_20 = (undefined1 *)&uStack_160;
  ExceptionList = &local_1c;
  local_68 = param_1;
  local_14 = 0;
  local_6c = this;
  local_2c = uStack_160;
  puVar13 = &stack0xfffffffc;
  puVar8 = &uStack_160;
  if (((param_1 == (int *)0x0) || (puVar13 = &stack0xfffffffc, puVar8 = &uStack_160, *param_1 == 0))
     || (puVar13 = &stack0xfffffffc, puVar8 = &uStack_160, param_1[1] == 0)) goto LAB_1000897e;
  local_5c = (undefined4 *)0x0;
  iVar10 = (**(code **)(*(int *)this + 0x30))(&local_5c);
  if (iVar10 < 0) {
    ExceptionList = local_1c;
    __security_check_cookie(local_2c ^ (uint)&stack0xfffffff0);
    return;
  }
  local_2d = 0;
  local_34[0] = 0xe3;
  (**(code **)(**(int **)((int)this + 4) + 0x1c))(local_34,1,*(undefined4 *)((int)this + 0xc));
  (**(code **)(**(int **)((int)this + 4) + 0x18))(&local_2d,1,*(undefined4 *)((int)this + 0xc));
  if (local_2d == 0xe3) {
    FUN_100089b0(this,(ushort *)&local_3c);
    puVar13 = local_3c;
    if (0xfff < (ushort)local_3c) goto LAB_10008836;
    FUN_100089e0(this,(uint *)&local_54);
    local_50 = 0;
    FUN_1000fb50((int *)&local_50,(uint)local_54);
    local_14._0_1_ = 8;
    local_64 = (uint *)local_50;
    (**(code **)(**(int **)((int)this + 4) + 0x18))
              ((uint *)local_50,local_54,*(undefined4 *)((int)this + 0xc));
    if (local_54 != (undefined1 *)0x0) {
      puVar13 = (undefined1 *)((int)local_64 + 1);
      do {
        uVar2 = puVar13[-1];
        puVar13[-1] = *puVar13;
        *puVar13 = uVar2;
        puVar13 = puVar13 + 2;
      } while (puVar13 + (-1 - (int)local_64) < local_54);
    }
    local_60 = local_54 + 0x20;
    local_58 = (undefined1 *)0x0;
    local_38 = 0;
    local_48 = 0;
    FUN_1000fb50((int *)&local_48,(uint)local_60);
    local_14._0_1_ = 9;
    uVar3 = local_5c[1];
    uVar4 = local_5c[2];
    uVar5 = local_5c[3];
    *(undefined4 *)local_48 = *local_5c;
    ((undefined4 *)local_48)[1] = uVar3;
    ((undefined4 *)local_48)[2] = uVar4;
    ((undefined4 *)local_48)[3] = uVar5;
    uVar3 = local_5c[5];
    uVar4 = local_5c[6];
    uVar5 = local_5c[7];
    ((undefined4 *)local_48)[4] = local_5c[4];
    ((undefined4 *)local_48)[5] = uVar3;
    ((undefined4 *)local_48)[6] = uVar4;
    ((undefined4 *)local_48)[7] = uVar5;
    FUN_10085890((undefined4 *)local_48 + 8,local_64,(uint)local_54);
    iVar10 = (*(code *)*param_1)(param_1[2],(undefined4 *)local_48,local_60,&local_58,&local_38);
    if (iVar10 != 0) {
      local_58 = &DAT_100e4724;
      local_38 = 4;
    }
    FUN_10008a10(this,local_38);
    local_40 = 0;
    (**(code **)(**(int **)((int)this + 4) + 0x18))(&local_40,4,*(undefined4 *)((int)this + 0xc));
    local_40 = (local_40 & 0xff0000 | local_40 >> 0x10) >> 8 |
               (local_40 << 0x10 | local_40 & 0xff00) << 8;
    if (local_40 != local_38) goto LAB_10008888;
    FUN_100089b0(this,(ushort *)&local_3c);
    puVar13 = local_3c;
    if (0xfff < (ushort)local_3c) goto LAB_100088db;
    uVar14 = 0;
    if (local_38 != 0) {
      do {
        uVar2 = local_58[uVar14];
        local_58[uVar14] = local_58[uVar14 + 1];
        local_58[uVar14 + 1] = uVar2;
        uVar14 = uVar14 + 2;
      } while (uVar14 < local_38);
    }
    (**(code **)(**(int **)((int)this + 4) + 0x1c))
              (local_58,local_38,*(undefined4 *)((int)this + 0xc));
    (**(code **)(**(int **)((int)this + 4) + 0x18))(&local_3c,2,*(undefined4 *)((int)this + 0xc));
    uVar9 = (ushort)local_3c << 8 | (ushort)local_3c >> 8;
    puVar13 = (undefined1 *)(uint)uVar9;
    local_3c = puVar13;
    if (uVar9 < 0x1000) {
      (*(code *)local_68[1])(local_68[3],0);
      piVar6 = local_48._4_4_;
      if (local_48._4_4_ != (int *)0x0) {
        local_14._0_1_ = 0x13;
        piVar1 = local_48._4_4_ + 1;
        LOCK();
        iVar10 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*local_48._4_4_ + 4))();
          piVar1 = piVar6 + 2;
          LOCK();
          iVar10 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar10 == 1) {
            (**(code **)(*piVar6 + 8))();
          }
        }
      }
      uVar7 = local_14._1_3_;
      local_14 = (uint)local_14._1_3_ << 8;
      piVar6 = local_50._4_4_;
      if (local_50._4_4_ != (int *)0x0) {
        local_14 = CONCAT31(uVar7,0x14);
        piVar1 = local_50._4_4_ + 1;
        LOCK();
        iVar10 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*local_50._4_4_ + 4))();
          piVar1 = piVar6 + 2;
          LOCK();
          iVar10 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar10 == 1) {
            (**(code **)(*piVar6 + 8))();
          }
        }
      }
      FUN_100087c4();
      return;
    }
  }
  else {
    local_64 = (uint *)(uint)local_2d;
    puVar11 = FUN_1000f060(local_150,(uint *)"BROM_SCMD_SLA error. code 0x%X");
    local_14._0_1_ = 2;
    pvVar12 = (void *)FUN_1000fa60(puVar11,(uint)&local_64);
    puVar11 = (undefined4 *)FUN_1000f1c0(pvVar12,local_94);
    iVar10 = FUN_100024c0(local_78,puVar11);
    local_14 = CONCAT31(local_14._1_3_,4);
    puVar13 = (undefined1 *)
              FUN_1000fa90(iVar10,
                           "long __thiscall BootRom::qualify_host(const struct sla_callbacks_t *)",
                           extraout_ECX,0x3e5);
LAB_10008836:
    local_64 = (uint *)((uint)puVar13 & 0xffff);
    puVar11 = FUN_1000f060(local_150,(uint *)"BROM_SCMD_SLA error. code 0x%X");
    local_14._0_1_ = 5;
    pvVar12 = (void *)FUN_1000fa60(puVar11,(uint)&local_64);
    puVar11 = (undefined4 *)FUN_1000f1c0(pvVar12,local_94);
    iVar10 = FUN_100024c0(local_78,puVar11);
    local_14._0_1_ = 7;
    FUN_1000fa90(iVar10,"long __thiscall BootRom::qualify_host(const struct sla_callbacks_t *)",
                 extraout_ECX_00,0x3ee);
LAB_10008888:
    local_60 = (undefined1 *)(uint)local_2d;
    puVar11 = FUN_1000f060(local_150,(uint *)"BROM_SCMD_SLA error. code 0x%X");
    local_14._0_1_ = 10;
    pvVar12 = (void *)FUN_1000fa60(puVar11,(uint)&local_60);
    puVar11 = (undefined4 *)FUN_1000f1c0(pvVar12,local_94);
    iVar10 = FUN_100024c0(local_78,puVar11);
    local_14._0_1_ = 0xc;
    puVar13 = (undefined1 *)
              FUN_1000fa90(iVar10,
                           "long __thiscall BootRom::qualify_host(const struct sla_callbacks_t *)",
                           extraout_ECX_01,0x418);
LAB_100088db:
    local_60 = (undefined1 *)((uint)puVar13 & 0xffff);
    puVar11 = FUN_1000f060(local_150,(uint *)"BROM_SCMD_SLA error. code 0x%X");
    local_14._0_1_ = 0xd;
    pvVar12 = (void *)FUN_1000fa60(puVar11,(uint)&local_60);
    puVar11 = (undefined4 *)FUN_1000f1c0(pvVar12,local_94);
    iVar10 = FUN_100024c0(local_78,puVar11);
    local_14._0_1_ = 0xf;
    FUN_1000fa90(iVar10,"long __thiscall BootRom::qualify_host(const struct sla_callbacks_t *)",
                 extraout_ECX_02,0x420);
    puVar13 = extraout_ECX_03;
  }
  local_60 = puVar13;
  puVar11 = FUN_1000f060(local_150,(uint *)"BROM_SCMD_SLA error. code 0x%X");
  local_14._0_1_ = 0x10;
  pvVar12 = (void *)FUN_1000fa60(puVar11,(uint)&local_60);
  puVar11 = (undefined4 *)FUN_1000f1c0(pvVar12,local_94);
  iVar10 = FUN_100024c0(local_78,puVar11);
  local_14 = CONCAT31(local_14._1_3_,0x12);
  FUN_1000fa90(iVar10,"long __thiscall BootRom::qualify_host(const struct sla_callbacks_t *)",
               extraout_ECX_04,0x430);
  puVar13 = puStack_24;
  puVar8 = (uint *)local_20;
LAB_1000897e:
  local_20 = (undefined1 *)puVar8;
  puStack_24 = puVar13;
  iVar10 = FUN_10002520(local_78,"struct sla_callbacks_t or it\'s function member is nullptr.");
  local_14 = CONCAT31(local_14._1_3_,1);
  FUN_1000fa90(iVar10,"long __thiscall BootRom::qualify_host(const struct sla_callbacks_t *)",
               extraout_ECX_05,0x3d4);
                    /* WARNING: Subroutine does not return */
  FUN_100916ee();
}


