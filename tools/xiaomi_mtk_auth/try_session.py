#!/usr/bin/env python3
"""Exchange browser cookies for unlockApi ssecurity if possible."""
from __future__ import annotations

import json
import re
from pathlib import Path

import requests

ROOT = Path(__file__).resolve().parent

cookies = {
    "userId": "<USER_ID>",
    "cUserId": "<CUSER_ID>",
    "passToken": "<PASS_TOKEN>",
    "serviceToken": "<SERVICE_TOKEN>",
    "deviceId": "<STS_DEVICE_ID>",
    "passport_ph": "<PASSPORT_PH>",
    "passport_slh": "<PASSPORT_SLH>",
    "passportsecurity_ph": "<PASSPORTSECURITY_PH>",
    "passportsecurity_slh": "<PASSPORTSECURITY_SLH>",
}


def parse_jsonp(text: str) -> dict:
    m = re.search(r"\{.*\}", text, re.S)
    if not m:
        return {}
    return json.loads(m.group(0))


def main() -> None:
    s = requests.Session()
    s.headers.update(
        {
            "User-Agent": (
                "Mozilla/5.0 (Windows NT 10.0; Win64; x64) "
                "AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36"
            ),
            "Accept": "application/json, text/plain, */*",
        }
    )
    for k, v in cookies.items():
        s.cookies.set(k, v, domain=".account.xiaomi.com", path="/")
        s.cookies.set(k, v, domain="account.xiaomi.com", path="/")

    print("=== serviceLogin unlockApi ===")
    r = s.get(
        "https://account.xiaomi.com/pass/serviceLogin",
        params={
            "sid": "unlockApi",
            "_json": "true",
            "passive": "true",
            "hidden": "false",
            "checkSafePhone": "true",
        },
        timeout=30,
    )
    j = parse_jsonp(r.text)
    print("code", j.get("code"), "keys", sorted(j.keys()))
    nu = j.get("notificationUrl") or ""
    print("notificationUrl", nu[:220])
    print("description", j.get("description") or j.get("desc"))

    if nu:
        print("=== GET notificationUrl ===")
        r2 = s.get(nu, timeout=30, allow_redirects=True)
        print("status", r2.status_code, "final", r2.url[:200])
        # any ssecurity in page?
        if "ssecurity" in r2.text:
            print("page contains ssecurity string")
        for pat in [r"ssecurity[\"'=: ]+([A-Za-z0-9+/=]+)", r"passToken", r"serviceToken"]:
            m = re.search(pat, r2.text)
            if m:
                print("found", pat, "->", m.group(0)[:80])

    print("=== serviceLoginAuth2 passToken ===")
    for callback in (
        "https://unlock.update.miui.com/sts",
        "https://unlock.update.intl.miui.com/sts",
    ):
        r3 = s.post(
            "https://account.xiaomi.com/pass/serviceLoginAuth2",
            data={
                "user": cookies["userId"],
                "userId": cookies["userId"],
                "passToken": cookies["passToken"],
                "sid": "unlockApi",
                "_json": "true",
                "callback": callback,
                "qs": j.get("qs") or "",
                "_sign": j.get("_sign") or "",
            },
            timeout=30,
        )
        j3 = parse_jsonp(r3.text)
        print(
            "callback",
            callback,
            "code",
            j3.get("code"),
            j3.get("description") or j3.get("desc"),
            "ssecurity",
            bool(j3.get("ssecurity")),
        )
        if j3.get("ssecurity"):
            print("SUCCESS ssecurity", j3["ssecurity"][:40], "...")
            save(j3)
            return

    # Try direct unlock API with web serviceToken anyway (will likely 401)
    print("=== probe unlock API without ssecurity (expect fail) ===")
    for host in (
        "https://unlock.update.intl.miui.com",
        "https://unlock.update.miui.com",
    ):
        try:
            r = s.post(
                host + "/api/v2/nonce",
                data={"clientId": "1", "r": "test"},
                headers={
                    "User-Agent": "XiaomiPCSuite",
                    "Content-Type": "application/x-www-form-urlencoded",
                    "Cookie": f"userId={cookies['userId']}; serviceToken={cookies['serviceToken']}",
                },
                timeout=20,
            )
            print(host, r.status_code, r.text[:200])
        except Exception as e:
            print(host, "err", e)

    save({})
    print("NO ssecurity — need LoginPro unlockApi login / identity verification")


def save(j3: dict) -> None:
    out = {
        "user_id": cookies["userId"],
        "pass_token": cookies["passToken"],
        "service_token": j3.get("serviceToken") or cookies["serviceToken"],
        "ssecurity": j3.get("ssecurity") or "",
        "nonce": j3.get("nonce") or "",
        "cookies": cookies,
        "note": "from browser cookies; unlockApi exchange status recorded",
    }
    path = ROOT / "sessions" / "passport.json"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(out, indent=2), encoding="utf-8")
    print("wrote", path)


if __name__ == "__main__":
    main()
