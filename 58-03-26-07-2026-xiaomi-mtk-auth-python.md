# Python Xiaomi MTK auth flow scripts

**Path:** `tools\xiaomi_mtk_auth\`  
**Based on:** `Mediatek V6\REVERSE\SERVERS_AND_REQUESTS.md` + `account_auth.exe` strings

## What was built

| Script | Purpose |
|--------|---------|
| `cli_auth_flow.py` | Passport import/login → nonce → userStatus → applyBind → ahaFlash |
| `cli_sla_challenge.py` | Local `SLA_Challenge*.dll` challenge/response |
| `cli_mtk_auth_session.py` | Challenge → local DLL + optional cloud ahaFlash |

Libs: `lib/passport.py`, `flash_api.py`, `sla_bridge.py`, `crypto_util.py`, `session_store.py`

## Protocol replicated

1. Xiaomi passport `sid=unlockApi`
2. `POST {unlock.update.*}/api/v2/nonce`
3. `POST …/api/v2/flash/userStatus` (`pcId`, `clientVersion`)
4. `POST …/api/v1/flash/applyBind` → `flashToken`
5. `POST …/api/v1/mtk/flash/ahaFlash` with `request=<hex challenge>`
6. Optional local SLA via DLL exports

Signing: HMAC over sorted `joinedStr`, default SHA1 + base64(ssecurity) as key  
Headers: `User-Agent: XiaomiPCSuite`, `Content-Type: application/x-www-form-urlencoded`

## Notes

- SLA DLLs are **32-bit** — need 32-bit Python for `cli_sla_challenge.py`
- Cloud APIs need a real Xiaomi session with flash rights for this ME_ID
- Next: import session tokens, get BROM challenge, run `cli_mtk_auth_session.py --cloud`
