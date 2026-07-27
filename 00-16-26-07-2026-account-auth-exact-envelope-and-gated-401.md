# account_auth exact remote-auth envelope and gated 401

## Outcome

`account_auth.exe` and `LoginPro.exe` are imported into the reusable Ghidra
project under `AAA-NEWFILES\Mediatek V6\REVERSE\ghidra\focused_project`.
Protocol-focused decompilation can be regenerated at will using the commands in
`ghidra\README.md`.

The Python flash client now reproduces the `account_auth.exe` request envelope.
A single controlled `POST /api/v2/nonce` with the paired unlock STS session
still returned an empty HTTP 401 with `WWW-Authenticate: Basic realm="default"`.
The response is an upstream gate rejection; it contains no application JSON.

## Queries fired and results

No Salesforce org or Salesforce metadata is involved, so no SOQL or Tooling API
query applies.

Read-only local analysis:

- Ghidra 12.1.2 imported and analyzed both x86 PE files.
- Eight LoginPro protocol functions and the full account_auth request chain were
  decompiled.
- PE version metadata identifies `account_auth.exe` as `6.3.706.22`.
- The current passport store contains a paired `ssecurity`, unlock-domain
  `serviceToken`, `unlockApi_slh`, and `unlockApi_ph`.
- The browser cookie file predates the stored STS pair; a repeat passport/STS
  login was therefore not issued.

Controlled remote verification:

- URL: `https://unlock.update.miui.com/api/v2/nonce`
- Form fields: `r`, `sid`, `sign`, `signature`
- Result: HTTP 401, zero-byte body, Basic realm `default`
- No status, bind, AHA, DA, or flash request followed the failed nonce.

## Execution path trace

### LoginPro

- `FUN_004016f0`: Xiaomi passport service-login URLs.
- `FUN_00403d30`: `\\.\Pipe\loginpro` IPC.
- `FUN_00429a50`: `XiaomiPCSuite` / `MITUNES` web request setup.

### account_auth remote transport

1. `FUN_004508f0` creates nonce outer fields:
   `sid=miui_unlocktool_client`, `r=<16 lowercase letters>`.
2. `FUN_00453f90` / `FUN_00450720` creates lowercase `sign`:
   empty-key HMAC-SHA1 of
   `POST\n<path>\n<sorted plain key=value form>`.
3. Nonce-dependent calls add `sid`, JsonCpp `StyledWriter` `data`, and the
   server `nonce`.
4. `FUN_00448430` / `FUN_0044cb60` AES-128-CBC encrypts every outer value:
   key is Base64-decoded `ssecurity`; IV is `0102030405060708`; padding is
   PKCS#7; ciphertext is Base64 encoded.
5. `FUN_00448a60` creates raw 20-byte `signature`:
   SHA1 of
   `POST&<path>&<sorted encrypted key=value form>&<raw ssecurity>`.
6. `FUN_00447d40` curl-escapes all form values.
7. `FUN_004482b0` emits only `User-Agent: XiaomiPCSuite` and:
   `serviceToken`, `userId`, `unlockApi_slh`, `unlockApi_ph` cookies.
8. `FUN_00448030` posts the form. Its curl options do not set HTTP Basic,
   Bearer, MAC, or any other Authorization header.
9. `FUN_004540c0` decrypts the HTTP response, Base64-decodes it, then parses
   JSON.

### Endpoint payloads

- `userStatus`: `pcId`, `clientVersion`, `clientId`
- `applyBind`: `pcId`, `shopAddress`, `shopPhone`, `clientVersion`, `clientId`
- `unbindPc`: `pcId`, `clientVersion`, `clientId`
- `ahaFlash`: `pcId`, `flashToken`, `clientVersion`, `clientId`

MTK uses `clientId=mtkFlash`; Qualcomm uses `qcomFlash`.
`flashToken` in AHA is Base64 of the device challenge bytes. `applyBind`
returns an `apply` boolean and is not the source of that challenge field.

`pcId` is lowercase MD5 of `device0` followed by the first adapter MAC rendered
as uppercase hexadecimal.

## Reuse check

Existing `crypto_util.py`, `flash_api.py`, CLI entry points, passport session
store, and Ghidra project were reused. No parallel auth client or helper layer
was introduced. Earlier speculative `sign_params` remains only so historical
probe scripts stay reproducible; the production flash path no longer uses it.

## Surgical diff

- Added exact inner HMAC, AES value encryption/decryption, raw SHA1 transport
  signature, and binary-safe curl-style form escaping.
- Corrected nonce fields, JsonCpp payload envelope, exact cookie header,
  response decoding, MTK client ID, client version, PC ID seed, and AHA
  challenge encoding.
- Removed the fake `clientSign` query and the incorrect `request` JSON field.
- Removed the incorrect applyBind-to-flashToken dependency from cloud AHA CLI
  execution.
- Added reusable headless Ghidra scripts, focused exports, and a LoginPro
  regeneration command.

## Verify-before-deploy

- Python compile check: passed.
- Offline protocol vector: passed for path-bound inner HMAC, AES round trip,
  raw signature escaping, exact nonce fields, JsonCpp formatting, and
  path-bound transport digest.
- Controlled nonce request: exact request reached the CN host and was rejected
  by the upstream Basic gate.
- No deployment, DA handshake, partition read, or flash operation was run.

## Remote-auth conclusion

The protocol reconstruction task is closed. The endpoint rejection occurs
before application response processing, and the original binary contains no
missing HTTP Authorization option to reproduce. The 401 response does not
identify whether admission is controlled by Xiaomi account entitlement,
workstation/network allowlisting, or retirement of this legacy service route.
A successful request from an admitted MiFlash/account environment is required
to distinguish those server-side policies.
