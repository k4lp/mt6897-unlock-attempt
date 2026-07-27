#!/usr/bin/env python3
"""
Brute-force DA loaders + auth files + SLA_Challenge DLLs against live BROM.
Does not trust folder/file names — only tries uploading whatever is in each blob.
"""
from __future__ import annotations

import os
import sys
import time
import ctypes
import hashlib
import logging
import traceback
from pathlib import Path

ROOT = Path(r"C:\UnlockPOCOX6Pro")
MTK = Path(r"C:\mtkclient")
sys.path.insert(0, str(MTK))

os.environ["PATH"] = (
    str(MTK / "mtkclient" / "Windows")
    + os.pathsep
    + r"C:\Program Files\UsbDk Runtime Library"
    + os.pathsep
    + os.environ.get("PATH", "")
)

from mtkclient.config.mtk_config import MtkConfig
from mtkclient.Library.mtk_class import Mtk
from mtkclient.Library.DA.mtk_da_handler import DaHandler

PL = ROOT / "tools" / "duchamp_kit" / "preloader_duchamp.bin"
if not PL.exists():
    PL = ROOT / "firmware" / "stock" / "duchamp_da_materials" / "preloader_duchamp.bin"

LOG = ROOT / "security" / "DAA" / "not_working" / "brute_results.log"
RESULTS = ROOT / "security" / "DAA" / "not_working" / "brute_hits.txt"


def log(msg: str):
    line = f"{time.strftime('%H:%M:%S')} {msg}"
    print(line, flush=True)
    with open(LOG, "a", encoding="utf-8", errors="replace") as f:
        f.write(line + "\n")


def collect_das() -> list[Path]:
    roots = [
        ROOT / "AAA-NEWFILES",
        ROOT / "tools",
        ROOT / "firmware",
        ROOT / "security",
        MTK / "mtkclient" / "Loader",
    ]
    files: list[Path] = []
    for r in roots:
        if not r.exists():
            continue
        for p in r.rglob("*"):
            if not p.is_file() or p.suffix.lower() != ".bin":
                continue
            n = p.name.lower()
            if "da" in n or "allinone" in n or p.parent.name.lower() == "download_agent":
                # skip huge metadata-looking blobs
                if p.stat().st_size > 40_000_000:
                    continue
                if p.stat().st_size < 50_000:
                    continue
                files.append(p)
    # dedup by size+sha of head
    seen = set()
    out = []
    for p in files:
        try:
            h = hashlib.sha256(p.read_bytes()[:65536] + str(p.stat().st_size).encode()).hexdigest()
        except OSError:
            continue
        if h in seen:
            continue
        seen.add(h)
        # require MTK DA magic
        head = p.read_bytes()[:0x80]
        if b"MTK_DOWNLOAD_AGENT" not in head and b"MTK_DA" not in head:
            continue
        out.append(p)
    # sort: prefer smaller single-ish, then name contains 1203-ish later
    out.sort(key=lambda p: (0 if b"v6" in p.read_bytes()[:0x40].lower() or b"MTK_DA_v6" in p.read_bytes()[:0x40] else 1, p.stat().st_size))
    return out


def collect_auths() -> list[Path | None]:
    auths: list[Path | None] = [None]  # no-auth first
    for r in [ROOT / "AAA-NEWFILES", ROOT / "security", ROOT / "tools"]:
        if not r.exists():
            continue
        for p in r.rglob("*.auth"):
            auths.append(p)
    # unique
    seen = set()
    res: list[Path | None] = []
    for a in auths:
        key = "none" if a is None else hashlib.sha256(a.read_bytes()).hexdigest()
        if key in seen:
            continue
        seen.add(key)
        res.append(a)
    return res


def collect_sla_dlls() -> list[Path]:
    dlls = []
    for r in [ROOT / "AAA-NEWFILES", ROOT / "tools"]:
        if not r.exists():
            continue
        for p in r.rglob("SLA_Challenge*.dll"):
            dlls.append(p)
    return list(dict.fromkeys(dlls))


def try_sla_dlls(challenge: bytes) -> list[bytes]:
    """Call every SLA_Challenge* export we can bind; return candidate responses."""
    responses = []
    for dll_path in collect_sla_dlls():
        try:
            dll = ctypes.WinDLL(str(dll_path))
        except OSError as e:
            log(f"  dll load fail {dll_path.name}: {e}")
            continue
        for exp in ("SLA_Challenge", "DA_SLA_Challenge", "_SLA_ChallengeEx@24"):
            if not hasattr(dll, exp):
                continue
            func = getattr(dll, exp)
            # Heuristic signatures tried:
            # 1) int SLA_Challenge(uchar* in, uint inlen, uchar* out, uint* outlen)
            # 2) int SLA_Challenge(void* h, void* u, uchar* in, uint inlen, uchar** out, uint* outlen)
            outbuf = (ctypes.c_ubyte * 0x200)()
            outlen = ctypes.c_uint(0x200)
            inbuf = (ctypes.c_ubyte * len(challenge)).from_buffer_copy(challenge)
            try:
                func.argtypes = [
                    ctypes.POINTER(ctypes.c_ubyte),
                    ctypes.c_uint,
                    ctypes.POINTER(ctypes.c_ubyte),
                    ctypes.POINTER(ctypes.c_uint),
                ]
                func.restype = ctypes.c_int
                rc = func(inbuf, len(challenge), outbuf, ctypes.byref(outlen))
                resp = bytes(outbuf[: outlen.value])
                if resp and resp != b"\x00" * len(resp):
                    log(f"  {dll_path.name}!{exp} rc={rc} outlen={outlen.value}")
                    responses.append(resp)
            except Exception:
                pass
            try:
                out_ptr = ctypes.POINTER(ctypes.c_ubyte)()
                outlen2 = ctypes.c_uint(0)
                func.argtypes = [
                    ctypes.c_void_p,
                    ctypes.c_void_p,
                    ctypes.POINTER(ctypes.c_ubyte),
                    ctypes.c_uint,
                    ctypes.POINTER(ctypes.POINTER(ctypes.c_ubyte)),
                    ctypes.POINTER(ctypes.c_uint),
                ]
                func.restype = ctypes.c_int
                rc = func(None, None, inbuf, len(challenge), ctypes.byref(out_ptr), ctypes.byref(outlen2))
                if out_ptr and outlen2.value and outlen2.value < 0x1000:
                    resp = ctypes.string_at(out_ptr, outlen2.value)
                    if resp:
                        log(f"  {dll_path.name}!{exp} ptr-rc={rc} outlen={outlen2.value}")
                        responses.append(resp)
            except Exception:
                pass
    return responses


def one_attempt(loader: Path, auth: Path | None, preloader: Path) -> str:
    """Returns status string: ok / sla / fail / usb_dead"""
    cfg = MtkConfig(loglevel=logging.ERROR)
    cfg.preload = str(preloader) if preloader.exists() else None
    # MtkConfig field names
    if hasattr(cfg, "preloader"):
        cfg.preloader = str(preloader) if preloader.exists() else None
    cfg.loader = str(loader)
    cfg.auth = str(auth) if auth else None
    cfg.skipwdt = True
    cfg.reconnect = True

    mtk = Mtk(config=cfg, loglevel=logging.ERROR)
    dah = DaHandler(mtk, loglevel=logging.ERROR)
    try:
        mtk = dah.configure_da(mtk)
        if mtk is None:
            return "no_connect"
        # if we got here with storage, success
        if getattr(mtk, "daloader", None) and getattr(mtk.daloader, "flash", None):
            return "ok"
        # try printgpt path
        try:
            gpt = mtk.daloader.get_gpt()
            if gpt:
                return "ok_gpt"
        except Exception as e:
            err = str(e).lower()
            if "sla" in err:
                return f"sla:{e}"
            return f"fail:{e}"
        return "connected_no_gpt"
    except Exception as e:
        err = str(e)
        low = err.lower()
        if "sla" in low:
            return f"sla:{err}"
        if "usb" in low or "10060" in low or "input/output" in low:
            return f"usb_dead:{err}"
        return f"fail:{err}"
    finally:
        try:
            mtk.port.close()
        except Exception:
            pass


def main():
    LOG.write_text("", encoding="utf-8")
    RESULTS.write_text("", encoding="utf-8")
    das = collect_das()
    auths = collect_auths()
    log(f"DA blobs: {len(das)}  auth variants: {len(auths)}  preloader={PL}")
    log("Waiting for BROM (Vol Up+Down). Each fail may need re-plug.")

    # Prefer V6 / known paths first
    def rank(p: Path) -> tuple:
        b = p.read_bytes()[:0x80]
        v6 = 0 if b"MTK_DA_v6" in b else 1
        return (v6, p.stat().st_size, str(p))

    das = sorted(das, key=rank)

    # Also dump SLA dll list
    for d in collect_sla_dlls():
        log(f"SLA dll present: {d}")

    attempt = 0
    for da in das:
        for auth in auths:
            attempt += 1
            an = "noauth" if auth is None else auth.name
            log(f"[{attempt}] TRY da={da.name} ({da.stat().st_size}) auth={an}")
            # subprocess for isolation — mtkclient CLI more reliable than partial API
            import subprocess

            cmd = [
                sys.executable,
                str(MTK / "mtk.py"),
                "printgpt",
                "--loader",
                str(da),
                "--skipwdt",
            ]
            if PL.exists():
                cmd += ["--preloader", str(PL)]
            if auth is not None:
                cmd += ["--auth", str(auth)]
            env = os.environ.copy()
            try:
                r = subprocess.run(
                    cmd,
                    cwd=str(MTK),
                    capture_output=True,
                    text=True,
                    encoding="utf-8",
                    errors="replace",
                    timeout=90,
                )
                out = (r.stdout or "") + "\n" + (r.stderr or "")
            except subprocess.TimeoutExpired as e:
                out = (e.stdout or "") + "\n" + (e.stderr or "") + "\nTIMEOUT"
                r = type("R", (), {"returncode": -1})()

            # classify
            status = "unknown"
            if "Progress: |" in out or "GPT Table" in out or "Sector size" in out:
                status = "SUCCESS"
            elif "Bad sla challenge" in out or "SLA required" in out:
                status = "SLA_BLOCK"
            elif "No da_loader" in out:
                status = "NO_LOADER"
            elif "Error on DA_Send" in out or "Failed to upload da" in out:
                status = "DA_SEND_FAIL"
            elif "Input/Output Error" in out or "10060" in out:
                status = "USB_DEAD"
            elif "Couldn't detect" in out and "Device detected" not in out:
                status = "NO_DEVICE"
            elif "Device detected" in out:
                status = "REACHED_BROM"

            # keep interesting lines
            keys = [
                "Forced DA",
                "Using custom loader",
                "CPU:",
                "SLA",
                "Auth",
                "DA_Send",
                "Failed",
                "Error",
                "GPT",
                "Progress",
                "hw_code",
                "dacode",
            ]
            interesting = [
                ln for ln in out.splitlines() if any(k.lower() in ln.lower() for k in keys)
            ][-15:]
            log(f"  => {status} rc={getattr(r, 'returncode', '?')}")
            for ln in interesting:
                log(f"     {ln[:200]}")

            if status == "SUCCESS":
                hit = f"HIT da={da} auth={an}\n"
                RESULTS.write_text(hit + out[-4000:], encoding="utf-8")
                log("*** SUCCESS — stopping brute ***")
                return 0

            if status in ("USB_DEAD", "NO_DEVICE"):
                log("  device gone — waiting for re-entry (20s poll)...")
                # wait until device comes back by short gettargetconfig-ish probe
                time.sleep(2)

    log("Brute finished — no SUCCESS")
    return 1


if __name__ == "__main__":
    sys.exit(main())
