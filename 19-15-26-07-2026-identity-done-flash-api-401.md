# Identity done; unlock session live; flash `/api/*` still 401

**When:** 2026-07-26  
**Phase:** 1 complete → 2 blocked on flash API auth format/privilege

## Wins (PHASE 1)

1. User completed **verifyPhone** identity for `sid=unlockApi`.
2. Browser STS hit `https://unlock.update.miui.com/sts` → **200** and set:
   - `serviceToken` on `.unlock.update.miui.com`
   - `unlockApi_slh`, `unlockApi_ph`
3. Cold `serviceLogin` **without** web `serviceToken` cookie returns real **`ssecurity`** after identity (`securityStatus=0`, empty `notificationUrl`).
4. Matched session saved in `tools\xiaomi_mtk_auth\sessions\passport.json`:
   - `ssecurity` present (rotates per login)
   - unlock `service_token` present
   - `region: cn`

### How to re-obtain ssecurity (important)

Do **not** include the browser web `serviceToken` from `account.xiaomi.com` when calling:

```
GET https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&_json=true&...
```

Only `userId` + `passToken` (+ passport_* cookies). Then follow `location` STS with a **browser User-Agent** (XiaomiPCSuite alone sometimes got STS 401).

Script: `tools\xiaomi_mtk_auth\probe_sts_ss_pair.py` / `finish_session_and_status.py`.

## Control experiment (proves cookie works)

| Endpoint | Result |
|----------|--------|
| `POST /v1/unlock/applyBind` (bootloader bind API) | **HTTP 200** JSON `code=10001` signature fail (expected with dummy body) |
| `POST /api/v2/nonce` (flash auth API) | **HTTP 401** empty body, `WWW-Authenticate: Basic realm="default"` |
| All `/api/v1/flash/*` and `/api/v1/mtk/flash/*` | same empty **401** |

So: unlock **serviceToken is accepted** by the host for `/v1/unlock/*`, but **`/api/*` flash surface rejects every combo we tried** (cookie-only, HMAC joinedStr, MAC Authorization header, Basic uid:token, Bearer, body credentials, multiple hosts/clientIds).

## What is NOT the problem anymore

- SIM / identity / `notificationUrl` / `authStart`
- Missing `ssecurity` in session file
- Missing unlock-domain `serviceToken`
- UsbDk / BROM rediscovery

## Current blocker (PHASE 2)

**Cloud authorized-flash API** (`/api/v2/nonce` → userStatus → applyBind → ahaFlash) does not accept our session the way we sign/send it.

Likely causes (ordered):

1. **Request signing/layout still wrong** for MiFlash `account_auth` (need live capture or deeper RE of `account_auth.exe`, not bootloader fixed-key scheme).
2. **Account not certified** for PC authorized flash (consumer account may get hard 401 on `/api/*` only).
3. Extra client gate (headers/cert) not yet rediscovered.

Bootloader fixed HMAC key (`10f29ff4…`) is a **different API** (`/v1/unlock/*`) and does **not** unlock `/api/v2/nonce`.

## Next actions

1. Capture a **real** `account_auth.exe` / MiFlash auth request (Fiddler/mitm) after LoginPro login — compare headers/body/sign to our client.
2. Deeper reverse of `account_auth.exe` signing around `joinedStr` / `clientSign`.
3. Parallel: install **32-bit Python** and exercise `SLA_Challenge1.dll` on a live BROM challenge (local path).
4. Do not re-bruteforce DAs; do not treat emerald pack as duchamp ROM.

## Files touched

- `sessions\passport.json` — live ssecurity + unlock serviceToken
- `sessions\cookies_browser_new.json` — browser dump
- `out\serviceLogin_live_new.json`, `OPEN_THIS_notificationUrl.txt` (earlier)
- Probes: `probe_unlock_login.py`, `import_sts_session.py`, `probe_sts_ss_pair.py`, `probe_api_paths.py`, `probe_basic_auth.py`, …
