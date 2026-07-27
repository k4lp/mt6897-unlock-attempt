# Free flasher boundary and fastboot catch

Date: 2026-07-26 19:41 IST

## Direct answer

The local project already contains every ordinary component of a free MT6897
flasher:

- verified BROM handshake and exact hardware code `0x1203`;
- the correct stock MT6897 DA and preloader;
- a verified India `duchamp` stock ROM;
- exact modem partition mapping;
- Xiaomi passport/STS session handling;
- reconstructed Xiaomi authorized-flash request signing;
- live 48-byte SLA challenge capture (bytes redacted as `<SLA_TOKEN_48_BYTES>`);
- an interface that can forward a returned SLA response to the same BROM
  session.

The missing component is not another USB write routine. BROM returns SLA status
`0x1D0D` before accepting the first DA byte. Xiaomi's `/api/v2/nonce`
authorized-flash endpoint rejects the ordinary consumer account with an
upstream HTTP 401 before application JSON. Public source searches found no
working MT6897 BootROM exploit, payload, or proof of concept. The exact-device
entry claim remains proprietary to commercial servicing tools.

## Contained fastboot route prepared

The stock package itself uses:

```text
fastboot flash modem_ab images\modem.img
```

A guarded reusable wrapper was added:

```text
tools\fastboot_recovery\FlashStockModemWhenFastbootAppears.ps1
```

It:

- validates the image length as `106856896`;
- validates SHA-256
  `A40AC5D609F390483B3C9CEF658AB16EE829F599BCE6B09F94FB4DAA99615CC4`;
- defaults to verification-only;
- requires `-ArmFlash` before issuing a device command;
- targets only `modem_ab`;
- records the fastboot terminal output;
- never enumerates, binds, or communicates with MediaTek COM6.

The script's verification-only run exited successfully.

Windows already has an installed signed Android bootloader driver whose INF
explicitly contains `USB\VID_18D1&PID_D00D`. A current official Google USB
driver was also downloaded and signature-checked, but was not installed or
bound because its current INF does not contain that older Xiaomi identifier.

## Live result

An exact stock command was armed before the phone was connected:

```text
C:\platform-tools\fastboot.exe flash modem_ab <verified modem.img>
```

It remained at:

```text
< waiting for any device >
```

The phone enumerated only as:

```text
MediaTek USB Port (COM6)
USB\VID_0E8D&PID_0003
Status: OK
```

No fastboot VID/PID appeared, no USB error was present, and no partition was
written. This proves the remaining fastboot problem is that LK never exposes
its USB fastboot interface, not command timing or a missing staged D00D driver.

## Honest remaining routes

1. Keep the fastboot catch armed for any transient LK/fastboot enumeration.
2. Obtain one admitted MT6897 SLA response or a legitimate servicing session,
   then reuse the existing local DA/flasher and restore only `modem_a` and
   `modem_b`.
3. Use an authorized service centre or a repair shop that already owns a
   supported commercial licence; this avoids purchasing a yearly licence for
   one device.
4. Direct UFS ISP/JTAG repair is physically possible but requires opening the
   phone, board-level access, and dedicated hardware.

Creating another wrapper cannot remove a cryptographic gate enforced before
host code reaches the flash device. Reproducing a proprietary paid exploit or
bypassing its licence was not attempted.
