# DO THIS — exact steps (POCO X6 Pro / duchamp)

You need **two things** eventually:
1. Xiaomi account tokens (only you can log in)
2. Phone in BROM (Vol Up + Vol Down + USB)

I can run all the scripts; I **cannot** invent your Xiaomi password/session.

---

## Part A — Xiaomi session (you do this once)

### Option A1 (easiest): use the pack’s LoginPro

1. Open folder:
   ```
   C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\mi\
   ```
2. Run **`LoginPro.exe`** (or **`account_auth.exe`** if that’s what you normally use).
3. Log in with your Xiaomi account (`sid=unlockApi` style unlock/flash login).
4. When logged in, we need these values from the session (any one method below).

### Grab tokens (pick one)

**Method 1 — if the tool shows debug / token fields**  
Copy:
- `userId`
- `ssecurity`
- `serviceToken` (and `passToken` if shown)

**Method 2 — browser**  
1. Browser → https://account.xiaomi.com → log in  
2. DevTools → Application → Cookies → `account.xiaomi.com`  
3. Note `userId`, `passToken`, `serviceToken` if present  
4. `ssecurity` often only appears after unlock-tool login (LoginPro is better)

### Import into our Python tool

Open **PowerShell**:

```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth

python cli_auth_flow.py import `
  --user-id PASTE_USERID `
  --ssecurity PASTE_SSECURITY `
  --service-token PASTE_SERVICE_TOKEN `
  --pass-token PASTE_PASSTOKEN
```

That writes:
```
C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\sessions\passport.json
```

Then:

```powershell
python cli_auth_flow.py status
python cli_auth_flow.py bind
```

If `status`/`bind` return JSON with code 0 / flashToken → cloud side works.

---

## Part B — Phone BROM (you + I)

1. Power phone **fully off**
2. On PC, start wait (I can run this for you):

```powershell
cd C:\mtkclient
$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH
python mtk.py gettargetconfig --skipwdt
```

3. Hold **Vol Up + Vol Down**, plug USB, keep holding ~3s  
4. You should see `CPU: MT6897` and ME_ID  

When mtkclient says **SLA required** / fails DA, we need the **challenge hex**.  
Until we hook capture automatically, use:

```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth
python cli_mtk_auth_session.py --challenge-hex YOUR_CHALLENGE_HEX --cloud
```

Or only cloud ahaFlash:

```powershell
python cli_auth_flow.py run --request-hex YOUR_CHALLENGE_HEX
```

Results go to:
```
C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\out\
  aha_result.bin
  sla_response.bin
```

---

## Part C — Flash attempt with result

```powershell
cd C:\mtkclient
$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH

python mtk.py printgpt `
  --loader C:\UnlockPOCOX6Pro\tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin `
  --preloader C:\UnlockPOCOX6Pro\tools\duchamp_kit\preloader_duchamp.bin `
  --auth C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\out\aha_result.bin `
  --skipwdt
```

Then re-enter BROM when it waits.

---

## Paths cheat-sheet

| What | Where |
|------|--------|
| Auth scripts | `C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\` |
| Start here | `...\xiaomi_mtk_auth\START_HERE.md` |
| Your session | `...\xiaomi_mtk_auth\sessions\passport.json` |
| Auth outputs | `...\xiaomi_mtk_auth\out\` |
| Xiaomi login UI | `C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\mi\LoginPro.exe` |
| account_auth | `...\Mediatek V6\mi\account_auth.exe` |
| SLA DLLs (32-bit!) | `...\Mediatek V6\SLA_Challenge1.dll` |
| Duchamp DA + PL | `C:\UnlockPOCOX6Pro\tools\duchamp_kit\` |
| mtkclient | `C:\mtkclient\` |
| RE / servers doc | `...\Mediatek V6\REVERSE\SERVERS_AND_REQUESTS.md` |

---

## What I need from you right now

Paste **any** of:

1. `userId` + `ssecurity` + `serviceToken` (best), or  
2. Say “session ready” after you ran `import` successfully, or  
3. Just say **“start BROM wait”** and plug the phone — I’ll run mtkclient and we’ll pair with auth after tokens exist.

Without (1)/(2), cloud auth cannot proceed. BROM checks can still run.
