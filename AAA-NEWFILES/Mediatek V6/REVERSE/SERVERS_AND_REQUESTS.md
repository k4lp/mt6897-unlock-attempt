# Mediatek V6 pack — servers & requests (string + export RE)

**Source:** `AAA-NEWFILES\Mediatek V6\`  
**Artifacts:** `REVERSE\strings\`, `REVERSE\network\`, `REVERSE\exports\`, `REVERSE\ghidra\`

This pack is **not pure stock SPFT**. It is SP Flash Tool V6 + **Xiaomi account/unlock client** + **third-party auth marketplaces** + **SLA_Challenge plugins**.

---

## 1. Binary roles

| Binary | Type | Role |
|--------|------|------|
| `SPFlashToolV6.exe` | native Qt | SPFT V6 UI/runtime; can call MTK flash API + optional cloud flash path |
| `flash.dll` | native | Core flash API (`flashtool_connect_device`, `flashtool_execute_command`, …) |
| `auth.exe` | **.NET** | Small auth helper / UI glue |
| `SLA_Challenge*.dll` | native | **SLA crypto plugins** (BROM/DA challenge response) |
| `mi\account_auth.exe` | native | **Xiaomi authorized-flash / unlock-tool client** (main network brain) |
| `mi\LoginPro.exe` | native | Xiaomi passport login UI (CEF/webview helper) |
| `imageChecker.dll` | native | Image/scatter verification |

### SLA exports (important)

**`SLA_Challenge-0.dll`**
- `SLA_Challenge`
- `SLA_Challenge_END`

**`SLA_Challenge-1.dll` / `SLA_Challenge.dll`**
- `DA_SLA_Challenge`
- `DA_SLA_Challenge_END`
- `SLA_Feature_Config`

**`SLA_Challenge1.dll`** (patched/extended)
- All of the above, plus:
- `_SLA_ChallengeEx@24`
- `_SLA_Challenge_End@8`
- `_can_flash@4`
- `_get_user_info@8`
- `_free_user_info@8`

Local SLA = call these with the device challenge blob. Online auth = Xiaomi/third-party HTTP below.

---

## 2. Servers they talk to

### A) Official-ish MediaTek (internal / telemetry style)

| Host | Port | Notes |
|------|------|--------|
| **`mcdat06.gcn.mediatek.inc`** | **8083** | MTK intranet-style host (`.inc` = internal). Likely **dead from public internet**. |

**Request seen in strings**
```
http://mcdat06.gcn.mediatek.inc:8083/api/flash/
```
- Method: HTTP (GET/POST via `QNetworkReply` — Qt network)
- Path: `/api/flash/`
- Used around timeout/datetime flash telemetry in SPFT V6

### B) Xiaomi passport (login)

| Host | Purpose |
|------|---------|
| **`https://account.xiaomi.com`** | Passport login |
| **`http://api.account.xiaomi.com`** | Account card / profile |

**Concrete endpoints (from `account_auth.exe` / `LoginPro.exe`)**

| Method (impl.) | URL | Purpose |
|----------------|-----|---------|
| Browser/POST flow | `https://account.xiaomi.com/pass/serviceLogin` | Start login |
| | `https://account.xiaomi.com/pass/serviceLogin?sid=**unlockApi**&json=false&passive=true&hidden=false&_locale=…&checkSafePhone=true` | Login for **unlockApi** service |
| | `https://account.xiaomi.com/pass/serviceLoginAuth2` | Auth step 2 / cookies |
| | `https://account.xiaomi.com/pass/loginStep2` | 2FA / step2 |
| | `https://account.xiaomi.com/pass/user/login/region` | Region |
| | `https://account.xiaomi.com/pass/getCode?icodeType?=login?` | Captcha/code |
| | `https://account.xiaomi.com/pass/logout` | Logout |
| | `https://account.xiaomi.com/pass/register…` | Register |
| | `https://account.xiaomi.com/pass/forgetPassword…` | Reset |
| | `http://api.account.xiaomi.com/pass/usersCard` | User card |

**Login identity / cookies (string field names)**
- `sid=unlockApi`
- `userId`, `passToken`, `serviceToken`, `ssecurity`, `nonce`, `step1Token`
- Cookie style: `userId=…; serviceToken=…; ick=…`
- Client id string: **`miui_unlocktool_client`**
- Also: `Client-Agent` / device UA patterns

### C) Xiaomi unlock / authorized flash API (the money endpoints)

Base hosts (regional):

| Host |
|------|
| **`https://unlock.update.miui.com`** |
| **`https://unlock.update.intl.miui.com`** |
| **`https://eu-unlock.update.intl.miui.com`** |
| **`https://in-unlock.update.intl.miui.com`** |
| **`https://ru-unlock.update.intl.miui.com`** |

**API paths (appended to those bases)**

| Path | Direction | Purpose |
|------|-----------|---------|
| **`/api/v2/nonce`** | client → server | Get server **nonce** for signed requests |
| **`/api/v2/flash/userStatus`** | client → server | PC bind / user certification status |
| **`/api/v1/flash/applyBind`** | client → server | Bind this PC to account for flash |
| **`/api/v1/flash/unbindPc`** | client → server | Unbind PC |
| **`/api/v1/flash/ahaFlash`** | client → server | **Apply authorized flash** (generic) |
| **`/api/v1/mtk/flash/ahaFlash`** | client → server | **MTK-specific authorized flash** (SLA/auth payload) |

**Exact request transport traced through the call graph**

Shared outer envelope:

- `sid=miui_unlocktool_client`
- nonce call: `r=<16 lowercase letters>`
- other calls: `data=<Json::StyledWriter payload>` and `nonce=<server nonce>`
- `sign=HMAC-SHA1(key="", "POST\n<path>\n<sorted outer form>")`, lowercase hex
- AES-128-CBC encrypt every outer value using Base64-decoded `ssecurity`,
  PKCS#7, IV `0102030405060708`; Base64-encode each ciphertext
- `signature=SHA1("POST&<path>&<sorted encrypted form>&<raw ssecurity>")`
  as a raw 20-byte digest
- curl URL-escape every value and POST as `application/x-www-form-urlencoded`
- no `clientSign` query parameter and no HTTP Authorization header

Exact headers:

- `User-Agent: XiaomiPCSuite`
- `Cookie: serviceToken=...;userId=...;unlockApi_slh=...;unlockApi_ph=...;`

Response order: AES/Base64 decrypt, Base64 decode, then JSON parse.

`/api/v2/flash/userStatus`:
- `pcId`
- `clientVersion`
- `clientId`

`/api/v1/flash/applyBind`:
- `pcId`
- `shopAddress`
- `shopPhone`
- `clientVersion`
- `clientId`
- response data contains boolean `apply`

`/api/v1/flash/ahaFlash` & `/api/v1/mtk/flash/ahaFlash`:
- `pcId`
- `flashToken=Base64(device challenge bytes)`
- `clientVersion`
- `clientId=mtkFlash` for MTK (`qcomFlash` for Qualcomm)
- `result` (often hex → bytes: `HexStringToBytes`)
- `descCN` / `descEN`
- This is where the **server-side signed auth / SLA material** for MTK flash is expected to come from

**Local SLA bridge (same binary)**
- `sla_challenge_service`
- `QueryAuthSignature code = %d, result_data = %s`
- `SLA_Challenge start LoopWrite sign_len = %d, sign_data = %s`
- `account_auth receive token:`
- `is_DA = true` / `is_DA = false`
- QueryAuthSignature flow: login/STS → nonce → **ahaFlash** → result bytes → device

### D) Third-party cracked/auth marketplaces (in SPFT UI strings)

| Host | Request |
|------|---------|
| **`https://matauthtool.com`** | `GET https://matauthtool.com/Api/V2/mtkfile/devices.xml` — device/model list for paid auth |
| **`https://user.matauthtool.com`** | `https://user.matauthtool.com/register.php` — account register |
| **`https://xiaomiauth.net`** | `https://xiaomiauth.net/apiv3/mtkengfile/` + `.zip` — **ENG file download by model** |
| **`https://xiaomiauth.org`** | `https://xiaomiauth.org/serverstatus` — health check |
| **`https://api.telegram.org`** | `.../bot…/sendMessage`, `getUpdates` — crack author notify channel |
| **`https://t.me/ammargsm`** | Telegram promo |

Context string:
```
https://xiaomiauth.net/apiv3/mtkengfile/ .zip
Invalid URL: Please select a model.
```

### E) Noise (not product API)

DigiCert CRL/OCSP, curl.haxx.se, openssl.org, adobe XMP, etc. — cert/runtime junk.

---

## 3. End-to-end request flow (as implemented)

```
[LoginPro / account_auth]
    │
    ├─1─ HTTPS account.xiaomi.com/pass/serviceLogin?sid=unlockApi
    ├─2─ serviceLoginAuth2  →  cookies: userId, serviceToken, passToken, ssecurity
    │
    ├─3─ POST {unlock.update.*}/api/v2/nonce
    │       body/query: clientId, sign, …
    │
    ├─4─ POST …/api/v2/flash/userStatus
    │       pcId, clientVersion, …
    │
    ├─5─ POST …/api/v1/flash/applyBind   (if not bound)
    │       → flashToken
    │
    └─6─ POST …/api/v1/mtk/flash/ahaFlash  (or /api/v1/flash/ahaFlash)
            flashToken + device/challenge material
            → signed result (hex) for SLA / auth_sv5 style payload

[SLA_Challenge*.dll]
    local: SLA_Challenge / DA_SLA_Challenge(challenge) → response
    or: use server signature from step 6 (QueryAuthSignature / LoopWrite)

[SPFlashToolV6 + flash.dll]
    local USB BROM/DA flash with auth file / SLA plugin loaded
    optional: GET/POST mcdat06…/api/flash/  (MTK internal; usually N/A)

[Third-party]
    GET matauthtool.com/Api/V2/mtkfile/devices.xml
    GET xiaomiauth.net/apiv3/mtkengfile/<model>.zip
```

---

## 4. What this means for POCO X6 Pro (duchamp)

1. **Generic `auth_sv5.auth` in the pack is not device-bound** — real flash auth is produced by **`/api/v1/mtk/flash/ahaFlash`** after Xiaomi login + PC bind, or by paid third-party services.
2. **SLA_Challenge DLLs are the local crypto interface** — especially `SLA_Challenge1.dll` with `_can_flash` / `_get_user_info` (looks like a cracked gate).
3. **`downloaded_file` under this pack is MT6789/emerald leftover** — ignore labels; network path does not depend on that scatter.
4. To get a working auth for ME_ID `<ME_ID>…` you need either:
   - Working Xiaomi **unlockApi** account + bind + ahaFlash for this device, or  
   - Third-party auth service that returns a matching auth/SLA blob, or  
   - Broken/cracked `SLA_Challenge1` that returns a valid signature offline (must be verified live).

---

## 5. Files generated under REVERSE/

```
REVERSE/
  SERVERS_AND_REQUESTS.md          ← this file
  network/
    network_iocs.json
    deep_iocs_by_file.txt
  strings/
    <each PE>.strings.txt
  exports/
    <dll>.exports.txt
  ghidra/
    imports/                       ← PE copies
    project/                       ← Ghidra project
    ghidra_scripts/DumpInteresting.py
    exports/                       ← decomp C (as headless finishes)
  decomp/
    auth_dotnet/                   ← .NET string/method dump
```

Ghidra headless **imports+analyzes** all key PEs; decompiler post-script dumps interesting functions to `ghidra/exports/*_decomp/*.c` when the run completes.
