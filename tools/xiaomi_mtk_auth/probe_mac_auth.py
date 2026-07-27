#!/usr/bin/env python3
"""Probe unlock API using Xiaomi passport-style MAC Authorization header."""
from __future__ import annotations

import base64
import hashlib
import hmac
import json
import random
import time
import uuid
from pathlib import Path
from urllib.parse import urlencode

import requests

ROOT = Path(__file__).resolve().parent
p = json.loads((ROOT / "sessions" / "passport.json").read_text(encoding="utf-8"))
ss = p["ssecurity"]
st = p["service_token"]
uid = p["user_id"]


def b64d(s: str) -> bytes:
    s = s.strip().replace("-", "+").replace("_", "/")
    s += "=" * ((-len(s)) % 4)
    return base64.b64decode(s)


def b64e(b: bytes) -> str:
    return base64.b64encode(b).decode()


def mac_sign(key: bytes, nonce: str, method: str, host: str, uri: str, query: str) -> str:
    # trailing newline required per Xiaomi docs
    msg = f"{nonce}\n{method}\n{host}\n{uri}\n{query}\n"
    return b64e(hmac.new(key, msg.encode(), hashlib.sha1).digest()), msg


def main() -> None:
    key_b64 = b64d(ss)
    key_raw = ss.encode()
    print("ss", ss)

    hosts = [
        ("unlock.update.miui.com", "https://unlock.update.miui.com"),
        ("in-unlock.update.intl.miui.com", "https://in-unlock.update.intl.miui.com"),
        ("unlock.update.intl.miui.com", "https://unlock.update.intl.miui.com"),
    ]
    uri = "/api/v2/nonce"
    method = "POST"

    param_sets = [
        {"r": str(uuid.uuid4()), "sid": "unlockApi", "clientId": "1"},
        {"r": str(uuid.uuid4()), "clientId": "1"},
        {"r": str(uuid.uuid4()), "sid": "unlockApi", "clientId": "MITUNES"},
        {},  # empty body
    ]

    for host, base in hosts:
        for params in param_sets:
            query = "&".join(f"{k}={params[k]}" for k in sorted(params)) if params else ""
            # nonce formats
            minutes = int(time.time() // 60)
            nonces = [
                f"{random.randrange(10**18)}:{minutes}",
                f"{uuid.uuid4().int % (10**18)}:{minutes}",
                str(uuid.uuid4()),
            ]
            for nonce in nonces:
                for key_name, key in (("b64", key_b64), ("raw", key_raw)):
                    mac, msg = mac_sign(key, nonce, method, host, uri, query)
                    auth = (
                        f'MAC access_token="{st}", '
                        f'nonce="{nonce}", '
                        f'mac="{mac}"'
                    )
                    headers = {
                        "User-Agent": "XiaomiPCSuite",
                        "Content-Type": "application/x-www-form-urlencoded",
                        "Accept": "application/json",
                        "Authorization": auth,
                        "Cookie": f"serviceToken={st}; userId={uid}",
                    }
                    # also try without cookie (token only in Authorization)
                    for hlabel, hdrs in (
                        ("auth+cookie", headers),
                        (
                            "auth-only",
                            {
                                k: v
                                for k, v in headers.items()
                                if k != "Cookie"
                            },
                        ),
                    ):
                        try:
                            r = requests.post(
                                base + uri,
                                data=urlencode(params) if params else None,
                                headers=hdrs,
                                timeout=15,
                            )
                        except Exception as e:
                            print("ERR", e)
                            continue
                        body = (r.text or "")[:120]
                        if r.status_code != 401 or body.strip():
                            print(
                                f"{r.status_code} {host} key={key_name} "
                                f"{hlabel} q={query[:40]!r} -> {body!r}"
                            )
                            if r.status_code == 200:
                                (ROOT / "out" / "mac_nonce_hit.json").write_text(
                                    json.dumps(
                                        {
                                            "host": host,
                                            "key": key_name,
                                            "hlabel": hlabel,
                                            "params": params,
                                            "nonce": nonce,
                                            "msg": msg,
                                            "mac": mac,
                                            "body": r.text,
                                        },
                                        indent=2,
                                    ),
                                    encoding="utf-8",
                                )
                                print("HIT message:\n", msg)
                                return

    # Also try form joinedStr + Authorization together (hybrid)
    print("\n--- hybrid form sign + MAC header on CN ---")
    host, base = hosts[0]
    params = {"r": str(uuid.uuid4()), "sid": "unlockApi", "clientId": "1"}
    query = "&".join(f"{k}={params[k]}" for k in sorted(params))
    minutes = int(time.time() // 60)
    nonce = f"{random.randrange(10**18)}:{minutes}"
    mac, msg = mac_sign(key_b64, nonce, "POST", host, uri, query)
    form_sig = b64e(hmac.new(key_b64, query.encode(), hashlib.sha1).digest())
    headers = {
        "User-Agent": "XiaomiPCSuite",
        "Content-Type": "application/x-www-form-urlencoded",
        "Authorization": (
            f'MAC access_token="{st}", nonce="{nonce}", mac="{mac}"'
        ),
        "Cookie": f"serviceToken={st}; userId={uid}",
    }
    data = urlencode({**params, "sign": form_sig, "signature": form_sig})
    r = requests.post(base + uri, data=data, headers=headers, timeout=15)
    print("hybrid", r.status_code, repr((r.text or "")[:150]))

    # Cookie serviceToken only + MAC with empty query
    print("done (no non-401 unless printed above)")


if __name__ == "__main__":
    main()
