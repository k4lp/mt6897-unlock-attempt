# INSTRUCTION_2 — Tomorrow morning: SIM + unlockApi identity (HUMAN + AI)

**Status:** THIS IS THE CURRENT BLOCKER.  
**AI:** After reading `TOMORROW_AI_HANDOFF.md`, use this for PHASE 1 only.  
**Human:** You need the SIM that receives SMS for Xiaomi account **userId `<USER_ID>`**.

---

## 1. Situation in plain language

You already logged into **xiaomi.com in a browser**. Those cookies prove the account works.

Flashing this phone the “authorized Xiaomi/MTK” way needs a **different kind of login**:

- Service name: **`unlockApi`**
- Special secret after that login: **`ssecurity`**
- Xiaomi often forces **SMS verification to the phone number on the account**

You opened:

```text
https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&json=false&passive=true&hidden=false&_locale=en&checkSafePhone=true
```

**That is the correct page.** You are not lost. You are waiting on **SIM/SMS**, which you said is only available in the **morning**.

We already tried automation with your browser cookies:

| Attempt | Result |
|---------|--------|
| Web cookies saved | Yes → `tools\xiaomi_mtk_auth\sessions\` |
| Convert web login → unlockApi ssecurity | **Failed** |
| Error | `70016` 登录验证失败 / identity `authStart` |
| Call flash APIs without ssecurity | **401** |

So **tomorrow morning is not “start over.”** It is **finish this page with the SIM**, then hand `ssecurity` to the scripts.

---

## 2. What you will do tomorrow morning (exact order)

### Step 0 — Prepare

- [ ] SIM for this Xiaomi account is in a phone that can show SMS.
- [ ] That phone has signal.
- [ ] PC is on; project still at `C:\UnlockPOCOX6Pro\`.
- [ ] Do **not** delete `tools\xiaomi_mtk_auth\sessions\`.

### Step 1 — Log into Xiaomi on PC (browser)

1. Open Chrome/Edge.
2. Go to: `https://account.xiaomi.com`
3. Log in as the same account (userId **<USER_ID>** if prompted).
4. Confirm you are logged in (account page loads).

### Step 2 — Start unlockApi login (the stuck page — finish it)

1. Open this URL (copy exactly):

```text
https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&json=false&passive=true&hidden=false&_locale=en&checkSafePhone=true
```

2. If it asks for phone / SMS / “verify it’s you”:
   - Use the phone that has the SIM
   - Enter the code
   - Complete every step until the page **leaves** the verify loop or shows success/redirect

3. Optional but often easier: use LoginPro instead of browser:

```text
C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\mi\LoginPro.exe
```

- Log in with the same account
- Complete SMS there
- Same goal: fully authorized for unlock/flash tools

### Step 3 — Capture `ssecurity` (the prize)

You need a string literally called **`ssecurity`** (long base64-looking value).

**Ways to get it:**

**A) Network tab (browser)**  
1. F12 → Network  
2. Retry the unlockApi login  
3. Find responses from `serviceLoginAuth2` or redirects containing JSON  
4. Look for `"ssecurity":"..."`  
5. Copy the value  

**B) LoginPro / account_auth**  
If the tool shows tokens or debug logs after login, copy `ssecurity` and any new `serviceToken`.

**C) Paste to AI**  
You can paste only:
- `ssecurity`
- `serviceToken` (if new)
- `passToken` (optional if still valid)
- confirm `userId` is still `<USER_ID>`

(Prefer not to paste full secrets into public places forever; local import is enough.)

### Step 4 — Import into our Python tool

Open **PowerShell**:

```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth

python cli_auth_flow.py import `
  --user-id <USER_ID> `
  --ssecurity PASTE_SSECURITY_HERE `
  --service-token PASTE_SERVICE_TOKEN_HERE `
  --pass-token PASTE_PASSTOKEN_HERE
```

This updates:

```text
C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\sessions\passport.json
```

**Verify:** open that file and confirm `"ssecurity"` is **not** `""`.

### Step 5 — Prove cloud auth works

```powershell
cd C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth
python cli_auth_flow.py status
python cli_auth_flow.py bind
```

**Good signs:**
- No crash “ssecurity missing”
- JSON responses
- Possibly `flashToken` after bind

**Bad signs:**
- Still 401 → signing/region/client_id tweak (AI handles; see handoff)
- “Not certified” / no rights → account may not be allowed to authorized-flash (AI documents; try SLA DLL path)

### Step 6 — Tell the AI

Say exactly:

```text
session ready, ssecurity set
```

Then the AI must continue **PHASE 2–3** in `TOMORROW_AI_HANDOFF.md` (bind already maybe done → BROM → ahaFlash → printgpt).

---

## 3. What the AI does after you say “session ready”

**Do not start a new architecture.** Execute:

1. Confirm ssecurity in `passport.json`
2. `status` + `bind` if not already clean
3. Start mtkclient BROM wait with PATH set
4. You: Vol Up+Down + USB
5. ahaFlash with challenge if needed
6. printgpt with:
   - loader: `tools\duchamp_kit\DA_DUCHAMP_OS1.0.12.0.bin`
   - preloader: `tools\duchamp_kit\preloader_duchamp.bin`
   - auth: `tools\xiaomi_mtk_auth\out\aha_result.bin`
7. Write findings md

Full command block is in `TOMORROW_AI_HANDOFF.md` PART D.

---

## 4. Parallel optional: BROM-only (does not replace SIM)

If you want to test the cable while waiting for nothing else:

```powershell
powershell -ExecutionPolicy Bypass -File C:\UnlockPOCOX6Pro\WAIT_BROM.ps1
```

Or ask AI to “start BROM wait”.  
That only reconfirms the phone still enters BROM. **It does not unlock SLA.**

---

## 5. What NOT to do tomorrow morning

- Do not factory-reset the account randomly mid-flow  
- Do not delete `sessions\passport.json`  
- Do not start “try every DA again” instead of finishing identity  
- Do not use the emerald/MT6789 files in `Mediatek V6\downloaded_file` as stock ROM for this phone  
- Do not expect web-only cookies to suddenly produce ssecurity without SMS  

---

## 6. Success definition for THIS document

**INSTRUCTION_2 is DONE when:**

1. SIM verification completed for unlockApi  
2. `ssecurity` is stored in `tools\xiaomi_mtk_auth\sessions\passport.json`  
3. `cli_auth_flow.py status` runs without “ssecurity missing”  

Then hand off to `TOMORROW_AI_HANDOFF.md` PHASE 2+.

---

## 7. Paths cheat-sheet

| What | Path |
|------|------|
| This file | `C:\UnlockPOCOX6Pro\INSTRUCTION_2.md` |
| AI handoff | `C:\UnlockPOCOX6Pro\TOMORROW_AI_HANDOFF.md` |
| Auth scripts | `C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\` |
| Session file | `C:\UnlockPOCOX6Pro\tools\xiaomi_mtk_auth\sessions\passport.json` |
| LoginPro | `C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\mi\LoginPro.exe` |
| account_auth | `C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\mi\account_auth.exe` |
| unlockApi URL | `https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&json=false&passive=true&hidden=false&_locale=en&checkSafePhone=true` |

---

**Bottom line for you:** Morning + SIM → finish that unlockApi page → get **ssecurity** → import → say **session ready**. Everything else is already built.
