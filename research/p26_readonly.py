"""Probe 26 - read-only. Settles framing facts the write-up gets wrong or never checked.

Nothing here writes to the device beyond command bytes for read commands.

  1  identity reads with full framing (0xFD, 0xFC, 0xD8, 0xFB, 0xE1, 0xE7)
  2  0xDF FIRST this session, read completely (p16 only read 64 of 76 bytes),
     then 0xDD - which one carries a status trailer, and does 0xDD come back
     empty once 0xDF has drained the buffer
  3  standard USB GET_DESCRIPTOR reads (device, config, strings 0-5)
  4  last, because its framing is unknown: one 0xC6 read attempt
"""
import json
import os
import struct
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
os.chdir(HERE)

from brom_usb import Log, Port, hx, release, handshake, wait_device  # noqa: E402
import usb.util  # noqa: E402

log = Log("p26_readonly")
res = {}
P = None


def save():
    with open("p26_result.json", "w") as f:
        json.dump(res, f, indent=2)


def connect(attempts=40):
    for attempt in range(1, attempts + 1):
        time.sleep(8.0)
        dev = wait_device(timeout=6, log=log)
        if dev is None:
            log(f"  device not present (attempt {attempt})")
            continue
        try:
            usb.util.claim_interface(dev, 1)
        except Exception:
            pass
        try:
            dev.ctrl_transfer(0x21, 0x20, 0, 0, bytes([0x00, 0x60, 0x24, 0x00, 0x00, 0x00, 0x08]), timeout=500)
            dev.ctrl_transfer(0x21, 0x22, 0x03, 0, b"", timeout=500)
        except Exception:
            pass
        if handshake(dev, log=log, tries=4):
            log(f"session up (attempt {attempt})")
            return Port(dev, log)
        log(f"  handshake refused (attempt {attempt})")
        release(dev)
    return None


def echo(data):
    if isinstance(data, int):
        data = bytes([data])
    P.write(data)
    back = P.read(len(data), timeout=500)
    if back != data:
        log(f"  echo mismatch sent={data.hex()} got={back.hex()}")
    return back == data


def txt(b):
    return "".join(chr(c) if 32 <= c < 127 else "." for c in b)


def fixed(cmd, name, n):
    """echo, then read up to n bytes (short timeout tells us the true size)."""
    if not echo(cmd):
        log(f"{name}: no echo")
        return
    d = P.read(n, timeout=500)
    log(f"{name:<18} {len(d)}/{n} bytes: {d.hex()}")
    res[name] = d.hex()
    save()


def lenpref(cmd, name):
    if not echo(cmd):
        log(f"{name}: no echo")
        return
    n = P.read(4, timeout=600)
    if len(n) != 4:
        log(f"{name}: bad length field {n.hex()}")
        return
    clen = int.from_bytes(n, "big")
    body = P.read(clen, timeout=2000) if 0 < clen <= 0x10000 else b""
    tr = P.read(2, timeout=500)
    log(f"{name:<18} length={clen} body={len(body)} bytes trailer={tr.hex() or 'NONE'}")
    log(f"{'':<18} {hx(body, 80)}")
    if body:
        log(f"{'':<18} {txt(body)}")
    res[name] = {"length": clen, "body": body.hex(), "trailer": tr.hex()}
    save()


P = connect()
if P is None:
    log("no BROM session")
    sys.exit(1)
DEV = P.dev

try:
    log("\n########## 1 - identity, full framing ##########")
    fixed(0xFD, "hw_code", 4)
    fixed(0xFC, "hw_sw_ver", 8)
    fixed(0xD8, "target_config", 6)
    fixed(0xFB, "pl_cap", 8)
    lenpref(0xE1, "me_id")
    lenpref(0xE7, "soc_id")

    log("\n########## 2 - 0xDF first, then 0xDD ##########")
    lenpref(0xDF, "log_df_first")
    lenpref(0xDD, "log_dd_second")
    ok = echo(0xFD)
    d = P.read(4, timeout=500)
    log(f"sync check hw_code: {d.hex()} (echo ok={ok})")
    res["sync_after_logs"] = ok and d.hex() == "12030000"

    log("\n########## 3 - standard descriptors (EP0, GET_DESCRIPTOR) ##########")
    for name, wvalue, windex, n in (("device", 0x0100, 0, 18), ("config", 0x0200, 0, 255),
                                    ("string0", 0x0300, 0, 255), ("string1", 0x0301, 0x0409, 255),
                                    ("string2", 0x0302, 0x0409, 255), ("string3", 0x0303, 0x0409, 255),
                                    ("string4", 0x0304, 0x0409, 255), ("string5", 0x0305, 0x0409, 255)):
        try:
            d = bytes(DEV.ctrl_transfer(0x80, 6, wvalue, windex, n, timeout=500))
            declared = d[0] if d else 0
            log(f"{name:<8} got {len(d)} bytes, bLength={declared}: {hx(d, 96)}")
            if name.startswith("string") and len(d) > 2:
                log(f"{'':<8} text: {d[2:declared].decode('utf-16-le', 'replace')!r}  extra beyond bLength: {d[declared:].hex() or 'none'}")
            res[f"desc_{name}"] = d.hex()
        except Exception as e:
            log(f"{name:<8} {type(e).__name__}: {e}")
            res[f"desc_{name}"] = repr(e)
        save()
    ok = echo(0xFD)
    d = P.read(4, timeout=500)
    log(f"sync check hw_code: {d.hex()} (echo ok={ok})")

    log("\n########## 4 - one 0xC6 read attempt (framing unknown, so last) ##########")
    if echo(0xC6):
        d = P.read(8, timeout=1500)
        log(f"0xC6 bare: {len(d)} bytes after echo: {d.hex()}")
        res["c6_bare"] = d.hex()
        if not d:
            P.write(struct.pack(">H", 0))
            d = P.read(16, timeout=1500)
            log(f"0xC6 + u16 0: {len(d)} bytes: {d.hex()}")
            res["c6_u16"] = d.hex()
    else:
        log("0xC6: no echo")
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    release(P.dev)
    log("result: p26_result.json   log:", log.path)
