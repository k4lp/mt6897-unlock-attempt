#!/usr/bin/env python3
"""/api/* returns WWW-Authenticate Basic — try Basic auth combos."""
from __future__ import annotations

import base64
import hashlib
import hmac
import json
import uuid
from pathlib import Path

import requests

ROOT = Path(__file__).resolve().parent
p = json.loads((ROOT / "sessions" / "passport.json").read_text(encoding="utf-8"))
st = p["service_token"]
ss = p["ssecurity"]
uid = p["user_id"]
pt = p.get("pass_token") or ""
slh = p.get("unlockApi_slh") or ""
ph = p.get("unlockApi_ph") or ""


def b64d(s: str) -> bytes:
    s = s.strip().replace("-", "+").replace("_", "/")
    s += "=" * ((-len(s)) % 4)
    return base64.b64decode(s)


def basic(user: str, password: str) -> str:
    token = base64.b64encode(f"{user}:{password}".encode()).decode()
    return f"Basic {token}"


def main() -> None:
    key = b64d(ss)
    rid = str(uuid.uuid4())
    params = {"r": rid, "sid": "unlockApi", "clientId": "1"}
    joined = "&".join(f"{k}={params[k]}" for k in sorted(params))
    sig = base64.b64encode(
        hmac.new(key, joined.encode(), hashlib.sha1).digest()
    ).decode()
    body = {**params, "sign": sig}

    combos = [
        ("uid:st", uid, st),
        ("st:uid", st, uid),
        ("uid:ss", uid, ss),
        ("ss:st", ss, st),
        ("st:ss", st, ss),
        ("uid:pt", uid, pt),
        ("uid:slh", uid, slh),
        ("uid:ph", uid, ph),
        ("uid:empty", uid, ""),
        ("st:empty", st, ""),
        ("empty:st", "", st),
    ]

    url = "https://unlock.update.miui.com/api/v2/nonce"
    cookie = f"serviceToken={st}; userId={uid}"

    for label, user, password in combos:
        for with_cookie in (True, False):
            headers = {
                "User-Agent": "XiaomiPCSuite",
                "Content-Type": "application/x-www-form-urlencoded",
                "Authorization": basic(user, password),
                "Accept": "application/json",
            }
            if with_cookie:
                headers["Cookie"] = cookie
            r = requests.post(url, data=body, headers=headers, timeout=15)
            txt = (r.text or "")[:100]
            if r.status_code != 401 or txt.strip():
                print(
                    f"{r.status_code} {label} cookie={with_cookie} -> {txt!r}"
                )
            else:
                # keep quiet for pure 401, count later
                pass

    # Also try Bearer
    for label, token in (("bearer-st", st), ("bearer-ss", ss)):
        headers = {
            "User-Agent": "XiaomiPCSuite",
            "Content-Type": "application/x-www-form-urlencoded",
            "Authorization": f"Bearer {token}",
            "Cookie": cookie,
        }
        r = requests.post(url, data=body, headers=headers, timeout=15)
        print(f"{r.status_code} {label} -> {(r.text or '')[:80]!r}")

    # Digest? skip
    # Try userId as header
    headers = {
        "User-Agent": "XiaomiPCSuite",
        "Content-Type": "application/x-www-form-urlencoded",
        "Cookie": cookie,
        "userId": uid,
        "serviceToken": st,
        "ssecurity": ss,
    }
    r = requests.post(url, data=body, headers=headers, timeout=15)
    print(f"{r.status_code} custom-headers -> {(r.text or '')[:80]!r}")

    # Form fields include userId + serviceToken + ssecurity
    body2 = {
        **body,
        "userId": uid,
        "serviceToken": st,
        "ssecurity": ss,
        "pcId": hashlib.md5(b"test").hexdigest(),
    }
    r = requests.post(
        url,
        data=body2,
        headers={
            "User-Agent": "XiaomiPCSuite",
            "Content-Type": "application/x-www-form-urlencoded",
            "Cookie": cookie,
        },
        timeout=15,
    )
    print(f"{r.status_code} body-creds -> {(r.text or '')[:80]!r}")

    print("done")


if __name__ == "__main__":
    main()
