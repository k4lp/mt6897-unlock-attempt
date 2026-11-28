"""Probe 19 - does 0xE3 (SLA) open the memory gate?

0xE3 answers 0x7017. mtkclient's handle_sla treats 0x7017 as "SLA handled"
(mtk_preloader.py:829) while its own error table names it DAA_Security_Error
(error.py:502). Nothing has tested the gate *immediately* after 0xE3 - the
earlier attempt had already stalled the pipe on 0xE8.

So: 0xE3 is the FIRST command of the session, and the memory paths are tried
straight after it, with nothing else in between.

Also re-tested here:
  - the 0xDA status byte order. mtkclient unpacks it little-endian
    (mtk_preloader.py:896) and special-cases 0x1A1D as "Kamakiri2 failed,
    cache issue", so "1d 1a" is 0x1A1D, not 0x1D1A.
  - 0xE2 with a zero-filled dummy auth (the Xiaomi trick mtkclient uses when
    no SLA key matches), then the gate again.

No 0xE8 here: it stalls the bulk endpoint.
"""
import json
import struct
import sys
import time

from brom_usb import Log, Port, hx, release

log = Log("p19_sla_gate")
res = {}
P = None
DEV = None


def save():
    with open("p19_result.json", "w") as f:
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


def peek(n=0x40, t=400):
    try:
        return P.read(n, timeout=t)
    except Exception:
        return b""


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


def show(tag, st, data):
    le = int.from_bytes(st, "little") if st and len(st) == 2 else None
    be = int.from_bytes(st, "big") if st and len(st) == 2 else None
    log(f"{tag:<34} status={st.hex() if st else None} be={hex(be) if be is not None else '?'}"
        f" le={hex(le) if le is not None else '?'} data={hx(data, 48) if data else ''}")


P = connect()
if P is None:
    log("no BROM session")
    sys.exit(1)
DEV = P.dev

try:
    log("\n########## 1 - 0xE3 first, then the gate ##########")
    if echo(0xE3):
        st = peek(2, 800)
        log(f"0xE3 status bytes: {st.hex()}")
        res["e3_status"] = st.hex()
        if len(st) == 2:
            log(f"  as BE: {int.from_bytes(st, 'big'):#06x}   as LE: {int.from_bytes(st, 'little'):#06x}")
        # anything more the device pushes is the challenge
        extra = peek(0x100, 800)
        if extra:
            log(f"0xE3 trailing {len(extra)} bytes: {hx(extra, 96)}")
            res["e3_extra"] = extra.hex()
            with open("p19_e3_extra.bin", "wb") as f:
                f.write(extra)
        else:
            log("0xE3: no trailing data")

        for a in (0x02000000, 0x08000000, 0x0):
            show(f"READ32 {a:#x}", *read32(a, 4))
        for a in (0x02000000, 0x0, 0x10000):
            show(f"0xDA mode0 {a:#x}", *da(0, a, 0x10))
        alive = echo(0xFD) and len(peek(4, 400)) == 4
        log(f"pipe alive after 0xE3: {alive}")
        res["alive_after_e3"] = alive
    else:
        log("0xE3: no echo")
    save()

    log("\n########## 2 - dummy auth, then the gate again ##########")
    if echo(0xE2):
        payload = b"\x00" * 0x100
        P.write(len(payload).to_bytes(4, "big"))
        rlen = peek(4, 800)
        log(f"  send_auth rlen={rlen.hex()}")
        st = peek(2, 800)
        log(f"  send_auth status={st.hex()}")
        res["send_auth_status"] = st.hex()
        if st == b"\x00\x00":
            P.write(payload)
            P.write(b"")
            time.sleep(0.05)
            crc = peek(2, 800)
            st2 = peek(2, 800)
            log(f"  send_auth crc={crc.hex()} status={st2.hex()}")
            res["send_auth_status2"] = st2.hex()
        for a in (0x02000000, 0x0):
            show(f"READ32 {a:#x} after auth", *read32(a, 4))
        for a in (0x02000000, 0x0):
            show(f"0xDA mode0 {a:#x} after auth", *da(0, a, 0x10))
    else:
        log("SEND_AUTH: no echo")
    save()

    alive = echo(0xFD) and len(peek(4, 400)) == 4
    log(f"final pipe alive: {alive}")
    res["alive_final"] = alive
except Exception as e:
    log("aborted:", repr(e))
finally:
    save()
    release(P.dev)
    log("result: p19_result.json   log:", log.path)
