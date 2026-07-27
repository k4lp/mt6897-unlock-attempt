// PROGRAM: flash.dll
// FUNCTION: FUN_100386f0 @ 100386f0
// DIRECT CALL TARGETS:
//   1003874b -> FUN_10040330 @ 10040330
//   1003875b -> FUN_1003e1f0 @ 1003e1f0
//   10038767 -> FUN_1003e730 @ 1003e730
//   1003877e -> FUN_10040330 @ 10040330
//   100387b5 -> FUN_10038dbb @ 10038dbb
//   100387cd -> __Mtx_lock @ 10050f02
//   100387da -> _Throw_C_error @ 10050b1f
//   100387fa -> FUN_10040330 @ 10040330
//   10038807 -> __Mtx_unlock @ 10050f27
//   10038814 -> _Throw_C_error @ 10050b1f
//   1003882a -> FUN_1004df80 @ 1004df80
//   10038836 -> FUN_10033d00 @ 10033d00
//   10038882 -> FUN_1000c8c0 @ 1000c8c0
//   1003889f -> __Mtx_unlock @ 10050f27
//   100388ac -> _Throw_C_error @ 10050b1f
//   1003893c -> FUN_10040330 @ 10040330
//   1003895d -> FUN_10040330 @ 10040330
//   1003896c -> FUN_10040330 @ 10040330
//   100389d2 -> FUN_10035b60 @ 10035b60
//   100389f3 -> FUN_10040330 @ 10040330
//   10038a28 -> FUN_10033d90 @ 10033d90
//   10038a4a -> FUN_1004efaa @ 1004efaa
//   10038a5e -> _memset @ 10085730
//   10038a6e -> FUN_10031220 @ 10031220
//   10038a77 -> FUN_10033d00 @ 10033d00
//   10038b0e -> FUN_10035b60 @ 10035b60
//   10038b30 -> FUN_10040330 @ 10040330
//   10038b8c -> FUN_10033d90 @ 10033d90
//   10038bae -> FUN_1004efaa @ 1004efaa
//   10038bc2 -> _memset @ 10085730
//   10038bd2 -> FUN_10031220 @ 10031220
//   10038bdb -> FUN_10033d00 @ 10033d00
//   10038ca2 -> FUN_1000c8c0 @ 1000c8c0
//   10038cf8 -> FUN_10033d90 @ 10033d90
//   10038d29 -> FUN_10038dbb @ 10038dbb
//   10038d52 -> FUN_1000c8c0 @ 1000c8c0
//   10038d5c -> __Mtx_unlock @ 10050f27
//   10038d69 -> _Throw_C_error @ 10050b1f
//   10038d9d -> FUN_10038dbb @ 10038dbb


void __fastcall
FUN_100386f0(undefined4 param_1,uint *param_2,size_t param_3,uint *param_4,uint *param_5,int param_6
            )

{
  _Mtx_internal_imp_t *p_Var1;
  uint uVar2;
  undefined1 uVar3;
  undefined4 *puVar4;
  int iVar5;
  void *pvVar6;
  uint *puVar7;
  uint *puVar8;
  int *piVar9;
  int *piVar10;
  undefined8 uVar11;
  uint uStack_88;
  undefined1 local_74 [4];
  uint *local_70;
  undefined1 local_6c [4];
  uint *local_68;
  int local_64;
  size_t local_60;
  undefined1 local_5c [4];
  undefined4 local_58;
  size_t local_54;
  undefined4 local_50;
  size_t local_4c;
  undefined1 local_48 [8];
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  int *local_28;
  uint *puStack_24;
  undefined8 local_20;
  uint local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_100c9180;
  local_10 = ExceptionList;
  uStack_88 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_88;
  ExceptionList = &local_10;
  local_60 = param_3;
  local_68 = param_4;
  local_70 = param_5;
  local_64 = param_6;
  local_8 = 0;
  local_18 = uStack_88;
  puStack_24 = param_2;
  FUN_10040330(2,"(1/2)connecting brom.");
  local_20 = 0;
  puVar4 = FUN_1003e1f0();
  FUN_1003e730(puVar4,(int *)&local_20);
  local_8._0_1_ = 1;
  if ((uint *)local_20 == (uint *)0x0) {
    FUN_10040330(4,"invalid session.");
    local_8 = CONCAT31(local_8._1_3_,2);
  }
  else {
    p_Var1 = (_Mtx_internal_imp_t *)((int)(uint *)local_20 + 0x34);
    local_38 = ZEXT48(p_Var1);
    iVar5 = __Mtx_lock(p_Var1);
    if (iVar5 != 0) {
      std::_Throw_C_error(iVar5);
    }
    local_38._0_5_ = CONCAT14(1,(int)local_38);
    local_8._0_1_ = 3;
    uVar3 = (undefined1)local_8;
    local_8._0_1_ = 3;
    if (*(int *)((int)(uint *)local_20 + 0x30) == 0) {
      local_8._0_1_ = uVar3;
      puVar4 = (undefined4 *)FUN_1004df80((undefined4 *)&local_30,param_2);
      FUN_10033d00((void *)((int)(uint *)local_20 + 0x18),puVar4);
      local_8._0_1_ = 6;
      piVar10 = local_30._4_4_;
      if (local_30._4_4_ != (int *)0x0) {
        LOCK();
        iVar5 = local_30._4_4_[1] + -1;
        local_30._4_4_[1] = iVar5;
        UNLOCK();
        if (iVar5 == 0) {
          (**(code **)*local_30._4_4_)();
          LOCK();
          piVar9 = piVar10 + 2;
          iVar5 = *piVar9 + -1;
          *piVar9 = iVar5;
          UNLOCK();
          if (iVar5 == 0) {
            (**(code **)(*piVar10 + 4))();
          }
        }
      }
      puVar8 = puStack_24;
      local_8._0_1_ = 3;
      puVar7 = puStack_24;
      do {
        uVar2 = *puVar7;
        puVar7 = (uint *)((int)puVar7 + 1);
      } while ((char)uVar2 != '\0');
      FUN_1000c8c0((uint *)local_20,puStack_24,(int)puVar7 - ((int)puStack_24 + 1));
      iVar5 = (**(code **)(**(int **)((int)(uint *)local_20 + 0x18) + 0xc))(puVar8,local_60);
      if (-1 < iVar5) {
        puVar4 = *(undefined4 **)((int)(uint *)local_20 + 0x20);
        if (*(int *)((int)(uint *)local_20 + 0x1c) != 0) {
          LOCK();
          piVar10 = (int *)(*(int *)((int)(uint *)local_20 + 0x1c) + 4);
          *piVar10 = *piVar10 + 1;
          UNLOCK();
        }
        (**(code **)*puVar4)
                  (*(undefined4 *)((int)(uint *)local_20 + 0x18),
                   *(undefined4 *)((int)(uint *)local_20 + 0x1c));
        puStack_24 = (uint *)(**(code **)(**(int **)((int)(uint *)local_20 + 0x20) + 4))(local_64);
        iVar5 = (int)(uint *)local_20;
        if ((int)puStack_24 < 0) {
          puVar7 = (uint *)(**(code **)(**(int **)((int)(uint *)local_20 + 0x20) + 0x40))();
          local_60 = (int)puVar7 + 1;
          puVar8 = puVar7;
          do {
            uVar2 = *puVar8;
            puVar8 = (uint *)((int)puVar8 + 1);
          } while ((char)uVar2 != '\0');
          FUN_1000c8c0((void *)(iVar5 + 100),puVar7,(int)puVar8 - local_60);
          local_8 = CONCAT31(local_8._1_3_,9);
          iVar5 = __Mtx_unlock((int)p_Var1);
          if (iVar5 != 0) {
            std::_Throw_C_error(iVar5);
          }
          local_8 = CONCAT31(local_8._1_3_,10);
          piVar10 = local_20._4_4_;
          if (local_20._4_4_ != (int *)0x0) {
            LOCK();
            iVar5 = local_20._4_4_[1] + -1;
            local_20._4_4_[1] = iVar5;
            UNLOCK();
            if (iVar5 == 0) {
              (**(code **)*local_20._4_4_)();
              LOCK();
              piVar9 = piVar10 + 2;
              iVar5 = *piVar9;
              *piVar9 = *piVar9 + -1;
              UNLOCK();
              if (iVar5 == 1) {
                (**(code **)(*piVar10 + 4))();
              }
            }
          }
          FUN_10038dbb();
          return;
        }
        *(undefined4 *)((int)(uint *)local_20 + 0x30) = 1;
        (**(code **)(**(int **)((int)(uint *)local_20 + 0x20) + 8))(local_48);
        FUN_10040330(2,"chip id: hw_code[0x%X] hw_sub_code[0x%X] hw_version[0x%X] sw_version[0x%X]")
        ;
        (**(code **)(**(int **)((int)(uint *)local_20 + 0x20) + 0x30))(local_5c);
        FUN_10040330(2,"SOC_ID [%s]");
        FUN_10040330(2,"(2/2)security verify tool and DA.");
        local_58 = 0;
        local_54 = 0;
        local_50 = 0;
        local_4c = 0;
        local_40 = 0;
        local_30 = 0;
        local_8._0_1_ = 0xc;
        piVar10 = (int *)0x0;
        if ((local_68 != (uint *)0x0) && ((char)*local_68 != '\0')) {
          local_28 = (int *)0x0;
          puStack_24 = (uint *)0x0;
          FUN_10035b60(&local_28,local_68);
          local_8._0_1_ = 0xd;
          iVar5 = (**(code **)(*local_28 + 0xc))(local_68,0);
          if (iVar5 < 0) {
            FUN_10040330(4,"Open auth file error.");
            puVar8 = puStack_24;
            local_8._0_1_ = 0xe;
            if (puStack_24 != (uint *)0x0) {
              LOCK();
              uVar2 = puStack_24[1] - 1;
              puStack_24[1] = uVar2;
              UNLOCK();
              if (uVar2 == 0) {
                (**(code **)*puStack_24)();
                LOCK();
                puVar7 = puVar8 + 2;
                uVar2 = *puVar7 - 1;
                *puVar7 = uVar2;
                UNLOCK();
                if (uVar2 == 0) {
                  (**(code **)(*puVar8 + 4))();
                }
              }
            }
            FUN_10033d90((int *)&local_38);
            local_8 = CONCAT31(local_8._1_3_,0x11);
            goto LAB_1003878d;
          }
          uVar11 = (**(code **)(*local_28 + 0x14))();
          local_68 = (uint *)((ulonglong)uVar11 >> 0x20);
          local_60 = (size_t)uVar11;
          local_54 = local_60;
          pvVar6 = (void *)FUN_1004efaa(local_60);
          if (pvVar6 == (void *)0x0) {
            pvVar6 = (void *)0x0;
          }
          else {
            _memset(pvVar6,0,local_60);
          }
          puVar4 = FUN_10031220(local_6c,pvVar6);
          FUN_10033d00(&local_40,puVar4);
          puVar8 = local_68;
          local_8._0_1_ = 0x12;
          if (local_68 != (uint *)0x0) {
            LOCK();
            uVar2 = local_68[1] - 1;
            local_68[1] = uVar2;
            UNLOCK();
            if (uVar2 == 0) {
              (**(code **)*local_68)();
              LOCK();
              puVar7 = puVar8 + 2;
              uVar2 = *puVar7 - 1;
              *puVar7 = uVar2;
              UNLOCK();
              if (uVar2 == 0) {
                (**(code **)(*puVar8 + 4))();
              }
            }
          }
          local_8._0_1_ = 0xd;
          local_58 = (undefined4)local_40;
          (**(code **)(*local_28 + 0x1c))((undefined4)local_40,local_54);
          puVar8 = puStack_24;
          local_8._0_1_ = 0x13;
          if (puStack_24 != (uint *)0x0) {
            LOCK();
            uVar2 = puStack_24[1] - 1;
            puStack_24[1] = uVar2;
            UNLOCK();
            if (uVar2 == 0) {
              (**(code **)*puStack_24)();
              LOCK();
              puVar7 = puVar8 + 2;
              uVar2 = *puVar7 - 1;
              *puVar7 = uVar2;
              UNLOCK();
              if (uVar2 == 0) {
                (**(code **)(*puVar8 + 4))();
              }
            }
          }
          piVar10 = local_40._4_4_;
        }
        local_8._0_1_ = 0xc;
        piVar9 = (int *)0x0;
        if ((local_70 != (uint *)0x0) && ((char)*local_70 != '\0')) {
          local_28 = (int *)0x0;
          puStack_24 = (uint *)0x0;
          FUN_10035b60(&local_28,local_70);
          local_8._0_1_ = 0x14;
          iVar5 = (**(code **)(*local_28 + 0xc))(local_70,0);
          if (iVar5 < 0) {
            FUN_10040330(4,"Open cert file error.");
            puVar8 = puStack_24;
            local_8._0_1_ = 0x15;
            if (puStack_24 != (uint *)0x0) {
              LOCK();
              uVar2 = puStack_24[1] - 1;
              puStack_24[1] = uVar2;
              UNLOCK();
              if (uVar2 == 0) {
                (**(code **)*puStack_24)();
                LOCK();
                puVar7 = puVar8 + 2;
                uVar2 = *puVar7 - 1;
                *puVar7 = uVar2;
                UNLOCK();
                if (uVar2 == 0) {
                  (**(code **)(*puVar8 + 4))();
                }
              }
            }
            local_8._0_1_ = 0x17;
            if (piVar10 != (int *)0x0) {
              LOCK();
              iVar5 = piVar10[1] + -1;
              piVar10[1] = iVar5;
              UNLOCK();
              if (iVar5 == 0) {
                (**(code **)*piVar10)();
                LOCK();
                iVar5 = piVar10[2] + -1;
                piVar10[2] = iVar5;
                UNLOCK();
                if (iVar5 == 0) {
                  (**(code **)(*piVar10 + 4))();
                }
              }
            }
            FUN_10033d90((int *)&local_38);
            local_8 = CONCAT31(local_8._1_3_,0x18);
            goto LAB_1003878d;
          }
          uVar11 = (**(code **)(*local_28 + 0x14))();
          local_70 = (uint *)((ulonglong)uVar11 >> 0x20);
          local_60 = (size_t)uVar11;
          local_4c = local_60;
          pvVar6 = (void *)FUN_1004efaa(local_60);
          if (pvVar6 == (void *)0x0) {
            pvVar6 = (void *)0x0;
          }
          else {
            _memset(pvVar6,0,local_60);
          }
          puVar4 = FUN_10031220(local_74,pvVar6);
          FUN_10033d00(&local_30,puVar4);
          puVar8 = local_70;
          local_8._0_1_ = 0x19;
          if (local_70 != (uint *)0x0) {
            LOCK();
            uVar2 = local_70[1] - 1;
            local_70[1] = uVar2;
            UNLOCK();
            if (uVar2 == 0) {
              (**(code **)*local_70)();
              LOCK();
              puVar7 = puVar8 + 2;
              uVar2 = *puVar7 - 1;
              *puVar7 = uVar2;
              UNLOCK();
              if (uVar2 == 0) {
                (**(code **)(*puVar8 + 4))();
              }
            }
          }
          local_8._0_1_ = 0x14;
          local_50 = (undefined4)local_30;
          (**(code **)(*local_28 + 0x1c))((undefined4)local_30,local_4c);
          puVar8 = puStack_24;
          local_8._0_1_ = 0x1a;
          if (puStack_24 != (uint *)0x0) {
            LOCK();
            uVar2 = puStack_24[1] - 1;
            puStack_24[1] = uVar2;
            UNLOCK();
            if (uVar2 == 0) {
              (**(code **)*puStack_24)();
              LOCK();
              puVar7 = puVar8 + 2;
              uVar2 = *puVar7 - 1;
              *puVar7 = uVar2;
              UNLOCK();
              if (uVar2 == 0) {
                (**(code **)(*puVar8 + 4))();
              }
            }
          }
          piVar9 = local_30._4_4_;
        }
        local_8._0_1_ = 0xc;
        local_64 = (**(code **)(**(int **)((int)(uint *)local_20 + 0x20) + 0x38))
                             (&local_58,&local_50,local_64 + 0xc);
        if (local_64 < 0) {
          puStack_24 = (uint *)local_20;
          puVar7 = (uint *)(**(code **)(*(int *)((uint *)local_20)[8] + 0x40))();
          local_60 = (int)puVar7 + 1;
          puVar8 = puVar7;
          do {
            uVar2 = *puVar8;
            puVar8 = (uint *)((int)puVar8 + 1);
          } while ((char)uVar2 != '\0');
          FUN_1000c8c0(puStack_24 + 0x19,puVar7,(int)puVar8 - local_60);
        }
        local_8._0_1_ = 0x1b;
        if (piVar9 != (int *)0x0) {
          LOCK();
          iVar5 = piVar9[1] + -1;
          piVar9[1] = iVar5;
          UNLOCK();
          if (iVar5 == 0) {
            (**(code **)*piVar9)();
            LOCK();
            iVar5 = piVar9[2] + -1;
            piVar9[2] = iVar5;
            UNLOCK();
            if (iVar5 == 0) {
              (**(code **)(*piVar9 + 4))();
            }
          }
        }
        local_8._0_1_ = 0x1c;
        if (piVar10 != (int *)0x0) {
          LOCK();
          iVar5 = piVar10[1] + -1;
          piVar10[1] = iVar5;
          UNLOCK();
          if (iVar5 == 0) {
            (**(code **)*piVar10)();
            LOCK();
            iVar5 = piVar10[2] + -1;
            piVar10[2] = iVar5;
            UNLOCK();
            if (iVar5 == 0) {
              (**(code **)(*piVar10 + 4))();
            }
          }
        }
        FUN_10033d90((int *)&local_38);
        local_8 = CONCAT31(local_8._1_3_,0x1d);
        piVar10 = local_20._4_4_;
        if (local_20._4_4_ != (int *)0x0) {
          LOCK();
          iVar5 = local_20._4_4_[1] + -1;
          local_20._4_4_[1] = iVar5;
          UNLOCK();
          if (iVar5 == 0) {
            (**(code **)*local_20._4_4_)();
            LOCK();
            piVar9 = piVar10 + 2;
            iVar5 = *piVar9;
            *piVar9 = *piVar9 + -1;
            UNLOCK();
            if (iVar5 == 1) {
              (**(code **)(*piVar10 + 4))();
            }
          }
        }
        FUN_10038dbb();
        return;
      }
      local_8 = CONCAT31(local_8._1_3_,7);
      iVar5 = __Mtx_unlock((int)p_Var1);
      if (iVar5 != 0) {
        std::_Throw_C_error(iVar5);
      }
      local_8 = CONCAT31(local_8._1_3_,8);
    }
    else {
      FUN_10040330(4,"Can not connect BROM again.");
      local_8 = CONCAT31(local_8._1_3_,4);
      iVar5 = __Mtx_unlock((int)p_Var1);
      if (iVar5 != 0) {
        std::_Throw_C_error(iVar5);
      }
      local_8 = CONCAT31(local_8._1_3_,5);
    }
  }
LAB_1003878d:
  piVar10 = local_20._4_4_;
  if (local_20._4_4_ != (int *)0x0) {
    LOCK();
    iVar5 = local_20._4_4_[1] + -1;
    local_20._4_4_[1] = iVar5;
    UNLOCK();
    if (iVar5 == 0) {
      (**(code **)*local_20._4_4_)();
      LOCK();
      piVar9 = piVar10 + 2;
      iVar5 = *piVar9 + -1;
      *piVar9 = iVar5;
      UNLOCK();
      if (iVar5 == 0) {
        (**(code **)(*piVar10 + 4))();
      }
    }
  }
  FUN_10038dbb();
  return;
}


