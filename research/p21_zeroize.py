"""Probe 21 - send 0xF0 ZEROIZATION to the BROM.

Requested explicitly. On this protocol 0xF0 is the zeroize-memory command:
it clears sensitive RAM (the BROM's working state), not flash and not efuse -
mtkclient's own DA-side zeroization() is a different, efuse-blow flow and is
not reachable here. Expect the USB session to die and the phone to need a
power cycle afterwards.

Everything around it is read-only:

  before   hw code, ME_ID, SOC_ID, the 0xDA cache byte, READ32 and 0xDA status
  the command   0xF0, echo, and whatever comes back
  after    the same reads again, to see what zeroization actually changed

If the pipe dies on 0xF0 the "after" block will not run; the "before" block
is what we are left with.
"""
import json
import struct
import sys
import time

from brom_usb import Log, Port, hx, release

log = Log("p21_zeroize")
res = {}
P = None
DEV = None


def save():
    with open("p21_result.json", "w") as f:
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


def txt(b):
    return "".join(chr(c) if 32 <= c < 127 else ("\n" if c in (10, 13) else ".") for c in b)


def da(mode, addr, length):
    if not echo(0xDA):
        return None, b""
    echo(struct.pack(">I", mode))
    echo(struct.pack(">I", addr))
    echo(struct.pack(">I", length))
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
    return st, out if False else b""


def lenpref(cmd, name, trailer=True):
    """echo + u32 length + body + u16 status trailer.

    The trailer is real: 0xE1/0xE7/0xDD/0xDF all end with it. Leaving it in
    the pipe desynchronises every later command - that is what made p21's
    first run look like 0xF0 answered with a SOC_ID.
    """
    if not echo(cmd):
        log(f"{name}: no echo")
        return b""
    n = peek(4, 600)
    if len(n) != 4:
        log(f"{name}: bad length field {hx(n, 8)}")
        return b""
    clen = int.from_bytes(n, "big")
    log(f"{name}: length {clen}")
    body = b""
    if 0 < clen <= 0x10000:
        body = peek(clen, 1500)
        log(f"{name}: {len(body)} bytes: {hx(body, 64)}")
    if trailer:
        st = peek(2, 600)
        log(f"{name}: trailer {st.hex()}")
        res[name + "_trailer"] = st.hex()
    res[name] = body.hex()
    return body


def snapshot(tag):
    """Everything we can read without disturbing state much."""
    out = {}
    if echo(0xFD):
        d = peek(4, 500)
        log(f"[{tag}] hw_code: {hx(d, 8)}")
        out["hw_code"] = d.hex()
    else:
        log(f"[{tag}] hw_code: no echo")
    st, data = read32(0x02000000, 4)
    log(f"[{tag}] READ32 0x02000000: status={st.hex() if st else None} data={hx(data, 32)}")
    out["read32"] = {"status": st.hex() if st else None, "data": data.hex()}
    st, data = da(0, 0x0, 0x10)
    log(f"[{tag}] 0xDA mode0 @0: status={st.hex() if st else None} data={hx(data, 32)}")
    out["da0"] = {"status": st.hex() if st else None, "data": data.hex()}
    st, data = da(2, 0, 4)
    log(f"[{tag}] 0xDA mode2 @0 (cache): status={st.hex() if st else None} data={hx(data, 16)}")
    out["cache"] = {"status": st.hex() if st else None, "data": data.hex()}
    body = lenpref(0xE1, "me_id")
    out["me_id"] = body.hex()
    body = lenpref(0xE7, "soc_id")
    out["soc_id"] = body.hex()
    body = lenpref(0xDD, "brom_log")
    out["brom_log"] = body.hex()
    res[tag] = out


P = connect()
if P is None:
    log("no BROM session")
    sys.exit(1)
DEV = P.dev

try:
    log("\n########## BEFORE ##########")
    snapshot("before")
    save()

    log("\n########## 0xF0 ZEROIZATION ##########")
    try:
        P.write(b"\xf0")
        log("  0xF0 written")
    except Exception as e:
        log(f"  write failed: {repr(e)}")
        raise SystemExit(2)
    echo_back = peek(1, 800)
    log(f"  echo: {hx(echo_back, 8)}")
    body = peek(0x40, 1000)
    log(f"  response: {len(body)} bytes: {hx(body, 64)}")
    if body:
        log(f"  response text: {txt(body)}")
    res["zeroize_echo"] = echo_back.hex()
    res["zeroize_response"] = body.hex()
    save()

    log("\n########## AFTER ##########")
    try:
        alive = echo(0xFD) and len(peek(4, 500)) == 4
        log(f"pipe alive after 0xF0: {alive}")
        res["alive_after_zeroize"] = alive
        if alive:
            snapshot("after")
    except Exception as e:
        log("after-phase failed (pipe likely dead):", repr(e))
        res["alive_after_zeroize"] = False
    save()
except Exception as e:
    log("aborted:", repr(e))
finally:
    save()
    release(P.dev)
    log("result: p21_result.json   log:", log.path)
