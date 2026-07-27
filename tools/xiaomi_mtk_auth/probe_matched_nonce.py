#!/usr/bin/env python3
"""Get matched ssecurity+STS token, then try more nonce variants."""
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

    j = None
    for attempt in range(5):
        r = s.get(
            "https://account.xiaomi.com/pass/serviceLogin",
            params={
                "sid": "unlockApi",
                "_json": "true",
                "passive": "false",
                "hidden": "false",
                "_locale": "en_US",
            },
            timeout=30,
        )
        j = pj(r.text)
        print(
            "attempt",
            attempt,
            "ss",
            j.get("ssecurity"),
            "sec",
            j.get("securityStatus"),
            "loc",
            bool(j.get("location")),
            "nu",
            bool(j.get("notificationUrl")),
        )
        if j.get("ssecurity") and j.get("location") and not j.get("notificationUrl"):
            break
        time.sleep(0.5)

    if not j or not j.get("ssecurity") or not j.get("location"):
        print("FAIL login payload:", json.dumps(j or {}, indent=2)[:600])
        raise SystemExit(1)

    ss = j["ssecurity"]
    loc = j["location"]
    r2 = s.get(
        loc,
        headers={
            "Referer": "https://account.xiaomi.com/",
            "User-Agent": (
                "Mozilla/5.0 (Windows NT 10.0; Win64; x64) "
                "AppleWebKit/537.36 (KHTML, like Gecko) "
                "Chrome/150.0.0.0 Safari/537.36"
            ),
        },
        timeout=30,
    )
    print("STS", r2.status_code, (r2.text or "")[:60])
    st = None
    slh = ph = None
    for c in s.cookies:
        if c.name == "serviceToken" and c.domain and "unlock" in c.domain:
            st = c.value
        if c.name == "unlockApi_slh":
            slh = c.value
        if c.name == "unlockApi_ph":
            ph = c.value
    if not st:
        print("no unlock serviceToken")
        for c in s.cookies:
            print(" ", c.name, c.domain, len(c.value))
        raise SystemExit(1)

    print("MATCHED ss=", ss, "st_len=", len(st), "slh=", slh, "ph=", ph)
    (OUT / "matched_session.json").write_text(
        json.dumps(
            {
                "ssecurity": ss,
                "service_token": st,
                "unlockApi_slh": slh,
                "unlockApi_ph": ph,
                "login": j,
            },
            indent=2,
        ),
        encoding="utf-8",
    )
    # update passport
    passport = {
        "user_id": "<USER_ID>",
        "pass_token": j.get("passToken") or cookies.get("passToken", ""),
        "service_token": st,
        "ssecurity": ss,
        "psecurity": j.get("psecurity") or "",
        "cookies": {
            "userId": "<USER_ID>",
            "serviceToken": st,
            "passToken": j.get("passToken") or cookies.get("passToken", ""),
            "unlockApi_slh": slh or "",
            "unlockApi_ph": ph or "",
            "deviceId": cookies.get("deviceId", ""),
        },
        "unlockApi_slh": slh or "",
        "unlockApi_ph": ph or "",
        "region": "cn",
        "source": "probe_matched_nonce",
        "note": "matched ssecurity + STS serviceToken same flow",
    }
    (SESS / "passport.json").write_text(
        json.dumps(passport, indent=2), encoding="utf-8"
    )

    key = b64d(ss)
    fixed_key = bytes.fromhex(
        "10f29ff413c89c8de02349cb3eb9a5f510f29ff413c89c8de02349cb3eb9a5f5"
    )
    uid = "<USER_ID>"
    base = "https://unlock.update.miui.com"
    rid = str(uuid.uuid4())
    params = {"r": rid, "sid": "unlockApi", "clientId": "1"}
    joined = "&".join(f"{k}={params[k]}" for k in sorted(params))

    def post(label: str, path: str, body: dict, cookie: str | None = None) -> None:
        headers = {
            "User-Agent": "XiaomiPCSuite",
            "Content-Type": "application/x-www-form-urlencoded",
            "Cookie": cookie
            or f"serviceToken={st}; userId={uid}"
            + (f"; unlockApi_slh={slh}; unlockApi_ph={ph}" if slh else ""),
        }
        r = requests.post(base + path, data=body, headers=headers, timeout=20)
        print(
            label,
            r.status_code,
            repr((r.text or "")[:140]),
            "www=",
            r.headers.get("WWW-Authenticate"),
        )
        if r.status_code == 200 and (r.text or "").strip():
            (OUT / "nonce_success.json").write_text(r.text, encoding="utf-8")
            print("SUCCESS", label)

    sig_b64 = base64.b64encode(
        hmac.new(key, joined.encode(), hashlib.sha1).digest()
    ).decode()
    sig_hex = hmac.new(key, joined.encode(), hashlib.sha1).hexdigest()
    path_msg = f"POST\n/api/v2/nonce\n{joined}"
    path_sig = base64.b64encode(
        hmac.new(key, path_msg.encode(), hashlib.sha1).digest()
    ).decode()
    fixed_msg = f"POST\n/api/v2/nonce\ndata={joined}"
    fixed_sig = hmac.new(fixed_key, fixed_msg.encode(), hashlib.sha1).hexdigest()

    post("A-ss-joined-b64", "/api/v2/nonce", {**params, "sign": sig_b64})
    post("B-ss-joined-hex", "/api/v2/nonce", {**params, "sign": sig_hex})
    post("C-ss-path-b64", "/api/v2/nonce", {**params, "sign": path_sig})
    post("D-fixed-bl", "/api/v2/nonce", {**params, "sign": fixed_sig})
    post("E-nosign", "/api/v2/nonce", params)
    post(
        "F-clientSign-q",
        f"/api/v2/nonce?clientSign={requests.utils.quote(sig_b64)}",
        params,
    )

    # bootloader endpoint control: should return JSON not empty if cookie works
    bl_msg = "POST\n/v1/unlock/applyBind\ndata={}&sid=miui_sec_android"
    bl_sig = hmac.new(fixed_key, bl_msg.encode(), hashlib.sha1).hexdigest()
    post(
        "G-bl-applyBind",
        "/v1/unlock/applyBind",
        {"data": "{}", "sid": "miui_sec_android", "sign": bl_sig},
    )

    # jar-managed cookies
    s2 = requests.Session()
    s2.headers.update(
        {
            "User-Agent": "XiaomiPCSuite",
            "Content-Type": "application/x-www-form-urlencoded",
        }
    )
    s2.cookies.set("serviceToken", st, domain=".unlock.update.miui.com", path="/")
    s2.cookies.set("userId", uid, domain=".miui.com", path="/")
    if slh:
        s2.cookies.set(
            "unlockApi_slh", slh, domain=".unlock.update.miui.com", path="/"
        )
        s2.cookies.set(
            "unlockApi_ph", ph or "", domain=".unlock.update.miui.com", path="/"
        )
    r = s2.post(
        base + "/api/v2/nonce",
        data={**params, "sign": sig_b64, "signature": sig_b64},
        timeout=20,
    )
    print(
        "H-jar",
        r.status_code,
        repr((r.text or "")[:140]),
        "www=",
        r.headers.get("WWW-Authenticate"),
    )

    # Also try intl host with same token
    for b in (
        "https://in-unlock.update.intl.miui.com",
        "https://unlock.update.intl.miui.com",
    ):
        r = requests.post(
            b + "/api/v2/nonce",
            data={**params, "sign": sig_b64},
            headers={
                "User-Agent": "XiaomiPCSuite",
                "Content-Type": "application/x-www-form-urlencoded",
                "Cookie": f"serviceToken={st}; userId={uid}",
            },
            timeout=20,
        )
        print("I", b, r.status_code, repr((r.text or "")[:100]))


if __name__ == "__main__":
    main()
