#!/usr/bin/env python3
"""One-shot probe: STS follow + region/ssecurity/signing combos for /api/v2/nonce."""
from __future__ import annotations

import json
import uuid
from pathlib import Path

import requests

from lib.crypto_util import form_body, sign_params
from lib.session_store import SessionStore

ROOT = Path(__file__).resolve().parent


def main() -> None:
    store = SessionStore(ROOT / "sessions" / "passport.json")
    d = store.data
    live = json.loads((ROOT / "out" / "serviceLogin_live.json").read_text(encoding="utf-8"))

    print("ssecurity top:", d.get("ssecurity"))
    print("login_meta ssecurity:", (d.get("login_meta") or {}).get("ssecurity"))
    print("live ssecurity:", live.get("ssecurity"))
    print("psecurity:", d.get("psecurity"))
    print("login_code:", d.get("login_code"), "source:", d.get("source"))

    cookies = dict(d.get("cookies") or {})
    st_candidates: dict[str, str] = {}
    if d.get("service_token"):
        st_candidates["stored"] = d["service_token"]

    for label, loc in [
        ("sts_location", d.get("sts_location") or ""),
        ("login_meta", (d.get("login_meta") or {}).get("location") or ""),
        ("live", live.get("location") or ""),
    ]:
        if not loc:
            continue
        s = requests.Session()
        s.headers["User-Agent"] = "XiaomiPCSuite"
        for k, v in cookies.items():
            s.cookies.set(k, v)
        print(f"\n=== Follow {label} ===")
        print("host:", loc.split("?")[0])
        try:
            r = s.get(loc, timeout=30, allow_redirects=True)
            print("status", r.status_code, "final", (r.url or "")[:140])
            for c in s.cookies:
                interesting = c.name in (
                    "serviceToken",
                    "userId",
                    "passToken",
                    "ssecurity",
                    "ick",
                )
                if interesting or "token" in c.name.lower():
                    print(
                        f"  {c.name}@{c.domain} len={len(c.value)} "
                        f"val[:40]={c.value[:40]}"
                    )
                    if c.name == "serviceToken" and c.value:
                        key = f"{label}_{c.domain or 'nodomain'}"
                        st_candidates[key] = c.value
            # also parse set-cookie for serviceToken
            sc = r.headers.get("Set-Cookie", "")
            if sc:
                print("Set-Cookie[:200]:", sc[:200])
        except Exception as e:
            print("STS error:", e)

    pairs = []
    seen = set()
    for name, ss in [
        ("top", d.get("ssecurity")),
        ("login_meta", (d.get("login_meta") or {}).get("ssecurity")),
        ("live", live.get("ssecurity")),
        ("psecurity", d.get("psecurity")),
    ]:
        if ss and ss not in seen:
            seen.add(ss)
            pairs.append((name, ss))

    regions = {
        "global": "https://unlock.update.intl.miui.com",
        "cn": "https://unlock.update.miui.com",
        "in": "https://in-unlock.update.intl.miui.com",
        "eu": "https://eu-unlock.update.intl.miui.com",
    }
    modes = [
        ("sha1", "ssecurity_b64"),
        ("sha1", "ssecurity_raw"),
        ("sha256", "ssecurity_b64"),
        ("sha1", "app_salt"),
    ]
    client_ids = ["1", "MITUNES", "miui_unlocktool_client"]

    print("\n=== serviceToken candidates ===")
    for k, v in st_candidates.items():
        print(f"  {k}: len={len(v)} {v[:28]}...")

    if not st_candidates:
        st_candidates["empty"] = ""

    print("\n=== nonce probe (only non-empty or non-401) ===")
    hits = []
    empty_401 = 0
    for reg, base in regions.items():
        for ss_name, ss in pairs:
            for algo, kmode in modes:
                for cid in client_ids:
                    for st_name, st in st_candidates.items():
                        params = {
                            "r": str(uuid.uuid4()),
                            "sid": "unlockApi",
                            "clientId": cid,
                        }
                        signed = sign_params(params, ss, algo=algo, key_mode=kmode)
                        signed.pop("_joinedStr", None)
                        data = form_body(signed, sort=True)
                        cs = requests.utils.quote(signed.get("clientSign", ""))
                        url = f"{base}/api/v2/nonce?clientSign={cs}"
                        headers = {
                            "User-Agent": "XiaomiPCSuite",
                            "Content-Type": "application/x-www-form-urlencoded",
                            "Cookie": (
                                f"serviceToken={st}; userId=<USER_ID>; "
                                f"passToken={d.get('pass_token', '')}"
                            ),
                        }
                        try:
                            r = requests.post(
                                url, data=data, headers=headers, timeout=20
                            )
                        except Exception as e:
                            print("ERR", e)
                            continue
                        body = (r.text or "").replace("\n", " ")[:120]
                        tag = (
                            f"{reg}|{ss_name}|{algo}|{kmode}|cid={cid}|st={st_name}"
                        )
                        if r.status_code == 401 and not body.strip():
                            empty_401 += 1
                            continue
                        print(f"  {r.status_code} {tag} -> {body!r}")
                        hits.append((r.status_code, tag, body))

    print(f"\nempty 401 count: {empty_401}")
    print(f"interesting hits: {len(hits)}")


if __name__ == "__main__":
    main()
