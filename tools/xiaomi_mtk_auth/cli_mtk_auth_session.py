#!/usr/bin/env python3
"""
BROM helper: capture SLA challenge context, try local DLL, optionally cloud ahaFlash.

This does NOT fully replace mtkclient's DA path; it prepares auth material:
  out/sla_response.bin  — local DLL response
  out/aha_result.bin    — cloud signature if the account is authorized

Typical:
  1) Put phone in BROM
  2) Run mtkclient until "SLA required" (or use gettargetconfig for MEID)
  3) Feed challenge hex here
  4) Retry mtkclient with --auth if aha returns auth file bytes
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))

from lib.sla_bridge import SlaChallengeBridge
from lib.session_store import SessionStore
from lib.passport import XiaomiPassport, PassportSession
from lib.flash_api import XiaomiFlashAuthAPI


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--config", default=str(ROOT / "config.json"))
    ap.add_argument("--challenge-hex", required=True)
    ap.add_argument("--dll", default=r"C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\SLA_Challenge1.dll")
    ap.add_argument("--cloud", action="store_true", help="also try Xiaomi ahaFlash")
    ap.add_argument("--region", default=None)
    args = ap.parse_args()

    cfg = {}
    cp = Path(args.config)
    if cp.exists():
        cfg = json.loads(cp.read_text(encoding="utf-8"))
    out = ROOT / cfg.get("out_dir", "out")
    out.mkdir(parents=True, exist_ok=True)

    ch = bytes.fromhex(args.challenge_hex.replace(" ", "").replace("0x", ""))
    (out / "challenge.bin").write_bytes(ch)
    print(f"[*] challenge {len(ch)} bytes")

    # Local DLL
    try:
        br = SlaChallengeBridge(args.dll)
        print("[*] SLA exports:", br.exports)
        name, resp = br.challenge(ch, prefer_da=True)
        (out / "sla_response.bin").write_bytes(resp)
        (out / "sla_response.hex").write_text(resp.hex(), encoding="utf-8")
        print(f"[+] local {name}: {len(resp)} bytes → out/sla_response.bin")
        br.end(True)
    except Exception as e:
        print(f"[!] local SLA failed: {e}")

    if not args.cloud:
        return

    sp = ROOT / cfg.get("session_dir", "sessions") / "passport.json"
    if not sp.exists():
        print("[!] no passport session — run cli_auth_flow.py import first")
        return
    store = SessionStore(sp)
    ps = PassportSession.from_dict(store.data)
    pp = XiaomiPassport(user_agent=cfg.get("user_agent", "XiaomiPCSuite"))
    api = XiaomiFlashAuthAPI(
        pp,
        ps,
        region=args.region or cfg.get("region", "global"),
        client_id=str(cfg.get("client_id", "mtkFlash")),
        client_version=str(cfg.get("client_version", "6.3.706.22")),
    )
    api.get_nonce()
    j = api.aha_flash(ch.hex(), mtk=True)
    (out / "aha_flash.json").write_text(json.dumps(j, indent=2), encoding="utf-8")
    (out / "aha_http.json").write_text(json.dumps(api.last_raw, indent=2), encoding="utf-8")
    print("[*] ahaFlash response saved")
    blob = api.extract_result_bytes(j)
    if blob:
        (out / "aha_result.bin").write_bytes(blob)
        print(f"[+] aha_result.bin ({len(blob)} bytes)")
    else:
        print("[!] no parseable result — see aha_flash.json / aha_http.json")
        print(json.dumps(j, indent=2)[:1500])


if __name__ == "__main__":
    main()
