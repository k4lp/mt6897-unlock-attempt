// PROGRAM: account_auth.exe
// FUNCTION: FUN_00441700 @ 00441700
// REFERENCED STRINGS:
//   https://account.xiaomi.com/pass/serviceLogin
//   https://account.xiaomi.com/
//   Cookie: passToken=


void __thiscall FUN_00441700(void *this,int *param_1,undefined4 *param_2)

{
  int iVar1;
  char cVar2;
  undefined4 *puVar3;
  undefined8 *puVar4;
  void *pvVar5;
  void **ppvVar6;
  int *piVar7;
  uint uVar8;
  uint in_stack_fffffdc8;
  uint in_stack_fffffde8;
  char *pcVar9;
  int iStack_1e8;
  undefined **local_1e4 [2];
  undefined8 local_1dc;
  undefined **local_1d4 [16];
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_180;
  undefined **local_17c [2];
  undefined4 local_174;
  uint local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined8 local_15c;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 *local_14c;
  undefined ***local_144;
  undefined4 local_140;
  undefined1 local_13c;
  uint local_134;
  int *local_130;
  int local_12c;
  void *local_128 [5];
  uint local_114;
  void *local_110 [4];
  undefined4 local_100;
  uint local_fc;
  void *local_f8 [4];
  undefined4 local_e8;
  uint local_e4;
  int local_e0;
  void *local_dc;
  undefined4 local_cc;
  uint local_c8;
  void *local_c4;
  undefined4 local_b4;
  uint local_b0;
  void *local_ac [4];
  void *local_9c;
  void *local_98;
  void *local_94 [4];
  void *local_84;
  void *local_80;
  int local_7c [2];
  void *local_74 [4];
  undefined4 local_64;
  uint local_60;
  void *local_5c [4];
  undefined4 local_4c;
  uint local_48;
  void *local_44 [3];
  undefined4 *local_38;
  undefined4 *local_34;
  uint local_30;
  void *local_2c [4];
  undefined4 local_1c;
  uint local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004c05bd;
  local_10 = ExceptionList;
  local_14 = DAT_004f6920 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_12c = 0;
  if ((int *)((int)this + 0x118) != param_1) {
    FUN_00402860((int *)((int)this + 0x118),param_1,0,0xffffffff);
  }
  local_98 = (void *)0xf;
  local_9c = (void *)0x0;
  local_ac[0] = (void *)((uint)local_ac[0] & 0xffffff00);
  local_80 = (void *)0xf;
  local_84 = (void *)0x0;
  local_94[0] = (void *)((uint)local_94[0] & 0xffffff00);
  local_8 = 1;
  local_7c[0] = 0;
  local_7c[1] = 0;
  local_7c[0] = FUN_0040b6e0();
  local_60 = 0xf;
  local_64 = 0;
  local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
  pcVar9 = "&_json=true&passive=true&hidden=false";
  local_8._0_1_ = 3;
  local_8._1_3_ = 0;
  puVar3 = (undefined4 *)(in_stack_fffffde8 & 0xffffff00);
  FUN_00402860(&stack0xfffffde8,(int *)local_74,0,0xffffffff);
  puVar3 = (undefined4 *)FUN_0044c240(local_128,puVar3);
  local_8._0_1_ = 4;
  local_48 = 0xf;
  local_4c = 0;
  local_5c[0] = (void *)((uint)local_5c[0] & 0xffffff00);
  FUN_00402b40(local_5c,(int *)"?sid=",5);
  local_8._0_1_ = 5;
  local_30 = 0xf;
  local_34 = (undefined4 *)0x0;
  local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
  FUN_00402b40(local_44,(int *)"https://account.xiaomi.com/pass/serviceLogin",0x2c);
  local_8._0_1_ = 6;
  puVar4 = FUN_00417e30(local_2c,(undefined8 *)local_44,local_5c);
  local_8._0_1_ = 7;
  pvVar5 = FUN_00417e30(local_110,puVar4,puVar3);
  local_8 = CONCAT31(local_8._1_3_,8);
  ppvVar6 = FUN_00417de0(local_f8,pvVar5,(int *)pcVar9);
  if (local_ac != ppvVar6) {
    if ((void *)0xf < local_98) {
      FID_conflict__free(local_ac[0]);
    }
    local_98 = (void *)0xf;
    local_9c = (void *)0x0;
    local_ac[0] = (void *)((uint)local_ac[0] & 0xffffff00);
    if (ppvVar6[5] < (void *)0x10) {
      if ((int)ppvVar6[4] + 1U != 0) {
        FUN_004955a0((undefined8 *)local_ac,(undefined8 *)ppvVar6,(int)ppvVar6[4] + 1U);
      }
    }
    else {
      local_ac[0] = *ppvVar6;
      *ppvVar6 = (void *)0x0;
    }
    local_9c = ppvVar6[4];
    local_98 = ppvVar6[5];
    ppvVar6[5] = (void *)0xf;
    ppvVar6[4] = (void *)0x0;
    *(undefined1 *)ppvVar6 = 0;
  }
  if (0xf < local_e4) {
    FID_conflict__free(local_f8[0]);
  }
  local_e4 = 0xf;
  local_e8 = 0;
  local_f8[0] = (void *)((uint)local_f8[0] & 0xffffff00);
  if (0xf < local_fc) {
    FID_conflict__free(local_110[0]);
  }
  local_fc = 0xf;
  local_100 = 0;
  local_110[0] = (void *)((uint)local_110[0] & 0xffffff00);
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  if (0xf < local_30) {
    FID_conflict__free(local_44[0]);
  }
  local_30 = 0xf;
  local_34 = (undefined4 *)0x0;
  local_44[0] = (void *)((uint)local_44[0] & 0xffffff00);
  if (0xf < local_48) {
    FID_conflict__free(local_5c[0]);
  }
  local_48 = 0xf;
  local_4c = 0;
  local_5c[0] = (void *)((uint)local_5c[0] & 0xffffff00);
  if (0xf < local_114) {
    FID_conflict__free(local_128[0]);
  }
  local_1e4[0] = &PTR_004deb30;
  local_1d4[0] = &PTR_004deb20;
  local_8 = CONCAT31(local_8._1_3_,9);
  local_12c = 1;
  local_17c[0] = std::basic_istream<char,std::char_traits<char>_>::vftable;
  local_180 = 0x50;
  local_1dc = 0;
  local_14c = (undefined4 *)0x0;
  local_174 = 0;
  local_16c = 0;
  local_168 = 0x201;
  local_164 = 6;
  local_160 = 0;
  local_15c = 0;
  local_154 = 0;
  local_150 = 0;
  FUN_00415870(local_17c,0,'\0');
  puVar3 = (undefined4 *)FUN_00495d96(4);
  if (puVar3 == (undefined4 *)0x0) {
    puVar3 = (undefined4 *)0x0;
  }
  else {
    piVar7 = FUN_00494e3a('\x01');
    *puVar3 = piVar7;
  }
  local_144 = local_1d4 + 2;
  local_140 = 0;
  local_14c = puVar3;
  piVar7 = FUN_00418e50(local_17c,&local_130);
  local_8 = 0xc;
  piVar7 = FUN_0041a580(piVar7);
  local_8 = CONCAT31(local_8._1_3_,0xb);
  if (local_130 != (int *)0x0) {
    puVar3 = (undefined4 *)(**(code **)(*local_130 + 8))();
    if (puVar3 != (undefined4 *)0x0) {
      (**(code **)*puVar3)();
    }
  }
  local_13c = (**(code **)(*piVar7 + 0x20))();
  if (local_144 == (undefined ***)0x0) {
    FUN_00415870(local_17c,local_170 | 4,'\0');
  }
  *(undefined ***)((int)local_1d4 + (int)local_1d4[0][1]) =
       std::basic_ostream<char,std::char_traits<char>_>::vftable;
  *(undefined **)((int)local_1d4 + (int)(local_1d4[0][1] + -4)) = local_1d4[0][1] + -8;
  *(undefined ***)((int)local_1e4 + (int)local_1e4[0][1]) =
       std::basic_iostream<char,std::char_traits<char>_>::vftable;
  *(undefined **)((int)&iStack_1e8 + (int)local_1e4[0][1]) = local_1e4[0][1] + -0x20;
  local_8 = 0xf;
  *(undefined ***)((int)local_1e4 + (int)local_1e4[0][1]) =
       std::basic_stringstream<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  *(undefined **)((int)&iStack_1e8 + (int)local_1e4[0][1]) = local_1e4[0][1] + -0x68;
  FUN_0041b2c0(local_1d4 + 2);
  local_1d4[2] = std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  local_194 = 0;
  local_190 = 0;
  local_8._0_1_ = 0x11;
  pvVar5 = (void *)FUN_00445ae0(this,(undefined1 *)local_128);
  local_8._0_1_ = 0x12;
  pvVar5 = FUN_004371e0(local_5c,(int *)"; userId=",pvVar5);
  local_8._0_1_ = 0x13;
  pvVar5 = FUN_00417de0(local_f8,pvVar5,(int *)"; deviceId=");
  local_8._0_1_ = 0x14;
  pvVar5 = FUN_00446840(local_110,pvVar5,(undefined4 *)((int)this + 0x130));
  local_8._0_1_ = 0x15;
  puVar3 = FUN_00417de0(local_2c,pvVar5,(int *)&DAT_004de668);
  local_8 = CONCAT31(local_8._1_3_,0x16);
  piVar7 = FUN_00417720((int *)local_1d4,"Cookie: passToken=");
  piVar7 = FUN_0041eee0(piVar7,param_2);
  FUN_0041eee0(piVar7,puVar3);
  if (0xf < local_18) {
    FID_conflict__free(local_2c[0]);
  }
  local_18 = 0xf;
  local_1c = 0;
  local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
  if (0xf < local_fc) {
    FID_conflict__free(local_110[0]);
  }
  local_fc = 0xf;
  local_100 = 0;
  local_110[0] = (void *)((uint)local_110[0] & 0xffffff00);
  if (0xf < local_e4) {
    FID_conflict__free(local_f8[0]);
  }
  local_e4 = 0xf;
  local_e8 = 0;
  local_f8[0] = (void *)((uint)local_f8[0] & 0xffffff00);
  if (0xf < local_48) {
    FID_conflict__free(local_5c[0]);
  }
  local_8 = CONCAT31(local_8._1_3_,0x11);
  local_48 = 0xf;
  local_4c = 0;
  local_5c[0] = (void *)((uint)local_5c[0] & 0xffffff00);
  if (0xf < local_114) {
    FID_conflict__free(local_128[0]);
  }
  ppvVar6 = FUN_00446200(local_1e4,local_128);
  if (local_94 != ppvVar6) {
    if ((void *)0xf < local_80) {
      FID_conflict__free(local_94[0]);
    }
    local_80 = (void *)0xf;
    local_84 = (void *)0x0;
    local_94[0] = (void *)((uint)local_94[0] & 0xffffff00);
    if (ppvVar6[5] < (void *)0x10) {
      if ((int)ppvVar6[4] + 1U != 0) {
        FUN_004955a0((undefined8 *)local_94,(undefined8 *)ppvVar6,(int)ppvVar6[4] + 1U);
      }
    }
    else {
      local_94[0] = *ppvVar6;
      *ppvVar6 = (void *)0x0;
    }
    local_84 = ppvVar6[4];
    local_80 = ppvVar6[5];
    ppvVar6[5] = (void *)0xf;
    ppvVar6[4] = (void *)0x0;
    *(undefined1 *)ppvVar6 = 0;
  }
  if (0xf < local_114) {
    FID_conflict__free(local_128[0]);
  }
  local_e0 = 0;
  local_c8 = 0xf;
  local_cc = 0;
  local_dc = (void *)((uint)local_dc & 0xffffff00);
  local_b0 = 0xf;
  local_b4 = 0;
  local_c4 = (void *)((uint)local_c4 & 0xffffff00);
  local_130 = (int *)&stack0xfffffdc8;
  local_8._0_1_ = 0x17;
  in_stack_fffffdc8 = in_stack_fffffdc8 & 0xffffff00;
  FUN_00402860(&stack0xfffffdc8,(int *)local_ac,0,0xffffffff);
  local_8._0_1_ = 0x18;
  FUN_00402860(&stack0xfffffde0,(int *)local_94,0,0xffffffff);
  local_8._0_1_ = 0x19;
  FUN_0040b940(&stack0xfffffdf8,local_7c);
  local_8 = CONCAT31(local_8._1_3_,0x17);
  local_134 = 10000000;
  local_130 = (int *)0x0;
  cVar2 = FUN_0043ea80(&local_134,(int)&local_e0,in_stack_fffffdc8);
  if (cVar2 == '\0') {
    local_12c = 0x3ec;
    if (0xf < local_b0) {
      FID_conflict__free(local_c4);
    }
    local_b0 = 0xf;
    local_b4 = 0;
    local_c4 = (void *)((uint)local_c4 & 0xffffff00);
    if (0xf < local_c8) {
      FID_conflict__free(local_dc);
    }
    local_c8 = 0xf;
    local_cc = 0;
    local_dc = (void *)((uint)local_dc & 0xffffff00);
    local_8 = CONCAT31(local_8._1_3_,3);
    FUN_00446150((int)local_17c);
    local_17c[0] = std::ios_base::vftable;
    std::ios_base::_Ios_base_dtor((ios_base *)local_17c);
    if (0xf < local_60) {
      FID_conflict__free(local_74[0]);
    }
    FUN_0043ef20(local_ac);
  }
  else {
    local_12c = FUN_00440790(&local_e0,this);
    if (0xf < local_b0) {
      FID_conflict__free(local_c4);
    }
    local_b0 = 0xf;
    local_b4 = 0;
    local_c4 = (void *)((uint)local_c4 & 0xffffff00);
    if (0xf < local_c8) {
      FID_conflict__free(local_dc);
    }
    local_c8 = 0xf;
    local_cc = 0;
    local_dc = (void *)((uint)local_dc & 0xffffff00);
    local_8 = CONCAT31(local_8._1_3_,3);
    FUN_00446150((int)local_17c);
    local_17c[0] = std::ios_base::vftable;
    std::ios_base::_Ios_base_dtor((ios_base *)local_17c);
    if (0xf < local_60) {
      FID_conflict__free(local_74[0]);
    }
    local_8 = 0xffffffff;
    FUN_0043ef20(local_ac);
    if (local_12c == 0) {
      piVar7 = FUN_00427db0((int *)&local_134);
      iVar1 = piVar7[1];
      *(int *)((int)this + 0x1a0) = *piVar7;
      *(int *)((int)this + 0x1a4) = iVar1;
      local_38 = (undefined4 *)0x0;
      local_34 = (undefined4 *)0x0;
      local_30 = 0;
      local_8 = 0x1a;
      uVar8 = 0;
      if (*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2 != 0) {
        do {
          local_60 = 0xf;
          local_64 = 0;
          local_74[0] = (void *)((uint)local_74[0] & 0xffffff00);
          FUN_00402b40(local_74,(int *)"https://account.xiaomi.com/",0x1b);
          local_8._0_1_ = 0x1b;
          if ((uint)(*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2) <= uVar8) {
                    /* WARNING: Subroutine does not return */
            FUN_00494c5c("invalid vector<T> subscript");
          }
          piVar7 = *(int **)(*(int *)((int)this + 400) + uVar8 * 4);
          FUN_00445a60(this,(undefined1 *)local_2c);
          local_8 = CONCAT31(local_8._1_3_,0x1c);
          (**(code **)(*piVar7 + 4))();
          if (0xf < local_18) {
            FID_conflict__free(local_2c[0]);
          }
          local_8 = CONCAT31(local_8._1_3_,0x1a);
          local_18 = 0xf;
          local_1c = 0;
          local_2c[0] = (void *)((uint)local_2c[0] & 0xffffff00);
          if (0xf < local_60) {
            FID_conflict__free(local_74[0]);
          }
          uVar8 = uVar8 + 1;
        } while (uVar8 < (uint)(*(int *)((int)this + 0x194) - *(int *)((int)this + 400) >> 2));
        if (local_38 != (undefined4 *)0x0) {
          FUN_0040ade0(local_38,local_34);
          FID_conflict__free(local_38);
        }
      }
    }
  }
  ExceptionList = local_10;
  FUN_0049558e(local_14 ^ (uint)&stack0xfffffffc);
  return;
}


