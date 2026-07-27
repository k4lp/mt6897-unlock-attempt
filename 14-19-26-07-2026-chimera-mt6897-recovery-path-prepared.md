# Chimera MT6897 BROM recovery path prepared

Date: 2026-07-26 19:14 IST

## Result

A commercially licensed but technically relevant recovery path has been
verified from Chimera's own official changelog and prepared locally. No phone
partition has been read, erased, or written.

The remaining manual gate is signing in to the Chimera desktop client with an
active licence. Chimera's Basic licence is listed by its official site at
USD 99.90/year or 999 Chimera credits. Do not spend or start a write operation
without the user's decision.

## Read-only USB result

A high-frequency SetupAPI watcher was built and run:

- `tools\usb_watch\ReadOnlyMtkUsbWatch.cs`
- `tools\usb_watch\ReadOnlyMtkUsbWatch.exe`
- `tools\usb_watch\mtk-usb-readonly.log`

It performs enumeration only: no bind, filter, driver, upload, or protocol
operation.

Normal connection with no requested volume-button sequence produced:

```text
2026-07-26 18:55:39.113 ARRIVE USB\VID_0E8D&PID_0003 ... MediaTek USB Port (COM6)
2026-07-26 18:55:43.784 REMOVE USB\VID_0E8D&PID_0003 ... MediaTek USB Port (COM6)
2026-07-26 18:56:21.122 ARRIVE USB\VID_0E8D&PID_0003 ... MediaTek USB Port (COM6)
```

No preloader PID `2000` or `2001` appeared. This brick currently exposes BROM
PID `0003` only.

## Why Chimera is different from the earlier public paths

Chimera's official download/changelog page records release `41.17.1809` dated
2024-11-06:

```text
World-First MTK SoC Support
Leveraging a new MTK exploit ...
procedures are available from bootrom/preloader mode
Mediatek Dimensity 8350 (MT6897) (Xiaomi POCO X6 Pro)
```

The same official entry states the tested SoCs support:

- Get Info
- Update Firmware
- Advanced Update Firmware
- Restore/Store Backup
- Factory Reset
- Remove FRP
- Repair IMEI
- Unlock/Relock Bootloader
- Root

This is an explicit pre-DA/BROM exploit claim for the exact tested phone, not
the downstream HeapBait route in public mtkclient and not a generic model-list
advertisement.

Official source:

https://chimeratool.com/en/download

## Official client validation and installation

Downloaded only from Chimera's official redirect:

```text
https://data.chimeratool.com/chimerainstallers/ChimeraInstaller.exe
```

Official page metadata:

```text
version: 47.38.1544
release: 2026-07-16
published MD5: 96fcc75dd27895a625da1022cb31b70a
```

Local validation:

```text
installer MD5: 96fcc75dd27895a625da1022cb31b70a
MD5 match: true
installer SHA-256:
6a8b7df69be2bf2ba0bbdbc6c27898800bd362d5707888325b239d6f668938bc
Authenticode: Valid
Signer: Griff Gate Pte. Ltd.
CA: DigiCert Trusted G4 Code Signing RSA4096 SHA384 2021 CA1
```

Installed files also had valid Griff Gate/DigiCert signatures:

- `C:\Program Files (x86)\Chimera\Chimera.exe`
- `C:\Program Files (x86)\Chimera\Drivers\51be9b727f591b18573d40b6fe913a90c5341bfb.exe`

The Chimera desktop client was launched successfully. User account
signup/billing pages were opened by the client. Credentials were not inspected
or recorded.

## Stock firmware prepared and verified

Original archive:

```text
C:\Users\Admin\Downloads\
duchamp_in_global_images_OS3.0.7.0.WNLINXM_20260519.0000.00_16.0_in_6b67e44f8a.tgz
```

Properties:

```text
product: duchamp / POCO X6 Pro
region: India
build: OS3.0.7.0.WNLINXM
Android: 16
archive bytes: 7,994,462,821
published MD5: 6b67e44f8aff9c6f07db3570c80a0f53
local MD5:     6b67e44f8aff9c6f07db3570c80a0f53
match: true
```

Extracted without changing the original archive:

```text
C:\UnlockPOCOX6Pro\firmware\stock\duchamp_OS3.0.7.0_WNLINXM\
duchamp_in_global_images_OS3.0.7.0.WNLINXM_16.0
```

The 59-file, 9,752,652,687-byte extracted set contains the correct:

- `images\MT6897_Android_scatter.xml`
- `images\download_agent\flash.xml`
- `images\download_agent\DA_BR.bin`
- `images\preloader_duchamp.bin`
- `images\modem.img`
- `images\lk.img`
- `images\boot.img`
- `images\super.img`

The public ROM listing corroborating the exact filename and MD5 is:

https://mirom.ezbox.idv.tw/en/phone/duchamp/

## Minimal recovery write plan

The scatter has separate UFS `modem_a` and `modem_b` partitions, each
`0x0C800000` bytes. `modem.img` is 106,856,896 bytes.

- `modem_a` maps `modem.img` and is marked downloadable/update.
- `modem_b` has the same size but is `NONE` in the scatter.
- Xiaomi's included `flash_all.bat` uses `fastboot flash modem_ab modem.img`,
  proving that the same stock image is intended for both slots.

If Chimera opens the device successfully:

1. Run only `Get Info` first to prove the exploit/DA path.
2. Use Advanced Update Firmware/manual partition selection.
3. Write the verified `images\modem.img` to both `modem_a` and `modem_b`.
4. Reboot and test.
5. Only if it still fails, proceed to a broader stock update/full flash.

Do not initially write preloader, efuse, persist, NVRAM/NVDATA, or the full
9.75 GB set. The known fault began with an edited modem; the contained repair
is faster and lower risk.

