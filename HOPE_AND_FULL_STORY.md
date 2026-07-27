# POCO X6 Pro (duchamp) recovery — full story, file map, and why we still have hope

**Device goal:** Soft-brick after edited **modem** flash → Little Kernel panic → fastboot UI briefly visible but **not USB-detected**. Need stock reflash (modem + OS) via **MediaTek BROM**, not fastboot/adb.

**Codename / SoC:** duchamp / **MT6897** (Dimensity 8300 Ultra), BROM hwcode **`0x1203`**

**Measured IDs (stable across sessions):**
- **ME_ID:** `<ME_ID>`
- **SOC_ID:** `<SOC_ID>`
- **Target config:** `0xe7` → **SBC=True, SLA=True, DAA=True** (fully locked Xiaomi-style)
- **HW Ver / sub:** `0xca00` / `0x8a00`

**Workspace root:** `C:\UnlockPOCOX6Pro\`

**Do not delete this file.** Read with:
- `INSTRUCTIONS_FOR_AI.md` (mandatory agent checklist — never skip steps)
- `INSTRUCTION_2.md` (morning SIM / unlockApi identity path — **current human stuck point**)

---

## 1. Why there is hope (honest status)

| Layer | Status | Proof |
|-------|--------|--------|
| Hardware dead? | **No** | Enters BROM `VID_0E8D`/`PID_0003` every time with Vol Up+Down |
| Fastboot USB recovery? | **No** | LK panic; screen only |
| Free mtkclient flash? | **No** | SLA blocks DA upload |
| Correct DA for this chip? | **Yes** | Duchamp / ENG DA_BR parse as `0x1203` (and force-loader for mislabeled packs) |
| Preloader for DRAM? | **Yes** | `preloader_duchamp.bin` |
| Auth protocol reverse? | **Yes** | Xiaomi unlock/flash HTTP + SLA DLLs documented |
| Python replica of auth flow? | **Yes** | `tools\xiaomi_mtk_auth\` |
| Cloud auth complete? | **Not yet** | Web cookies work; **unlockApi needs SIM identity verify** |
| Stock full ROM images? | **Still missing** | Only DA/preloader/scatter so far |

**Hope = BROM alive + right DA + auth path understood + scripts ready.**  
**Block = Xiaomi `ssecurity` for `sid=unlockApi` after phone/SIM verification + stock images later.**

---

## 2. Chronological story (what we did)

### Phase A — Environment & first BROM contact
1. Workspace README: mtkclient at `C:\mtkclient`, Ghidra at `C:\Ghidra`, findings as `mm-hh-DD-MM-YYYY-*.md`, security layer folders.
2. Installed Python deps for mtkclient (`Cryptodome`, `pyusb`, …).
3. **UsbDk** required on Windows; without it: COM5 phantom + handshake fail.
4. First success: `python mtk.py gettargetconfig` → full chip/security dump.
5. Log: `22-02-26-07-2026-mtkclient-brom-initial-checks.md`

### Phase B — Brick context & security map
1. User brick: edited modem → LK panic; wants stock reflash.
2. Organized random root dumps (Auth flash tool DLLs) into `tools\`.
3. Created `security\{BROM,SLA,DAA,SBC}\{working,not_working}\`.
4. Patched mtkclient so handshake works if USB already open:
   - `C:\mtkclient\mtkclient\Library\Port.py` (`handshake` loop)
   - `C:\mtkclient\mtkclient\Library\DA\mtk_da_handler.py` (`connect` always inits if no `.state`)
5. Stock mtkclient `MTK_DA_V6.bin` had **no** `0x1203` entry → “No valid da loader”.
6. Log: `32-02-26-07-2026-recovery-path-and-security-layers.md`

### Phase C — Preloader + duchamp DA materials
1. User dropped `Preloader_Duchamp\preloader_duchamp.bin`.
2. `AAA-NEWFILES` → **Preloader-Auth-DA-Files-BFT** with real **XIAOMI\duchamp** DAs:
   - `DA_DUCHAMP_OS1.0.12.0.bin` — MTK_DA_v6, **hw 0x1203**
   - ENG pack: `DA_BR.bin` exact **0x1203 / 0xca00 / 0x8a00**
3. Staged to:
   - `tools\duchamp_kit\`
   - `firmware\stock\duchamp_da_materials\`
   - `security\DAA\working\candidates\`
4. Probes: DA send **starts**, then **SLA required / Bad sla challenge** or USB die after generic auth.
5. Generic `auth_sv5.auth` ≠ ME_ID-bound.
6. Log: `50-02-26-07-2026-duchamp-da-auth-probes.md`

### Phase D — “Names lie” / force DA + brute
1. User: MTK doesn’t put reliable chip names in strings → brute/force.
2. Patched `C:\mtkclient\mtkclient\Library\DA\daconfig.py` `setup()`:
   - If no exact dacode match, **force closest entry** in custom loader (mislabeled emerald/etc.).
3. Brute script: `security\DAA\not_working\brute_da_sla.py` + logs.
4. Result: force works for selection; **still SLA wall**.

### Phase E — Mediatek V6 pack reverse (the hope for auth)
1. User dropped full **SP Flash Tool V6 + Xiaomi account_auth** tree:
   - `AAA-NEWFILES\Mediatek V6\`
2. Created `AAA-NEWFILES\Mediatek V6\REVERSE\` with strings, network IOCs, exports, Ghidra imports.
3. **Critical discovery — servers & paths** (see `REVERSE\SERVERS_AND_REQUESTS.md`):
   - Xiaomi passport: `account.xiaomi.com` **`sid=unlockApi`**
   - Flash API hosts: `unlock.update.miui.com`, `unlock.update.intl.miui.com`, eu/in/ru variants
   - APIs: `/api/v2/nonce`, `/api/v2/flash/userStatus`, `/api/v1/flash/applyBind`, **`/api/v1/mtk/flash/ahaFlash`**
   - Local SLA: `SLA_Challenge*.dll` (all **32-bit**)
   - Third-party noise: matauthtool / xiaomiauth (cracked pack extras)
4. Log: `55-03-26-07-2026-mediatek-v6-reverse-servers.md`

### Phase F — Python auth replica
1. Built `tools\xiaomi_mtk_auth\`:
   - `cli_auth_flow.py` — import/status/bind/aha/run
   - `cli_sla_challenge.py` — DLL SLA (needs 32-bit Python)
   - `cli_mtk_auth_session.py` — challenge → local + cloud
   - `lib\passport.py`, `flash_api.py`, `sla_bridge.py`, `crypto_util.py`, `session_store.py`
2. Log: `58-03-26-07-2026-xiaomi-mtk-auth-python.md`

### Phase G — Browser cookies (current stuck point)
1. User pasted **account.xiaomi.com** browser cookies (`userId=<USER_ID>`, `passToken`, web `serviceToken`, …).
2. Scripts saved partial session:
   - `tools\xiaomi_mtk_auth\sessions\passport.json`
   - `tools\xiaomi_mtk_auth\sessions\cookies_browser.txt`
3. Automated exchange for **unlockApi**:
   - `serviceLogin?sid=unlockApi` → **code 0** but returns **`notificationUrl`** → identity `authStart` (phone/SIM verify)
   - `serviceLoginAuth2` with web `passToken` → **`70016 登录验证失败`**
   - Unlock APIs without `ssecurity` → **401**
4. **User cannot finish identity now** — SIM is in another phone until **morning**.
5. **That is the only remaining gate before cloud ahaFlash experiments.**

---

## 3. Explicit file & folder map (do not lose)

### Root (`C:\UnlockPOCOX6Pro\`)
| Path | Purpose |
|------|---------|
| `README.txt` | Original project rules |
| `HOPE_AND_FULL_STORY.md` | **This document** — story + map + hope |
| `INSTRUCTIONS_FOR_AI.md` | **Mandatory AI checklist** — never skip |
| `INSTRUCTION_2.md` | **Morning SIM / unlockApi identity** — human stuck point |
| `WAIT_BROM.ps1` | One-click BROM wait for mtkclient |
| `22-02-26-…-brom-initial-checks.md` | First BROM success |
| `32-02-26-…-recovery-path-and-security-layers.md` | Brick + layer plan |
| `50-02-26-…-duchamp-da-auth-probes.md` | Duchamp DA probes |
| `55-03-26-…-mediatek-v6-reverse-servers.md` | Network RE summary |
| `58-03-26-…-xiaomi-mtk-auth-python.md` | Python auth package notes |
| `04-04-26-…-full-workspace-scan-and-recovery-plan.md` | Earlier scan/plan if present |

### Tools
| Path | Purpose |
|------|---------|
| `tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin` | Primary DA (0x1203) |
| `tools\duchamp_kit\DA_duchamp_OS1.0.8.0.bin` | Alternate DA |
| `tools\duchamp_kit\preloader_duchamp.bin` | Preloader / EMI |
| `tools\Preloader-Auth-DA-Files-BFT\` | Large multi-vendor DA/auth archive (moved from AAA-NEWFILES) |
| `tools\xiaomi_mtk_auth\` | **Python auth flow replica** |
| `tools\xiaomi_mtk_auth\START_HERE.md` | Short human start |
| `tools\xiaomi_mtk_auth\README.md` | Package usage |
| `tools\xiaomi_mtk_auth\cli_auth_flow.py` | Main cloud auth CLI |
| `tools\xiaomi_mtk_auth\cli_sla_challenge.py` | Local SLA DLL |
| `tools\xiaomi_mtk_auth\cli_mtk_auth_session.py` | Challenge → local/cloud |
| `tools\xiaomi_mtk_auth\try_session.py` | Cookie → unlockApi probe |
| `tools\xiaomi_mtk_auth\lib\*.py` | passport, flash_api, sla_bridge, crypto |
| `tools\xiaomi_mtk_auth\sessions\passport.json` | **Current session (partial — no ssecurity)** |
| `tools\xiaomi_mtk_auth\sessions\cookies_browser.txt` | Browser cookie dump used |
| `tools\xiaomi_mtk_auth\out\` | aha/sla outputs when cloud works |
| `tools\xiaomi_mtk_auth\config.json` | Region/client settings |

### Firmware staging
| Path | Purpose |
|------|---------|
| `firmware\stock\duchamp_da_materials\` | Extracted duchamp DA + eng preloader pack |
| `firmware\stock\duchamp_da_materials\eng_preloader\...\DA_BR.bin` | ENG DA exact ver match |
| `firmware\stock\duchamp_da_materials\eng_preloader\...\MT6897_Android_scatter.*` | Partition map only (no full images) |
| `firmware\stock\` | **Put full stock ROM here when available** |

### Security knowledge store
| Path | Purpose |
|------|---------|
| `security\BROM\working\` | BROM handshake notes, preloader copy, mtkclient patches note |
| `security\BROM\not_working\` | Stuck BROM echo mismatch notes |
| `security\SLA\working\candidates\` | Generic auth files tried |
| `security\SLA\not_working\` | printgpt logs, SLA fails |
| `security\DAA\working\candidates\` | Working DA file candidates |
| `security\DAA\not_working\` | brute scripts/logs, DA_SEND fails |
| `security\SBC\not_working\` | No public MT6897 payload |

### AAA-NEWFILES (inbox + V6 pack)
| Path | Purpose |
|------|---------|
| `AAA-NEWFILES\` | Drop zone for new user files |
| `AAA-NEWFILES\Mediatek V6\` | SPFT V6 + Xiaomi auth + SLA DLLs |
| `AAA-NEWFILES\Mediatek V6\SPFlashToolV6.exe` | Flash tool UI |
| `AAA-NEWFILES\Mediatek V6\flash.dll` | Core flashtool API |
| `AAA-NEWFILES\Mediatek V6\SLA_Challenge*.dll` | Local SLA (32-bit) |
| `AAA-NEWFILES\Mediatek V6\mi\LoginPro.exe` | Xiaomi login UI |
| `AAA-NEWFILES\Mediatek V6\mi\account_auth.exe` | **Main RE target for auth HTTP** |
| `AAA-NEWFILES\Mediatek V6\auth_sv5.auth` | Generic auth (not ME-bound) |
| `AAA-NEWFILES\Mediatek V6\downloaded_file\` | **Mislabeled leftover** (MT6789/emerald scatter — ignore names) |
| `AAA-NEWFILES\Mediatek V6\REVERSE\SERVERS_AND_REQUESTS.md` | **Full server/request RE** |
| `AAA-NEWFILES\Mediatek V6\REVERSE\network\` | IOC JSON + deep scrape |
| `AAA-NEWFILES\Mediatek V6\REVERSE\strings\` | Per-PE string dumps |
| `AAA-NEWFILES\Mediatek V6\REVERSE\exports\` | DLL exports |
| `AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\` | Ghidra project/imports/scripts |

### External tools (machine-wide)
| Path | Purpose |
|------|---------|
| `C:\mtkclient\` | mtkclient V2.1.4 (edited) |
| `C:\mtkclient\mtkclient\Library\Port.py` | Handshake patch |
| `C:\mtkclient\mtkclient\Library\DA\mtk_da_handler.py` | Connect/init patch |
| `C:\mtkclient\mtkclient\Library\DA\daconfig.py` | Force DA on label mismatch |
| `C:\mtkclient\mtkclient\Windows\libusb-1.0.dll` | USB bulk |
| `C:\Program Files\UsbDk Runtime Library\` | UsbDk (required on Windows) |
| `C:\Ghidra\` | Reverse engineering |

---

## 4. Security stack (measured, not guessed)

From live BROM `gettargetconfig` / printgpt probes:

1. **BROM USB** — working (UsbDk + libusb path)
2. **SLA** — **blocking** DA send (`0x1D0D` / Bad sla challenge)
3. **DAA** — signed DA required; needs auth or valid SLA path
4. **SBC** — secure boot on; no public kamakiri payload for MT6897 in tree

---

## 5. Auth protocol (decoded — the “hope”)

### Cloud (Xiaomi)
```
Browser/LoginPro login
  → sid=unlockApi (+ identity/authStart if required)  ← STUCK HERE until SIM
  → ssecurity + unlock serviceToken
  → POST unlock.update.*/api/v2/nonce
  → POST …/api/v2/flash/userStatus
  → POST …/api/v1/flash/applyBind → flashToken
  → POST …/api/v1/mtk/flash/ahaFlash  request=<challenge hex>
  → result bytes → use as --auth / SLA material
```

### Local
```
SLA_Challenge*.dll  (32-bit)
  SLA_Challenge / DA_SLA_Challenge / _can_flash / _get_user_info
```

### Signing (replica defaults)
- `User-Agent: XiaomiPCSuite`
- `Content-Type: application/x-www-form-urlencoded`
- HMAC over sorted `joinedStr` (default SHA1, key = b64decode(ssecurity))
- Fields: `clientId`, `pcId`, `clientVersion`, `sign`/`signature`/`clientSign`, …

Implementation: `tools\xiaomi_mtk_auth\lib\crypto_util.py`, `flash_api.py`

---

## 6. Exact “resume tomorrow” commands (after SIM)

See **`INSTRUCTION_2.md`** for the identity/SIM procedure.

After `ssecurity` exists:

```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth
python cli_auth_flow.py import --user-id <USER_ID> --ssecurity PASTE --service-token PASTE --pass-token PASTE
python cli_auth_flow.py status
python cli_auth_flow.py bind

# With phone BROM challenge hex:
python cli_auth_flow.py run --request-hex CHALLENGE_HEX

cd C:\mtkclient
$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH
python mtk.py printgpt `
  --loader C:\UnlockPOCOX6Pro\tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin `
  --preloader C:\UnlockPOCOX6Pro\tools\duchamp_kit\preloader_duchamp.bin `
  --auth C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\out\aha_result.bin `
  --skipwdt
```

BROM entry: power off → hold Vol Up+Vol Down → plug USB.

---

## 7. What NOT to throw away

- Any `mm-hh-DD-MM-YYYY-*.md` findings
- `tools\duchamp_kit\` and `firmware\stock\duchamp_da_materials\`
- `tools\xiaomi_mtk_auth\` (especially `sessions\`)
- `AAA-NEWFILES\Mediatek V6\` and entire `REVERSE\`
- mtkclient patches in `Port.py`, `mtk_da_handler.py`, `daconfig.py`
- `security\**` probe logs

**Do not commit live tokens to git if this folder is ever published.** Session files contain secrets.

---

## 8. Bottom line

We turned a “no idea how to reflash locked MTK Xiaomi” problem into:

1. Confirmed recoverable BROM path  
2. Correct DA + preloader on disk  
3. Full reverse of the online auth endpoints  
4. Working Python scaffolding for the same flow  
5. A **single clear missing key**: complete **`unlockApi` identity with SIM** → obtain **`ssecurity`**

That is real hope. Morning = SIM + `INSTRUCTION_2.md`. AI resume = `INSTRUCTIONS_FOR_AI.md`.
