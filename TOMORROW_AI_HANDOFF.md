# TOMORROW — AI HANDOFF (READ THIS FIRST — ENTIRE FILE)

**If you are an AI starting a new session on this machine: this is the single source of truth for “what do we do next.”**  
You do **not** have the prior chat. Do **not** improvise a new recovery theory. Do **not** start from zero.

| Priority | File |
|----------|------|
| **1 — YOU ARE HERE** | `C:\UnlockPOCOX6Pro\TOMORROW_AI_HANDOFF.md` (this file) |
| 2 | `C:\UnlockPOCOX6Pro\INSTRUCTIONS_FOR_AI.md` |
| 3 | `C:\UnlockPOCOX6Pro\INSTRUCTION_2.md` (human SIM / identity steps) |
| 4 | `C:\UnlockPOCOX6Pro\HOPE_AND_FULL_STORY.md` (history + file map) |
| 5 | `C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\REVERSE\SERVERS_AND_REQUESTS.md` |

Workspace root: **`C:\UnlockPOCOX6Pro\`**

---

# PART A — SITUATION (GENERAL CONTEXT EVERY AI NEEDS)

## A1. What the user is trying to do

- Device: **Xiaomi POCO X6 Pro 5G**, codename **duchamp**
- SoC: **MediaTek MT6897** (Dimensity 8300 Ultra)
- Problem: User flashed a **slightly edited modem** partition. Device now **soft-bricked**:
  - Little Kernel (LK) panics
  - Fastboot **screen** may show ~5–8 seconds
  - Fastboot is **NOT detected over USB** (cannot use normal `fastboot flash`)
- Goal: **Reflash stock modem + as much of the OS as needed** (ideally full stock) to recover the phone
- Only hardware entry that works for tools: **BROM** via **Volume Up + Volume Down** while plugging USB (phone power off first)

## A2. What we already proved on this PC

1. **Phone is not dead.** It enters MediaTek **BROM** (`USB VID 0E8D PID 0003`).
2. **mtkclient can talk BROM** if Windows has **UsbDk** and libusb on PATH.
3. Live security flags from BROM:
   - **SBC = on**, **SLA = on**, **DAA = on**
   - Free “just send DA and write modem” with stock mtkclient **does not work**
4. We have the **correct Download Agent (DA)** files for this chip (`hwcode 0x1203`), plus **preloader**.
5. DA upload **starts**, then dies on **SLA** (“SLA required” / “Bad sla challenge”) unless real Xiaomi auth is used.
6. We reverse-engineered the **Xiaomi authorized-flash / unlock-tool HTTP API** from the Mediatek V6 pack.
7. We built **Python scripts** that replicate that auth flow.
8. User provided **browser cookies** for Xiaomi account **userId `<USER_ID>`**.
9. Those cookies are **web login only**. They are **not enough** for flash auth.
10. To finish flash auth we need **`ssecurity` from `sid=unlockApi`**, which requires **SMS/identity verification with the account SIM**.
11. User **cannot do SIM verification until morning** (SIM is in another phone).
12. **Tomorrow’s job starts at finishing unlockApi identity, then continuing the automated pipeline — not at rediscovering BROM.**

## A3. Device identity (stable — do not “rediscover” unless live read differs)

| Field | Value |
|-------|--------|
| Product | POCO X6 Pro 5G / **duchamp** |
| SoC | **MT6897** |
| BROM hwcode | **0x1203** |
| HW version / subcode | **0xca00** / **0x8a00** |
| ME_ID | `<ME_ID>` |
| SOC_ID | `<SOC_ID>` |
| Target config | `0xe7` (SBC+SLA+DAA) |
| Xiaomi account userId (in use) | `<USER_ID>` |

## A4. Mental model of the recovery stack

```
[ PHYSICAL ]
  Power OFF → hold VOL+ and VOL- → plug USB → BROM (not fastboot)

[ TOOLING ]
  UsbDk + libusb → mtkclient (C:\mtkclient) talks BROM protocol

[ DOWNLOAD AGENT ]
  DA binary (duchamp kit) + preloader_duchamp.bin for DRAM
  Stock mtkclient DA pack lacked 0x1203; we use Xiaomi duchamp DA files

[ SECURITY WALL ]
  SLA (and DAA): device will not accept unsigned/unauthed DA session
  Generic auth_sv5.auth on disk is NOT bound to this ME_ID

[ AUTH WALL — WHERE WE ARE ]
  Xiaomi online authorized flash:
    login sid=unlockApi → ssecurity
    → nonce → userStatus → applyBind → flashToken
    → ahaFlash(request=challenge) → auth/signature bytes
    → feed mtkclient --auth OR local SLA DLL

[ CURRENT BLOCK ]
  unlockApi requires identity verification with SIM (SMS).
  User delayed until morning. Web cookies alone → no ssecurity.
```

## A5. What “hope” means (do not oversell, do not undersell)

**Hope is real because:**
- BROM works
- Correct DA + preloader on disk
- Auth protocol + Python client exist
- Account login exists; only SIM identity left for unlockApi

**Hope is not finished because:**
- No `ssecurity` yet
- No successful GPT/printgpt through DA yet
- Full stock ROM images may still need to be placed under `firmware\stock\` before full reflash

---

# PART B — WHAT TOMORROW IS (AND IS NOT)

## B1. Tomorrow IS

1. Help user complete **unlockApi identity** with SIM (see `INSTRUCTION_2.md`).
2. Import **`ssecurity`** into `tools\xiaomi_mtk_auth\sessions\passport.json`.
3. Run **status + bind** against Xiaomi unlock/flash API.
4. Put phone in **BROM**, run mtkclient with **duchamp DA + preloader**.
5. If SLA challenge appears, run **ahaFlash / SLA scripts** with that challenge.
6. Retry **printgpt** with resulting auth blob.
7. Write a new findings file `mm-hh-DD-MM-YYYY-….md`.
8. Only if DA is open: plan/flash stock modem (and more) — **confirm with user before writing flash**.

## B2. Tomorrow is NOT

- Re-installing the whole project from scratch
- Re-debating whether BROM works
- Re-bruteforcing every DA filename for hours
- Using emerald/MT6789 `downloaded_file` as the main firmware because the folder name says so
- Claiming success from generic `auth_sv5.auth`
- Flashing partitions without a working DA session and user OK
- Deleting `sessions\`, `REVERSE\`, `security\`, or findings “to clean up”
- Ignoring UsbDk and wondering why USB handshake fails

## B3. Dead ends already burned (if you try these first, you are wrong)

| Action | Outcome already known |
|--------|----------------------|
| mtkclient without UsbDk | Handshake / COM failures |
| Only stock `MTK_DA_V6.bin` | No da_loader for 0x1203 (we patched force + have duchamp DA) |
| Generic auth_sv5 | Not for this ME_ID |
| Brute all DAs | Still SLA_BLOCK / DA_SEND_FAIL |
| Web passToken → unlockApi Auth2 | **70016** |
| Unlock API without ssecurity | **401** |
| Trust “emerald” / “MT6789” names in V6 pack | Wrong product leftovers |

---

# PART C — FILE MAP (EXPLICIT PATHS)

## C1. Critical docs (root)

| Path | Role |
|------|------|
| `C:\UnlockPOCOX6Pro\TOMORROW_AI_HANDOFF.md` | **This handoff — start here** |
| `C:\UnlockPOCOX6Pro\INSTRUCTIONS_FOR_AI.md` | Standing AI rules |
| `C:\UnlockPOCOX6Pro\INSTRUCTION_2.md` | Human SIM / identity procedure |
| `C:\UnlockPOCOX6Pro\HOPE_AND_FULL_STORY.md` | Full history + inventory |
| `C:\UnlockPOCOX6Pro\README.txt` | Original project rules + pointers |
| `C:\UnlockPOCOX6Pro\WAIT_BROM.ps1` | BROM wait helper |

## C2. Auth (tomorrow’s software focus)

| Path | Role |
|------|------|
| `C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\` | Python auth package |
| `...\cli_auth_flow.py` | import / status / bind / aha / run |
| `...\cli_sla_challenge.py` | Local SLA DLL (needs **32-bit Python**) |
| `...\cli_mtk_auth_session.py` | challenge → local + optional cloud |
| `...\try_session.py` | Cookie exchange probe (already ran) |
| `...\lib\passport.py` | Xiaomi passport |
| `...\lib\flash_api.py` | nonce / userStatus / applyBind / ahaFlash |
| `...\lib\sla_bridge.py` | ctypes SLA DLL |
| `...\lib\crypto_util.py` | HMAC joinedStr signing |
| `...\sessions\passport.json` | **Session state — check ssecurity** |
| `...\sessions\cookies_browser.txt` | Browser cookies dump |
| `...\out\` | Outputs: aha_result.bin, sla_response.bin, JSON logs |
| `...\config.json` | Region / client settings |
| `...\START_HERE.md` | Short human guide |
| `...\README.md` | Package docs |

## C3. Device-side flash materials

| Path | Role |
|------|------|
| `C:\UnlockPOCOX6Pro\tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin` | **Primary DA (0x1203)** |
| `C:\UnlockPOCOX6Pro\tools\duchamp_kit\DA_duchamp_OS1.0.8.0.bin` | Alternate DA |
| `C:\UnlockPOCOX6Pro\tools\duchamp_kit\preloader_duchamp.bin` | Preloader |
| `C:\UnlockPOCOX6Pro\firmware\stock\duchamp_da_materials\` | Expanded DA/eng materials |
| `...\eng_preloader\duchamp eng preloader\images\download_agent\DA_BR.bin` | ENG DA exact ver match |
| `...\eng_preloader\...\MT6897_Android_scatter.*` | Partition map only |
| `C:\UnlockPOCOX6Pro\firmware\stock\` | **Place full stock ROM images here when available** |

## C4. Mediatek V6 reverse pack

| Path | Role |
|------|------|
| `C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\` | SPFT V6 + Xiaomi auth + SLA |
| `...\mi\LoginPro.exe` | Login UI for unlockApi |
| `...\mi\account_auth.exe` | RE’d auth client (HTTP) |
| `...\SLA_Challenge1.dll` | SLA plugin (32-bit, has _can_flash) |
| `...\SLA_Challenge.dll` | Larger SLA plugin (32-bit) |
| `...\REVERSE\SERVERS_AND_REQUESTS.md` | Servers + request fields |
| `...\downloaded_file\` | **Ignore as primary ROM** (MT6789/emerald leftover) |

## C5. mtkclient (edited)

| Path | Role |
|------|------|
| `C:\mtkclient\` | mtkclient install |
| `C:\mtkclient\mtk.py` | CLI entry |
| `C:\mtkclient\mtkclient\Library\Port.py` | Handshake patch (already-open USB) |
| `C:\mtkclient\mtkclient\Library\DA\mtk_da_handler.py` | Connect init patch |
| `C:\mtkclient\mtkclient\Library\DA\daconfig.py` | Force DA on hw_code mismatch |
| `C:\mtkclient\mtkclient\Windows\libusb-1.0.dll` | Must be on PATH |
| `C:\Program Files\UsbDk Runtime Library\` | UsbDk required |

## C6. Security knowledge folders

| Path | Role |
|------|------|
| `security\BROM\working\` | BROM success notes |
| `security\BROM\not_working\` | Stuck BROM cases |
| `security\SLA\working\candidates\` | Auth candidates tried |
| `security\SLA\not_working\` | SLA fail logs |
| `security\DAA\working\candidates\` | DA candidates |
| `security\DAA\not_working\` | brute logs, DA_SEND fails |
| `security\SBC\not_working\` | No public exploit |

---

# PART D — TOMORROW EXECUTION PLAN (ORDERED — DO NOT REORDER)

## PHASE 0 — Session open (AI, 2 minutes)

Run these checks **before** doing anything clever:

```powershell
# 1) Is ssecurity already present?
Get-Content C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\sessions\passport.json | Select-String ssecurity

# 2) Duchamp kit present?
Test-Path C:\UnlockPOCOX6Pro\tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin
Test-Path C:\UnlockPOCOX6Pro\tools\duchamp_kit\preloader_duchamp.bin

# 3) New files dropped?
Get-ChildItem C:\UnlockPOCOX6Pro\AAA-NEWFILES -ErrorAction SilentlyContinue
```

**Branch:**

| Condition | Go to |
|-----------|--------|
| `ssecurity` empty or missing | **PHASE 1** (identity/SIM) — do not skip to flash |
| `ssecurity` non-empty | **PHASE 2** |
| User only wants BROM test | PHASE 3 only, but do not claim auth done |

Write findings only after meaningful progress: new `mm-hh-DD-MM-YYYY-….md`.

---

## PHASE 1 — Finish unlockApi identity (HUMAN + AI assist)

**This is the blocked step. User needs SIM.**

### 1.1 Explain to user (copy this if needed)

> Your web Xiaomi login is fine, but flash/unlock tools need a special session (`unlockApi`) that asks for SMS verification on the phone number tied to the account. Put the SIM in a phone, open the unlock login link (or LoginPro), enter the code, then we need the value called **ssecurity**. Without it the cloud auth scripts cannot sign API calls.

### 1.2 Exact user actions

Full detail: **`INSTRUCTION_2.md`**. Summary:

1. SIM in a phone that can receive SMS for account **<USER_ID>**.
2. Browser logged into Xiaomi **or** use LoginPro:
   ```
   C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\mi\LoginPro.exe
   ```
3. Open:
   ```
   https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&json=false&passive=true&hidden=false&_locale=en&checkSafePhone=true
   ```
4. Complete SMS / identity until no longer stuck on verify.
5. Capture **`ssecurity`** (+ unlock `serviceToken` if new, + `passToken`).

### 1.3 AI imports session (do this for the user when they paste tokens)

```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth

python cli_auth_flow.py import `
  --user-id <USER_ID> `
  --ssecurity PASTE_SSECURITY `
  --service-token PASTE_SERVICE_TOKEN `
  --pass-token PASTE_PASSTOKEN
```

### 1.4 Phase 1 success gate (ALL required)

- [ ] `passport.json` → `"ssecurity": "<non-empty>"`
- [ ] `python cli_auth_flow.py status` does **not** crash with “ssecurity missing”
- [ ] HTTP is not pure 401 empty (body may still say not certified — note it)

**If still no ssecurity:** stay in PHASE 1. Do **not** invent alternative magic.

---

## PHASE 2 — Cloud bind / flashToken

```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth
python cli_auth_flow.py status
python cli_auth_flow.py bind
```

### 2.1 What success looks like

- JSON responses (possibly nested `code`/`data`)
- `flashToken` saved in session or bind response
- Files under `out\` if written

### 2.2 What failure looks like (and what it means)

| Failure | Meaning | Next |
|---------|---------|------|
| ssecurity missing | PHASE 1 incomplete | Back to PHASE 1 |
| 401 / sign errors | Try config: `client_id` `1` vs `MITUNES`, `sign_algo` sha1 vs sha256, `sign_key_mode` ssecurity_b64 vs ssecurity_raw in `config.json` | Adjust once, retest status |
| Account not allowed / not certified | Account cannot authorized-flash this device | Document; try local SLA DLL path; do not fake success |
| Network errors | Connectivity | Retry |

### 2.3 Signing defaults (already implemented)

- Host region default: **global** → `https://unlock.update.intl.miui.com`
- `User-Agent: XiaomiPCSuite`
- Form body, HMAC over sorted `joinedStr`
- See `lib\flash_api.py` and `REVERSE\SERVERS_AND_REQUESTS.md`

---

## PHASE 3 — BROM + mtkclient (device side)

### 3.1 Prepare PATH every time

```powershell
$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH
cd C:\mtkclient
```

### 3.2 Optional: confirm BROM still works

```powershell
python mtk.py gettargetconfig --skipwdt
```

User: power off → hold **Vol Up + Vol Down** → plug USB.

Expect: `CPU: MT6897`, hwcode `0x1203`, SLA/DAA true.

### 3.3 Attempt DA + GPT with best auth we have

**If `out\aha_result.bin` exists and is non-trivial size:**

```powershell
python mtk.py printgpt `
  --loader C:\UnlockPOCOX6Pro\tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin `
  --preloader C:\UnlockPOCOX6Pro\tools\duchamp_kit\preloader_duchamp.bin `
  --auth C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\out\aha_result.bin `
  --skipwdt
```

**If only generic auth exists, do not pretend it will work** — try only after aha_result.

**ENG DA fallback:**

```powershell
python mtk.py printgpt `
  --loader "C:\UnlockPOCOX6Pro\firmware\stock\duchamp_da_materials\eng_preloader\duchamp eng preloader\images\download_agent\DA_BR.bin" `
  --preloader C:\UnlockPOCOX6Pro\tools\duchamp_kit\preloader_duchamp.bin `
  --auth C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\out\aha_result.bin `
  --skipwdt
```

### 3.4 If mtkclient says SLA required / prints challenge

1. Capture challenge hex if available in logs.
2. Run:
   ```powershell
   cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth
   python cli_auth_flow.py run --request-hex CHALLENGE_HEX
   # and/or
   python cli_mtk_auth_session.py --challenge-hex CHALLENGE_HEX --cloud
   ```
3. Local SLA DLL (only if **32-bit** Python available):
   ```powershell
   python cli_sla_challenge.py --dll "C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\SLA_Challenge1.dll" --hex CHALLENGE_HEX
   ```
4. Retry printgpt with new `out\aha_result.bin`.

### 3.5 Phase 3 success gate

- [ ] printgpt (or equivalent) shows partition table / GPT
- [ ] Log saved under `security\SLA\working\` or `security\DAA\working\`
- [ ] New findings md written

---

## PHASE 4 — Flash planning (ONLY after DA open)

**Stop and ask user before any write.**

Minimum recovery intent (from original README):
- Restore **modem** (md1img / related)
- Restore **LK** if panicking
- Prefer **full stock** if images available

Images location: `C:\UnlockPOCOX6Pro\firmware\stock\`  
If empty of real partition images: help user obtain stock duchamp ROM; do not flash random emerald leftovers.

Use mtkclient write commands only with explicit partition list and user confirmation.

---

# PART E — API / SERVER CHEAT SHEET (SO AI DOESN’T GUESS)

| Host | Use |
|------|-----|
| `https://account.xiaomi.com` | Passport; `sid=unlockApi` |
| `https://unlock.update.miui.com` | CN unlock/flash API |
| `https://unlock.update.intl.miui.com` | Global (default in config) |
| `https://eu-unlock.update.intl.miui.com` | EU |
| `https://in-unlock.update.intl.miui.com` | IN |
| `https://ru-unlock.update.intl.miui.com` | RU |

| Path | Role |
|------|------|
| `/api/v2/nonce` | Server nonce for signing |
| `/api/v2/flash/userStatus` | PC bind / certification status |
| `/api/v1/flash/applyBind` | Bind PC → `flashToken` |
| `/api/v1/flash/unbindPc` | Unbind |
| `/api/v1/flash/ahaFlash` | Authorized flash |
| `/api/v1/mtk/flash/ahaFlash` | **MTK** authorized flash (primary) |

Full field notes: `AAA-NEWFILES\Mediatek V6\REVERSE\SERVERS_AND_REQUESTS.md`

---

# PART F — HOW TO TALK TO THE USER TOMORROW

1. Open with: status of `ssecurity` (yes/no), not a lecture on MTK history.
2. If no ssecurity: walk **INSTRUCTION_2** only; offer to run import when they paste tokens.
3. If ssecurity yes: run status/bind without being asked, report JSON outcomes.
4. For BROM: say exactly “power off, hold both volumes, plug USB” while mtkclient already waiting.
5. Never ask them to re-download mtkclient or re-do UsbDk unless broken.
6. Never say “try emerald DA” as the main plan.
7. After any win/loss: write `mm-hh-DD-MM-YYYY-….md` and update a short “Current status” note if needed.

---

# PART G — SELF-AUDIT BEFORE YOU END A TURN

- [ ] Did I check `passport.json` ssecurity first?
- [ ] Did I avoid dead ends in §B3?
- [ ] Did I use full paths under `C:\UnlockPOCOX6Pro` and `C:\mtkclient`?
- [ ] Did I set PATH for UsbDk + libusb before mtkclient?
- [ ] Did I refuse to flash without DA + user OK?
- [ ] Did I save logs/findings so the next AI also won’t be blind?

If any box is no, fix it before stopping.

---

# PART H — ONE-PAGE “IF YOU ONLY READ ONE SCREEN”

**Device:** soft-bricked duchamp MT6897; BROM works; fastboot USB does not.  
**Need:** Xiaomi unlockApi **`ssecurity`** (SIM SMS in morning) → our Python auth → ahaFlash → mtkclient printgpt with duchamp DA.  
**Primary DA:** `tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin`  
**Preloader:** `tools\duchamp_kit\preloader_duchamp.bin`  
**Auth code:** `tools\xiaomi_mtk_auth\`  
**Session file:** `tools\xiaomi_mtk_auth\sessions\passport.json`  
**Stuck:** identity at `serviceLogin?sid=unlockApi` until SIM.  
**Do next:** INSTRUCTION_2 → import ssecurity → status → bind → BROM → aha → printgpt.  
**Do not:** brute random DAs, trust emerald pack, skip UsbDk, flash blind, delete knowledge.

---

*End of handoff. If this file conflicts with improvisation, this file wins unless the user explicitly overrides.*
