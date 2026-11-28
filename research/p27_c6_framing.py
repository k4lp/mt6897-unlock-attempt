"""Probe 27 - read-only. Resolve the one ambiguity p26 left: 0xC6 framing.

p26 sent 0xC6, got the echo and nothing else, then sent two zero bytes and got
"0000" back. Because the argument was zero, that could be either an echo of the
argument or a status word. Here the argument is non-zero, so the two cases
look different.

0xC6 is a read command (PWR_READ16). No write command is sent.
"""
import json
import os
import struct
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
os.chdir(HERE)

from brom_usb import Log, Port, release, handshake, wait_device  # noqa: E402
import usb.util  # noqa: E402

log = Log("p27_c6_framing")
res = {}
P = None


def save():
    with open("p27_result.json", "w") as f:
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


def sync():
    P.write(b"\xfd")
    d = P.read(5, timeout=600)
    ok = d.hex() == "fd12030000"
    log(f"sync check (0xFD): {d.hex()} -> {'in sync' if ok else 'OUT OF SYNC'}")
    return ok


P = connect()
if P is None:
    log("no BROM session")
    sys.exit(1)

try:
    sync()
    log("\n########## 0xC6 with a non-zero argument, fed two bytes at a time ##########")
    P.write(b"\xc6")
    e = P.read(1, timeout=500)
    log(f"0xC6 echo: {e.hex()}")
    res["echo"] = e.hex()
    steps = []
    for i, arg in enumerate((0x0102, 0x0304, 0x0506, 0x0708)):
        d = P.read(16, timeout=1200)
        if d:
            log(f"  unsolicited before arg {i}: {d.hex()}")
            steps.append({"unsolicited": d.hex()})
        P.write(struct.pack(">H", arg))
        d = P.read(16, timeout=1200)
        kind = "echo of the argument" if d == struct.pack(">H", arg) else ("nothing" if not d else "NOT a plain echo")
        log(f"  sent {arg:04x} -> {len(d)} bytes: {d.hex()}  ({kind})")
        steps.append({"sent": f"{arg:04x}", "got": d.hex()})
        res["steps"] = steps
        save()
        if d and d != struct.pack(">H", arg):
            break
    tail = P.read(32, timeout=1500)
    log(f"tail after arguments: {len(tail)} bytes: {tail.hex()}")
    res["tail"] = tail.hex()
    res["in_sync_after"] = sync()
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    release(P.dev)
    log("result: p27_result.json   log:", log.path)
