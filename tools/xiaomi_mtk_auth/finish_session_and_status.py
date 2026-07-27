#!/usr/bin/env python3
"""Cold serviceLogin → ssecurity → STS → nonce/userStatus/bind probe."""
from __future__ import annotations

import hashlib
import json
import re
import uuid
from datetime import datetime
from pathlib import Path

import requests

from lib.crypto_util import form_body, sign_params

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "out"
SESS = ROOT / "sessions"


def pj(text: str) -> dict:
    m = re.search(r"\{.*\}", text, re.S)
    return json.loads(m.group(0)) if m else {}


def main() -> None:
    cookies = json.loads(
        (SESS / "cookies_browser_new.json").read_text(encoding="utf-8")
    )
    uid = cookies["userId"]

    s = requests.Session()
    s.headers["User-Agent"] = "XiaomiPCSuite"
    # CRITICAL: do NOT set web serviceToken from account.xiaomi.com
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

    print("=== cold serviceLogin unlockApi ===")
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
    (OUT / "ssecurity_found.json").write_text(
        json.dumps(j, indent=2), encoding="utf-8"
    )
    print(
        "code",
        j.get("code"),
        "sec",
        j.get("securityStatus"),
        "ss",
        j.get("ssecurity"),
        "nu",
        bool(j.get("notificationUrl")),
    )
    if not j.get("ssecurity"):
        raise SystemExit("No ssecurity — abort")

    ss = j["ssecurity"]
    pt = j.get("passToken") or cookies["passToken"]
    loc = j.get("location") or ""
    print("follow STS:", loc[:80], "...")
    r2 = s.get(loc, timeout=30, allow_redirects=True)
    print("STS", r2.status_code, (r2.text or "")[:80])

    unlock_st = None
    unlock_slh = None
    unlock_ph = None
    for c in s.cookies:
        print(f"  cookie {c.name}@{c.domain} len={len(c.value)}")
        if c.name == "serviceToken" and c.domain and "unlock.update" in c.domain:
            unlock_st = c.value
        if c.name == "unlockApi_slh":
            unlock_slh = c.value
        if c.name == "unlockApi_ph":
            unlock_ph = c.value
    if not unlock_st:
        for c in s.cookies:
            if c.name == "serviceToken" and len(c.value) > 100:
                unlock_st = c.value
    if not unlock_st:
        raise SystemExit("No unlock serviceToken from STS")

    passport = {
        "user_id": uid,
        "pass_token": pt,
        "service_token": unlock_st,
        "ssecurity": ss,
        "psecurity": j.get("psecurity") or "",
        "nonce": str(j.get("nonce") or ""),
        "cookies": {
            "userId": uid,
            "passToken": pt,
            "serviceToken": unlock_st,
            "cUserId": cookies.get("cUserId", ""),
            "deviceId": cookies.get("deviceId", ""),
            "unlockApi_slh": unlock_slh or "",
            "unlockApi_ph": unlock_ph or "",
        },
        "unlockApi_slh": unlock_slh or "",
        "unlockApi_ph": unlock_ph or "",
        "sts_location": loc,
        "region": "cn",
        "login_meta": j,
        "securityStatus": j.get("securityStatus"),
        "source": "cold_serviceLogin_after_identity",
        "note": "REAL ssecurity; omit web serviceToken on passport serviceLogin",
        "saved_at": datetime.now().isoformat(timespec="seconds"),
    }
    (SESS / "passport.json").write_text(
        json.dumps(passport, indent=2), encoding="utf-8"
    )
    print("passport saved; ssecurity=", ss)

    cfg_path = ROOT / "config.json"
    cfg = json.loads(cfg_path.read_text(encoding="utf-8"))
    cfg["region"] = "cn"
    cfg_path.write_text(json.dumps(cfg, indent=2), encoding="utf-8")
    print("config region=cn")

    print("=== nonce probe ===")
    best = None
    for algo, kmode in (
        ("sha1", "ssecurity_b64"),
        ("sha1", "ssecurity_raw"),
        ("sha256", "ssecurity_b64"),
        ("sha1", "app_salt"),
    ):
        for cid in ("1", "MITUNES", "miui_unlocktool_client"):
            params = {
                "r": str(uuid.uuid4()),
                "sid": "unlockApi",
                "clientId": cid,
            }
            signed = sign_params(params, ss, algo=algo, key_mode=kmode)
            signed.pop("_joinedStr", None)
            data = form_body(signed, sort=True)
            cs = requests.utils.quote(signed.get("clientSign", ""))
            cookie = f"serviceToken={unlock_st}; userId={uid}; passToken={pt}"
            if unlock_slh:
                cookie += f"; unlockApi_slh={unlock_slh}"
            if unlock_ph:
                cookie += f"; unlockApi_ph={unlock_ph}"
            headers = {
                "User-Agent": "XiaomiPCSuite",
                "Content-Type": "application/x-www-form-urlencoded",
                "Cookie": cookie,
            }
            for base in (
                "https://unlock.update.miui.com",
                "https://in-unlock.update.intl.miui.com",
                "https://unlock.update.intl.miui.com",
            ):
                rr = requests.post(
                    f"{base}/api/v2/nonce?clientSign={cs}",
                    data=data,
                    headers=headers,
                    timeout=20,
                )
                body = (rr.text or "").replace("\n", " ")[:160]
                if rr.status_code != 401 or body.strip():
                    host = base.split("//", 1)[1]
                    print(
                        f"  {rr.status_code} {host} {algo}/{kmode}/cid={cid} -> {body!r}"
                    )
                if rr.status_code == 200 and (rr.text or "").strip():
                    best = (base, algo, kmode, cid, rr.text, headers)
                    break
            if best:
                break
        if best:
            break

    if not best:
        print("No successful nonce. Trying cli_auth_flow status next.")
        return

    base, algo, kmode, cid, body, headers = best
    print("BEST nonce path:", base, algo, kmode, "cid=", cid)
    (OUT / "nonce_ok.json").write_text(body, encoding="utf-8")
    cfg["sign_algo"] = algo
    cfg["sign_key_mode"] = kmode
    cfg["client_id"] = cid
    cfg["region"] = (
        "cn"
        if "intl" not in base
        else ("in" if base.startswith("https://in-") else "global")
    )
    cfg_path.write_text(json.dumps(cfg, indent=2), encoding="utf-8")

    nj = json.loads(body)
    data_n = nj.get("data") if isinstance(nj.get("data"), dict) else nj
    nonce = (data_n or {}).get("nonce") or nj.get("nonce")
    print("server nonce:", nonce)

    seed = f"{uuid.getnode():012x}-{uid}"
    pcid = hashlib.md5(seed.encode()).hexdigest()
    us_params = {
        "pcId": pcid,
        "clientVersion": cfg.get("client_version", "1.0.0"),
        "clientId": cid,
        "nonce": str(nonce),
    }
    us_signed = sign_params(us_params, ss, algo=algo, key_mode=kmode)
    us_signed.pop("_joinedStr", None)
    us_data = form_body(us_signed, sort=True)
    us_cs = requests.utils.quote(us_signed.get("clientSign", ""))
    ur = requests.post(
        f"{base}/api/v2/flash/userStatus?clientSign={us_cs}",
        data=us_data,
        headers=headers,
        timeout=20,
    )
    print("userStatus", ur.status_code, (ur.text or "")[:600])
    (OUT / "user_status.json").write_text(ur.text or "", encoding="utf-8")

    # applyBind
    bn = str(nonce)
    # refresh nonce first if possible
    try:
        uj = json.loads(ur.text or "{}")
        dn = uj.get("data") if isinstance(uj.get("data"), dict) else uj
        if isinstance(dn, dict) and dn.get("nonce"):
            bn = str(dn["nonce"])
    except Exception:
        pass

    bind_params = {
        "pcId": pcid,
        "clientVersion": cfg.get("client_version", "1.0.0"),
        "clientId": cid,
        "nonce": bn,
        "shopPhone": "",
        "shopAddress": "",
    }
    b_signed = sign_params(bind_params, ss, algo=algo, key_mode=kmode)
    b_signed.pop("_joinedStr", None)
    b_data = form_body(b_signed, sort=True)
    b_cs = requests.utils.quote(b_signed.get("clientSign", ""))
    br = requests.post(
        f"{base}/api/v1/flash/applyBind?clientSign={b_cs}",
        data=b_data,
        headers=headers,
        timeout=20,
    )
    print("applyBind", br.status_code, (br.text or "")[:600])
    (OUT / "apply_bind.json").write_text(br.text or "", encoding="utf-8")
    try:
        bj = json.loads(br.text or "{}")
        data_b = bj.get("data") if isinstance(bj.get("data"), dict) else bj
        tok = (data_b or {}).get("flashToken") or bj.get("flashToken")
        if tok:
            passport["flash_token"] = tok
            (SESS / "passport.json").write_text(
                json.dumps(passport, indent=2), encoding="utf-8"
            )
            print("flashToken saved")
    except Exception as e:
        print("bind parse err", e)


if __name__ == "__main__":
    main()
