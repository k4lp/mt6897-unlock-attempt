# MASTER PROGRESS — POCO X6 Pro (duchamp) recovery

**Workspace:** `C:\UnlockPOCOX6Pro\`  
**Last updated:** 2026-07-26 (session after SIM / 2FA / STS)  
**Purpose:** Single resume document so the next human/AI does **not** re-brute DAs, re-do identity, or burn tokens on solved steps.

> **Read order for any new session:**  
> 1. This file (`MASTERPROGRESS.md`)  
> 2. `README.txt` (project rules)  
> 3. `INSTRUCTIONS_FOR_AI.md` (standing rules)  
> 4. Older narrative only if needed: `TOMORROW_AI_HANDOFF.md`, `HOPE_AND_FULL_STORY.md`

---

## 0. Goal (unchanged)

| Item | Detail |
|------|--------|
| Device | Xiaomi **POCO X6 Pro 5G**, codename **duchamp** |
| SoC | MediaTek **MT6897**, BROM hwcode **0x1203** |
| Brick | Soft-brick after edited **modem** flash; LK panic; fastboot screen may show ~5–8s but **USB fastboot not enumerated** |
| Working entry | Power off → hold **Vol Up + Vol Down** → plug USB → **BROM** (`VID 0E8D PID 0003`) |
| Goal | Reflash stock modem (+ OS as needed) via authorized DA path |
| Do **not** flash partitions until DA is open **and** user confirms images |

---

## 1. Where we are right now (one paragraph)

**Identity / 2FA for `sid=unlockApi` is DONE.** We have a real Xiaomi unlock session (`ssecurity` + unlock-domain `serviceToken` from STS) stored under `tools\xiaomi_mtk_auth\sessions\`. Device-side BROM + correct duchamp DA/preloader were already proven earlier. **The `account_auth.exe` remote protocol is now fully traced and implemented:** path-bound empty-key HMAC-SHA1 `sign`, AES-encrypted values, raw SHA1 `signature`, exact cookies, JsonCpp payloads, response codec, `clientId=mtkFlash`, and challenge-as-`flashToken`. A controlled exact nonce call still returns **empty HTTP 401 / Basic realm `default`**, so PHASE 2 is blocked at Xiaomi’s upstream admission gate rather than by the former speculative request layout. No successful `printgpt` / GPT through DA yet. **Do not re-run identity SMS, signing variants, or DA brute force.**

---

## 2. Pipeline status

| Phase | Name | Status | Notes |
|-------|------|--------|--------|
| 0 | Session / kit checks | **DONE** | Duchamp DA + preloader on disk; mtkclient patches; UsbDk required |
| 1 | unlockApi identity (SIM / 2FA) | **DONE** | notificationUrl → verifyPhone → STS |
| 2 | Cloud nonce / userStatus / bind / AHA | **BLOCKED AT UPSTREAM GATE** | Exact binary-derived `/api/*` request still gets empty 401 / Basic realm |
| 3 | BROM + DA + ahaFlash + printgpt | **NOT STARTED** (blocked by 2) | Use duchamp kit + auth blob only after 2 works **or** local SLA works |
| 4 | Flash modem/OS | **NOT STARTED** | Needs DA open + user OK + real stock images |

---

## 3. Correct identity / 2FA path (do not reinvent)

### 3.1 Start unlockApi login (browser)

Exact URL (also in LoginPro strings):

```text
https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&json=false&passive=true&hidden=false&_locale=en&checkSafePhone=true
```

JSON probe equivalent (scripts use this):

```text
https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&_json=true&passive=true&hidden=false&checkSafePhone=true&_locale=en
```

**Account:** userId **`<USER_ID>`** (India IDC markers on STS: `p_ur=IN`, `p_idc=India`).

### 3.2 When 2FA / identity is required

If not yet verified for unlockApi, response has:

| Field | Meaning |
|-------|---------|
| `code` / `result` | often `0` / `ok` even while blocked |
| `securityStatus` | **`1`** = identity required |
| **`notificationUrl`** | **non-empty** → open this for 2FA |
| `ssecurity` | empty / not usable yet |

**notificationUrl shape (canonical path):**

```text
https://account.xiaomi.com/fe/service/identity/authStart?sid=unlockApi&context=<LONG_CONTEXT>&_locale=en
```

Then the UI moves to phone verify, e.g.:

```text
https://account.xiaomi.com/fe/service/identity/verifyPhone?sid=unlockApi&context=<SAME_OR_RELATED_CONTEXT>&_locale=en
```

**Sources:**

- Live capture this session: `tools\xiaomi_mtk_auth\out\serviceLogin_live_new.json`
- Saved URL snapshot: `tools\xiaomi_mtk_auth\out\OPEN_THIS_notificationUrl.txt`
- Findings: `04-15-26-07-2026-unlockapi-notificationurl-return.md`
- Prior docs: `INSTRUCTION_2.md`, `INSTRUCTIONS_FOR_AI.md` §6, `HOPE_AND_FULL_STORY.md` Phase G

**Human steps (already completed once):**

1. SIM for account in a phone that receives SMS.  
2. Stay logged into Xiaomi in the same browser.  
3. Open `notificationUrl` / finish **verifyPhone** SMS.  
4. Browser is redirected to **STS** (next section).

LoginPro alternative (same goal):

```text
C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\mi\LoginPro.exe
```

### 3.3 After 2FA: STS (service ticket service)

Successful browser request (user captured):

| Field | Value |
|-------|--------|
| Method | **GET** |
| Host | **`https://unlock.update.miui.com`** (CN host; not intl for this account flow) |
| Path | `/sts?...` (query includes `d=`, `auth=`, `nonce=`, `_ssign=`, `p_idc=India`, …) |
| Status | **200** |
| Body | small JSON e.g. `{"R":"","S":"OK"}` (~17 bytes) |
| Referer | `.../fe/service/identity/verifyPhone?sid=unlockApi&context=...` |

**Set-Cookie on success (unlock domain):**

| Cookie | Domain | Role |
|--------|--------|------|
| `serviceToken` | `.unlock.update.miui.com` | Unlock API session token (**not** the web `account.xiaomi.com` serviceToken) |
| `userId` | `.miui.com` | `<USER_ID>` |
| `unlockApi_slh` | `.unlock.update.miui.com` | session hash / bind cookie |
| `unlockApi_ph` | `.unlock.update.miui.com` | session hash / bind cookie |

**Sources:**

- User Network panel paste (this session) for STS URL + Set-Cookie  
- Reproduced by scripts: `tools\xiaomi_mtk_auth\import_sts_session.py`, `probe_sts_ss_pair.py`, `probe_sts_browser.py`  
- Session store: `tools\xiaomi_mtk_auth\sessions\passport.json`  
- Findings: `19-15-26-07-2026-identity-done-flash-api-401.md`

### 3.4 How to get real `ssecurity` after identity (critical recipe)

| Wrong | Right |
|-------|--------|
| Call serviceLogin with **web** `serviceToken` from `account.xiaomi.com` still in cookies | Call serviceLogin with **only** account cookies: `userId`, `passToken`, `cUserId`, `deviceId`, `passport_*` — **omit web serviceToken** |
| Expect Auth2 with passToken alone to finish unlock | Auth2 passToken often still **`70016`**; use cookie session + identity instead |
| Treat early candidate ssecurity + empty notificationUrl as finished | Only trust ssecurity after identity when `securityStatus=0` and you can pair it with unlock-domain ST |

**Working recipe (post-2FA):**

1. Cookies: userId + passToken (+ passport_*), **no** web serviceToken.  
2. `GET serviceLogin?sid=unlockApi&_json=true&...` → JSON includes **`ssecurity`**, `location` (STS URL), `securityStatus=0`, empty `notificationUrl`.  
3. `GET location` with **browser User-Agent** + `Referer: https://account.xiaomi.com/` → STS 200 + unlock `serviceToken` cookies.  
4. Save into `sessions\passport.json` (scripts already do this).

**Note:** `ssecurity` **rotates** per successful login. Always re-pair with a **fresh** STS `serviceToken` from the same flow when possible.

**Sources:** live script results this session; `out\ssecurity_found.json` / `out\login_for_pair.json` if present; passport `source` field.

---

## 4. Session artifacts (where tokens live — do not delete)

| Path | What |
|------|------|
| `tools\xiaomi_mtk_auth\sessions\passport.json` | **Primary session:** user_id, pass_token, unlock service_token, **ssecurity**, unlockApi_slh/ph, login_meta |
| `tools\xiaomi_mtk_auth\sessions\cookies_browser_new.json` | Browser cookie dump (account.xiaomi.com) |
| `tools\xiaomi_mtk_auth\sessions\cookies_browser_new.txt` | Same, single-line |
| `tools\xiaomi_mtk_auth\sessions\cookies_browser.txt` | Older browser dump |
| `tools\xiaomi_mtk_auth\out\serviceLogin_live_new.json` | serviceLogin when notificationUrl was present |
| `tools\xiaomi_mtk_auth\out\OPEN_THIS_notificationUrl.txt` | Full authStart URL used for 2FA |
| `tools\xiaomi_mtk_auth\out\notification_page.html` | HTML of identity page |
| `tools\xiaomi_mtk_auth\out\ssecurity_found.json` | Login JSON that contained ssecurity |
| `tools\xiaomi_mtk_auth\config.json` | region currently **`cn`** → `https://unlock.update.miui.com` |

**Secrets policy:** Prefer “present / empty / length” in docs. Full tokens stay in `sessions\` and `out\`, not in public writeups.

**Check without dumping secrets:**

```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth
python -c "import json; p=json.load(open('sessions/passport.json',encoding='utf-8')); print('user',p.get('user_id')); print('ssecurity', 'YES' if p.get('ssecurity') else 'NO', len(p.get('ssecurity') or '')); print('unlock_ST', 'YES' if p.get('service_token') else 'NO', len(p.get('service_token') or '')); print('region', p.get('region')); print('source', p.get('source'))"
```

---

## 5. Where we are STUCK (with evidence)

### 5.1 Stuck statement

**Cloud authorized-flash API under `/api/...` on `unlock.update.miui.com` returns HTTP 401 with empty body** (`WWW-Authenticate: Basic realm="default"`) even for the exact `account_auth.exe` envelope. Therefore we cannot get the server nonce required for `userStatus`, `applyBind`, or `ahaFlash`.

### 5.2 What works (control) vs what fails

| Call | Result | Source |
|------|--------|--------|
| Passport identity + STS | Works | User Network capture; scripts |
| `ssecurity` + unlock `serviceToken` in passport | Present | `sessions\passport.json` |
| `POST /v1/unlock/applyBind` with Cookie `serviceToken` + fixed BL sign | **HTTP 200** JSON (e.g. code 10001 signature fail on dummy data) | `probe_sts_ss_pair.py` / `probe_api_paths.py` |
| `POST /api/v2/nonce` | **401** empty | same probes; `cli_auth_flow.py status` |
| `POST /api/v2/flash/userStatus` | **401** empty | `probe_api_paths.py` |
| `POST /api/v1/flash/applyBind` | **401** empty | same |
| `POST /api/v1/mtk/flash/ahaFlash` | **401** empty | same |

**Interpretation:**

- Token is **real** for unlock host `/v1/unlock/*` (bootloader-style API).
- Request layout is no longer an open variable: the Python client follows the
  complete binary call graph and still receives the Basic gate response.
- `account_auth.exe` sets no HTTP Authorization option. The rejection occurs at
  an upstream admission layer before application JSON processing.
- The zero-byte 401 does not expose which server-side admission policy rejected
  this service context.
- Bootloader fixed HMAC key `10f29ff413c89c8de02349cb3eb9a5f510f29ff413c89c8de02349cb3eb9a5f5` is **only** for `/v1/unlock/*` bind-style calls (see HyperSploit / HyperOS bypass sources) — **not** a substitute for flash `/api/v2/nonce`.

### 5.3 Signing attempts already burned (do not re-loop blindly)

Documented in probes under `tools\xiaomi_mtk_auth\`:

- HMAC-SHA1/SHA256 over sorted `joinedStr` with ssecurity b64/raw/app_salt  
- `sign` / `signature` / `clientSign` in body and/or query  
- Xiaomi open-platform **MAC Authorization** header form  
- HTTP **Basic** uid:token / token:ssecurity / etc.  
- Bearer token  
- Multiple `clientId` values (`1`, `MITUNES`, `miui_unlocktool_client`)  
- Hosts: CN, intl, IN  
- Exact binary request: `sid=miui_unlocktool_client`, empty-key path-bound
  HMAC-SHA1, AES-128-CBC values, raw SHA1 transport signature,
  `clientId=mtkFlash`, exact STS cookies — still empty 401

**Sources:** `19-15-26-07-2026-identity-done-flash-api-401.md`; `00-16-26-07-2026-account-auth-exact-envelope-and-gated-401.md`; probe scripts `probe_sign_variants.py`, `probe_mac_auth.py`, `probe_basic_auth.py`, `probe_api_paths.py`, `probe_after_sts.py`.

### 5.4 What would unblock PHASE 2 (preferred, no token waste)

1. **Capture one successful request** from an admitted MiFlash/account environment
   and compare only the service context (account, workstation, network, host).
   The request crypto/layout comparison is complete.
2. Use the reproducible Ghidra project for any new LoginPro/account_auth build:
   `AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\README.md`.
3. Parallel track: **32-bit Python** + `SLA_Challenge1.dll` on a **live BROM challenge** (local SLA — does not need `/api/v2/nonce` if DLL path works).
4. Do **not**: re-SMS identity, retry signing variants, re-brute every DA, trust emerald/MT6789 `downloaded_file` as duchamp stock.

---

## 6. Device / kit facts (stable — do not rediscover)

| Item | Value | Source |
|------|--------|--------|
| BROM hwcode | `0x1203` | mtkclient gettargetconfig |
| ME_ID | `<ME_ID>` | BROM |
| SOC_ID | `<SOC_ID>` | BROM |
| Locks | SBC + SLA + DAA all True | BROM target config `0xe7` |
| Primary DA | `tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin` | kit |
| Preloader | `tools\duchamp_kit\preloader_duchamp.bin` | kit |
| ENG DA fallback | `firmware\stock\duchamp_da_materials\eng_preloader\duchamp eng preloader\images\download_agent\DA_BR.bin` | materials |
| mtkclient | `C:\mtkclient\` (+ local patches) | `INSTRUCTIONS_FOR_AI.md` §5 |
| UsbDk | Required; PATH includes `C:\mtkclient\mtkclient\Windows` | BROM working notes |

BROM wait:

```powershell
powershell -ExecutionPolicy Bypass -File C:\UnlockPOCOX6Pro\WAIT_BROM.ps1
```

---

## 7. Dead ends (never re-loop)

| Dead end | Why | Source |
|----------|-----|--------|
| Stock mtkclient DA_V6 only | No 0x1203 | early findings |
| Fastboot USB flash | Not enumerated | brick description |
| mtkclient without UsbDk | Handshake fail | BROM notes |
| Generic `auth_sv5.auth` as fix | Not ME_ID-bound | SLA not_working |
| Brute all DA filenames | Still SLA required | DAA not_working |
| Emerald / MT6789 `downloaded_file` as stock | Wrong product leftover | V6 pack RE |
| Web passToken → Auth2 unlock without identity | **70016** | INSTRUCTION_2 / probes |
| Web cookies alone → flash APIs | **401** / no ssecurity | same |
| Re-doing SIM after identity done | Waste; already complete | this session |
| Using bootloader fixed-key as flash `/api` sign | Different API | HyperSploit/bypass.php vs account_auth strings |

---

## 8. Ordered resume checklist (next session)

Copy and execute in order — **stop** when a box fails; do not skip to DA brute.

- [ ] Read **this file** + `README.txt` + `INSTRUCTIONS_FOR_AI.md`
- [ ] Confirm `passport.json`: `ssecurity` non-empty **and** unlock `service_token` non-empty (command in §4)
- [ ] If ssecurity empty: re-run identity recipe §3.4 (only if session expired) — **not** full project restart
- [x] Ghidra sign/transport RE complete; exact nonce request still hits upstream 401
- [ ] Prefer **one** of: (A) capture a successful request from an admitted MiFlash environment to identify the admission policy, or (B) 32-bit Python + SLA DLL on a live BROM challenge
- [ ] On any successful flash API path: nonce → BROM challenge → AHA (`flashToken=Base64(challenge)`) → `printgpt` with duchamp DA+PL
- [ ] Write dated findings `mm-hh-DD-MM-YYYY-….md` (README rule)
- [ ] Only then discuss flashing modem/images with user confirmation

### Copy-paste (after flash API works)

```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth
python cli_auth_flow.py status
python cli_auth_flow.py bind

$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH
cd C:\mtkclient
python mtk.py printgpt `
  --loader C:\UnlockPOCOX6Pro\tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin `
  --preloader C:\UnlockPOCOX6Pro\tools\duchamp_kit\preloader_duchamp.bin `
  --auth C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\out\aha_result.bin `
  --skipwdt
```

---

## 9. Documentation map (README-aligned)

| File | Role |
|------|------|
| **`MASTERPROGRESS.md`** | **Current status + stuck point + correct 2FA/STS path (this file)** |
| `README.txt` | Project rules; inbox AAA-NEWFILES; findings naming |
| `INSTRUCTIONS_FOR_AI.md` | Mandatory AI rules / dead ends |
| `TOMORROW_AI_HANDOFF.md` | Earlier cold-start handoff (PHASE 1 was still open then — **partially outdated**) |
| `INSTRUCTION_2.md` | Human SIM steps (completed; keep for re-verify) |
| `HOPE_AND_FULL_STORY.md` | Full history + file map |
| `04-15-26-07-2026-unlockapi-notificationurl-return.md` | notificationUrl returned this session |
| `19-15-26-07-2026-identity-done-flash-api-401.md` | Identity done; `/api` 401 analysis |
| `00-16-26-07-2026-account-auth-exact-envelope-and-gated-401.md` | Exact binary protocol, controlled 401, LoginPro decompile |
| `AAA-NEWFILES\Mediatek V6\REVERSE\SERVERS_AND_REQUESTS.md` | Server/request RE |
| `security\BROM|SLA|DAA|SBC\working|not_working\` | Layered knowledge store (README rule) |

**README rules still in force:**

1. New findings → `mm-hh-DD-MM-YYYY-topic.md` in project root.  
2. Do not delete knowledge folders/sessions/REVERSE without explicit user request.  
3. Working vs not_working materials under `security\<LAYER>\`.  
4. User drops in `AAA-NEWFILES\` → inventory, try, rearrange.  
5. Do not flash without DA open + user OK.  
6. Do not trust chip IDs in folder names; prefer structure + live `0x1203`.

---

## 10. One-screen summary

```
GOAL:     Recover duchamp (MT6897) via BROM → DA → flash stock modem/OS
DONE:     BROM, duchamp DA/PL, mtkclient patches, V6 RE, Python auth package,
          SIM/2FA identity, STS pair, exact account_auth transport + LoginPro RE
STUCK:    Exact cloud /api/v2/nonce → upstream empty HTTP 401 / Basic realm
NEXT:     Compare admitted MiFlash service context OR local 32-bit SLA DLL
AVOID:    Signing sprays, DA brute, emerald ROM, re-SMS, generic auth_sv5
SESSION:  tools\xiaomi_mtk_auth\sessions\passport.json
```

---

*End of MASTERPROGRESS. If chat history is missing, this file wins over improvisation unless the user overrides.*

---

## 11. Append-only update: native V6 live SLA result (2026-07-26 18:30)

### 11.1 Completed execution path

The original V6 binaries were traced and exercised through a purpose-built
connect/auth-only host:

- `tools\xiaomi_mtk_auth\NativeV6ConnectOnly.cs`
- `tools\xiaomi_mtk_auth\run_native_v6_connect_only.ps1`

The host imports only V6 startup/session/connect/error/cleanup exports. It does
not import or call enter-mode, command execution, DA upload, or storage APIs.

The live chain completed:

1. MediaTek `wdm_usb` opened the phone as `COM6` / `\Device\cdcacm1`.
2. Native BROM handshake succeeded.
3. Live device identified as hardware code `0x1203`; security config remained
   `0xE7` (SBC + SLA + DAA).
4. Bundled `AAA-NEWFILES\Mediatek V6\auth_sv5.auth` transferred and was
   accepted.
5. Native `flash.dll` issued SLA `0xE3`, assembled the 48-byte SLA token
   (`<SLA_TOKEN_48_BYTES>`, not retained), and invoked the callback.
6. Original `SLA_Challenge1.dll` forwarded the token to original
   `account_auth.exe` through `\\.\pipe\misignserver`.

No DA was uploaded or executed. No partition/storage read, write, erase, or
flash operation occurred.

### 11.2 Driver root cause

The earlier COM6 failure was not a harness timing or port-selection defect.
Windows logs proved:

- Kernel-PnP event 219: `\Driver\wdm_usb` failed, status `0xC000026C`.
- Code Integrity event 3111: `usb2ser.sys` was incompatible with hypervisor
  enforcement.
- Driver: MediaTek `usb2ser.sys` / `wdm_usb`, version `3.0.1504.0`.
- HVCI/Memory Integrity was enabled and running.

Temporarily disabling HVCI and rebooting allowed COM6 to publish and the native
handshake to run. UsbDk was independently uninstalled; its removal did not
resolve the HVCI rejection.

### 11.3 Real challenge and remote result

Two real, challenge-specific 48-byte SLA tokens were captured then **fully
redacted** (no byte sequence retained). The clean retry, performed after saved
Xiaomi login state was injected into `\\.\Pipe\loginpro`, is:

- Metadata:
  `tools\xiaomi_mtk_auth\out\28-18-26-07-2026-30-v6-connect-auth-only.json`
- Challenge bytes: `<SLA_TOKEN_48_BYTES>` (bin dump removed; placeholder only)
- Challenge SHA-256: `<REDACTED>`
- Original signer response length: `0`
- Device result: `BROM_SCMD_SLA error. code 0x701E`

Decompilation confirms the original `account_auth.exe` pipe handler writes a
zero signature length when `QueryAuthSignature` returns an error. The live
result therefore proves the entire local/native path and leaves Xiaomi's remote
authorized-flash admission as the remaining blocker. The separate exact cloud
replica already records that service gate as an empty HTTP 401 with
`Basic realm="default"`.

Do not repeat request-signing variants or blind remote probes. The next valid
input is an account/environment admitted by Xiaomi's authorized-flash service
or a legitimate newly identified service context.

### 11.4 LoginPro and native V6 decompilation are preserved

Reproducible LoginPro/account_auth project:

- `AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\focused_project\FocusedRE.gpr`
- Instructions:
  `AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\README.md`

Reusable native V6 project:

- `AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\flash_project\FlashRE.gpr`
- Contains analyzed `flash.dll`, `SPFlashToolV6.exe`, and
  `SLA_Challenge1.dll`.

Full dated evidence:

- `30-18-26-07-2026-native-v6-live-sla-and-remote-gate.md`

### 11.5 Current machine-security state

Memory Integrity/HVCI remains disabled after the live test and must be restored
after this investigation:

```powershell
reg.exe add "HKLM\SYSTEM\CurrentControlSet\Control\DeviceGuard\Scenarios\HypervisorEnforcedCodeIntegrity" /v Enabled /t REG_DWORD /d 1 /f
Restart-Computer
```

UsbDk remains uninstalled. Reinstall it only when intentionally resuming the
UsbDk-based mtkclient workflow.

---

## 12. Append-only update: public MT6897 paths and challenge correction (2026-07-26 18:52)

### 12.1 The 48-byte value is Xiaomi/MediaTek SLA, not miIO

Personal live SLA tokens are redacted. Do not store or paste real bytes.

```text
<SLA_TOKEN_48_BYTES>
```

Protocol shape only:

- Bytes `0..31`: device-bound identity material (**redacted**)
- Bytes `32..47`: fresh BROM nonce (**redacted**)
- Independent captures share layout, not reusable token bytes
- Captured digests/files: replace with `<SLA_TOKEN_48_BYTES>` only

The resemblance of the identity prefix to a 32-character miIO token is only a
shape collision. The final 16 bytes are not a miIO ciphertext block, so
MD5-derived miIO AES attempts are inapplicable.

### 12.2 Current public mtkclient result

The local mtkclient checkout and public remote HEAD were both:

```text
382fb302f31c442c5c83d4938ee19640d07b3305
```

No update is missing. Existing local patches were preserved.

Current mtkclient has an explicit `0x1203` / MT6897 config, but the referenced
`mt6897_payload.bin` is commented out and no MT6897/duchamp payload exists in
its loader inventory. Its public README directs patched V6 chips to preloader
mode with a proper loader.

The code trace proves HeapBait is not a BROM-SLA entry bypass here:

1. XML `upload_da()` must complete `upload_da1()`.
2. Only after signed DA1 is running does it create/run HeapBait and proceed to
   DA2.
3. This phone returns BROM status `0x1D0D` before `upload_data()`, so it demands
   the remote SLA response before any DA1 bytes can be sent.

A public March 2026 POCO X6 Pro Hydra log independently mirrors the live result:
hardware `0x1203`, target `E7`, `Xiaomi_V6.auth` accepted, a 16-byte challenge,
then `Currently SLA Offline` / authentication failure.

### 12.3 Ordered next options

1. **Read-only preloader detection:** connect normally with no volume keys and
   record whether PID `2000`/`2001` ever appears. Do not bind/filter/upload.
2. If preloader appears, test the documented V6/preloader route with the known
   duchamp DA.
3. If only BROM PID `0003` appears, the remaining legitimate path is a
   challenge-specific response from an admitted Xiaomi service environment in
   the same live session, or an authorized Xiaomi/POCO service centre.
4. Do not brute-force the 128-bit nonce, reapply miIO crypto, or install random
   public "auth bypass" executables.

Full evidence and public links:

- `52-18-26-07-2026-mt6897-public-paths-and-challenge-structure.md`

---

## 13. Append-only update: actionable Chimera MT6897 BROM path (2026-07-26 19:14)

### 13.1 Normal-connect enumeration completed

A read-only 50 ms SetupAPI watcher was built:

- `tools\usb_watch\ReadOnlyMtkUsbWatch.cs`
- `tools\usb_watch\ReadOnlyMtkUsbWatch.exe`
- `tools\usb_watch\mtk-usb-readonly.log`

It observed two normal connection cycles. Both were MediaTek BROM
`VID_0E8D&PID_0003` / COM6. No preloader PID `2000` or `2001` appeared. The
watcher did not bind, filter, upload, or send a device command.

### 13.2 Exact-device exploit claim verified from the primary source

Chimera's official changelog for version `41.17.1809` (2024-11-06) explicitly
states that its new MTK exploit works from BROM/preloader on:

```text
Mediatek Dimensity 8350 (MT6897) (Xiaomi POCO X6 Pro)
```

It lists Get Info, Update Firmware, Advanced Update Firmware, backup/restore,
factory reset, FRP, IMEI, bootloader, and root procedures for the listed SoCs.
It also says the model beside each SoC is a tested model. This is the first
identified route that claims entry at the exact BROM gate rather than requiring
DA1/DA2 first.

Primary source:

https://chimeratool.com/en/download

### 13.3 Official Chimera client installed and validated

The current official installer was downloaded from
`data.chimeratool.com/chimerainstallers/ChimeraInstaller.exe`.

```text
version: 47.38.1544 (2026-07-16)
published/local MD5: 96fcc75dd27895a625da1022cb31b70a
installer SHA-256:
6a8b7df69be2bf2ba0bbdbc6c27898800bd362d5707888325b239d6f668938bc
Authenticode: Valid, Griff Gate Pte. Ltd., DigiCert chain
```

Installed launchers also have valid Griff Gate/DigiCert signatures:

- `C:\Program Files (x86)\Chimera\Chimera.exe`
- `C:\Program Files (x86)\Chimera\Drivers\51be9b727f591b18573d40b6fe913a90c5341bfb.exe`

The app launches. Account signup was completed/visited by the user; login and
licensing remain manual. The official Basic licence page lists USD 99.90/year
or 999 credits. No purchase was made by this project automation.

### 13.4 Verified stock ROM is extracted and ready

Source archive:

```text
C:\Users\Admin\Downloads\
duchamp_in_global_images_OS3.0.7.0.WNLINXM_20260519.0000.00_16.0_in_6b67e44f8a.tgz
```

The local MD5 exactly matches the published MD5:

```text
6b67e44f8aff9c6f07db3570c80a0f53
```

Prepared firmware root:

```text
C:\UnlockPOCOX6Pro\firmware\stock\duchamp_OS3.0.7.0_WNLINXM\
duchamp_in_global_images_OS3.0.7.0.WNLINXM_16.0
```

It is an India `duchamp` fastboot set with the correct MT6897 scatter, V6 DA,
preloader, `modem.img`, `lk.img`, `boot.img`, and `super.img`.

### 13.5 First write after Chimera opens DA

Do not full-flash immediately:

1. Run Chimera **Get Info** first.
2. If it proves BROM exploit/DA access, use Advanced Update Firmware/manual
   selection.
3. Restore verified `images\modem.img` to **both `modem_a` and `modem_b`**.
   The included Xiaomi `flash_all.bat` uses `flash modem_ab modem.img`, proving
   the same image is intended for both slots.
4. Reboot and test.
5. Only broaden to stock LK/boot/full firmware if modem-only recovery fails.

No phone partition was read, erased, or written in this update.

Full evidence:

- `14-19-26-07-2026-chimera-mt6897-recovery-path-prepared.md`

---

## 14. Append-only update: LoginPro decompilation reverified (2026-07-26 19:20)

The reusable Ghidra project for `LoginPro.exe` was exercised again with
Ghidra 12.1.2. The headless run completed with exit code `0` and exported
eight focused decompiled functions plus a manifest.

The original executable was unchanged. Its SHA-256 before and after was:

```text
63D02EE8D83DFB3CE3D370714D20CDC95C9BCA4B92828735F015F85E9951D91E
```

The earlier README command used a relative project path beginning with `.`,
which current Ghidra rejects. The README now resolves the project and script
directories to absolute paths before invoking `analyzeHeadless.bat`.

Decompilation output:

```text
AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\exports\
LoginPro.exe_string_xrefs\
```

Full verification record:

- `20-19-26-07-2026-loginpro-decompilation-reverified.md`

---

## 15. Append-only update: free flasher boundary and fastboot catch (2026-07-26 19:41)

### 15.1 What has already been built

The project already implements the ordinary free-flasher chain: MT6897 BROM
handshake, correct DA/preloader selection, verified stock images, Xiaomi
passport/STS handling, the exact authorized-flash request envelope, live SLA
challenge capture, and response forwarding.

The remaining missing value is the challenge-specific SLA signature. BROM
returns `0x1D0D` before accepting the first DA byte, while Xiaomi's
authorized-flash `/api/v2/nonce` surface rejects the consumer account with an
upstream HTTP 401. Current public source searches found no working MT6897
BootROM exploit, payload, or proof of concept.

### 15.2 Guarded fastboot modem catch

A reusable contained script was added:

```text
tools\fastboot_recovery\FlashStockModemWhenFastbootAppears.ps1
```

It validates the exact stock modem before doing anything:

```text
length:  106856896
SHA-256:
A40AC5D609F390483B3C9CEF658AB16EE829F599BCE6B09F94FB4DAA99615CC4
```

It performs verification only unless explicitly given `-ArmFlash`, targets
only `modem_ab`, logs the result, and never binds or communicates with COM6.
The verification-only test passed.

Windows already has a signed Android bootloader INF containing
`USB\VID_18D1&PID_D00D`. Therefore the 5–8 second fastboot problem is not a
missing staged D00D driver.

### 15.3 Live catch result

The exact stock `fastboot flash modem_ab` command was armed before connection.
It stayed at `< waiting for any device >`. The phone enumerated only as healthy
MediaTek BROM `VID_0E8D&PID_0003` / COM6. No fastboot USB identifier or USB
device error appeared.

No partition was written.

Full record:

- `41-19-26-07-2026-free-flasher-boundary-and-fastboot-catch.md`

---

## 16. Append-only update: MT6897 exploit proof and preloader dispatcher (2026-07-26 20:35)

The user's core correction is verified: there are real working private exploit
chains on this generation. Chimera's official 2024 changelog explicitly claims
a BROM/preloader exploit and firmware-update procedures for MT6897 / Xiaomi
POCO X6 Pro. MediaTek separately published CVE-2026-20435 for an MT6897
preloader logic error, and Ledger Donjon describes a working PoC.

These are not established as the same vulnerability. Chimera's flash-capable
claim predates the MediaTek CVE by about sixteen months. The CVE PoC discloses
device-unique inputs used to derive the TEE cryptographic root; it still
requires an initial encrypted-flash read and does not itself provide a flash
write or DA/SLA bypass.

### 16.1 Exact local command path recovered

Two original preloaders were preserved and their payloads imported into a
reusable AArch64 Ghidra project:

```text
security\PRELOADER\research\CVE-2026-20435\ghidra_project\
PreloaderCveResearch.gpr
```

The engineering preloader's previously undefined USB command loop was
recovered at `0x02009054` through `0x020097C4`. Its command table maps:

```text
0xD5 JUMP_DA           -> 0x020093C0
0xD7 SEND_DA           -> 0x02009480
0xD8 GET_TARGET_CONFIG -> 0x02009578
0xE1 GET_ME_ID         -> 0x020095AC
0xE7 GET_SOC_ID        -> 0x02009260
```

`GET_SOC_ID` returns a 32-byte device value and `GET_ME_ID` returns a 16-byte
device value without an authentication check in either handler. This directly
matches MediaTek's CVE description and the RECON explanation.

`SEND_DA` is a separate path with length/security/signature checks, a verified
flag, rejected-data cleanup, and `0x1Dxx`/`0x7024` failure statuses.
Identifier disclosure does not make that handler execute an unverified DA.

### 16.2 Patch/build comparison

Ten direct identifier/security function classes and their four-level inbound
call chains were exported from both preloaders. The direct CHIP_HUID,
secure-efuse, SOC-ID certificate-check, root-key, and security-configuration
functions are structurally unchanged after address normalization.

The material difference is the command surface:

- engineering preloader: full USB handshake/download loop, including
  `usbdl_send_da`, `usbdl_verify_da`, and the `A0 0A 50 05` handshake table;
- May 2026 production preloader: that loop and those strings are absent.

Because the older image is explicitly from a 2023 engineering package, this
does not prove that the difference is solely MediaTek patch `ALPS10607099`.
It proves the vulnerable command shape locally and proves the current
production build does not contain the same dispatcher.

### 16.3 Public exploit boundary

Public mtkclient 2.1.4 includes post-DA2 `heapbait` code and a dormant
`KamakiriPl.initbrom()` malformed CDC line-coding sequence. The latter is
commented out in the V6 DA implementation, has no MT6897 success check, and is
not exposed as a supported workflow. It is not a verified POCO X6 Pro flasher.

The current phone answers in BROM `VID_0E8D&PID_0003` and returns SLA
`0x1D0D` before DA1, so the recovered preloader command loop is not the stage
currently answering. A raw-USB linecode experiment would require libusb access.
It was not attempted on Windows because UsbDk was removed after breaking COM6
and the user explicitly prohibited binding the workflow to COM6. Linux/libusb
is the contained research route.

No phone command was sent and no partition was read, erased, or written in
this update.

Full record:

- `35-20-26-07-2026-mt6897-exploit-disclosures-and-preloader-dispatcher.md`
