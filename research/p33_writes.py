"""Probe 33 - writes. Owner-authorised: writes are allowed on this device.

Measurable write surfaces, in increasing order of risk:

  1  0xD2 / 0xD4 at several address kinds, no payload sent unless accepted.
     p31 got 1d04 at 0x02004000. The open question is *order*: does the auth
     refusal happen before or after the address/length checks? Misaligned and
     out-of-range addresses distinguish the two. No payload is sent unless a
     write is accepted, and then it is zeros.
  2  0xC8 cache control with an address argument - if it flushes a line by
     address, it is an address-touching primitive even though nothing comes
     back.
  3  0xC7 PWR_WRITE16. Blind: 0xC6 returns no data, so the value cannot be read
     back and the only observable is survival. Sent once, at 0x02004000 (not a
     plausible PMIC register) with value 0, then at 0x0000 with value 0.
     THESE ARE PMIC-STAGE WRITES: zeros into a power register can drop a rail.
     Zero payload and out-of-range address first, never a rail-ish register
     with a non-zero value.
  4  survival check: hw code, ME_ID length, READ32 gate, mode-0 zero page,
     mode-3 in-bounds write + read-back as a control.

Nothing here writes a non-zero value to any address.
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

log = Log("p33_writes")
res = {}


def save():
    with open("p33_result.json", "w") as f:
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
    except Exception:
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


def dev_write(cmd, addr, length, name):
    """0xD2/0xD4. Returns the status, sends no payload unless accepted."""
    if not alive():
        raise Desync(f"{name} sync before")
    P.write(bytes([cmd]))
    e = P.read(1, timeout=800)
    if e != bytes([cmd]):
        raise Desync(f"{name} echo {e.hex() or 'NONE'}")
    for blob in (struct.pack(">I", addr), struct.pack(">I", length)):
        P.write(blob)
        back = P.read(len(blob), timeout=800)
        if back != blob:
            raise Desync(f"{name} arg {blob.hex()} -> {back.hex() or 'NONE'}")
    st = P.read(2, timeout=1200)
    log(f"{name:<12} @{addr:#010x} len {length:<3} status={st.hex() or 'NONE'}")
    res.setdefault("writes", []).append({"cmd": name, "addr": f"{addr:#x}",
                                        "len": length, "status": st.hex()})
    save()
    if st == b"\x00\x00":
        log("   ACCEPTED - writing zeros")
        P.write(bytes(length))
        tr = P.read(2, timeout=1200)
        res["writes"][-1]["trailer"] = tr.hex()
        res["write_accepted"] = f"{name}@{addr:#x}"
        log(f"   trailer={tr.hex() or 'NONE'}")
        save()
    return st


def cache_cmd(addr):
    """0xC8 cache control with one address argument."""
    if not alive():
        raise Desync(f"0xC8 @{addr:#x} sync before")
    P.write(b"\xC8")
    e = P.read(1, timeout=800)
    if e != b"\xC8":
        raise Desync(f"0xC8 echo {e.hex() or 'NONE'}")
    P.write(struct.pack(">I", addr))
    back = P.read(4, timeout=900)
    d = P.read(16, timeout=1200)
    log(f"0xC8 @{addr:#010x}  arg_echo={back.hex() or 'NONE'}  payload={d.hex() or '-'}")
    res.setdefault("c8", []).append({"addr": f"{addr:#x}", "arg_echo": back.hex(),
                                     "payload": d.hex()})
    save()
    if back != struct.pack(">I", addr):
        raise Desync(f"0xC8 @{addr:#x} arg not echoed")


def pwr_write16(addr, value):
    """0xC7. Blind - there is no read-back for this block."""
    if not alive():
        raise Desync(f"0xC7 @{addr:#x} sync before")
    P.write(b"\xC7")
    e = P.read(1, timeout=800)
    if e != b"\xC7":
        raise Desync(f"0xC7 echo {e.hex() or 'NONE'}")
    P.write(struct.pack(">I", addr))
    a = P.read(4, timeout=900)
    P.write(struct.pack(">H", value))
    v = P.read(2, timeout=900)
    d = P.read(8, timeout=1200)
    log(f"0xC7 @{addr:#010x} = {value:#06x}  addr_echo={a.hex() or 'NONE'}"
        f"  val_echo={v.hex() or 'NONE'}  payload={d.hex() or '-'}")
    res.setdefault("pwr_write", []).append({"addr": f"{addr:#x}", "value": value,
                                           "addr_echo": a.hex(), "val_echo": v.hex(),
                                           "payload": d.hex()})
    save()
    if not alive():
        raise Desync(f"0xC7 @{addr:#x} killed the pipe")


try:
    log("\n########## 1 - baseline ##########")
    log(f"hw_code: {alive()}")

    log("\n########## 2 - write gate: is auth checked before or after bounds ##########")
    for cmd, name, ln in ((0xD4, "WRITE32", 4), (0xD2, "WRITE16", 2)):
        for addr, kind in ((0x02004000, "valid-ish aligned"),
                           (0x00000000, "address zero"),
                           (0x00000002, "misaligned"),
                           (0xFFFFFFF0, "top of space")):
            try:
                dev_write(cmd, addr, ln, f"{name} {kind}")
            except Desync as e:
                log(f"   stopped: {e}")
                if not recover(f"{name} @{addr:#x}"):
                    raise

    log("\n########## 3 - 0xC8 cache control by address ##########")
    for addr in (0x00000000, 0x02004000, 0x02005E80):
        try:
            cache_cmd(addr)
        except Desync as e:
            log(f"   stopped: {e}")
            if not recover(f"0xC8 @{addr:#x}"):
                raise

    log("\n########## 4 - 0xC7 PWR_WRITE16, zeros, blind ##########")
    for addr, value in ((0x02004000, 0x0000), (0x00000000, 0x0000)):
        try:
            pwr_write16(addr, value)
        except Desync as e:
            log(f"   stopped: {e}")
            if not recover(f"0xC7 @{addr:#x}"):
                raise

    log("\n########## 5 - survival and state ##########")
    ok = alive()
    log(f"pipe alive: {ok}")
    res["alive_final"] = ok
    save()
    if ok:
        for part in (b"\xD1", struct.pack(">I", 0x02000000), struct.pack(">I", 1)):
            echo(part)
        st = P.read(2, timeout=900)
        log(f"READ32 0x02000000: status={st.hex() or 'NONE'}")
        res["read32_final"] = st.hex()
        echo(0xE1)
        n = P.read(4, timeout=900)
        clen = int.from_bytes(n, "big") if len(n) == 4 else -1
        body = P.read(clen, timeout=2000) if 0 < clen <= 0x100 else b""
        tr = P.read(2, timeout=900) if body else b""
        log(f"ME_ID: length={clen} body={len(body)} trailer={tr.hex() or '-'}")
        res["me_id_after"] = {"length": clen, "body": body.hex()}
        for part in (b"\xDA", struct.pack(">I", 0), struct.pack(">I", 0), struct.pack(">I", 0x10)):
            echo(part)
        st = P.read(2, timeout=900)
        d = P.read(0x10, timeout=2000) if st == b"\x00\x00" else b""
        tr = P.read(2, timeout=900) if d else b""
        log(f"0xDA mode0 @0: status={st.hex() or 'NONE'} data={d.hex() or '-'} tr={tr.hex() or '-'}")
        res["mode0_after"] = {"status": st.hex(), "data": d.hex()}
        # control: mode 3 still works and the buffer is still writable
        marker = bytes([0xA5, 0x5A, 0xC3, 0x3C])
        for part in (b"\xDA", struct.pack(">I", 3), struct.pack(">I", 0x0), struct.pack(">I", 4)):
            echo(part)
        st = P.read(2, timeout=900)
        if st == b"\x00\x00":
            P.write(marker)
            tr = P.read(2, timeout=900)
            log(f"mode3 marker write: trailer={tr.hex() or 'NONE'}")
            for part in (b"\xDA", struct.pack(">I", 2), struct.pack(">I", 0x0), struct.pack(">I", 4)):
                echo(part)
            st = P.read(2, timeout=900)
            d = P.read(4, timeout=1500) if st == b"\x00\x00" else b""
            P.read(2, timeout=900)
            log(f"mode2 read-back: status={st.hex()} data={d.hex() or '-'}"
                f"  {'WROTE' if d == marker else 'differs'}")
            res["mode3_control"] = {"status": st.hex(), "data": d.hex()}
        save()
except Desync as e:
    log("ladder stopped:", e)
    res["stopped"] = str(e)
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    log("\nsummary:", json.dumps({k: res[k] for k in res if k != "writes"})[:600])
    release(P.dev)
    log("result: p33_result.json   log:", log.path)
