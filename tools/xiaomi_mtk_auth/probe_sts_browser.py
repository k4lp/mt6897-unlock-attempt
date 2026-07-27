#!/usr/bin/env python3
"""Browser-faithful serviceLogin → STS → nonce using same Session."""
from __future__ import annotations

import base64
import hashlib
import hmac
import json
import re
import uuid
from pathlib import Path
from urllib.parse import urlencode

import requests

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "out"
SESS = ROOT / "sessions"


def pj(text: str) -> dict:
    m = re.search(r"\{.*\}", text, re.S)
    return json.loads(m.group(0)) if m else {}


def b64d(s: str) -> bytes:
    s = s.strip().replace("-", "+").replace("_", "/")
    s += "=" * ((-len(s)) % 4)
    return base64.b64decode(s)


def main() -> None:
    cookies = json.loads(
        (SESS / "cookies_browser_new.json").read_text(encoding="utf-8")
    )
    # Prefer latest passport passToken if rotated
    try:
        passport = json.loads((SESS / "passport.json").read_text(encoding="utf-8"))
        if passport.get("pass_token"):
            cookies["passToken"] = passport["pass_token"]
    except Exception:
        pass

    s = requests.Session()
    s.headers.update(
        {
            "User-Agent": (
                "Mozilla/5.0 (Windows NT 10.0; Win64; x64) "
                "AppleWebKit/537.36 (KHTML, like Gecko) "
                "Chrome/150.0.0.0 Safari/537.36"
            ),
            "Accept": (
                "text/html,application/xhtml+xml,application/xml;q=0.9,"
                "image/avif,image/webp,image/apng,*/*;q=0.8"
            ),
            "Accept-Language": "en-GB,en-US;q=0.9,en;q=0.8",
        }
    )
    # no web serviceToken
    for k in (
        "userId",
        "passToken",
        "cUserId",
        "deviceId",
        "passport_ph",
        "passport_slh",
        "passportsecurity_ph",
        "passportsecurity_slh",
        "JSESSIONID",
        "pass_ua",
        "uLocale",
    ):
        if k in cookies:
            for d in (".account.xiaomi.com", "account.xiaomi.com", ".xiaomi.com"):
                s.cookies.set(k, cookies[k], domain=d, path="/")

    print("=== serviceLogin ===")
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
    j = pj(r.text)
    print(
        "code",
        j.get("code"),
        "sec",
        j.get("securityStatus"),
        "ss",
        j.get("ssecurity"),
        "nu",
        (j.get("notificationUrl") or "")[:60],
    )
    ss = j.get("ssecurity") or ""
    loc = j.get("location") or ""
    if not loc:
        print("no location", json.dumps(j, indent=2)[:800])
        return

    print("=== STS browser-style ===")
    # Match user headers
    r2 = s.get(
        loc,
        headers={
            "Referer": "https://account.xiaomi.com/",
            "Sec-Fetch-Dest": "document",
            "Sec-Fetch-Mode": "navigate",
            "Sec-Fetch-Site": "cross-site",
            "Upgrade-Insecure-Requests": "1",
        },
        timeout=30,
        allow_redirects=True,
    )
    print("STS", r2.status_code, "body", repr((r2.text or "")[:80]))
    print("Set-Cookie header:", r2.headers.get("Set-Cookie", "")[:250])

    st = slh = ph = None
    for c in s.cookies:
        if c.name == "serviceToken" and c.domain and "unlock" in c.domain:
            st = c.value
            print("ST domain", c.domain, "len", len(c.value))
        if c.name == "unlockApi_slh":
            slh = c.value
        if c.name == "unlockApi_ph":
            ph = c.value
        if c.name == "serviceToken":
            print("any ST", c.domain, len(c.value))

    if not st:
        # fall back to user's captured token from earlier success
        user_st = "<SERVICE_TOKEN>"
        print("STS did not set ST; using user-captured ST + fresh ss if any")
        st = user_st
        slh = "<UNLOCKAPI_SLH>"
        ph = "<UNLOCKAPI_PH>"

    if not ss:
        print("No ssecurity in this login response — cannot sign")
        # still try cookie-only
        ss = ""

    print("ss", ss or "(none)", "st_len", len(st), "slh", slh, "ph", ph)

    # Save
    out = {
        "ssecurity": ss,
        "service_token": st,
        "unlockApi_slh": slh,
        "unlockApi_ph": ph,
        "login_meta": j,
        "sts_status": r2.status_code,
        "sts_body": r2.text,
    }
    (OUT / "browser_sts_session.json").write_text(
        json.dumps(out, indent=2), encoding="utf-8"
    )

    print("=== nonce attempts ===")
    base = "https://unlock.update.miui.com"
    cookie = f"serviceToken={st}; userId=<USER_ID>"
    if slh:
        cookie += f"; unlockApi_slh={slh}; unlockApi_ph={ph}"

    # list what cookies requests Session would send
    print("session cookies for unlock host:")
    for c in s.cookies:
        if c.domain and "unlock" in c.domain:
            print(" ", c.name, c.value[:40])

    headers_list = [
        {
            "User-Agent": "XiaomiPCSuite",
            "Content-Type": "application/x-www-form-urlencoded",
            "Cookie": cookie,
        },
        {
            "User-Agent": "Mozilla/5.0",
            "Content-Type": "application/x-www-form-urlencoded",
            "Cookie": cookie,
            "Referer": "https://unlock.update.miui.com/",
            "Origin": "https://unlock.update.miui.com",
        },
    ]

    rid = str(uuid.uuid4())
    params = {"clientId": "1", "r": rid, "sid": "unlockApi"}
    joined = "&".join(f"{k}={params[k]}" for k in sorted(params))
    sig = ""
    if ss:
        key = b64d(ss)
        sig = base64.b64encode(
            hmac.new(key, joined.encode(), hashlib.sha1).digest()
        ).decode()
        print("joined", joined, "sig", sig)

    for i, headers in enumerate(headers_list):
        for label, data, url in (
            ("nosign", params, base + "/api/v2/nonce"),
            (
                "sign",
                {**params, "sign": sig, "signature": sig, "clientSign": sig},
                base + "/api/v2/nonce",
            ),
            (
                "csignq",
                params,
                base + f"/api/v2/nonce?clientSign={requests.utils.quote(sig)}",
            ),
        ):
            if "sign" in label and not sig:
                continue
            r = requests.post(url, data=data, headers=headers, timeout=20)
            print(
                f"h{i}/{label}",
                r.status_code,
                "www",
                r.headers.get("WWW-Authenticate"),
                "body",
                repr((r.text or "")[:100]),
            )
            if r.status_code == 200 and (r.text or "").strip():
                (OUT / "nonce_success.json").write_text(r.text, encoding="utf-8")
                print("SUCCESS")
                # update passport
                if ss:
                    passport = {
                        "user_id": "<USER_ID>",
                        "pass_token": j.get("passToken")
                        or cookies.get("passToken", ""),
                        "service_token": st,
                        "ssecurity": ss,
                        "cookies": {
                            "userId": "<USER_ID>",
                            "serviceToken": st,
                            "passToken": j.get("passToken")
                            or cookies.get("passToken", ""),
                            "unlockApi_slh": slh or "",
                            "unlockApi_ph": ph or "",
                        },
                        "unlockApi_slh": slh or "",
                        "unlockApi_ph": ph or "",
                        "region": "cn",
                        "source": "probe_sts_browser_success",
                    }
                    (SESS / "passport.json").write_text(
                        json.dumps(passport, indent=2), encoding="utf-8"
                    )
                return

    # Also try using Session directly (cookies auto)
    if st:
        s.cookies.set(
            "serviceToken", st, domain=".unlock.update.miui.com", path="/"
        )
        s.cookies.set("userId", "<USER_ID>", domain=".miui.com", path="/")
        s.headers["User-Agent"] = "XiaomiPCSuite"
        s.headers["Content-Type"] = "application/x-www-form-urlencoded"
        r = s.post(
            base + "/api/v2/nonce",
            data={**params, "sign": sig} if sig else params,
            timeout=20,
        )
        print(
            "session-post",
            r.status_code,
            r.headers.get("WWW-Authenticate"),
            repr((r.text or "")[:100]),
        )


if __name__ == "__main__":
    main()
