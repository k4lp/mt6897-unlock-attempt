// PROGRAM: flash.dll
// FUNCTION: FUN_1004b060 @ 1004b060
// DIRECT CALL TARGETS:
//   1004b0ac -> FUN_10040330 @ 10040330
//   1004b0ca -> __security_check_cookie @ 1004e91f
//   1004b10e -> FUN_1000c8c0 @ 1000c8c0
//   1004b120 -> FUN_100358c0 @ 100358c0
//   1004b131 -> FUN_10040330 @ 10040330
//   1004b169 -> FUN_1004ecc3 @ 1004ecc3
//   1004b181 -> FUN_10035860 @ 10035860
//   1004b18a -> FUN_1000ae10 @ 1000ae10
//   1004b1c1 -> FUN_1004ecc3 @ 1004ecc3
//   1004b20d -> basic_string<char,std::char_traits<char>,std::allocator<char>_> @ 1000aed0
//   1004b21b -> FUN_10034d60 @ 10034d60
//   1004b227 -> FUN_100033c0 @ 100033c0
//   1004b235 -> FUN_10029f70 @ 10029f70
//   1004b272 -> FUN_1000af10 @ 1000af10
//   1004b280 -> FUN_10034d60 @ 10034d60
//   1004b2a3 -> FUN_1000c8c0 @ 1000c8c0
//   1004b2d9 -> FUN_10040330 @ 10040330
//   1004b2f7 -> FUN_10040330 @ 10040330
//   1004b306 -> FUN_1000af10 @ 1000af10
//   1004b318 -> FUN_100358c0 @ 100358c0
//   1004b33c -> FUN_1000c8c0 @ 1000c8c0
//   1004b352 -> FUN_1002a050 @ 1002a050
//   1004b35e -> FUN_1000ae10 @ 1000ae10
//   1004b395 -> FUN_1004ecc3 @ 1004ecc3
//   1004b3e8 -> FUN_1004ecc3 @ 1004ecc3
//   1004b3f9 -> FUN_1000af10 @ 1000af10
//   1004b403 -> FUN_10036000 @ 10036000
//   1004b436 -> CreateFileW @ EXTERNAL:00000010
//   1004b444 -> GetLastError @ EXTERNAL:00000011
//   1004b452 -> FUN_10040330 @ 10040330
//   1004b475 -> FUN_10034300 @ 10034300
//   1004b48f -> FUN_10040330 @ 10040330
//   1004b4c9 -> FUN_1004ecc3 @ 1004ecc3
//   1004b511 -> FUN_1004ecc3 @ 1004ecc3
//   1004b52e -> FUN_10029f70 @ 10029f70
//   1004b54c -> ClearCommError @ EXTERNAL:00000022
//   1004b55f -> SetupComm @ EXTERNAL:0000001d
//   1004b58b -> GetCommState @ EXTERNAL:00000021
//   1004b5ca -> SetCommState @ EXTERNAL:00000024
//   1004b5d8 -> GetLastError @ EXTERNAL:00000011
//   1004b5e6 -> FUN_10040330 @ 10040330
//   1004b620 -> FUN_1004ecc3 @ 1004ecc3
//   1004b66e -> thunk_FUN_100916ee @ 1004b849
//   1004b676 -> ClearCommBreak @ EXTERNAL:00000020
//   1004b687 -> EscapeCommFunction @ EXTERNAL:0000001f
//   1004b68e -> EscapeCommFunction @ EXTERNAL:0000001f
//   1004b695 -> PurgeComm @ EXTERNAL:0000001b
//   1004b6d7 -> SetCommTimeouts @ EXTERNAL:00000023
//   1004b6df -> FUN_1004e930 @ 1004e930
//   1004b6fe -> CreateEventW @ EXTERNAL:0000001e
//   1004b70e -> CreateEventW @ EXTERNAL:0000001e
//   1004b71e -> CreateEventW @ EXTERNAL:0000001e
//   1004b72d -> CreateEventW @ EXTERNAL:0000001e
//   1004b73c -> operator= @ 100177e0
//   1004b754 -> FUN_10040330 @ 10040330
//   1004b78e -> FUN_1004ecc3 @ 1004ecc3
//   1004b7d2 -> FUN_1004ecc3 @ 1004ecc3
//   1004b7ef -> FUN_10029f70 @ 10029f70
//   1004b81c -> FUN_1004ecc3 @ 1004ecc3
//   1004b84e -> FUN_100916ee @ 100916ee
//   1004b853 -> FUN_100916ee @ 100916ee
//   1004b858 -> FUN_100916ee @ 100916ee
//   1004b85d -> FUN_100916ee @ 100916ee
//   1004b862 -> FUN_100916ee @ 100916ee


void __thiscall FUN_1004b060(void *this,uint *param_1,char *param_2)

{
  uint uVar1;
  undefined8 uVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  void **ppvVar6;
  LPCWSTR ***ppppWVar7;
  HANDLE pvVar8;
  BOOL BVar9;
  undefined4 *puVar10;
  uint *puVar11;
  void *pvVar12;
  byte *in_stack_fffffef8;
  char *pcVar13;
  uint uStack_f0;
  void *local_dc [4];
  undefined4 local_cc;
  uint local_c8;
  undefined4 local_c4;
  char *local_c0;
  byte local_b9;
  _COMMTIMEOUTS local_b8;
  _DCB local_a4;
  DWORD local_88;
  void *local_84 [3];
  ulonglong local_78;
  uint local_70;
  void *local_6c [4];
  undefined4 local_5c;
  uint local_58;
  LPCWSTR **local_54 [4];
  undefined4 local_44;
  uint local_40;
  undefined8 local_3c;
  undefined4 local_34;
  void *local_30 [4];
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_100cacb0;
  local_10 = ExceptionList;
  uStack_f0 = DAT_1010300c ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_f0;
  ExceptionList = &local_10;
  local_c0 = param_2;
  local_18 = uStack_f0;
  if (*(int *)((int)this + 4) == -1) {
    if (param_1 != (uint *)0x0) {
      local_8 = 0;
      local_20 = 0;
      local_1c = 0xf;
      local_30[0] = (void *)((uint)local_30[0] & 0xffffff00);
      puVar11 = param_1;
      do {
        uVar1 = *puVar11;
        puVar11 = (uint *)((int)puVar11 + 1);
      } while ((char)uVar1 != '\0');
      FUN_1000c8c0(local_30,param_1,(int)puVar11 - ((int)param_1 + 1));
      local_8 = CONCAT31(local_8._1_3_,1);
      iVar3 = FUN_100358c0(local_30,(byte *)"COM://");
      if (iVar3 == 0) {
        piVar4 = (int *)FUN_10035860(local_30,(undefined1 *)local_dc,6,0xffffffff);
        FUN_1000ae10(local_30,piVar4);
        if (0xf < local_c8) {
          pvVar12 = local_dc[0];
          if ((0xfff < local_c8 + 1) &&
             (pvVar12 = *(void **)((int)local_dc[0] + -4),
             0x1f < (uint)((int)local_dc[0] + (-4 - (int)pvVar12)))) {
                    /* WARNING: Subroutine does not return */
            FUN_100916ee();
          }
          FUN_1004ecc3(pvVar12);
        }
        if ((local_c0 != (char *)0x0) && (*local_c0 != '\0')) {
          local_78 = 0;
          local_70 = 0;
          local_8 = CONCAT31(local_8._1_3_,2);
          local_b9 = 0x40;
          std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::
          basic_string<char,std::char_traits<char>,std::allocator<char>_>
                    ((basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
                     &stack0xfffffef8,local_c0);
          FUN_10034d60(&local_78,local_b9,in_stack_fffffef8);
          uVar5 = FUN_100033c0((char *)local_78);
          *(undefined4 *)((int)this + 0xc) = uVar5;
          FUN_10029f70((int *)&local_78);
        }
        local_3c = 0;
        local_34 = 0;
        local_8 = CONCAT31(local_8._1_3_,3);
        local_b9 = 0x40;
        FUN_1000af10(&stack0xfffffef8,(uint *)local_30);
        FUN_10034d60(&local_3c,local_b9,in_stack_fffffef8);
        if (local_30 != (void **)local_3c) {
          ppvVar6 = (void **)local_3c;
          if ((void *)0xf < ((void **)local_3c)[5]) {
            ppvVar6 = *(void **)local_3c;
          }
          FUN_1000c8c0(local_30,(uint *)ppvVar6,(uint)((void **)local_3c)[4]);
        }
        if (1 < (uint)((local_3c._4_4_ - (int)(void **)local_3c) / 0x18)) {
          FUN_10040330(2,"Device friendly name: %s");
        }
        FUN_10040330(2,"Opening device: %s baud rate %d");
        FUN_1000af10(local_6c,(uint *)local_30);
        local_8._0_1_ = 4;
        iVar3 = FUN_100358c0(local_30,&DAT_100e8898);
        if (iVar3 == 0) {
          local_78 = local_78 & 0xffffffff;
          local_70 = 0xf;
          local_84[0] = (void *)((uint)local_84[0] & 0xffffff00);
          FUN_1000c8c0(local_84,(uint *)&DAT_100e8890,4);
          local_8 = CONCAT31(local_8._1_3_,5);
          puVar11 = FUN_1002a050((uint *)local_dc,(uint *)local_84,(uint *)local_30);
          FUN_1000ae10(local_6c,(int *)puVar11);
          if (0xf < local_c8) {
            pvVar12 = local_dc[0];
            if ((0xfff < local_c8 + 1) &&
               (pvVar12 = *(void **)((int)local_dc[0] + -4),
               0x1f < (uint)((int)local_dc[0] + (-4 - (int)pvVar12)))) {
                    /* WARNING: Subroutine does not return */
              FUN_100916ee();
            }
            FUN_1004ecc3(pvVar12);
          }
          local_8._0_1_ = 4;
          local_cc = 0;
          local_c8 = 0xf;
          local_dc[0] = (void *)((uint)local_dc[0] & 0xffffff00);
          if (0xf < local_70) {
            pvVar12 = local_84[0];
            if ((0xfff < local_70 + 1) &&
               (pvVar12 = *(void **)((int)local_84[0] + -4),
               0x1f < (uint)((int)local_84[0] + (-4 - (int)pvVar12)))) {
                    /* WARNING: Subroutine does not return */
              FUN_100916ee();
            }
            FUN_1004ecc3(pvVar12);
          }
        }
        FUN_1000af10(&stack0xfffffef8,(uint *)local_6c);
        FUN_10036000(local_54,0,(LPCSTR)in_stack_fffffef8);
        local_8 = CONCAT31(local_8._1_3_,6);
        for (iVar3 = 0x14; iVar3 != 0; iVar3 = iVar3 + -1) {
          ppppWVar7 = local_54;
          if (7 < local_40) {
            ppppWVar7 = (LPCWSTR ***)local_54[0];
          }
          pvVar8 = CreateFileW((LPCWSTR)ppppWVar7,0xc0000000,0,(LPSECURITY_ATTRIBUTES)0x0,3,
                               0x40000000,(HANDLE)0x0);
          *(HANDLE *)((int)this + 4) = pvVar8;
          if (pvVar8 != (HANDLE)0xffffffff) break;
          GetLastError();
          FUN_10040330(1,"CreateFile error code[0x%x], retry.");
          local_c4 = 0x32;
          local_c0 = (char *)0x0;
          FUN_10034300(&local_c4);
        }
        if (*(HANDLE *)((int)this + 4) == (HANDLE)0xffffffff) {
          FUN_10040330(4,"Create COM File failed.");
          if (7 < local_40) {
            ppppWVar7 = (LPCWSTR ***)local_54[0];
            if ((0xfff < local_40 * 2 + 2) &&
               (ppppWVar7 = (LPCWSTR ***)local_54[0][-1],
               0x1f < (uint)((int)local_54[0] + (-4 - (int)ppppWVar7)))) {
                    /* WARNING: Subroutine does not return */
              FUN_100916ee();
            }
            FUN_1004ecc3(ppppWVar7);
          }
          local_44 = 0;
          local_40 = 7;
          local_54[0] = (LPCWSTR **)((uint)local_54[0] & 0xffff0000);
          if (0xf < local_58) {
            pvVar12 = local_6c[0];
            if ((0xfff < local_58 + 1) &&
               (pvVar12 = *(void **)((int)local_6c[0] + -4),
               0x1f < (uint)((int)local_6c[0] + (-4 - (int)*(void **)((int)local_6c[0] + -4))))) {
                    /* WARNING: Subroutine does not return */
              FUN_100916ee();
            }
LAB_1004b50f:
            local_40 = 7;
            local_44 = 0;
            FUN_1004ecc3(pvVar12);
          }
        }
        else {
          local_88 = 0;
          ClearCommError(*(HANDLE *)((int)this + 4),&local_88,(LPCOMSTAT)0x0);
          SetupComm(*(HANDLE *)((int)this + 4),0x14000,0x14000);
          local_a4.EofChar = '\0';
          local_a4.EvtChar = '\0';
          local_a4.wReserved1 = 0;
          local_a4.DCBlength = 0;
          local_a4.BaudRate = 0;
          local_a4.fDummy2 = 0;
          local_a4.fAbortOnError = 0;
          local_a4.fRtsControl = 0;
          local_a4.fNull = 0;
          local_a4.fErrorChar = 0;
          local_a4.fInX = 0;
          local_a4.fOutX = 0;
          local_a4.fTXContinueOnXoff = 0;
          local_a4.fDsrSensitivity = 0;
          local_a4.fDtrControl = 0;
          local_a4.fOutxDsrFlow = 0;
          local_a4.fOutxCtsFlow = 0;
          local_a4.fParity = 0;
          local_a4.fBinary = 0;
          local_a4.wReserved = 0;
          local_a4.XonLim = 0;
          local_a4.XoffLim = 0;
          local_a4.ByteSize = '\0';
          local_a4.Parity = '\0';
          local_a4.StopBits = '\0';
          local_a4.XonChar = '\0';
          local_a4.XoffChar = '\0';
          local_a4.ErrorChar = '\0';
          GetCommState(*(HANDLE *)((int)this + 4),&local_a4);
          uVar2 = local_a4._16_8_;
          local_a4.BaudRate = *(DWORD *)((int)this + 0xc);
          local_a4.ByteSize = '\b';
          local_a4.Parity = '\0';
          local_a4._8_4_ = local_a4._8_4_ & 0xffff9c91 | 0x1011;
          local_a4._21_3_ = SUB83(uVar2,5);
          local_a4.StopBits = '\0';
          BVar9 = SetCommState(*(HANDLE *)((int)this + 4),&local_a4);
          if (BVar9 != 0) {
            ClearCommBreak(*(HANDLE *)((int)this + 4));
            EscapeCommFunction(*(HANDLE *)((int)this + 4),3);
            EscapeCommFunction(*(HANDLE *)((int)this + 4),5);
            PurgeComm(*(HANDLE *)((int)this + 4),0xf);
            local_b8.ReadIntervalTimeout = 0;
            local_b8.ReadTotalTimeoutMultiplier = 0;
            local_b8.ReadTotalTimeoutConstant = 0;
            local_b8.WriteTotalTimeoutMultiplier = 1;
            local_b8.WriteTotalTimeoutConstant = 60000;
            SetCommTimeouts(*(HANDLE *)((int)this + 4),&local_b8);
            puVar10 = (undefined4 *)FUN_1004e930(0x10);
            *puVar10 = 0;
            puVar10[1] = 0;
            puVar10[2] = 0;
            puVar10[3] = 0;
            *(undefined4 **)((int)this + 8) = puVar10;
            pvVar8 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCWSTR)0x0);
            *(HANDLE *)(*(int *)((int)this + 8) + 8) = pvVar8;
            pvVar8 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,1,0,(LPCWSTR)0x0);
            *(HANDLE *)(*(int *)((int)this + 8) + 0xc) = pvVar8;
            pvVar8 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCWSTR)0x0);
            **(undefined4 **)((int)this + 8) = pvVar8;
            pvVar8 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,1,0,(LPCWSTR)0x0);
            *(HANDLE *)(*(int *)((int)this + 8) + 4) = pvVar8;
            std::basic_string<char,std::char_traits<char>,std::allocator<char>_>::operator=
                      ((basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
                       ((int)this + 0x10),
                       (basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>
                        *)local_30);
            FUN_10040330(2,"Open complete: %s ");
            if (7 < local_40) {
              ppppWVar7 = (LPCWSTR ***)local_54[0];
              if ((0xfff < local_40 * 2 + 2) &&
                 (ppppWVar7 = (LPCWSTR ***)local_54[0][-1],
                 0x1f < (uint)((int)local_54[0] + (-4 - (int)ppppWVar7)))) goto code_r0x1004b849;
              FUN_1004ecc3(ppppWVar7);
            }
            local_44 = 0;
            local_40 = 7;
            local_54[0] = (LPCWSTR **)((uint)local_54[0] & 0xffff0000);
            if (0xf < local_58) {
              pvVar12 = local_6c[0];
              if ((0xfff < local_58 + 1) &&
                 (pvVar12 = *(void **)((int)local_6c[0] + -4),
                 0x1f < (uint)((int)local_6c[0] + (-4 - (int)pvVar12)))) goto code_r0x1004b849;
              FUN_1004ecc3(pvVar12);
            }
            local_5c = 0;
            local_58 = 0xf;
            local_6c[0] = (void *)((uint)local_6c[0] & 0xffffff00);
            FUN_10029f70((int *)&local_3c);
            if (0xf < local_1c) {
              pvVar12 = local_30[0];
              if ((0xfff < local_1c + 1) &&
                 (pvVar12 = *(void **)((int)local_30[0] + -4),
                 0x1f < (uint)((int)local_30[0] + (-4 - (int)pvVar12)))) goto code_r0x1004b849;
              FUN_1004ecc3(pvVar12);
            }
            goto LAB_1004b0b7;
          }
          GetLastError();
          FUN_10040330(4,"SetCommState error code[0x%x]");
          if (7 < local_40) {
            ppppWVar7 = (LPCWSTR ***)local_54[0];
            if ((0xfff < local_40 * 2 + 2) &&
               (ppppWVar7 = (LPCWSTR ***)local_54[0][-1],
               0x1f < (uint)((int)local_54[0] + (-4 - (int)ppppWVar7)))) goto code_r0x1004b849;
            FUN_1004ecc3(ppppWVar7);
          }
          local_44 = 0;
          local_40 = 7;
          local_54[0] = (LPCWSTR **)((uint)local_54[0] & 0xffff0000);
          if (0xf < local_58) {
            pvVar12 = local_6c[0];
            if ((0xfff < local_58 + 1) &&
               (pvVar12 = *(void **)((int)local_6c[0] + -4),
               0x1f < (uint)((int)local_6c[0] + (-4 - (int)pvVar12)))) {
                    /* WARNING: Subroutine does not return */
              thunk_FUN_100916ee();
            }
            goto LAB_1004b50f;
          }
        }
        local_5c = 0;
        local_58 = 0xf;
        local_6c[0] = (void *)((uint)local_6c[0] & 0xffffff00);
        FUN_10029f70((int *)&local_3c);
      }
      else {
        FUN_10040330(2,"%s should start with [COM://]");
      }
      if (0xf < local_1c) {
        pvVar12 = local_30[0];
        if ((0xfff < local_1c + 1) &&
           (pvVar12 = *(void **)((int)local_30[0] + -4),
           0x1f < (uint)((int)local_30[0] + (-4 - (int)pvVar12)))) {
code_r0x1004b849:
                    /* WARNING: Subroutine does not return */
          FUN_100916ee();
        }
        FUN_1004ecc3(pvVar12);
      }
      goto LAB_1004b0b7;
    }
    pcVar13 = "TransportCom::open parameter invalid.";
  }
  else {
    pcVar13 = "Can not open twice.";
  }
  local_14 = (undefined1 *)&uStack_f0;
  FUN_10040330(4,pcVar13);
LAB_1004b0b7:
  ExceptionList = local_10;
  __security_check_cookie(local_18 ^ (uint)&stack0xfffffffc);
  return;
}


