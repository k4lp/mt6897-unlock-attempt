# MANDATORY INSTRUCTIONS FOR ANY AI / AGENT ON THIS PROJECT

**Read `MASTERPROGRESS.md` FIRST (current status, stuck point, 2FA/STS path, sources).**  
**Then this file for standing rules.**  
**Then `TOMORROW_AI_HANDOFF.md` only for extra cold-start detail (PHASE 1 identity is DONE — see MASTERPROGRESS).**  
**`INSTRUCTION_2.md` only if passport ssecurity is empty again (re-verify).**  
**Also:** `HOPE_AND_FULL_STORY.md` for history/file map.  
**Workspace:** `C:\UnlockPOCOX6Pro\`

If you skip steps, you will repeat dead ends (wrong DA, no UsbDk, generic auth, re-SMS after identity done, web cookies without unlockApi) and waste the user’s time.

---

## 0. Absolute rules (never violate)

1. **Do not delete or “clean up” knowledge** without explicit user request:
   - All `*-????-??-??-????-*.md` findings files
   - `HOPE_AND_FULL_STORY.md`, `INSTRUCTIONS_FOR_AI.md`, `INSTRUCTION_2.md`
   - `security\**`, `tools\duchamp_kit\`, `tools\xiaomi_mtk_auth\`, `AAA-NEWFILES\Mediatek V6\REVERSE\`
2. **New findings** → new markdown file named `mm-hh-DD-MM-YYYY-topic.md` in project root (per `README.txt`).
3. **Security layers:** working materials → `security\<LAYER>\working\` (or `candidates`); fails → `not_working\` with logs.
4. **User drops files in `AAA-NEWFILES\`** → inventory, try, then rearrange (do not leave critical stuff only in inbox forever).
5. **Do not flash partitions** until DA is open **and** user confirms stock images + flash set.
6. **Do not trust folder/file names for chip ID** (user lesson: MTK/Xiaomi packs mislabel). Prefer structural parse (`MTK_DOWNLOAD_AGENT`, hw_code in DA header) + live BROM `0x1203`.
7. **Do not claim SLA is solved** until GPT/printgpt or real flash path succeeds end-to-end.
8. **Secrets:** `sessions\passport.json` and cookie files contain live tokens. Do not paste full tokens into new public docs. Prefer “session present / ssecurity yes|no”.
9. **Windows USB:** mtkclient needs UsbDk + `C:\mtkclient\mtkclient\Windows` on PATH for libusb.
10. **SLA DLLs are 32-bit.** 64-bit Python cannot LoadLibrary them. Cloud auth scripts work on 64-bit Python.

---

## 1. Session start checklist (run in order)

Copy this mentally every time:

- [ ] Read `MASTERPROGRESS.md` (current stuck point + resume checklist)
- [ ] Read `README.txt`
- [ ] Check `tools\xiaomi_mtk_auth\sessions\passport.json`:
  - Is `ssecurity` non-empty?
  - Is unlock-domain `service_token` non-empty?
  - If **both present** → PHASE 1 done; do **not** re-do SIM / notificationUrl unless user says session expired
  - If **ssecurity empty** → `INSTRUCTION_2.md` / MASTERPROGRESS §3 identity path
- [ ] Do **not** burn tokens re-probing `/api/v2/nonce` variants already listed in MASTERPROGRESS §5.3
- [ ] Check `AAA-NEWFILES\` for new drops
- [ ] Confirm UsbDk installed; PATH includes libusb folder when running mtkclient
- [ ] Confirm duchamp kit exists:
  - `tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin`
  - `tools\duchamp_kit\preloader_duchamp.bin`

---

## 2. Known device facts (do not rediscover unless contradicted)

| Item | Value |
|------|--------|
| Model family | POCO X6 Pro 5G / duchamp |
| SoC | MT6897 |
| BROM hwcode | **0x1203** |
| HW ver / sub | 0xca00 / 0x8a00 |
| ME_ID | <ME_ID> |
| SOC_ID | <SOC_ID> |
| Locks | SBC + SLA + DAA all True |
| BROM entry | Power off → **Vol Up + Vol Down** → plug USB |
| userId (account used) | <USER_ID> |

---

## 3. Dead ends already proven (do not loop)

| Dead end | Why |
|----------|-----|
| Stock mtkclient DA_V6 only | No 0x1203 entry (unless forced multi-loader nonsense) |
| Fastboot / adb recovery | LK panic; USB not enumerated |
| Serial COM-only without UsbDk | Errno 22 / handshake fail |
| Generic `auth_sv5.auth` as solution | Not ME_ID-bound; USB often dies after send |
| Brute every DA name forever | Force-loader still hits **SLA required** |
| Emerald/MT6789 `downloaded_file` as “the” firmware | Wrong product leftover; ignore labels |
| Web `passToken` alone → unlockApi | **70016**; needs identity authStart + SIM |
| Web cookies → `/api/v2/nonce` without ssecurity | **401** |

---

## 4. Working commands (copy-paste)

### BROM identity only
```powershell
cd C:\mtkclient
$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH
python mtk.py gettargetconfig --skipwdt
```
Or: `C:\UnlockPOCOX6Pro\WAIT_BROM.ps1`

### DA attempt (needs auth file that actually works)
```powershell
cd C:\mtkclient
$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH
python mtk.py printgpt `
  --loader C:\UnlockPOCOX6Pro\tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin `
  --preloader C:\UnlockPOCOX6Pro\tools\duchamp_kit\preloader_duchamp.bin `
  --auth C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\out\aha_result.bin `
  --skipwdt
```
Fallback DA:  
`firmware\stock\duchamp_da_materials\eng_preloader\duchamp eng preloader\images\download_agent\DA_BR.bin`

### Auth package
```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth
python cli_auth_flow.py status
python cli_auth_flow.py bind
python cli_auth_flow.py run --request-hex <CHALLENGE_HEX>
```

### After ssecurity is obtained (import)
```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth
python cli_auth_flow.py import --user-id <USER_ID> --ssecurity <SS> --service-token <ST> --pass-token <PT>
```

---

## 5. mtkclient local patches (preserve)

| File | Change |
|------|--------|
| `C:\mtkclient\mtkclient\Library\Port.py` | Handshake works when USB already connected |
| `C:\mtkclient\mtkclient\Library\DA\mtk_da_handler.py` | `preloader.init` if connected but no `.state` |
| `C:\mtkclient\mtkclient\Library\DA\daconfig.py` | Force DA entry when hw_code label ≠ device dacode |

Documented also under `security\BROM\working\mtkclient_patches.md` if present.

---

## 6. Current human/AI blocker (as of MASTERPROGRESS)

**Stuck on:** Cloud **authorized-flash** API (`/api/v2/nonce` and `/api/v1/flash/*` / mtk ahaFlash) → **empty HTTP 401**.

**PHASE 1 DONE (do not re-open unless session expired):**
- Identity/2FA: `notificationUrl` → `authStart` → `verifyPhone` → STS on `unlock.update.miui.com`
- `passport.json` holds `ssecurity` + unlock `serviceToken` (see MASTERPROGRESS §3–§4)

**Evidence for stuck point:** same unlock token works on `/v1/unlock/applyBind` (JSON 200) but not `/api/*` (401 empty). Full sources in `MASTERPROGRESS.md` §5.

**What to do when user returns:** Follow **`MASTERPROGRESS.md` §8**. Prefer live `account_auth` capture / RE / local SLA — not DA brute or re-SMS.

---

## 7. Ordered resume pipeline (when user is ready)

1. Confirm SIM available → complete **INSTRUCTION_2** until `ssecurity` non-empty in session.
2. `cli_auth_flow.py status` then `bind` → expect `flashToken`.
3. Start mtkclient BROM wait; user Vol Up+Down.
4. Capture SLA/DA challenge if needed; `cli_auth_flow.py run --request-hex ...` or `cli_mtk_auth_session.py --cloud`.
5. Retry `printgpt` with `--loader` duchamp DA + `--preloader` + `--auth out\aha_result.bin`.
6. On GPT success: write findings md; stage auth under `security\SLA\working\`.
7. Only then discuss flashing modem/lk/stock images from `firmware\stock\` (images must exist).

---

## 8. When user drops new files in AAA-NEWFILES

1. List everything (tree + sizes).
2. Classify: DA / preloader / auth / ROM / tool / junk.
3. Parse DA headers for hw codes (don’t trust names).
4. Stage useful copies into `tools\`, `firmware\`, `security\...\working|not_working`.
5. Update a new findings md + one line in `HOPE_AND_FULL_STORY.md` status if major.
6. Leave inbox clean when materials are staged (user preference).

---

## 9. Self-test before saying “blocked”

You may only say “blocked” if **all** are true:

- [ ] UsbDk + mtkclient BROM still connects  
- [ ] Duchamp DA still on disk  
- [ ] `passport.json` checked for ssecurity  
- [ ] If no ssecurity: user still cannot do SIM identity (INSTRUCTION_2)  
- [ ] You did not “forget” force-loader / UsbDk / wrong emerald DA as the reason  

Otherwise: execute the next unchecked box in §7.

---

## 10. Pointer index

| Doc | Role |
|------|------|
| **`MASTERPROGRESS.md`** | **Current status, 2FA/STS path, stuck point + sources** |
| `HOPE_AND_FULL_STORY.md` | Narrative + full file map |
| `INSTRUCTION_2.md` | SIM / unlockApi identity steps (if session dies) |
| `tools\xiaomi_mtk_auth\START_HERE.md` | Short human steps |
| `AAA-NEWFILES\Mediatek V6\REVERSE\SERVERS_AND_REQUESTS.md` | Server/request RE |
| `README.txt` | Original project rules |
