"""Probe 23 - the 0xDA mode 2/3 address gate, and the boundary of the mode 0 window.

Everything so far only ever exercised 0xDA mode 0 (read). Modes 2 and 3 are
the "cache" pair mtkclient's meta.py uses, and mode 2 was only ever tried at
address 0 - where it reads back what mode 3 wrote. If they have their own,
looser address gate, that is an arbitrary read.

Also pins down the mode 0 window at address 0: max length, and how it reacts
to unaligned addresses.

Read-only apart from mode 3 writes, which only ever target the address-0
object that the write has been verified against.
"""
import json
import struct
import sys
import time

from brom_usb import Log, Port, hx, release

log = Log("p23_modes")
res = {}
P = None
DEV = None
MARKER = bytes([0xA5, 0x5A, 0xC3, 0x3C, 0xDE, 0xAD, 0xBE, 0xEF])


def save():
    with open("p23_result.json", "w") as f:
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


def da(mode, addr, length, data=None):
    if not echo(0xDA):
        return None, b""
    echo(struct.pack(">I", mode))
    echo(struct.pack(">I", addr))
    echo(struct.pack(">I", length))
    if mode in (0, 2):
        st = peek(2, 600)
        if st == b"\x00\x00":
            out = b""
            t0 = time.time()
            while len(out) < length and time.time() - t0 < 4:
                try:
                    out += P.read(length - len(out), timeout=900)
                except Exception:
                    break
            P.read(2)
            return st, out
        return st, b""
    st = peek(2, 600)
    if st == b"\x00\x00":
        P.write((data or b"\x00")[:length])
        P.read(2)
        return st, b""
    return st, b""


def show(tag, st, data):
    log(f"{tag:<40} status={st.hex() if st else None} data={hx(data, 48) if data else ''}")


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
    log("\n########## 1 - mode 0 window at address 0 ##########")
    for length in (0x1, 0x4, 0x8, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x21, 0x24, 0x40):
        st, data = da(0, 0, length)
        log(f"mode0 @0 len={length:#04x}: status={st.hex() if st else None} data={hx(data, 32)}")
        res[f"mode0_0_len_{length:x}"] = {"status": st.hex() if st else None, "data": data.hex()}
        if data and any(data):
            for s in strings(data):
                log(f"    string: {s}")

    log("\n########## 2 - mode 0 with unaligned / odd addresses ##########")
    for addr in (0x1, 0x2, 0x3, 0x4, 0x8, 0xC, 0x10, 0x14, 0x18, 0x1C):
        st, data = da(0, addr, 0x10)
        log(f"mode0 @{addr:#06x} len=0x10: status={st.hex() if st else None} data={hx(data, 24)}")
        res[f"mode0_{addr:x}"] = {"status": st.hex() if st else None, "data": data.hex()}
        if data and any(data):
            for s in strings(data):
                log(f"    string: {s}")

    log("\n########## 3 - mode 2 across addresses (the untested gate) ##########")
    for addr in (0x0, 0x4, 0x10, 0x100, 0x1000, 0x10000, 0x100A00, 0x1000D000,
                 0x02000000, 0x02005E60, 0x02005E80, 0x1C007000, 0x40000000):
        st, data = da(2, addr, 0x10)
        log(f"mode2 @{addr:#010x}: status={st.hex() if st else None} data={hx(data, 24)}")
        res[f"mode2_{addr:x}"] = {"status": st.hex() if st else None, "data": data.hex()}
        if data and any(data):
            for s in strings(data):
                log(f"    string: {s}")

    log("\n########## 4 - plant a target address, then read it back with mode 2 ##########")
    for target in (0x02000000, 0x1000D000, 0x100A00, 0x02005E80):
        st, _ = da(3, 0, 4, struct.pack("<I", target))
        log(f"mode3 write {target:#x}: status={st.hex() if st else None}")
        st, data = da(2, target, 0x10)
        log(f"mode2 @{target:#x}: status={st.hex() if st else None} data={hx(data, 24)}")
        res[f"planted_{target:x}"] = {"status": st.hex() if st else None, "data": data.hex()}
        if data and any(data):
            for s in strings(data):
                log(f"    string: {s}")

    log("\n########## 5 - restore the marker, confirm mode 3 still writes ##########")
    st, _ = da(3, 0, 8, MARKER)
    st, data = da(2, 0, 8)
    log(f"mode2 @0: status={st.hex() if st else None} data={hx(data, 16)}")
    res["marker"] = data.hex()

    alive = echo(0xFD) and len(peek(4, 500)) == 4
    log(f"final pipe alive: {alive}")
    res["alive_final"] = alive
except Exception as e:
    log("aborted:", repr(e))
finally:
    save()
    release(P.dev)
    log("result: p23_result.json   log:", log.path)
