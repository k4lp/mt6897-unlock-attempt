# Recovery path + security layers (after re-reading README)

**When:** 2026-07-26 ~02:32 local  
**Goal (from README):** phone is soft-bricked after a modified modem flash (LK panics; fastboot UI shows ~5–8s but not USB-detected). Want to reflash stock modem + full OS.

## README rules applied

| Rule | Action taken |
|------|----------------|
| Findings in `mm-hh-DD-MM-YYYY-….md` | This file + prior BROM check file |
| Layer folders with working / not_working | `security\{BROM,SLA,DAA,SBC}\{working,not_working}` |
| Random root dumps organized | Auth flash tool files moved under `tools\` |
| Edit mtkclient as needed | Local patches (see below) |

## Project layout now

```
C:\UnlockPOCOX6Pro\
  README.txt
  22-02-26-07-2026-mtkclient-brom-initial-checks.md
  32-02-26-07-2026-recovery-path-and-security-layers.md   (this file)
  firmware\
    stock\          <-- PUT STOCK ROM HERE (currently EMPTY)
    dumps\
  security\
    BROM\working\   <-- handshake + gettargetconfig OK
    BROM\not_working\
    SLA\not_working\  <-- printgpt / DA blocked
    DAA\not_working\
    SBC\not_working\
  tools\
    Auth_Flash_Tool_Needrom\   (Tool.vmp.exe + MetaCore + deps, pass was 123)
    AuthFlashTool.exe          (user-dropped AuthFlashTool, VMProtect-ish)
```

## What we know about the brick

1. Edited modem was flashed → **Little Kernel panic**.
2. Fastboot **screen** appears briefly, **USB fastboot not enumerated** (not useful for `fastboot flash`).
3. Device **still enters BROM** (`VID_0E8D` / `PID_0003`) — recovery must be via BROM + DA (or auth tool), not fastboot/adb.

## Security stack (measured)

| Layer | Status | Evidence |
|-------|--------|----------|
| **BROM USB + handshake** | **WORKING** (with UsbDk) | `gettargetconfig` full success |
| **SLA** | **BLOCKING** | target_config bit set; mtkclient: “Auth file is required” |
| **DAA** | **BLOCKING** | same; DA load will demand signed DA |
| **SBC** | **ON** | secure boot; no public `mt6897_payload.bin` in mtkclient (commented) |

Chip identity:

- **MT6897** Dimensity 8300 Ultra (`hwcode 0x1203`) — duchamp family  
- ME_ID `<ME_ID>`  
- SOC_ID `<SOC_ID>`

## Tools inventory

### Working for BROM access

- `C:\mtkclient` + **UsbDk 1.0.22** + `libusb-1.0.dll` from `mtkclient\Windows`
- Session PATH prefix:
  ```
  C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library
  ```

### Auth / commercial flash tools (not verified working yet)

| Path | Notes |
|------|--------|
| `tools\Auth_Flash_Tool_Needrom\` | Needrom pack; `Tool.vmp.exe` + `MetaCore.dll` (SLA challenge / META API strings) |
| `tools\AuthFlashTool.exe` | Separate AuthFlashTool binary dropped in root |
| No `.auth` / cert files found on disk | |

`MetaCore.dll` strings show SLA challenge APIs (`SLA_Challenge.dll`, `META_VerifySla_r`, modem download META ops). These tools expect **online / paid auth**, not offline free DA.

### Stock ROM

- **`firmware\stock` is empty.**
- Incomplete download seen earlier: `Downloads\Unconfirmed *.crdownload` (not a usable ROM).
- Needrom shortcut only points at `http://www.needrom.com/`.
- Xiaomi **Software Fix** on this PC only has a **Motorola** rescue log — not POCO X6 Pro.

**Blocker for reflash:** we need a real **duchamp / POCO X6 Pro** stock package (fastboot images or scatter + imgs) under `firmware\stock\`.

## mtkclient local patches (BROM working)

1. `Port.handshake` — handshake even if USB already open (device stayed in BROM).  
2. `mtk_da_handler.connect` — call `preloader.init` when USB is open but no `.state`.

Details: `security\BROM\working\mtkclient_patches.md`

## Probes run this session

| Probe | Result | Folder |
|-------|--------|--------|
| `gettargetconfig` | **OK** — full target config | `security\BROM\working` |
| `printgpt` (DA path) | Failed: already-open BROM without init; then after patch, **echo mismatch** (stuck BROM) | `security\SLA\not_working` |
| Auth tool offline reverse | No embedded free auth; SLA_Challenge / password UI expected | `tools\` |

### Stuck BROM note

After a successful `gettargetconfig`, the device can remain as `0e8d:0003` but stop responding to `0xA0→0x5F` handshake (echoes `0xA0`).  

**Fix:** full power-cycle, re-enter BROM **after** mtkclient is already waiting:

```
power off → hold Vol+ and Vol- → plug USB
```

## Recovery plan (stock reflash)

### Path A — preferred if auth available

1. Place stock ROM in `firmware\stock\` (official / matching region).  
2. Obtain valid **auth_sv5.auth** (+ cert if required) for this ME_ID / model, **or** use a working paid Auth Flash tool that can sign DA for MT6897.  
3. Fresh BROM entry, then either:
   - `python mtk.py --auth <file.auth> printgpt` then flash partitions, or  
   - AuthFlashTool / Needrom tool with scatter from stock pack.  
4. Minimum recovery write set if full ROM is huge:  
   `md1img` / modem-related, `lk` / `lk2`, `boot` / `init_boot`, `vendor_boot`, `dtbo`, possibly `preloader` / `logo` — exact names from GPT once DA works.  
5. Prefer **full stock reflash** over modem-only if LK and other images may be inconsistent.

### Path B — exploit / payload (unlikely short-term)

- mtkclient has **no** ready kamakiri payload for MT6897 (`loader` commented in `brom_config.py`).  
- New crypto / SLA+DAA on this gen — public free unlock is rare.  
- Ghidra is available at `C:\Ghidra` for DA/preloader RE if we dump binaries later.

### Path C — service / authorized flash

- Xiaomi service auth flash for locked devices when self-auth is unavailable.

## Immediate next actions (ordered)

1. **User:** drop complete stock ROM into `firmware\stock\` (or finish Needrom download).  
2. **User:** re-enter BROM cleanly (unplug, power off 10s, wait for mtkclient, then button combo + plug).  
3. **Us:** retry `printgpt` / DA load to capture the **exact** SLA/DAA error with a live handshake (log into `security\SLA\not_working`).  
4. **Us:** if user has `.auth` or AuthFlashTool credentials, wire them into mtkclient `--auth` or document the tool’s success under `security\SLA\working`.  
5. Only after DA reads GPT: flash modem + LK (+ rest of stock) from `firmware\stock`.

## Commands that work today

```powershell
cd C:\mtkclient
$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH
# Start this FIRST, then put phone in BROM:
python mtk.py gettargetconfig
# After auth file exists:
# python mtk.py --auth C:\path\to\auth_sv5.auth printgpt
```

## Bottom line

- **BROM is reachable** → hardware not dead.  
- **Fastboot USB is not** → matches LK panic story.  
- **Reflash is blocked by SLA+DAA** until auth tool/auth file works, **and** by **missing stock ROM** on disk.  
- Free mtkclient DA flash for this chip is not available with current materials.
