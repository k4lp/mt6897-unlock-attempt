"""Probe 24 - the PWR block and 0xC8, sent WITH arguments.

Every sweep so far sent one byte and read the echo. That is fine for the
identity commands but it under-tests the block the preloader maps as:

    0xC4 PWR_INIT      0xC5 PWR_DEINIT
    0xC6 PWR_READ16    0xC7 PWR_WRITE16
    0xC0-0xC3 OLD_SLA_SEND_AUTH / GET_RN / VERIFY_RN
    0xC8 CMD_C8 "cache control"

Bare, they all just echo. PWR_READ16 in particular is a *register* read, and
the SLA gate we mapped sits on the generic memory paths (READ32 and 0xDA) -
a power-management register read may travel a different route entirely.

0xC7 (write) and 0xC1 (send auth) are not exercised: this stays read-only.

Phase 1  0xC6 with an address argument, across a spread of addresses
Phase 2  0xC8 with argument shapes
Phase 3  0xC2 (OLD_SLA_GET_RN) bare - it may hand back a random number
Phase 4  0xC0/0xC1/0xC3/0xC4/0xC5 bare, in case any answers with data
"""
import json
import struct
import sys
import time

from brom_usb import Log, Port, hx, release

log = Log("p24_pwr")
res = {}
P = None
DEV = None


def save():
    with open("p24_result.json", "w") as f:
        json.dump(res, f, indent=2)


def connect(max_wait=1800):
    from brom_usb import handshake, wait_device
    import usb.util
    for attempt in range(1, max_wait):
        time.sleep(6.0)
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


def peek(n=0x40, t=500):
    try:
        return P.read(n, timeout=t)
    except Exception:
        return b""


def txt(b):
    return "".join(chr(c) if 32 <= c < 127 else ("\n" if c in (10, 13) else ".") for c in b)


def show(tag, data):
    log(f"{tag:<44} {len(data)} bytes: {hx(data, 48)}")
    if data:
        log(f"{'':<44} text: {txt(data)[:200]}")


def strings(data, minlen=5):
    out, cur = [], b""
    for c in data:
        if 32 <= c < 127:
            cur += bytes([c])
        else:
            if len(cur) >= minlen:
                out.append(cur.decode())
            cur = b""
    if len(cur) >= minlen:
        out.append(cur.decode())
    return out


P = connect()
if P is None:
    log("no BROM session")
    sys.exit(1)
DEV = P.dev

try:
    log("\n########## 1 - 0xC6 PWR_READ16 with an address ##########")
    for addr in (0x0, 0x4, 0x1000, 0x10000, 0x100A00, 0x1000D000, 0x1C007000,
                 0x02000000, 0x02005E60, 0x02005E80, 0x11002000, 0x40000000):
        if not echo(0xC6):
            log(f"0xC6 @{addr:#x}: no echo")
            break
        echo(struct.pack(">I", addr))
        d = peek(0x40, 600)
        show(f"0xC6 @{addr:#010x}", d)
        res[f"c6_{addr:x}"] = d.hex()
        if d and any(d):
            for s in strings(d):
                log(f"    string: {s}")

    log("\n########## 2 - 0xC8 cache control with arguments ##########")
    for label, args in (("none", []), ("zero", [0]), ("one", [1]),
                        ("addr_100a00", [0x100A00]), ("zero_len", [0, 0])):
        if not echo(0xC8):
            log(f"0xC8 {label}: no echo")
            break
        for a in args:
            echo(struct.pack(">I", a))
        d = peek(0x40, 600)
        show(f"0xC8 {label}", d)
        res[f"c8_{label}"] = d.hex()
        if d and any(d):
            for s in strings(d):
                log(f"    string: {s}")

    log("\n########## 3 - 0xC2 OLD_SLA_GET_RN ##########")
    if echo(0xC2):
        d = peek(0x100, 800)
        show("0xC2", d)
        res["c2"] = d.hex()
    else:
        log("0xC2: no echo")

    log("\n########## 4 - remaining PWR / OLD_SLA bytes, bare ##########")
    for cmd in (0xC0, 0xC1, 0xC3, 0xC4, 0xC5):
        if not echo(cmd):
            log(f"cmd {cmd:#04x}: no echo")
            break
        d = peek(0x40, 600)
        show(f"cmd {cmd:#04x}", d)
        res[f"cmd_{cmd:02x}"] = d.hex()

    log("\n########## 5 - sanity: the gate is still where it was ##########")
    if echo(0xDA):
        echo(struct.pack(">I", 0))
        echo(struct.pack(">I", 0))
        echo(struct.pack(">I", 0x10))
        st = peek(2, 600)
        data = peek(0x10, 600) if st == b"\x00\x00" else b""
        log(f"0xDA mode0 @0: status={st.hex() if st else None} data={hx(data, 32)}")
    alive = echo(0xFD) and len(peek(4, 500)) == 4
    log(f"final pipe alive: {alive}")
    res["alive_final"] = alive
except Exception as e:
    log("aborted:", repr(e))
finally:
    save()
    release(P.dev)
    log("result: p24_result.json   log:", log.path)
