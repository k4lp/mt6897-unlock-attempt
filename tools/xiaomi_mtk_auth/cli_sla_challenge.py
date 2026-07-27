#!/usr/bin/env python3
"""Call SLA_Challenge*.dll the way SPFT / account_auth do.

Examples:
  python cli_sla_challenge.py --dll path\\SLA_Challenge1.dll --hex 001122...
  python cli_sla_challenge.py --dll ... --file challenge.bin --out response.bin
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))

from lib.sla_bridge import SlaChallengeBridge


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument(
        "--dll",
        default=r"C:\UnlockPOCOX6Pro\AAA-NEWFILES\Mediatek V6\SLA_Challenge1.dll",
    )
    ap.add_argument("--hex")
    ap.add_argument("--file")
    ap.add_argument("--out", default=str(ROOT / "out" / "sla_response.bin"))
    ap.add_argument("--brom", action="store_true", help="prefer SLA_Challenge over DA_SLA_Challenge")
    args = ap.parse_args()

    if args.hex:
        data = bytes.fromhex(args.hex.replace(" ", "").replace("0x", ""))
    elif args.file:
        data = Path(args.file).read_bytes()
    else:
        raise SystemExit("Provide --hex or --file")

    br = SlaChallengeBridge(args.dll)
    print("[*] DLL:", args.dll)
    print("[*] exports:", br.exports)
    cf = br.can_flash()
    if cf is not None:
        print("[*] can_flash =", cf)

    name, resp = br.challenge(data, prefer_da=not args.brom)
    print(f"[+] {name} → {len(resp)} bytes")
    print("    hex:", resp.hex())
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(resp)
    (out.with_suffix(".hex")).write_text(resp.hex(), encoding="utf-8")
    print("[+] wrote", out)
    try:
        br.end(prefer_da=not args.brom)
    except Exception:
        pass


if __name__ == "__main__":
    main()
