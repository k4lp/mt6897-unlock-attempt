# Xiaomi MTK Auth Flow (Python)

Replica of the auth stack reverse-engineered from:

- `mi/account_auth.exe` (Xiaomi authorized flash / unlock-tool client)
- `mi/LoginPro.exe` (passport UI)
- `SLA_Challenge*.dll` (local SLA plugins)
- `SPFlashToolV6.exe` (third-party + SPFT shell)

Full server map: `AAA-NEWFILES/Mediatek V6/REVERSE/SERVERS_AND_REQUESTS.md`

## Install

```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth
pip install -r requirements.txt
Copy-Item config.example.json config.json
```

**SLA DLLs in the V6 pack are 32-bit.** Cloud auth (`cli_auth_flow.py`) works on 64-bit Python.
Local `cli_sla_challenge.py` needs **32-bit Python** to `LoadLibrary` `SLA_Challenge*.dll`.

## Flow (same as the EXE)

```
Passport (sid=unlockApi)
   → POST /api/v2/nonce
   → POST /api/v1/mtk/flash/ahaFlash
       JSON flashToken = Base64(device challenge bytes)
   → result bytes → SLA / mtkclient --auth
```

`userStatus` and `applyBind` are separate PC/account authorization operations.
`applyBind` returns an `apply` boolean; it does not supply the AHA `flashToken`.

Regional hosts: `unlock.update.miui.com` / `*.intl.miui.com` / eu|in|ru.

## Commands

### 1) Import session (recommended)

Password login often hits captcha. Prefer tokens from a logged-in browser / LoginPro:

```powershell
python cli_auth_flow.py import `
  --user-id YOUR_UID `
  --ssecurity BASE64_SSECURITY `
  --service-token SERVICE_TOKEN `
  --pass-token PASS_TOKEN
```

Or cookies file (`name=value; ...` or JSON):

```powershell
python cli_auth_flow.py import --user-id UID --ssecurity SS --cookie-file cookies.txt
```

### 2) Check bind status

```powershell
python cli_auth_flow.py status
python cli_auth_flow.py bind
```

### 3) Local SLA DLL

```powershell
python cli_sla_challenge.py `
  --dll "C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\SLA_Challenge1.dll" `
  --hex <CHALLENGE_HEX>
```

### 4) Cloud ahaFlash with challenge

```powershell
python cli_auth_flow.py aha --request-hex <CHALLENGE_HEX>
# or
python cli_mtk_auth_session.py --challenge-hex <CHALLENGE_HEX> --cloud
```

Outputs land in `out/`:
- `aha_flash.json`, `aha_result.bin`
- `sla_response.bin`

### 5) Hand to mtkclient

If `aha_result.bin` looks like an `auth_sv5` / signature blob:

```powershell
cd C:\mtkclient
$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH
python mtk.py printgpt `
  --loader C:\UnlockPOCOX6Pro\tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin `
  --preloader C:\UnlockPOCOX6Pro\tools\duchamp_kit\preloader_duchamp.bin `
  --auth C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\out\aha_result.bin `
  --skipwdt
```

## Signing notes

The request protocol is now traced through the executable rather than inferred:

- Plain outer fields use `sid=miui_unlocktool_client`.
- `sign` is lowercase empty-key HMAC-SHA1 over
  `POST\n<path>\n<sorted plain key=value form>`.
- Every outer value is AES-128-CBC encrypted with the Base64-decoded
  `ssecurity`, PKCS#7 padding, and IV `0102030405060708`, then Base64 encoded.
- `signature` is the raw 20-byte SHA1 digest of
  `POST&<path>&<sorted encrypted form>&<raw ssecurity>`.
- The raw digest and encrypted values are curl-style URL escaped in the POST
  body. There is no `clientSign` query parameter.
- Cookies are exactly `serviceToken`, `userId`, `unlockApi_slh`, and
  `unlockApi_ph`.
- MTK uses `clientId=mtkFlash`; this binary is version `6.3.706.22`.
- Responses are AES-decrypted, Base64-decoded, then parsed as JSON.

An empty HTTP 401 with `Basic realm="default"` occurs before application JSON
processing. Changing hash algorithms or adding Basic/MAC/Bearer headers does
not reproduce this client and should not be retried.

## Honest limits

- Xiaomi only returns a useful `ahaFlash` result if the account is **allowed** to authorized-flash that device.
- Local `SLA_Challenge1.dll` may be cracked (`_can_flash`) but still need a valid signature for production silicon.
- This pack’s generic `auth_sv5.auth` is **not** ME_ID-bound; cloud/DLL output is what matters.

## Layout

```
tools/xiaomi_mtk_auth/
  cli_auth_flow.py          # passport + nonce/status/bind/aha
  cli_sla_challenge.py      # SLA DLL only
  cli_mtk_auth_session.py   # challenge → local + optional cloud
  lib/
    passport.py
    flash_api.py
    sla_bridge.py
    crypto_util.py
    session_store.py
  sessions/passport.json
  out/
```
