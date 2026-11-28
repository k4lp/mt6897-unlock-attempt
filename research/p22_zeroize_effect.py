"""Probe 22 - what does 0xF0 actually zeroize?

p21 sent 0xF0 and the session survived: echo f0, no payload, identifiers
unchanged, memory gate unchanged. The only delta was the boot log dropping
from 69 bytes to 0 - but 0xDD drains that buffer anyway, so that is not proof.

This probe settles it. In one session:

  1  plant a marker in the 0xDA cache (mode 3 write at address 0) and read it
     back (mode 2) - proof of what that RAM object holds
  2  send 0xF0
  3  read the cache again - if the marker is gone, 0xF0 really zeroed RAM
  4  read 0xDD and 0xDF - the log, with 0xF0 as the FIRST thing that ran in
     the session, so a zero length means zeroized and 69 means untouched
  5  re-read the identifiers and the memory gate
"""
import json
import struct
import sys
import time

from brom_usb import Log, Port, hx, release

log = Log("p22_zeroize_effect")
res = {}
P = None
DEV = None
MARKER = bytes([0xA5, 0x5A, 0xC3, 0x3C, 0xDE, 0xAD, 0xBE, 0xEF])


def save():
    with open("p22_result.json", "w") as f:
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


def read32(addr, dwords=4):
    if not echo(0xD1):
        return None, b""
    echo(struct.pack(">I", addr))
    echo(struct.pack(">I", dwords))
    st = peek(2, 600)
    if st == b"\x00\x00":
        out = peek(dwords * 4, 1500)
        P.read(2)
        return st, out
    return st, b""


def lenpref(cmd, name):
    if not echo(cmd):
        log(f"{name}: no echo")
        return b""
    n = peek(4, 600)
    if len(n) != 4:
        log(f"{name}: bad length field {hx(n, 8)}")
        return b""
    clen = int.from_bytes(n, "big")
    body = b""
    if 0 < clen <= 0x10000:
        body = peek(clen, 1500)
    log(f"{name}: length {clen}, {len(body)} bytes: {hx(body, 48)}")
    res[name + "_len"] = clen
    res[name] = body.hex()
    return body


P = connect()
if P is None:
    log("no BROM session")
    sys.exit(1)
DEV = P.dev

try:
    log("\n########## 1 - plant a RAM marker ##########")
    show_st, _ = da(3, 0, 8, MARKER)
    log(f"mode3 write marker: status={show_st.hex() if show_st else None}")
    st, data = da(2, 0, 8)
    log(f"mode2 read marker:  status={st.hex() if st else None} data={hx(data, 16)}")
    res["marker_before"] = data.hex()
    res["marker_present_before"] = data == MARKER

    log("\n########## 2 - 0xF0 ZEROIZATION ##########")
    P.write(b"\xf0")
    log("  0xF0 written")
    ech = peek(1, 800)
    log(f"  echo: {hx(ech, 8)}")
    body = peek(0x40, 1000)
    log(f"  response: {len(body)} bytes: {hx(body, 64)}")
    res["zeroize_echo"] = ech.hex()
    res["zeroize_response"] = body.hex()

    log("\n########## 3 - what survived ##########")
    st, data = da(2, 0, 8)
    log(f"mode2 read marker:  status={st.hex() if st else None} data={hx(data, 16)}")
    res["marker_after"] = data.hex()
    res["marker_present_after"] = data == MARKER

    log("\n########## 4 - the log, with 0xF0 the first command of the session ##########")
    lenpref(0xDD, "log_dd_after")
    lenpref(0xDF, "log_df_after")

    log("\n########## 5 - identifiers and gate ##########")
    lenpref(0xE1, "me_id")
    lenpref(0xE7, "soc_id")
    st, data = read32(0x02000000, 4)
    log(f"READ32 0x02000000: status={st.hex() if st else None} data={hx(data, 32)}")
    res["read32_after"] = {"status": st.hex() if st else None, "data": data.hex()}
    st, data = da(0, 0x0, 0x10)
    log(f"0xDA mode0 @0: status={st.hex() if st else None} data={hx(data, 32)}")
    res["da0_after"] = {"status": st.hex() if st else None, "data": data.hex()}
    alive = echo(0xFD) and len(peek(4, 500)) == 4
    log(f"final pipe alive: {alive}")
    res["alive_final"] = alive
except Exception as e:
    log("aborted:", repr(e))
finally:
    save()
    release(P.dev)
    log("result: p22_result.json   log:", log.path)
