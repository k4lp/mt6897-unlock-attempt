"""Probe 25 - what is the 0xDA mode 2/3 object, really?

p23 called it an "8-byte scratch", but its own log shows mode 2 returning
16 bytes at 0x0, 0x4 and 0x10, so the readable region is at least 0x00-0x1F.
Nobody has mapped where it ends, whether the "address" is an offset into one
buffer, or whether mode 3 accepts more than 8 bytes.

This probe maps that, and nothing else:

  1  sanity + fresh-session baseline
  2  plant an 8-byte marker at 0, read it back at shifted offsets
     -> tells us if the address argument is an offset into one buffer
  3  mode 2 length ceiling at address 0
  4  mode 2 address boundary between 0x18 and 0x100
  5  mode 3 with 16 bytes at 0, and 8 bytes at 0x10 - both inside the region
     p23 already proved readable - then read back
  6  gate re-check (mode 0, READ32)

Writes go only to offsets 0x00-0x1F of the scratch object (BROM RAM, cleared
by a power cycle). Anything non-zero that we did not write is saved.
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

log = Log("p25_scratch_map")
res = {}
P = None
M8 = bytes([0xA5, 0x5A, 0xC3, 0x3C, 0xDE, 0xAD, 0xBE, 0xEF])
M16 = bytes(range(0x11, 0x21))
N8 = bytes([0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 0x99])


def save():
    with open("p25_result.json", "w") as f:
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


class Desync(Exception):
    pass


def da(mode, addr, length, data=None):
    """Returns (status_bytes, data, trailer_bytes). Raises Desync on a bad echo."""
    for part in (bytes([0xDA]), struct.pack(">I", mode), struct.pack(">I", addr), struct.pack(">I", length)):
        if not echo(part):
            raise Desync(f"echo lost in 0xDA mode{mode} @{addr:#x} len {length:#x}")
    st = P.read(2, timeout=700)
    if st != b"\x00\x00":
        return st, b"", b""
    if mode in (0, 2):
        out = P.read(length, timeout=3000)
        tr = P.read(2, timeout=700)
        return st, out, tr
    P.write(data[:length])
    tr = P.read(2, timeout=700)
    return st, b"", tr


def rd(tag, mode, addr, length, known=b""):
    st, data, tr = da(mode, addr, length)
    log(f"{tag:<34} status={st.hex() or None} trailer={tr.hex() or '-'} data={hx(data, 64)}")
    res[tag] = {"status": st.hex(), "trailer": tr.hex(), "data": data.hex()}
    if data and any(data) and not known:
        log(f"    ^ NON-ZERO data we did not write")
        with open(f"p25_{tag.replace(' ', '_').replace('@', 'at')}.bin", "wb") as f:
            f.write(data)
    save()
    return st, data


def wr(tag, addr, payload):
    st, _, tr = da(3, addr, len(payload), payload)
    log(f"{tag:<34} status={st.hex() or None} trailer={tr.hex() or '-'}")
    res[tag] = {"status": st.hex(), "trailer": tr.hex()}
    save()
    return st == b"\x00\x00"


P = connect()
if P is None:
    log("no BROM session")
    sys.exit(1)

try:
    log("\n########## 1 - sanity + baseline ##########")
    ok = echo(0xFD)
    hw = P.read(4, timeout=500)
    log(f"hw_code: {hw.hex()} (echo ok={ok})")
    res["hw_code"] = hw.hex()
    rd("base m2 @0x00 len 0x10", 2, 0x0, 0x10)
    rd("base m2 @0x10 len 0x10", 2, 0x10, 0x10)

    log("\n########## 2 - 8-byte marker at 0, read at shifted offsets ##########")
    wr("m3 write M8 @0", 0, M8)
    rd("m2 @0x00 len 0x10", 2, 0x0, 0x10, known=M8)
    rd("m2 @0x04 len 0x10", 2, 0x4, 0x10, known=M8)
    rd("m2 @0x08 len 0x08", 2, 0x8, 0x08, known=M8)
    rd("m2 @0x10 len 0x10", 2, 0x10, 0x10, known=M8)

    log("\n########## 3 - mode 2 length ceiling at address 0 ##########")
    for length in (0x18, 0x20, 0x40, 0x80, 0x100):
        st, data = rd(f"m2 @0x00 len {length:#x}", 2, 0x0, length, known=M8)
        if st != b"\x00\x00":
            break
        if any(data[8:]):
            log("    ^ non-zero bytes beyond the 8-byte marker")
            with open(f"p25_m2_len_{length:x}.bin", "wb") as f:
                f.write(data)

    log("\n########## 4 - mode 2 address boundary ##########")
    for addr in (0x18, 0x1C, 0x20, 0x30, 0x40, 0x80, 0xC0, 0xFC):
        rd(f"m2 @{addr:#04x} len 0x04", 2, addr, 0x4)

    log("\n########## 5 - mode 3 inside the proven-readable region ##########")
    if wr("m3 write M16 @0", 0, M16):
        rd("m2 @0x00 len 0x10 after M16", 2, 0x0, 0x10, known=M16)
    if wr("m3 write N8 @0x10", 0x10, N8):
        rd("m2 @0x10 len 0x10 after N8", 2, 0x10, 0x10, known=N8)
        rd("m2 @0x00 len 0x10 after N8", 2, 0x0, 0x10, known=N8)

    log("\n########## 6 - gate re-check ##########")
    rd("m0 @0x00 len 0x10", 0, 0x0, 0x10, known=M16)
    if echo(0xD1):
        echo(struct.pack(">I", 0x02000000))
        echo(struct.pack(">I", 1))
        st = P.read(2, timeout=700)
        log(f"READ32 0x02000000: status={st.hex() or None}")
        res["read32"] = st.hex()
    alive = echo(0xFD) and len(P.read(4, timeout=500)) == 4
    log(f"final pipe alive: {alive}")
    res["alive_final"] = alive
except Desync as e:
    log("desync, stopping:", e)
    res["desync"] = str(e)
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    release(P.dev)
    log("result: p25_result.json   log:", log.path)
