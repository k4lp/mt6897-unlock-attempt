#!/usr/bin/env python3
"""Import post-identity STS unlock session and complete unlockApi login."""
from __future__ import annotations

import json
import re
import uuid
from datetime import datetime
from pathlib import Path
from urllib.parse import unquote

import requests

from lib.crypto_util import form_body, sign_params
from lib.session_store import SessionStore

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "out"
SESS = ROOT / "sessions"

# From user's browser STS response (identity completed)
STS_URL = (
    "https://unlock.update.miui.com/sts"
    "?d=<DEVICE_ID>"
    "&ticket=0&pwd=0&p_ts=0&fid=0&p_lm=1&p_ur=IN"
    "&auth=<STS_AUTH>"
    "&m=525&_group=DEFAULT&tsl=1&p_ca=0&p_idc=India"
    "&nonce=<STS_NONCE>"
    "&_ssign=<STS_SSIGN>"
)

UNLOCK_SERVICE_TOKEN = "<SERVICE_TOKEN>"
UNLOCK_SLH = "<UNLOCKAPI_SLH>"
UNLOCK_PH = "<UNLOCKAPI_PH>"
USER_ID = "<USER_ID>"

# Keep account.xiaomi.com cookies for passport re-login
ACCOUNT_COOKIES = json.loads(
    (SESS / "cookies_browser_new.json").read_text(encoding="utf-8")
)


def parse_jsonp(text: str) -> dict:
    m = re.search(r"\{.*\}", text, re.S)
    return json.loads(m.group(0)) if m else {"_raw": (text or "")[:500]}


def main() -> None:
    print("=== 1) Re-run serviceLogin unlockApi after identity ===")
    s = requests.Session()
    s.headers["User-Agent"] = (
        "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 "
        "(KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36"
    )
    for k, v in ACCOUNT_COOKIES.items():
        for domain in (".account.xiaomi.com", "account.xiaomi.com", ".xiaomi.com"):
            s.cookies.set(k, v, domain=domain, path="/")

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
    j = parse_jsonp(r.text)
    (OUT / "serviceLogin_after_identity.json").write_text(
        json.dumps(j, indent=2), encoding="utf-8"
    )
    print(
        "code",
        j.get("code"),
        "result",
        j.get("result"),
        "securityStatus",
        j.get("securityStatus"),
    )
    print("notificationUrl empty?", not bool(j.get("notificationUrl")))
    print("ssecurity:", j.get("ssecurity") or "(none)")
    print("location present:", bool(j.get("location")))

    ssecurity = j.get("ssecurity") or ""
    location = j.get("location") or STS_URL
    psecurity = j.get("psecurity") or ""

    # Prefer user-captured unlock serviceToken from STS Set-Cookie
    unlock_st = UNLOCK_SERVICE_TOKEN
    unlock_slh = UNLOCK_SLH
    unlock_ph = UNLOCK_PH

    # If serviceLogin gave a fresh location, follow it too
    print("\n=== 2) Follow STS (user URL + optional new location) ===")
    for label, url in [("user_sts", STS_URL), ("login_location", location)]:
        if not url or url == "user_sts":
            continue
        if label == "login_location" and url == STS_URL:
            continue
        ss = requests.Session()
        ss.headers["User-Agent"] = "XiaomiPCSuite"
        for k, v in ACCOUNT_COOKIES.items():
            ss.cookies.set(k, v)
        try:
            rr = ss.get(url, timeout=30, allow_redirects=True)
            print(label, "HTTP", rr.status_code, "body", (rr.text or "")[:80])
            for c in ss.cookies:
                if c.name in ("serviceToken", "unlockApi_slh", "unlockApi_ph", "userId"):
                    print(f"  {c.name}@{c.domain} len={len(c.value)}")
                    if c.name == "serviceToken" and c.value:
                        unlock_st = c.value
                    if c.name == "unlockApi_slh":
                        unlock_slh = c.value
                    if c.name == "unlockApi_ph":
                        unlock_ph = c.value
            print("  response body:", (rr.text or "")[:200])
        except Exception as e:
            print(label, "err", e)

    if not ssecurity:
        # Try Auth2 after identity with passToken
        print("\n=== 3) serviceLoginAuth2 passToken after identity ===")
        r3 = s.post(
            "https://account.xiaomi.com/pass/serviceLoginAuth2",
            data={
                "user": USER_ID,
                "userId": USER_ID,
                "passToken": ACCOUNT_COOKIES.get("passToken", ""),
                "sid": "unlockApi",
                "_json": "true",
                "callback": "https://unlock.update.miui.com/sts",
            },
            timeout=30,
        )
        j3 = parse_jsonp(r3.text)
        (OUT / "auth2_after_identity.json").write_text(
            json.dumps(j3, indent=2), encoding="utf-8"
        )
        print(
            "code",
            j3.get("code"),
            "desc",
            j3.get("description") or j3.get("desc"),
            "ssecurity",
            j3.get("ssecurity") or "(none)",
            "notificationUrl",
            bool(j3.get("notificationUrl")),
        )
        if j3.get("ssecurity"):
            ssecurity = j3["ssecurity"]
            if j3.get("location"):
                location = j3["location"]
            if j3.get("psecurity"):
                psecurity = j3["psecurity"]

    if not ssecurity:
        print("\n[!] Still no ssecurity. Looking for it in Network may be needed.")
        print("    Checking if psecurity / prior candidates can be used for probe...")
        # load prior candidates only as last resort probe
        candidates = []
        for path in [
            OUT / "serviceLogin_after_identity.json",
            OUT / "serviceLogin_live.json",
            OUT / "serviceLogin_meta.json",
        ]:
            if path.exists():
                jj = json.loads(path.read_text(encoding="utf-8"))
                if jj.get("ssecurity"):
                    candidates.append((path.name, jj["ssecurity"]))
        print("candidates:", candidates)

    # Build passport
    cookies = dict(ACCOUNT_COOKIES)
    cookies["userId"] = USER_ID
    cookies["serviceToken"] = unlock_st
    cookies["unlockApi_slh"] = unlock_slh
    cookies["unlockApi_ph"] = unlock_ph
    cookies["passToken"] = ACCOUNT_COOKIES.get("passToken", "")

    passport = {
        "user_id": USER_ID,
        "pass_token": ACCOUNT_COOKIES.get("passToken", ""),
        "service_token": unlock_st,
        "ssecurity": ssecurity,
        "psecurity": psecurity,
        "nonce": str(j.get("nonce") or ""),
        "cookies": cookies,
        "unlockApi_slh": unlock_slh,
        "unlockApi_ph": unlock_ph,
        "sts_location": STS_URL,
        "region": "cn",
        "login_meta": j,
        "securityStatus": j.get("securityStatus"),
        "notificationUrl": j.get("notificationUrl") or "",
        "source": "user_sts_after_verifyPhone",
        "note": "Identity done; unlock serviceToken from STS Set-Cookie on unlock.update.miui.com",
        "saved_at": datetime.now().isoformat(timespec="seconds"),
    }
    (SESS / "passport.json").write_text(json.dumps(passport, indent=2), encoding="utf-8")
    print("\n=== passport saved ===")
    print("ssecurity:", ssecurity or "(EMPTY)")
    print("unlock serviceToken len:", len(unlock_st))

    # Probe nonce on CN host with various signing if we have ssecurity
    if ssecurity:
        print("\n=== 4) nonce / userStatus probe (CN) ===")
        probe_api(ssecurity, unlock_st, USER_ID, ACCOUNT_COOKIES.get("passToken", ""))
    else:
        print("\n=== 4) skipped API probe — need ssecurity from user ===")
        print("After identity, open DevTools on serviceLogin/Auth2 JSON and paste ssecurity.")


def probe_api(ssecurity: str, service_token: str, user_id: str, pass_token: str) -> None:
    base = "https://unlock.update.miui.com"
    modes = [
        ("sha1", "ssecurity_b64"),
        ("sha1", "ssecurity_raw"),
        ("sha256", "ssecurity_b64"),
    ]
    client_ids = ["1", "MITUNES", "miui_unlocktool_client"]
    for algo, kmode in modes:
        for cid in client_ids:
            params = {"r": str(uuid.uuid4()), "sid": "unlockApi", "clientId": cid}
            signed = sign_params(params, ssecurity, algo=algo, key_mode=kmode)
            signed.pop("_joinedStr", None)
            data = form_body(signed, sort=True)
            cs = requests.utils.quote(signed.get("clientSign", ""))
            url = f"{base}/api/v2/nonce?clientSign={cs}"
            headers = {
                "User-Agent": "XiaomiPCSuite",
                "Content-Type": "application/x-www-form-urlencoded",
                "Cookie": (
                    f"serviceToken={service_token}; userId={user_id}; "
                    f"passToken={pass_token}; unlockApi_slh={UNLOCK_SLH}; "
                    f"unlockApi_ph={UNLOCK_PH}"
                ),
            }
            try:
                r = requests.post(url, data=data, headers=headers, timeout=20)
            except Exception as e:
                print("err", e)
                continue
            body = (r.text or "").replace("\n", " ")[:200]
            if r.status_code != 401 or body.strip():
                print(f"  {r.status_code} {algo}/{kmode}/cid={cid} -> {body!r}")
                if r.status_code == 200:
                    (OUT / "nonce_ok.json").write_text(
                        json.dumps(
                            {
                                "algo": algo,
                                "key_mode": kmode,
                                "client_id": cid,
                                "body": body,
                            },
                            indent=2,
                        ),
                        encoding="utf-8",
                    )
                    # also try userStatus
                    try:
                        nj = r.json()
                    except Exception:
                        nj = {}
                    data_n = nj.get("data") if isinstance(nj.get("data"), dict) else nj
                    nonce = (data_n or {}).get("nonce") or nj.get("nonce")
                    if nonce:
                        us_params = {
                            "pcId": "probe",
                            "clientVersion": "1.0.0",
                            "clientId": cid,
                            "nonce": str(nonce),
                        }
                        us_signed = sign_params(
                            us_params, ssecurity, algo=algo, key_mode=kmode
                        )
                        us_signed.pop("_joinedStr", None)
                        us_data = form_body(us_signed, sort=True)
                        us_cs = requests.utils.quote(us_signed.get("clientSign", ""))
                        ur = requests.post(
                            f"{base}/api/v2/flash/userStatus?clientSign={us_cs}",
                            data=us_data,
                            headers=headers,
                            timeout=20,
                        )
                        print(
                            "  userStatus",
                            ur.status_code,
                            (ur.text or "")[:300].replace("\n", " "),
                        )
                        (OUT / "user_status_probe.json").write_text(
                            ur.text or "", encoding="utf-8"
                        )
                    return
    print("  all combos pure 401 or fail")


if __name__ == "__main__":
    main()
