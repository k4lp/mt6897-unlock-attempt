# mtkclient BROM initial checks — POCO X6 Pro

**When:** 2026-07-26 ~02:22 local  
**Tool:** mtkclient V2.1.4 at `C:\mtkclient`  
**Command:** `python mtk.py gettargetconfig --debugmode`

## Setup fixes applied

1. Installed missing Python deps: `pyusb`, `pycryptodome`/`pycryptodomex`, `colorama`, `pyserial`
2. Installed **UsbDk 1.0.22** via winget (`daynix.UsbDk`) — required on Windows for bulk USB to MediaTek BROM
3. Put `C:\mtkclient\mtkclient\Windows` (libusb-1.0.dll) on PATH for the session

Without UsbDk, the device appeared as `MediaTek USB Port (COM5)` / `VID_0E8D&PID_0003` but handshake failed:
- USB bulk: `Operation not supported or unimplemented on this platform`
- Serial: `[Errno 22] Invalid argument` opening COM5

## Result: BROM connection OK

| Field | Value |
|--------|--------|
| Mode | **BROM** (not preloader) |
| CPU | **MT6897** (Dimensity 8300 Ultra) |
| HW code | `0x1203` |
| HW version | `0x0` |
| HW subcode | `0x8a00` |
| HW Ver | `0xca00` |
| SW Ver | `0x0` |
| BROM ver | `0x05` |
| Target config | `0xe7` |
| ME_ID | `<ME_ID>` |
| SOC_ID | `<SOC_ID>` |

### Security flags (from target config)

| Flag | Value | Meaning |
|------|-------|---------|
| SBC | **True** | Secure Boot Check on |
| SLA | **True** | Serial Link Auth required |
| DAA | **True** | Download Agent Auth required |
| SWJTAG | True | |
| Root cert required | False | |
| Mem read auth | **True** | |
| Mem write auth | **True** | |
| Cmd 0xC8 blocked | **True** | |
| EPP_PARAM @0x600 | False | |

### Config addresses used by mtkclient (chipdb)

- WDT: `0x1c007000` — **write failed** with `INVALID_ADDRESS (0x1d02)` (chipconfig may need a better WDT for this silicon)
- UART: `0x11002000`
- BROM payload addr: `0x100a00`
- DA payload addr: `0x201000`
- var1: `0xa`
- DA mode in db: XML (`damode=DAmodes.XML`)

## Implications for unlock work

1. Device is **fully locked** Xiaomi-style (SBC + SLA + DAA). Stock DA / free flash path is blocked without auth.
2. mtkclient explicitly reported: **`Auth file is required. Use --auth option.`**
3. Dumping / writing flash via DA will need either:
   - A valid `auth_sv5.auth` (and possibly cert) for this device, or
   - A BROM exploit / patched payload path if one exists for MT6897 (may not; newer Dimensity + new crypto)
4. Chip entry exists in `brom_config.py` for `0x1203` as “Xiaomi 14T / Redmi K70E / Poco X6 Pro 5G (duchamp)” — known platform family.
5. WDT disable error is non-fatal for `gettargetconfig` but may matter for longer sessions / payload staging.

## USB identity when in BROM

- `USB\VID_0E8D&PID_0003` — classic MediaTek BROM
- CDC Communication + CDC Data interfaces, bulk EP 0x81 / 0x01 (512 bytes)

## Recommended next steps

1. Keep UsbDk installed; always run with `libusb-1.0.dll` on PATH (or from `mtkclient\Windows`).
2. Re-enter BROM the same way (power off → hold Vol Up+Down → plug USB) with mtkclient already waiting.
3. Investigate whether any public/private auth, SLA keys, or MT6897 exploit path exists for duchamp.
4. Optionally re-check/fix WDT address in `brom_config.py` for `0x1203` if watchdog kills sessions.
5. Try `printgpt` / DA path only after auth/exploit strategy is clear — expect SLA/DAA failure otherwise.

## Repro command (working)

```powershell
cd C:\mtkclient
$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH
python mtk.py gettargetconfig
```
