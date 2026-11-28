"""Probe 17 - does 0xE4 page through the BROM's log?

p16 showed the BROM answers 0xE4 with a text fragment ("000 0000\\r\\n" plus
two NUL bytes) before the 0xE4 echo and status 0x703A. If 0xE4 is a log
cursor, calling it repeatedly walks further into the boot log, and the boot
log is where a planted string would live.

Also re-reads the full log through 0xDD and 0xDF and diffs them, and tries
0xE4 with a few argument shapes in case it takes an index.

0xE8 is NOT run here: it stalls the bulk endpoint (p15, p16).
"""
import json
import struct
import sys
import time

from brom_usb import Log, Port, hx, release

log = Log("p17_e4")
res = {}
P = None
DEV = None


def save():
    with open("p17_result.json", "w") as f:
        json.dump(res, f, indent=2)


def connect(max_wait=1800):
    from brom_usb import handshake, wait_device
    import usb.util
    for attempt in range(1, max_wait):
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


def peek(n=0x40, t=300):
    try:
        return P.read(n, timeout=t)
    except Exception:
        return b""


def txt(b):
    return "".join(chr(c) if 32 <= c < 127 else ("\n" if c in (10, 13) else ".") for c in b)


P = connect()
if P is None:
    log("no BROM session")
    sys.exit(1)
DEV = P.dev

try:
    log("\n########## 0xDD / 0xDF full log ##########")
    for cmd, name in ((0xDD, "log_dd"), (0xDF, "log_df")):
        if not echo(cmd):
            log(f"{name}: no echo")
            continue
        n = peek(4, 600)
        log(f"{name} length field: {hx(n, 8)}")
        if len(n) == 4:
            clen = int.from_bytes(n, "big")
            log(f"{name} length: {clen}")
            if 0 < clen <= 0x10000:
                body = peek(clen, 1500)
                log(f"{name} body ({len(body)} bytes):\n{txt(body)}")
                res[name] = body.hex()
                with open(f"p17_{name}.bin", "wb") as f:
                    f.write(body)

    log("\n########## 0xE4 repeated - is it a log cursor? ##########")
    collected = []
    for i in range(40):
        try:
            P.write(b"\xe4")
        except Exception as e:
            log(f"0xE4 #{i}: write failed {repr(e)}")
            break
        d = peek(0x40, 300)
        if not d:
            log(f"0xE4 #{i}: nothing")
            continue
        collected.append(d)
        log(f"0xE4 #{i}: {len(d)} bytes: {hx(d, 64)}")
        log(f"          text: {txt(d)[:160]}")
    res["e4_stream"] = b"".join(collected).hex()
    if collected:
        with open("p17_e4_stream.bin", "wb") as f:
            f.write(b"".join(collected))
        joined = txt(b"".join(collected))
        log(f"\n--- 0xE4 stream as text ({len(collected)} replies) ---\n{joined}")

    log("\n########## 0xE4 with argument shapes ##########")
    for label, arg in (("zero", 0), ("one", 1), ("two", 2), ("idx45", 0x45),
                       ("len100", 0x100), ("addr100a00", 0x100A00)):
        if not echo(0xE4):
            log(f"0xE4 {label}: no echo")
            continue
        echo(struct.pack(">I", arg))
        d = peek(0x40, 600)
        log(f"0xE4 {label}: {len(d)} bytes: {hx(d, 64)} text={txt(d)[:120]}")
        res[f"e4_{label}"] = d.hex()

    log("\n########## 0xE3 variants ##########")
    for label, args in (("bare", []), ("with_zero", [0])):
        if not echo(0xE3):
            log(f"0xE3 {label}: no echo")
            continue
        for a in args:
            echo(struct.pack(">I", a))
        d = peek(0x40, 600)
        log(f"0xE3 {label}: {len(d)} bytes: {hx(d, 64)}")
        res[f"e3_{label}"] = d.hex()

    alive = echo(0xFD) and len(peek(4, 500)) == 4
    log(f"final pipe alive: {alive}")
    res["alive_final"] = alive
except Exception as e:
    log("aborted:", repr(e))
finally:
    save()
    release(P.dev)
    log("result: p17_result.json   log:", log.path)
