#!/usr/bin/env python3
"""
Full Xiaomi MTK authorized-flash auth flow (replica of account_auth.exe).

Steps:
  1) Passport session (import recommended)
  2) POST nonce
  3) userStatus
  4) applyBind (account/PC authorization)
  5) ahaFlash / mtk ahaFlash with the device challenge as flashToken
  6) Write result bytes for mtkclient / SLA

Examples:
  python cli_auth_flow.py import --user-id 123 --ssecurity XXX --service-token YYY
  python cli_auth_flow.py status
  python cli_auth_flow.py bind
  python cli_auth_flow.py aha --request-hex 001122... --mtk
  python cli_auth_flow.py run --request-hex 001122...
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))

from lib.passport import XiaomiPassport, PassportSession
from lib.flash_api import XiaomiFlashAuthAPI, HOSTS
from lib.session_store import SessionStore


def load_cfg(path: Path) -> dict:
    if path.exists():
        return json.loads(path.read_text(encoding="utf-8"))
    # defaults
    ex = ROOT / "config.example.json"
    return json.loads(ex.read_text(encoding="utf-8")) if ex.exists() else {}


def session_path(cfg: dict) -> Path:
    d = ROOT / cfg.get("session_dir", "sessions")
    d.mkdir(parents=True, exist_ok=True)
    return d / "passport.json"


def out_dir(cfg: dict) -> Path:
    d = ROOT / cfg.get("out_dir", "out")
    d.mkdir(parents=True, exist_ok=True)
    return d


def get_api(cfg: dict, store: SessionStore) -> XiaomiFlashAuthAPI:
    ps = PassportSession.from_dict(store.data)
    if not ps.user_id or not ps.ssecurity:
        raise SystemExit("No passport session. Run: cli_auth_flow.py import ...")
    pp = XiaomiPassport(
        passport_base=cfg.get("passport_base", "https://account.xiaomi.com"),
        sid=cfg.get("sid", "unlockApi"),
        user_agent=cfg.get("user_agent", "XiaomiPCSuite"),
    )
    return XiaomiFlashAuthAPI(
        passport=pp,
        session=ps,
        region=cfg.get("region", "global"),
        client_id=str(cfg.get("client_id", "mtkFlash")),
        client_version=str(cfg.get("client_version", "6.3.706.22")),
        user_agent=cfg.get("user_agent", "XiaomiPCSuite"),
        sign_algo=cfg.get("sign_algo", "sha1"),
        sign_key_mode=cfg.get("sign_key_mode", "ssecurity_b64"),
    )


def cmd_import(args, cfg):
    store = SessionStore(session_path(cfg))
    cookies = {}
    if args.cookie_file:
        # name=value; name=value  OR json
        raw = Path(args.cookie_file).read_text(encoding="utf-8").strip()
        if raw.startswith("{"):
            cookies = json.loads(raw)
        else:
            for part in raw.replace("\n", ";").split(";"):
                part = part.strip()
                if "=" in part:
                    k, v = part.split("=", 1)
                    cookies[k.strip()] = v.strip()
    pp = XiaomiPassport(user_agent=cfg.get("user_agent", "XiaomiPCSuite"))
    if args.pass_token and args.user_id and not args.ssecurity:
        print("[*] Logging in with passToken...")
        ps = pp.login_with_passtoken(args.user_id, args.pass_token)
    elif args.password and args.user:
        print("[*] Password login (may fail on captcha)...")
        ps = pp.login_with_password(args.user, args.password)
    else:
        if not args.ssecurity or not args.user_id:
            raise SystemExit("Need --user-id and --ssecurity (or password / passToken login)")
        ps = pp.import_manual(
            user_id=args.user_id,
            ssecurity=args.ssecurity,
            service_token=args.service_token or "",
            pass_token=args.pass_token or "",
            cookies=cookies,
        )
    store.update(**ps.to_dict())
    print("[+] Session saved:", session_path(cfg))
    print(json.dumps({k: (v[:16] + "…") if isinstance(v, str) and len(v) > 20 else v
                      for k, v in ps.to_dict().items() if k != "cookies"}, indent=2))


def cmd_status(args, cfg):
    store = SessionStore(session_path(cfg))
    api = get_api(cfg, store)
    print("[*] nonce…")
    print(json.dumps(api.get_nonce(), indent=2)[:1500])
    print("[*] userStatus…")
    j = api.user_status()
    print(json.dumps(j, indent=2)[:2000])
    (out_dir(cfg) / "user_status.json").write_text(json.dumps(j, indent=2), encoding="utf-8")
    print("[*] last request:", api.last_raw.get("url"))
    print("    joinedStr:", api.last_raw.get("joinedStr"))


def cmd_bind(args, cfg):
    store = SessionStore(session_path(cfg))
    api = get_api(cfg, store)
    api.get_nonce()
    j = api.apply_bind(shop_phone=args.phone or "", shop_address=args.address or "")
    print(json.dumps(j, indent=2)[:2000])
    (out_dir(cfg) / "apply_bind.json").write_text(json.dumps(j, indent=2), encoding="utf-8")


def cmd_aha(args, cfg):
    store = SessionStore(session_path(cfg))
    api = get_api(cfg, store)

    req = (args.request_hex or "").replace(" ", "").replace("0x", "")
    if args.request_file:
        raw = Path(args.request_file).read_bytes()
        # allow hex text file
        try:
            txt = raw.decode("ascii").strip()
            if all(c in "0123456789abcdefABCDEF \n\r" for c in txt):
                req = "".join(txt.split())
            else:
                req = raw.hex()
        except Exception:
            req = raw.hex()

    if not req:
        raise SystemExit("Provide --request-hex or --request-file (device challenge blob)")

    print(f"[*] ahaFlash mtk={not args.generic} request_len={len(req)//2}")
    api.get_nonce()
    j = api.aha_flash(
        req,
        mtk=not args.generic,
        flash_token=args.flash_token or None,
    )
    print(json.dumps(j, indent=2)[:3000])
    outp = out_dir(cfg)
    (outp / "aha_flash.json").write_text(json.dumps(j, indent=2), encoding="utf-8")
    (outp / "aha_last_http.json").write_text(json.dumps(api.last_raw, indent=2), encoding="utf-8")

    blob = api.extract_result_bytes(j)
    if blob:
        path = outp / "aha_result.bin"
        path.write_bytes(blob)
        print(f"[+] wrote {path} ({len(blob)} bytes)")
        (outp / "aha_result.hex").write_text(blob.hex(), encoding="utf-8")
    else:
        print("[!] could not parse result bytes — inspect aha_flash.json")


def cmd_run(args, cfg):
    """nonce → status → bind → aha in one shot."""
    store = SessionStore(session_path(cfg))
    api = get_api(cfg, store)
    print("[1] nonce")
    print(json.dumps(api.get_nonce(), indent=2)[:800])
    print("[2] userStatus")
    st = api.user_status()
    print(json.dumps(st, indent=2)[:800])
    print("[3] applyBind")
    b = api.apply_bind()
    print(json.dumps(b, indent=2)[:800])
    if args.request_hex or args.request_file:
        cmd_aha(args, cfg)
    else:
        print("[*] no request blob — skip ahaFlash (pass --request-hex when you have BROM challenge)")


def cmd_hosts(_args, cfg):
    print(json.dumps(HOSTS, indent=2))
    print("active region:", cfg.get("region", "global"))


def main():
    ap = argparse.ArgumentParser(description="Xiaomi MTK auth flow replica")
    ap.add_argument("--config", default=str(ROOT / "config.json"))
    sub = ap.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("import", help="Import / login passport session")
    p.add_argument("--user-id")
    p.add_argument("--ssecurity")
    p.add_argument("--service-token")
    p.add_argument("--pass-token")
    p.add_argument("--user", help="email/phone for password login")
    p.add_argument("--password")
    p.add_argument("--cookie-file")
    p.set_defaults(func=cmd_import)

    p = sub.add_parser("status", help="nonce + userStatus")
    p.set_defaults(func=cmd_status)

    p = sub.add_parser("bind", help="applyBind PC/account authorization")
    p.add_argument("--phone", default="")
    p.add_argument("--address", default="")
    p.set_defaults(func=cmd_bind)

    p = sub.add_parser("aha", help="ahaFlash / mtk ahaFlash")
    p.add_argument("--request-hex")
    p.add_argument("--request-file")
    p.add_argument("--flash-token")
    p.add_argument("--generic", action="store_true", help="use /api/v1/flash/ahaFlash not mtk path")
    p.set_defaults(func=cmd_aha)

    p = sub.add_parser("run", help="full flow")
    p.add_argument("--request-hex")
    p.add_argument("--request-file")
    p.add_argument("--flash-token")
    p.add_argument("--generic", action="store_true")
    p.set_defaults(func=cmd_run)

    p = sub.add_parser("hosts", help="list regional API hosts")
    p.set_defaults(func=cmd_hosts)

    args = ap.parse_args()
    cfg_path = Path(args.config)
    if not cfg_path.exists():
        # copy example
        ex = ROOT / "config.example.json"
        if ex.exists() and args.config.endswith("config.json"):
            cfg_path.write_text(ex.read_text(encoding="utf-8"), encoding="utf-8")
            print(f"[*] wrote default {cfg_path}")
    cfg = load_cfg(cfg_path)
    args.func(args, cfg)


if __name__ == "__main__":
    main()
