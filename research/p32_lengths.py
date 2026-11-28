"""Probe 32 - aggressive, last untried surface: the length fields we control.

Everything that returns data has a fixed request shape. Two commands take a
length from us instead:

  0xD1 READ32        cmd, u32 addr, u32 len -> status, data
  0xE2 SEND_AUTH     cmd, u32 len -> u32 rlen, status -> payload, crc, status

The READ32 gate answers 1d08 before the length is ever considered, and 0xE2
took a 0x100-byte dummy and refused it at verification with 8005 (p19). Nobody
has fed either one a length that cannot be satisfied - 0, 1, or a value above
the address space - which is the classic place a handler allocates or copies
without checking.

Ascending order, so the small answers are banked before anything can wedge:
  0x100 control, 0, 1, then 0x1000, 0x40000000, 0xFFFFFFFF.
If a huge length is accepted, the BROM is left waiting for that many bytes and
the session is unserviceable - that is logged and the ladder stops there.

Not sent: 0xC7 (PWR_WRITE16 - rail voltage), 0xC1/0xC3.
"""
import json
import os
import struct
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
os.chdir(HERE)

from brom_usb import Log, release, wait_session  # noqa: E402

log = Log("p32_lengths")
res = {}


def save():
    with open("p32_result.json", "w") as f:
        json.dump(res, f, indent=2)


P = wait_session(log=log, wait_minutes=45)
if P is None:
    log("no BROM session")
    sys.exit(1)


class Desync(Exception):
    pass


def echo(data):
    if isinstance(data, int):
        data = bytes([data])
    P.write(data)
    back = P.read(len(data), timeout=600)
    if back != data:
        log(f"  echo mismatch sent={data.hex()} got={back.hex() or 'NONE'}")
    return back == data


def alive():
    try:
        if not echo(0xFD):
            return False
        return P.read(4, timeout=700) == b"\x12\x03\x00\x00"
    except Exception as e:
        log(f"  sync check raised {type(e).__name__}")
        return False


def recover(tag, silence=32.0):
    global P
    log(f"\n!! {tag}: recovering (release, {silence:.0f}s silence)")
    try:
        release(P.dev)
    except Exception:
        pass
    time.sleep(silence)
    p = wait_session(log=log, wait_minutes=40)
    res.setdefault("recoveries", []).append({"after": tag, "ok": p is not None})
    save()
    if p is None:
        return False
    P = p
    log("   session back")
    return True


def read32_with_len(addr, length):
    """0xD1 with an arbitrary length. Logs whatever comes back."""
    if not alive():
        raise Desync(f"READ32 addr={addr:#x} len={length:#x} sync before")
    P.write(b"\xD1")
    e = P.read(1, timeout=800)
    if e != b"\xD1":
        raise Desync(f"READ32 echo {e.hex() or 'NONE'}")
    for blob in (struct.pack(">I", addr), struct.pack(">I", length)):
        P.write(blob)
        back = P.read(len(blob), timeout=800)
        if back != blob:
            raise Desync(f"READ32 arg {blob.hex()} -> {back.hex() or 'NONE'}")
    st = P.read(2, timeout=2000)
    log(f"READ32 @{addr:#010x} len {length:#010x}  status={st.hex() or 'NONE'}")
    res.setdefault("read32", []).append({"addr": f"{addr:#x}", "len": f"{length:#x}",
                                         "status": st.hex() or ""})
    save()
    if st != b"\x00\x00":
        return
    data = P.read(length, timeout=3000) if length <= 0x1000 else b""
    log(f"    data {len(data)} bytes: {data.hex()[:64] or '-'}")
    res["read32"][-1]["data"] = data.hex()
    save()
    if length > 0x1000:
        raise Desync(f"READ32 accepted len {length:#x}; BROM is waiting for data")


def send_auth(lenval, plen=None):
    """0xE2 with a chosen length. Sends a payload only if the BROM accepted."""
    if not alive():
        raise Desync(f"0xE2 len={lenval:#x} sync before")
    P.write(b"\xE2")
    e = P.read(1, timeout=800)
    if e != b"\xE2":
        raise Desync(f"0xE2 echo {e.hex() or 'NONE'}")
    P.write(struct.pack(">I", lenval))
    rlen = P.read(4, timeout=1500)
    st = P.read(2, timeout=1500)
    entry = {"sent_len": f"{lenval:#x}", "rlen": rlen.hex(), "status": st.hex()}
    log(f"0xE2 len {lenval:#010x}  rlen={rlen.hex() or 'NONE'}  status={st.hex() or 'NONE'}")
    res.setdefault("e2", []).append(entry)
    save()
    if st != b"\x00\x00":
        return st
    if plen:
        P.write(bytes(plen))
        log(f"    sent {plen} zero payload bytes")
        crc = P.read(2, timeout=2000)
        st2 = P.read(2, timeout=2000)
        log(f"    crc={crc.hex() or 'NONE'}  status2={st2.hex() or 'NONE'}")
        entry["crc"] = crc.hex()
        entry["status2"] = st2.hex()
        save()
    elif lenval and lenval > 0x1000:
        log("    accepted a length above 0x1000; not feeding it - BROM now waits")
        raise Desync(f"0xE2 accepted len {lenval:#x}")
    return st


try:
    log("\n########## A - baseline ##########")
    log(f"hw_code: {alive()}")
    read32_with_len(0x02000000, 1)

    log("\n########## B - READ32 with lengths that cannot be satisfied ##########")
    for length in (0x0, 0x1, 0x2, 0x1000, 0x40000000, 0xFFFFFFFF):
        try:
            read32_with_len(0x02000000, length)
        except Desync as e:
            log(f"   stopped at len {length:#x}: {e}")
            if not recover(f"READ32 len {length:#x}"):
                raise

    log("\n########## C - 0xE2 SEND_AUTH length ladder ##########")
    for length, plen in ((0x0, None), (0x1, None), (0x100, 0x100),
                         (0x1000, None), (0x40000000, None), (0xFFFFFFFF, None)):
        try:
            send_auth(length, plen)
        except Desync as e:
            log(f"   stopped at len {length:#x}: {e}")
            if not recover(f"0xE2 len {length:#x}"):
                raise

    log("\n########## D - final state ##########")
    ok = alive()
    log(f"pipe alive at end: {ok}")
    res["alive_final"] = ok
    save()
    if ok:
        read32_with_len(0x02000000, 1)
except Desync as e:
    log("ladder stopped:", e)
    res["stopped"] = str(e)
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    log("\nsummary:", json.dumps({k: res[k] for k in res if k != "read32"})[:600])
    release(P.dev)
    log("result: p32_result.json   log:", log.path)
