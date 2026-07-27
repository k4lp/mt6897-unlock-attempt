#!/usr/bin/env python3
"""Obtain ssecurity then follow STS with browser headers; compare 401 cases."""
from __future__ import annotations

import base64
import hashlib
import hmac
import json
import re
import time
import uuid
from pathlib import Path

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

    # 1) Get ssecurity via cold login
    s = requests.Session()
    s.headers["User-Agent"] = "XiaomiPCSuite"
    for k in (
        "userId",
        "passToken",
        "cUserId",
        "deviceId",
        "passport_ph",
        "passport_slh",
        "passportsecurity_ph",
        "passportsecurity_slh",
    ):
        if k in cookies:
            s.cookies.set(k, cookies[k], domain=".account.xiaomi.com")
            s.cookies.set(k, cookies[k], domain="account.xiaomi.com")

    r = s.get(
        "https://account.xiaomi.com/pass/serviceLogin",
        params={
            "sid": "unlockApi",
            "_json": "true",
            "passive": "false",
            "hidden": "false",
            "checkSafePhone": "true",
            "_locale": "en_US",
        },
        timeout=30,
    )
    j = pj(r.text)
    print("login ss", j.get("ssecurity"), "loc", bool(j.get("location")))
    ss = j.get("ssecurity") or ""
    loc = j.get("location") or ""
    (OUT / "login_for_pair.json").write_text(json.dumps(j, indent=2), encoding="utf-8")

    st = None
    slh = ph = None
    if loc:
        # Follow with browser UA (what worked for STS)
        r2 = s.get(
            loc,
            headers={
                "User-Agent": (
                    "Mozilla/5.0 (Windows NT 10.0; Win64; x64) "
                    "AppleWebKit/537.36 (KHTML, like Gecko) "
                    "Chrome/150.0.0.0 Safari/537.36"
                ),
                "Referer": "https://account.xiaomi.com/",
                "Accept": "text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8",
                "Sec-Fetch-Site": "cross-site",
                "Sec-Fetch-Mode": "navigate",
                "Sec-Fetch-Dest": "document",
            },
            timeout=30,
            allow_redirects=True,
        )
        print("STS browser-UA", r2.status_code, repr((r2.text or "")[:80]))
        print("Set-Cookie:", (r2.headers.get("Set-Cookie") or "")[:200])
        for c in s.cookies:
            if c.name == "serviceToken" and c.domain and "unlock" in c.domain:
                st = c.value
            if c.name == "unlockApi_slh":
                slh = c.value
            if c.name == "unlockApi_ph":
                ph = c.value

    if not st:
        # Separate browser-style passive login for ST only
        print("fallback: passive login for ST")
        s3 = requests.Session()
        for k, v in cookies.items():
            if k == "serviceToken":
                continue
            s3.cookies.set(k, v, domain=".account.xiaomi.com")
        r3 = s3.get(
            "https://account.xiaomi.com/pass/serviceLogin",
            params={
                "sid": "unlockApi",
                "_json": "true",
                "passive": "true",
                "hidden": "false",
                "_locale": "en",
            },
            timeout=30,
        )
        j3 = pj(r3.text)
        loc3 = j3.get("location") or ""
        print("passive ss?", j3.get("ssecurity"), "loc", bool(loc3))
        if loc3:
            r4 = s3.get(
                loc3,
                headers={
                    "User-Agent": "Mozilla/5.0",
                    "Referer": "https://account.xiaomi.com/",
                },
                timeout=30,
            )
            print("passive STS", r4.status_code, repr((r4.text or "")[:60]))
            for c in s3.cookies:
                if c.name == "serviceToken" and c.domain and "unlock" in c.domain:
                    st = c.value
                if c.name == "unlockApi_slh":
                    slh = c.value
                if c.name == "unlockApi_ph":
                    ph = c.value

    print("FINAL ss", ss, "st_len", len(st or ""), "slh", slh, "ph", ph)
    if not st:
        raise SystemExit("no serviceToken")

    # Compare auth failures
    base = "https://unlock.update.miui.com/api/v2/nonce"
    params = {"r": str(uuid.uuid4()), "sid": "unlockApi", "clientId": "1"}
    joined = "&".join(f"{k}={params[k]}" for k in sorted(params))
    headers_base = {
        "User-Agent": "XiaomiPCSuite",
        "Content-Type": "application/x-www-form-urlencoded",
    }

    def try_cookie(label: str, cookie: str, body: dict | None = None) -> None:
        r = requests.post(
            base,
            data=body or params,
            headers={**headers_base, "Cookie": cookie},
            timeout=20,
        )
        print(
            label,
            r.status_code,
            "len",
            len(r.text or ""),
            "www",
            r.headers.get("WWW-Authenticate"),
            "body",
            repr((r.text or "")[:80]),
        )

    try_cookie("no-cookie", "")
    try_cookie("garbage-st", "serviceToken=AAAA; userId=<USER_ID>")
    try_cookie("st-only", f"serviceToken={st}")
    try_cookie("st-uid", f"serviceToken={st}; userId=<USER_ID>")
    try_cookie(
        "st-uid-slh",
        f"serviceToken={st}; userId=<USER_ID>; unlockApi_slh={slh}; unlockApi_ph={ph}",
    )

    if ss:
        key = b64d(ss)
        sig = base64.b64encode(
            hmac.new(key, joined.encode(), hashlib.sha1).digest()
        ).decode()
        try_cookie(
            "st-signed",
            f"serviceToken={st}; userId=<USER_ID>; unlockApi_slh={slh}; unlockApi_ph={ph}",
            {**params, "sign": sig, "signature": sig, "clientSign": sig},
        )
        # MAC header
        minutes = int(time.time() // 60)
        nonce = f"{uuid.uuid4().int % 10**18}:{minutes}"
        msg = f"{nonce}\nPOST\nunlock.update.miui.com\n/api/v2/nonce\n{joined}\n"
        mac = base64.b64encode(
            hmac.new(key, msg.encode(), hashlib.sha1).digest()
        ).decode()
        r = requests.post(
            base,
            data=params,
            headers={
                **headers_base,
                "Cookie": f"serviceToken={st}; userId=<USER_ID>",
                "Authorization": (
                    f'MAC access_token="{st}", nonce="{nonce}", mac="{mac}"'
                ),
            },
            timeout=20,
        )
        print(
            "mac-header",
            r.status_code,
            repr((r.text or "")[:80]),
            r.headers.get("WWW-Authenticate"),
        )

        # Save passport
        (SESS / "passport.json").write_text(
            json.dumps(
                {
                    "user_id": "<USER_ID>",
                    "pass_token": j.get("passToken") or cookies.get("passToken", ""),
                    "service_token": st,
                    "ssecurity": ss,
                    "psecurity": j.get("psecurity") or "",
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
                    "source": "probe_sts_ss_pair",
                    "login_meta": j,
                },
                indent=2,
            ),
            encoding="utf-8",
        )
        print("passport updated")

    # Control: bootloader endpoint
    fixed_key = bytes.fromhex(
        "10f29ff413c89c8de02349cb3eb9a5f510f29ff413c89c8de02349cb3eb9a5f5"
    )
    bl_msg = "POST\n/v1/unlock/applyBind\ndata={}&sid=miui_sec_android"
    bl_sig = hmac.new(fixed_key, bl_msg.encode(), hashlib.sha1).hexdigest()
    r = requests.post(
        "https://unlock.update.miui.com/v1/unlock/applyBind",
        data={"data": "{}", "sid": "miui_sec_android", "sign": bl_sig},
        headers={
            **headers_base,
            "Cookie": f"serviceToken={st}; userId=<USER_ID>",
        },
        timeout=20,
    )
    print("bl-control", r.status_code, repr((r.text or "")[:200]))


if __name__ == "__main__":
    main()
