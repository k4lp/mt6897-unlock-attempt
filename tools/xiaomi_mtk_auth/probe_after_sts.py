#!/usr/bin/env python3
"""Probe unlock API with post-identity unlock serviceToken + candidate HMAC keys."""
from __future__ import annotations

import json
import uuid
from pathlib import Path

import requests

from lib.crypto_util import form_body, sign_params

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "out"

# From user STS Set-Cookie
UNLOCK_ST = "<SERVICE_TOKEN>"
UNLOCK_SLH = "<UNLOCKAPI_SLH>"
UNLOCK_PH = "<UNLOCKAPI_PH>"
USER_ID = "<USER_ID>"
PASS_TOKEN = json.loads(
    (ROOT / "sessions" / "cookies_browser_new.json").read_text(encoding="utf-8")
)["passToken"]

# HMAC key candidates
KEYS = {
    "unlockApi_ph": UNLOCK_PH,
    "psecurity": "<PSECURITY>",
    "old_live_ss": "<SSECURITY>",
    "old_meta_ss": "<SSECURITY>",
    "old_login_meta_ss": "<SSECURITY>",
}

HOSTS = {
    "cn": "https://unlock.update.miui.com",
    "global": "https://unlock.update.intl.miui.com",
    "in": "https://in-unlock.update.intl.miui.com",
}

MODES = [
    ("sha1", "ssecurity_b64"),
    ("sha1", "ssecurity_raw"),
    ("sha256", "ssecurity_b64"),
    ("sha1", "app_salt"),
]
CLIENT_IDS = ["1", "MITUNES", "miui_unlocktool_client"]


def cookie_header() -> str:
    return (
        f"serviceToken={UNLOCK_ST}; userId={USER_ID}; "
        f"passToken={PASS_TOKEN}; unlockApi_slh={UNLOCK_SLH}; "
        f"unlockApi_ph={UNLOCK_PH}"
    )


def main() -> None:
    hits = []
    empty_401 = 0
    print("Probing nonce...")
    for host_name, base in HOSTS.items():
        for key_name, key in KEYS.items():
            for algo, kmode in MODES:
                for cid in CLIENT_IDS:
                    params = {
                        "r": str(uuid.uuid4()),
                        "sid": "unlockApi",
                        "clientId": cid,
                    }
                    signed = sign_params(params, key, algo=algo, key_mode=kmode)
                    signed.pop("_joinedStr", None)
                    data = form_body(signed, sort=True)
                    cs = requests.utils.quote(signed.get("clientSign", ""))
                    url = f"{base}/api/v2/nonce?clientSign={cs}"
                    headers = {
                        "User-Agent": "XiaomiPCSuite",
                        "Content-Type": "application/x-www-form-urlencoded",
                        "Cookie": cookie_header(),
                    }
                    try:
                        r = requests.post(
                            url, data=data, headers=headers, timeout=15
                        )
                    except Exception as e:
                        print("ERR", e)
                        continue
                    body = (r.text or "").replace("\n", " ")[:180]
                    tag = f"{host_name}|{key_name}|{algo}|{kmode}|cid={cid}"
                    if r.status_code == 401 and not body.strip():
                        empty_401 += 1
                        continue
                    print(f"  {r.status_code} {tag} -> {body!r}")
                    hits.append((r.status_code, tag, body, r.text))
                    if r.status_code == 200:
                        (OUT / "nonce_hit.json").write_text(
                            json.dumps(
                                {
                                    "tag": tag,
                                    "key_name": key_name,
                                    "key": key,
                                    "algo": algo,
                                    "key_mode": kmode,
                                    "client_id": cid,
                                    "host": base,
                                    "body": r.text,
                                },
                                indent=2,
                            ),
                            encoding="utf-8",
                        )
                        # try userStatus immediately
                        try_user_status(
                            base, key, algo, kmode, cid, r.text, headers
                        )
                        print("SUCCESS path found:", tag)
                        return

    # Also try UNSIGNED / cookie-only nonce
    print("\nCookie-only (no sign) probes...")
    for host_name, base in HOSTS.items():
        for cid in CLIENT_IDS:
            headers = {
                "User-Agent": "XiaomiPCSuite",
                "Content-Type": "application/x-www-form-urlencoded",
                "Cookie": cookie_header(),
            }
            for path, data in [
                ("/api/v2/nonce", f"r={uuid.uuid4()}&sid=unlockApi&clientId={cid}"),
                ("/api/v2/nonce", f"r={uuid.uuid4()}&clientId={cid}"),
            ]:
                r = requests.post(
                    base + path, data=data, headers=headers, timeout=15
                )
                body = (r.text or "").replace("\n", " ")[:120]
                if r.status_code != 401 or body.strip():
                    print(f"  {r.status_code} {host_name} cid={cid} -> {body!r}")

    print(f"\nempty 401: {empty_401}, interesting hits: {len(hits)}")
    (OUT / "nonce_probe_hits.json").write_text(
        json.dumps(
            [{"status": h[0], "tag": h[1], "body": h[2]} for h in hits],
            indent=2,
        ),
        encoding="utf-8",
    )


def try_user_status(base, key, algo, kmode, cid, nonce_body, headers) -> None:
    try:
        j = json.loads(nonce_body)
    except Exception:
        return
    data = j.get("data") if isinstance(j.get("data"), dict) else j
    nonce = (data or {}).get("nonce") or j.get("nonce")
    if not nonce:
        print("  no nonce field in body")
        return
    params = {
        "pcId": "aabbccddeeff00112233445566778899",
        "clientVersion": "1.0.0",
        "clientId": cid,
        "nonce": str(nonce),
    }
    signed = sign_params(params, key, algo=algo, key_mode=kmode)
    signed.pop("_joinedStr", None)
    data = form_body(signed, sort=True)
    cs = requests.utils.quote(signed.get("clientSign", ""))
    r = requests.post(
        f"{base}/api/v2/flash/userStatus?clientSign={cs}",
        data=data,
        headers=headers,
        timeout=20,
    )
    print("  userStatus", r.status_code, (r.text or "")[:400].replace("\n", " "))
    (OUT / "user_status_hit.json").write_text(r.text or "", encoding="utf-8")


if __name__ == "__main__":
    main()
