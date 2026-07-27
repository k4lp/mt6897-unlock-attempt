# unlockApi notificationUrl returned (identity still required)

**When:** 2026-07-26 (tomorrow session resume)  
**Phase:** 1 — unlockApi identity (INSTRUCTION_2)

## What we did
1. Read `README.txt` → `TOMORROW_AI_HANDOFF.md` → `INSTRUCTION_2.md`.
2. User pasted fresh browser cookies (account.xiaomi.com).
3. Saved to `tools\xiaomi_mtk_auth\sessions\cookies_browser_new.json`.
4. Ran `probe_unlock_login.py` → `serviceLogin?sid=unlockApi&_json=true`.

## Result (matches yesterday’s stuck point)

| Check | Result |
|-------|--------|
| HTTP serviceLogin | 200 |
| code / result | 0 / ok |
| **securityStatus** | **1** (identity required) |
| **ssecurity** | empty (not issued yet) |
| **notificationUrl** | **present** → `.../fe/service/identity/authStart?sid=unlockApi&context=...` |
| Browser-style serviceLogin | redirects to same authStart |
| Auth2 with passToken alone | **70016** 登录验证失败 (CN STS) / 10025 bad callback (intl) |

This is exactly what `HOPE_AND_FULL_STORY.md` Phase G and `INSTRUCTIONS_FOR_AI.md` §6 described: web login OK, unlockApi needs **identity/authStart + SIM**.

Earlier on-disk `serviceLogin_live.json` had empty notificationUrl + a candidate ssecurity — those were **not** a completed unlock session (status still 401; note said unconfirmed). Real gate is still authStart.

## Files
- `tools\xiaomi_mtk_auth\out\serviceLogin_live_new.json`
- `tools\xiaomi_mtk_auth\out\OPEN_THIS_notificationUrl.txt`
- `tools\xiaomi_mtk_auth\out\notification_page.html`
- `tools\xiaomi_mtk_auth\sessions\passport.json` — ssecurity cleared; notificationUrl stored

## Next (human)
1. SIM for account **<USER_ID>** in a phone that gets SMS.
2. Open the notificationUrl (or LoginPro) while browser is logged in.
3. Complete SMS / verify.
4. Capture real **ssecurity** (+ unlock serviceToken) → import → status/bind.
