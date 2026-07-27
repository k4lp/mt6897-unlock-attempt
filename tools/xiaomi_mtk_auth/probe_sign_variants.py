#!/usr/bin/env python3
"""Try many signing/cookie variants for /api/v2/nonce."""
from __future__ import annotations

import base64
import hashlib
import hmac
import json
import uuid
from pathlib import Path
from urllib.parse import quote, urlencode

import requests

ROOT = Path(__file__).resolve().parent
p = json.loads((ROOT / "sessions" / "passport.json").read_text(encoding="utf-8"))
ss = p["ssecurity"]
st = p["service_token"]
uid = p["user_id"]
pt = p["pass_token"]
slh = p.get("unlockApi_slh") or ""
ph = p.get("unlockApi_ph") or ""


def b64d(s: str) -> bytes:
    s = s.strip().replace("-", "+").replace("_", "/")
    s += "=" * ((-len(s)) % 4)
    return base64.b64decode(s)


def b64e(b: bytes) -> str:
    return base64.b64encode(b).decode()


def hmac_b64(key: bytes, msg: str, algo: str = "sha1") -> str:
    h = hashlib.sha1 if algo == "sha1" else hashlib.sha256
    return b64e(hmac.new(key, msg.encode(), h).digest())


def join_sorted(d: dict) -> str:
    return "&".join(f"{k}={d[k]}" for k in sorted(d))


def try_req(label: str, url: str, data, headers: dict) -> requests.Response:
    r = requests.post(url, data=data, headers=headers, timeout=20)
    body = (r.text or "")[:180]
    print(f"{label}: {r.status_code} body={body!r}")
    if r.status_code == 200 and body.strip():
        (ROOT / "out" / "nonce_variant_hit.json").write_text(
            json.dumps({"label": label, "url": url, "body": r.text}, indent=2),
            encoding="utf-8",
        )
    return r


def main() -> None:
    key = b64d(ss)
    print("ss", ss, "key_hex", key.hex(), "st_len", len(st))

    r_id = str(uuid.uuid4())
    params_a = {"r": r_id, "sid": "unlockApi", "clientId": "1"}
    js = join_sorted(params_a)
    sig = hmac_b64(key, js)
    print("joined", js)
    print("sig", sig)

    cookie_variants = {
        "st_only": f"serviceToken={st}",
        "st_uid": f"serviceToken={st}; userId={uid}",
        "st_uid_pt": f"serviceToken={st}; userId={uid}; passToken={pt}",
        "st_uid_slh": (
            f"serviceToken={st}; userId={uid}; "
            f"unlockApi_slh={slh}; unlockApi_ph={ph}"
        ),
        "full": (
            f"serviceToken={st}; userId={uid}; passToken={pt}; "
            f"unlockApi_slh={slh}; unlockApi_ph={ph}"
        ),
    }

    headers_base = {
        "User-Agent": "XiaomiPCSuite",
        "Content-Type": "application/x-www-form-urlencoded",
        "Accept": "application/json",
    }
    base = "https://unlock.update.miui.com"

    print("\n--- cookie only ---")
    try_req(
        "cookie-only",
        base + "/api/v2/nonce",
        f"r={r_id}&sid=unlockApi&clientId=1",
        {**headers_base, "Cookie": cookie_variants["st_uid"]},
    )

    print("\n--- sign in body, cookie variants ---")
    for cname, cookie in cookie_variants.items():
        data = urlencode({**params_a, "sign": sig, "signature": sig})
        try_req(
            f"sign-body/{cname}",
            base + "/api/v2/nonce",
            data,
            {**headers_base, "Cookie": cookie},
        )

    print("\n--- clientSign query ---")
    try_req(
        "clientSign-q",
        base + f"/api/v2/nonce?clientSign={quote(sig)}",
        urlencode(params_a),
        {**headers_base, "Cookie": cookie_variants["st_uid"]},
    )

    print("\n--- path prefixes ---")
    for path_prefix in (
        "POST&/api/v2/nonce&",
        "POST&/api/v2/nonce?",
        "/api/v2/nonce&",
        "nonce",
    ):
        msg = path_prefix + js if path_prefix != "nonce" else js
        sig2 = hmac_b64(key, msg)
        data = urlencode({**params_a, "sign": sig2})
        try_req(
            f"pfx:{path_prefix}",
            base + "/api/v2/nonce",
            data,
            {**headers_base, "Cookie": cookie_variants["st_uid"]},
        )

    print("\n--- raw key / sha256 / concat ---")
    for label, s in (
        ("rawkey", hmac_b64(ss.encode(), js)),
        ("sha256", hmac_b64(key, js, "sha256")),
        (
            "concat-sha1",
            b64e(hashlib.sha1((js + ss).encode()).digest()),
        ),
        (
            "app-salt",
            hmac_b64(("miui_unlocktool_client" + ss).encode(), js),
        ),
    ):
        data = urlencode({**params_a, "sign": s, "clientSign": s})
        try_req(
            label,
            base + f"/api/v2/nonce?clientSign={quote(s)}",
            data,
            {**headers_base, "Cookie": cookie_variants["st_uid"]},
        )

    print("\n--- hosts ---")
    for b in (
        "https://unlock.update.miui.com",
        "https://in-unlock.update.intl.miui.com",
        "https://unlock.update.intl.miui.com",
    ):
        r = requests.post(
            b + "/api/v2/nonce",
            data=urlencode({**params_a, "sign": sig}),
            headers={**headers_base, "Cookie": cookie_variants["st_uid"]},
            timeout=20,
        )
        print(b, r.status_code, repr((r.text or "")[:100]))

    print("\n--- GET ---")
    r = requests.get(
        base + "/api/v2/nonce",
        params={**params_a, "sign": sig, "clientSign": sig},
        headers={**headers_base, "Cookie": cookie_variants["st_uid"]},
        timeout=20,
    )
    print("GET", r.status_code, repr((r.text or "")[:100]))

    # Some servers want clientId as MITUNES device_label
    print("\n--- clientId MITUNES ---")
    params_m = {"r": str(uuid.uuid4()), "sid": "unlockApi", "clientId": "MITUNES"}
    jsm = join_sorted(params_m)
    sigm = hmac_b64(key, jsm)
    try_req(
        "mitunes",
        base + "/api/v2/nonce",
        urlencode({**params_m, "sign": sigm}),
        {**headers_base, "Cookie": cookie_variants["st_uid"]},
    )

    # Try side-channel: is serviceToken still valid? Hit STS style root
    print("\n--- unlock root ---")
    r = requests.get(
        base + "/",
        headers={"User-Agent": "XiaomiPCSuite", "Cookie": cookie_variants["st_uid"]},
        timeout=20,
    )
    print("root", r.status_code, len(r.text or ""), repr((r.text or "")[:80]))


if __name__ == "__main__":
    main()
