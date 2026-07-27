#!/usr/bin/env python3
"""serviceToken works on /v1/unlock/*; find what works under /api/* flash paths."""
from __future__ import annotations

import base64
import hashlib
import hmac
import json
import uuid
from pathlib import Path
from urllib.parse import urlencode

import requests

ROOT = Path(__file__).resolve().parent
p = json.loads((ROOT / "sessions" / "passport.json").read_text(encoding="utf-8"))
st = p["service_token"]
ss = p["ssecurity"]
uid = p["user_id"]
slh = p.get("unlockApi_slh") or ""
ph = p.get("unlockApi_ph") or ""
cuser = (p.get("cookies") or {}).get("cUserId") or "<CUSER_ID>"


def b64d(s: str) -> bytes:
    s = s.strip().replace("-", "+").replace("_", "/")
    s += "=" * ((-len(s)) % 4)
    return base64.b64decode(s)


def main() -> None:
    key = b64d(ss)
    cookie = (
        f"serviceToken={st}; userId={uid}; cUserId={cuser}; "
        f"unlockApi_slh={slh}; unlockApi_ph={ph}"
    )
    headers = {
        "User-Agent": "XiaomiPCSuite",
        "Content-Type": "application/x-www-form-urlencoded",
        "Cookie": cookie,
        "Accept": "application/json",
    }

    rid = str(uuid.uuid4())
    params = {"r": rid, "sid": "unlockApi", "clientId": "1"}
    joined = "&".join(f"{k}={params[k]}" for k in sorted(params))
    sig = base64.b64encode(
        hmac.new(key, joined.encode(), hashlib.sha1).digest()
    ).decode()
    body = {**params, "sign": sig, "signature": sig, "clientSign": sig}

    bases = [
        "https://unlock.update.miui.com",
        "https://in-unlock.update.intl.miui.com",
        "https://unlock.update.intl.miui.com",
    ]
    paths = [
        "/api/v2/nonce",
        "/api/v1/nonce",
        "/api/nonce",
        "/v2/nonce",
        "/nonce",
        "/api/v2/flash/userStatus",
        "/api/v1/flash/userStatus",
        "/api/v1/flash/applyBind",
        "/api/v1/flash/ahaFlash",
        "/api/v1/mtk/flash/ahaFlash",
        "/api/v2/flash/ahaFlash",
        "/v1/flash/userStatus",
        "/v1/flash/applyBind",
        "/v1/mtk/flash/ahaFlash",
        # bootloader controls
        "/v1/unlock/nonce",
        "/v1/micloud/nonce",
        "/api/v2/unlock/nonce",
    ]

    print("cookie st_len", len(st), "ss", ss)
    for base in bases:
        for path in paths:
            url = base + path
            try:
                r = requests.post(url, data=body, headers=headers, timeout=12)
            except Exception as e:
                print("ERR", url, e)
                continue
            body_txt = (r.text or "")[:100]
            interesting = r.status_code != 401 or body_txt.strip()
            # always print CN host fully; others only if interesting
            if base.endswith("unlock.update.miui.com") or interesting:
                print(f"{r.status_code} {url} {body_txt!r}")
            if r.status_code == 200 and body_txt.strip() and "Signature" not in body_txt:
                (ROOT / "out" / "path_hit.json").write_text(
                    json.dumps(
                        {"url": url, "status": r.status_code, "body": r.text},
                        indent=2,
                    ),
                    encoding="utf-8",
                )

    # Extra headers variants on /api/v2/nonce
    print("\n--- header variants on CN /api/v2/nonce ---")
    url = "https://unlock.update.miui.com/api/v2/nonce"
    for extra in (
        {"X-Requested-With": "XMLHttpRequest"},
        {"Client-Agent": "XiaomiPCSuite"},
        {"Connection": "keep-alive", "Accept-Encoding": "gzip"},
        {"Content-Type": "application/json"},
    ):
        h = {**headers, **extra}
        data = body if extra.get("Content-Type") != "application/json" else json.dumps(body)
        r = requests.post(url, data=data, headers=h, timeout=12)
        print(extra, r.status_code, repr((r.text or "")[:80]))

    # GET variants
    print("\n--- GET ---")
    r = requests.get(
        "https://unlock.update.miui.com/api/v2/nonce",
        params={**params, "sign": sig},
        headers={"User-Agent": "XiaomiPCSuite", "Cookie": cookie},
        timeout=12,
    )
    print("GET api/v2/nonce", r.status_code, repr((r.text or "")[:80]))

    # Known working bl endpoint again
    fixed_key = bytes.fromhex(
        "10f29ff413c89c8de02349cb3eb9a5f510f29ff413c89c8de02349cb3eb9a5f5"
    )
    bl_msg = "POST\n/v1/unlock/applyBind\ndata={}&sid=miui_sec_android"
    bl_sig = hmac.new(fixed_key, bl_msg.encode(), hashlib.sha1).hexdigest()
    r = requests.post(
        "https://unlock.update.miui.com/v1/unlock/applyBind",
        data={"data": "{}", "sid": "miui_sec_android", "sign": bl_sig},
        headers=headers,
        timeout=12,
    )
    print("bl again", r.status_code, (r.text or "")[:120])


if __name__ == "__main__":
    main()
