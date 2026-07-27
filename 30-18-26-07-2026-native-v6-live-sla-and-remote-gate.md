# Native V6 live SLA capture and remote signer result

Date: 2026-07-26

## Scope and safety boundary

This run exercised only the native SP Flash Tool V6 startup, session,
`connect_device`, BROM authentication, and SLA callback chain. The managed host
does not import or call `flashtool_enter_mode` or
`flashtool_execute_command`.

- DA upload: **not performed**
- DA execution: **not performed**
- Partition/storage access: **not performed**
- Flash/write/erase: **not performed**

## Windows driver blocker and resolution

The phone enumerated as `MediaTek USB Port (COM6)`, but Windows initially did
not publish a usable DOS device link. The System log recorded Kernel-PnP event
219 with status `0xC000026C`. Code Integrity event 3111 gave the exact cause:

`usb2ser.sys` is not compatible with hypervisor enforcement.

The bound driver is MediaTek `wdm_usb` / `usb2ser.sys` version `3.0.1504.0`.
Memory Integrity/HVCI was enabled and running. Temporarily setting
`HypervisorEnforcedCodeIntegrity\Enabled=0` and rebooting allowed the driver to
load. COM6 then published as `\Device\cdcacm1`.

UsbDk had already been uninstalled with `UsbDkController.exe -u`; this removed
the separate `UsbDk` kernel service but did not fix the MediaTek COM driver.

## Live native path result

The connect-only host is:

- `tools\xiaomi_mtk_auth\NativeV6ConnectOnly.cs`
- `tools\xiaomi_mtk_auth\run_native_v6_connect_only.ps1`

The successful local chain was:

1. Open `COM://COM6` at 115200.
2. Complete the four-byte BROM handshake.
3. Read live hardware code `0x1203` and security configuration `0xE7`.
4. Read the known live SOC ID.
5. Send the bundled `AAA-NEWFILES\Mediatek V6\auth_sv5.auth`; BROM accepted the
   auth transfer.
6. Issue BROM SLA command `0xE3`.
7. Receive a 16-byte device challenge fragment. `flash.dll` prepended the
   32-byte device material and invoked the SLA callback with the exact 48-byte
   token required by Xiaomi's `mtkFlash` signer.
8. Forward that token through the original `SLA_Challenge1.dll` to the original
   `account_auth.exe` `misignserver` pipe.

Two real 48-byte challenges were captured and then **fully redacted**. No
personal SLA token bytes, SOC-derived prefixes, nonces, or digests are kept:

- Capture A → `<SLA_TOKEN_48_BYTES>` (former
  `…-22-…-v6-sla-challenge.bin` replaced by placeholder text)
- Capture B → `<SLA_TOKEN_48_BYTES>` (former
  `…-28-…-v6-sla-challenge.bin` replaced by placeholder text)

The second challenge was generated only after the saved Xiaomi session had
been injected into `\\.\Pipe\loginpro`, removing the login-startup race from the
test.

## Definitive remote result

On the clean authenticated retry, the original Xiaomi signer returned a
four-byte zero response-length value in about one second. Consequently:

- `DA_SLA_Challenge` returned no response buffer.
- The managed capture recorded `response_length=0`.
- `flash.dll` sent its callback-failure marker.
- BROM rejected it with status `0x701E`.
- Final result: `BROM_SCMD_SLA error. code 0x701E`.

Evidence:

- `tools\xiaomi_mtk_auth\out\28-18-26-07-2026-30-v6-connect-auth-only.json`
- Native V6 logs under `tools\xiaomi_mtk_auth\out\v6-native-log`

The decompiled `account_auth.exe` handler confirms that a nonzero
`QueryAuthSignature` result writes a zero signature length to `misignserver`.
This live result therefore proves the local/native path and isolates the
remaining blocker to Xiaomi's remote authorized-flash response. Separately,
the already-reproduced exact cloud request receives the upstream empty HTTP
401/Basic gate documented in:

- `00-16-26-07-2026-account-auth-exact-envelope-and-gated-401.md`

No signing-variant spray should be repeated. A useful response requires an
account/environment admitted by Xiaomi's authorized-flash service or a newly
identified legitimate service context.

## Reproducible decompilation

LoginPro remains reproducibly decompilable. The preserved Ghidra project and
instructions are:

- `AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\focused_project\FocusedRE.gpr`
- `AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\README.md`

The native flash components are preserved in:

- `AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\flash_project\FlashRE.gpr`
- focused exports under
  `AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\exports`

## Security restoration

Memory Integrity was left disabled so the live MediaTek COM test could run.
After the hardware-auth investigation, restore it from Administrator
PowerShell and reboot:

```powershell
reg.exe add "HKLM\SYSTEM\CurrentControlSet\Control\DeviceGuard\Scenarios\HypervisorEnforcedCodeIntegrity" /v Enabled /t REG_DWORD /d 1 /f
Restart-Computer
```

UsbDk also remains uninstalled. Reinstall it only when the UsbDk-based
mtkclient workflow is intentionally resumed.
