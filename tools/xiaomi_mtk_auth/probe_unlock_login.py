#!/usr/bin/env python3
"""Probe unlockApi serviceLogin with browser cookies; surface notificationUrl."""
from __future__ import annotations

import json
import re
from pathlib import Path

import requests

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "out"
SESS = ROOT / "sessions"
OUT.mkdir(exist_ok=True)
SESS.mkdir(exist_ok=True)

# Fresh browser cookies (user dump this session)
COOKIES = {
    "userId": "<USER_ID>",
    "cUserId": "<CUSER_ID>",
    "passToken": "<PASS_TOKEN>",
    "serviceToken": "<SERVICE_TOKEN>",
    "deviceId": "<STS_DEVICE_ID>",
    "passport_ph": "<PASSPORT_PH>",
    "passport_slh": "<PASSPORT_SLH>",
    "passportsecurity_ph": "<PASSPORTSECURITY_PH>",
    "passportsecurity_slh": "<PASSPORTSECURITY_SLH>",
    "pass_ua": "web",
    "uLocale": "en_US",
    "JSESSIONID": "<JSESSIONID>",
    "captchaToken": "<CAPTCHA_TOKEN>",
    "retrieveCaptchaToken": "<RETRIEVE_CAPTCHA_TOKEN>",
}


def parse_jsonp(text: str) -> dict:
    m = re.search(r"\{.*\}", text, re.S)
    if not m:
        return {"_raw": (text or "")[:800]}
    return json.loads(m.group(0))


def main() -> None:
    (SESS / "cookies_browser_new.json").write_text(
        json.dumps(COOKIES, indent=2), encoding="utf-8"
    )
    (SESS / "cookies_browser_new.txt").write_text(
        "; ".join(f"{k}={v}" for k, v in COOKIES.items()), encoding="utf-8"
    )

    s = requests.Session()
    s.headers.update(
        {
            "User-Agent": (
                "Mozilla/5.0 (Windows NT 10.0; Win64; x64) "
                "AppleWebKit/537.36 (KHTML, like Gecko) "
                "Chrome/120.0.0.0 Safari/537.36"
            ),
            "Accept": "application/json, text/plain, */*",
        }
    )
    for k, v in COOKIES.items():
        for domain in (".account.xiaomi.com", "account.xiaomi.com", ".xiaomi.com"):
            s.cookies.set(k, v, domain=domain, path="/")

    print("=== 1) serviceLogin unlockApi (_json=true) ===")
    r = s.get(
        "https://account.xiaomi.com/pass/serviceLogin",
        params={
            "sid": "unlockApi",
            "_json": "true",
            "passive": "true",
            "hidden": "false",
            "checkSafePhone": "true",
            "_locale": "en",
        },
        timeout=30,
    )
    print("HTTP", r.status_code)
    j = parse_jsonp(r.text)
    (OUT / "serviceLogin_live_new.json").write_text(
        json.dumps(j, indent=2), encoding="utf-8"
    )
    nu = j.get("notificationUrl") or ""
    print("code:", j.get("code"), "result:", j.get("result"), "desc:", j.get("description") or j.get("desc"))
    print("ssecurity:", j.get("ssecurity") or "(none)")
    print("psecurity:", j.get("psecurity") or "(none)")
    print("securityStatus:", j.get("securityStatus"))
    print("notificationUrl:", nu if nu else "(EMPTY)")
    if j.get("location"):
        print("location:", j["location"][:220])
    if nu:
        print("\n>>> OPEN THIS URL FOR IDENTITY / SMS <<<")
        print(nu)
        print("=== 1b) GET notificationUrl ===")
        rnu = s.get(nu, timeout=30, allow_redirects=True)
        print("status", rnu.status_code, "final", (rnu.url or "")[:250])
        (OUT / "notification_page.html").write_text(rnu.text or "", encoding="utf-8", errors="replace")
        if "authStart" in (rnu.url or "") or "identity" in (rnu.url or ""):
            print("Landed on identity flow page.")

    print("\n=== 2) serviceLogin browser-style (json=false) ===")
    r2 = s.get(
        "https://account.xiaomi.com/pass/serviceLogin",
        params={
            "sid": "unlockApi",
            "json": "false",
            "passive": "true",
            "hidden": "false",
            "_locale": "en",
            "checkSafePhone": "true",
        },
        timeout=30,
        allow_redirects=True,
    )
    print("HTTP", r2.status_code, "final:", (r2.url or "")[:250])
    if "authStart" in (r2.url or "") or "identity" in (r2.url or "").lower():
        print("Browser-style redirect is identity flow.")
    for m in re.finditer(r"https?://[^\s\"']+authStart[^\s\"']*", r2.text or ""):
        print("authStart in body:", m.group(0)[:250])

    print("\n=== 3) serviceLoginAuth2 passToken ===")
    for callback in (
        "https://unlock.update.miui.com/sts",
        "https://unlock.update.intl.miui.com/sts",
        "https://in-unlock.update.intl.miui.com/sts",
    ):
        r3 = s.post(
            "https://account.xiaomi.com/pass/serviceLoginAuth2",
            data={
                "user": COOKIES["userId"],
                "userId": COOKIES["userId"],
                "passToken": COOKIES["passToken"],
                "sid": "unlockApi",
                "_json": "true",
                "callback": callback,
                "qs": j.get("qs") or "",
                "_sign": j.get("_sign") or "",
            },
            timeout=30,
        )
        j3 = parse_jsonp(r3.text)
        host = callback.split("//", 1)[1].split("/", 1)[0]
        print(
            f"  {host}: code={j3.get('code')} "
            f"desc={j3.get('description') or j3.get('desc')} "
            f"ssecurity={bool(j3.get('ssecurity'))} "
            f"notificationUrl={bool(j3.get('notificationUrl'))} "
            f"location={bool(j3.get('location'))}"
        )
        if j3.get("notificationUrl"):
            print("    NU:", j3["notificationUrl"][:260])
        if j3.get("ssecurity"):
            print("    SS:", j3["ssecurity"])
        safe = host.replace(".", "_")
        (OUT / f"auth2_{safe}.json").write_text(
            json.dumps(j3, indent=2), encoding="utf-8"
        )

    # If we got ssecurity + location, follow STS for unlock serviceToken
    ss = j.get("ssecurity") or ""
    loc = j.get("location") or ""
    if ss and loc:
        print("\n=== 4) Follow STS location for unlock serviceToken ===")
        s4 = requests.Session()
        s4.headers["User-Agent"] = "XiaomiPCSuite"
        for k, v in COOKIES.items():
            s4.cookies.set(k, v)
        try:
            r4 = s4.get(loc, timeout=30, allow_redirects=True)
            print("STS status", r4.status_code, "final", (r4.url or "")[:180])
            st = None
            for c in s4.cookies:
                if c.name == "serviceToken":
                    print(f"  cookie serviceToken@{c.domain} len={len(c.value)}")
                    st = c.value
            if st:
                # update passport with live tokens
                passport = {
                    "user_id": COOKIES["userId"],
                    "pass_token": COOKIES["passToken"],
                    "service_token": st,
                    "ssecurity": ss,
                    "nonce": str(j.get("nonce") or ""),
                    "cookies": {
                        **COOKIES,
                        "serviceToken": st,
                        "userId": COOKIES["userId"],
                        "passToken": COOKIES["passToken"],
                    },
                    "sts_location": loc,
                    "login_meta": j,
                    "source": "probe_unlock_login_new_cookies",
                    "note": "STS followed; unlock serviceToken if domain set",
                }
                (SESS / "passport.json").write_text(
                    json.dumps(passport, indent=2), encoding="utf-8"
                )
                print("wrote sessions/passport.json with ssecurity + STS token")
        except Exception as e:
            print("STS error:", e)

    print("\n=== DONE ===")
    print("Saved: out/serviceLogin_live_new.json, sessions/cookies_browser_new.*")


if __name__ == "__main__":
    main()
