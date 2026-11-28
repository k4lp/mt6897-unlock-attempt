"""Probe 31 - aggressive ladder, part 2, with in-session recovery.

p30 died at `0xC6 @0x1000d000` with the argument echo truncated to three of
four bytes - the same failure p24 hit at the same address. But the BROM stayed
on the USB bus afterwards, so it was the bulk pipe that wedged, not the chip
that reset. That means one power cycle can cover several crash tests: drop the
handle, stay silent so the BROM returns to its initial state (§8 note 1), then
take a fresh session.

Still to do, and still the write side, which is where a primitive could live:

  A  baseline
  B  0xD2 / 0xD4 write gate, zero payload at 0x02004000 - status only
  C  0xDA mode 3: in-bounds controls, then overrun (0x20 len 0x2C), then two
     wrap attempts. Mode 2 refuses overruns with 1d1c (p28); nobody has asked
     mode 3 the same question. Payload is all zeros.
  D  0xC6 neighbours 0x1000C000 / 0x1000E000, then 0x1000D000 again to confirm
     the truncation, with recovery in between
  E  state after recovery: does the BROM consider itself restarted

Every risky step is wrapped: a desync triggers recovery and the ladder
continues. Not sent: 0xC7 (PWR_WRITE16 - rail voltage), 0xC1/0xC3 (auth
payload), 0xE2 (auth file).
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

log = Log("p31_ladder2")
res = {}


def save():
    with open("p31_result.json", "w") as f:
        json.dump(res, f, indent=2)


P = wait_session(log=log, wait_minutes=45)
if P is None:
    log("no BROM session")
    sys.exit(1)


class Desync(Exception):
    pass


def recover(tag, silence=32.0):
    """Drop the handle, let the BROM go quiet, ask for a session once.

    wait_session makes one handshake attempt per appearance and then goes
    quiet until the device is replugged, so this cannot spam a wedged BROM.
    """
    global P
    log(f"\n!! {tag}: recovering (release, {silence:.0f}s silence)")
    try:
        release(P.dev)
    except Exception:
        pass
    time.sleep(silence)
    p = wait_session(log=log, wait_minutes=40)
    ok = p is not None
    res.setdefault("recoveries", []).append({"after": tag, "ok": ok})
    save()
    if ok:
        P = p
        log("   session back")
    else:
        log("   could not recover - need a power cycle")
    return ok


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
        log(f"  sync check raised {type(e).__name__}: {e}")
        return False


def read32(addr):
    for part in (b"\xD1", struct.pack(">I", addr), struct.pack(">I", 1)):
        echo(part)
    st = P.read(2, timeout=800)
    log(f"READ32 @{addr:#010x}: status={st.hex() or 'NONE'}")
    res.setdefault("read32", {})[f"{addr:#x}"] = st.hex()
    save()
    return st


def da(mode, addr, length, payload=None):
    for part in (b"\xDA", struct.pack(">I", mode), struct.pack(">I", addr), struct.pack(">I", length)):
        if not echo(part):
            raise Desync(f"0xDA m{mode} @{addr:#x} len {length:#x}")
    st = P.read(2, timeout=800)
    tag = f"m{mode} @{addr:#010x} len {length:#06x}"
    if st != b"\x00\x00":
        log(f"{tag:<42} status={st.hex()}  refused")
        res.setdefault("da", []).append({"tag": tag, "status": st.hex()})
        save()
        return st, b""
    data = b""
    if payload is not None:
        P.write(payload)
        tr = P.read(2, timeout=1000)
        log(f"{tag:<42} status=0000  ACCEPTED  trailer={tr.hex() or '-'}")
    else:
        data = P.read(length, timeout=3000)
        tr = P.read(2, timeout=800)
        log(f"{tag:<42} status=0000  data={data.hex() or '-'} tr={tr.hex() or '-'}")
    res.setdefault("da", []).append({"tag": tag, "status": st.hex(), "data": data.hex(),
                                    "wrote": payload is not None})
    save()
    return st, data


def pwr_read(addr):
    P.write(b"\xC6")
    e = P.read(1, timeout=800)
    if e != b"\xC6":
        raise Desync(f"0xC6 @{addr:#x} echo {e.hex() or 'NONE'}")
    arg = struct.pack(">I", addr)
    P.write(arg)
    back = P.read(4, timeout=1000)
    d = P.read(8, timeout=900)
    ok = back == arg
    log(f"0xC6 @{addr:#010x}  echo={back.hex() or 'NONE'} ({'full' if ok else 'TRUNCATED'})"
        f"  payload={d.hex() or '-'}")
    res.setdefault("c6", []).append({"addr": f"{addr:#x}", "echo": back.hex(), "payload": d.hex()})
    save()
    if not ok:
        raise Desync(f"0xC6 @{addr:#x} truncated echo")
    return d


try:
    log("\n########## A - baseline ##########")
    log(f"hw_code: {alive()}")
    read32(0x02000000)
    read32(0x02005E80)

    log("\n########## B - write gate: 0xD2 / 0xD4 with a zero payload ##########")
    for cmd, name in ((0xD2, "WRITE16"), (0xD4, "WRITE32")):
        addr, length = 0x02004000, (2 if cmd == 0xD2 else 4)
        log(f"-- {name} @{addr:#010x} len {length} (zeros)")
        try:
            if not alive():
                raise Desync(f"{name} sync before")
            P.write(bytes([cmd]))
            e = P.read(1, timeout=800)
            log(f"   echo: {e.hex() or 'NONE'}")
            entry = {"cmd": name, "echo": e.hex()}
            res.setdefault("wgate", []).append(entry)
            save()
            if e != bytes([cmd]):
                raise Desync(f"{name} echo")
            for blob in (struct.pack(">I", addr), struct.pack(">I", length)):
                P.write(blob)
                back = P.read(len(blob), timeout=800)
                log(f"   arg {blob.hex()} -> {back.hex() or 'NONE'}")
                if back != blob:
                    raise Desync(f"{name} arg")
            st = P.read(2, timeout=900)
            log(f"   status: {st.hex() or 'NONE'}")
            entry["status"] = st.hex()
            save()
            if st == b"\x00\x00":
                log("   ACCEPTED - sending zeros")
                P.write(bytes(length))
                tr = P.read(2, timeout=900)
                entry["trailer"] = tr.hex()
                res["write_gate_open"] = name
                log(f"   trailer: {tr.hex() or 'NONE'}")
                save()
            log(f"   pipe after: {'alive' if alive() else 'DEAD'}")
        except Desync as e:
            log(f"   stopped: {e}")
            if not recover(name):
                raise

    log("\n########## C - 0xDA mode 3: controls, then overrun ##########")
    z = bytes
    for addr, length, label in ((0x28, 0x04, "in bounds"),
                                (0x24, 0x08, "ends exactly at the end"),
                                (0x20, 0x2C, "OVERRUN 0x20 past"),
                                (0x24, 0x2C, "OVERRUN 0x24 past"),
                                (0xFFFFFFE0, 0x2C, "WRAP below base"),
                                (0xFFFFFFFC, 0x08, "WRAP 4 past base")):
        log(f"-- {label}")
        try:
            da(3, addr, length, z(length))
        except Desync as e:
            log(f"   stopped: {e}")
            if not recover(label):
                raise

    log("\n########## D - 0xC6 neighbours, then the address that bites ##########")
    try:
        pwr_read(0x1000C000)
    except Desync:
        if not recover("0xC6 @0x1000C000"):
            raise
    try:
        pwr_read(0x1000E000)
    except Desync:
        if not recover("0xC6 @0x1000E000"):
            raise
    crashed = False
    try:
        pwr_read(0x1000D000)
        log("   0x1000d000 answered fully this time")
    except Desync:
        crashed = True
        res["c6_1000d000_crash"] = True
        log("   0x1000d000 truncated again -> reproducible")
        save()
        if not recover("0xC6 @0x1000D000"):
            raise

    log("\n########## E - what state is the BROM in now ##########")
    ok = alive()
    log(f"pipe alive: {ok}")
    res["alive_after_crash"] = ok
    save()
    if ok:
        read32(0x02000000)
        # Is the 69-byte boot log back? That is the only cheap reset tell.
        for part in (b"\xDD",):
            echo(part)
        n = P.read(4, timeout=800)
        clen = int.from_bytes(n, "big") if len(n) == 4 else -1
        body = P.read(clen, timeout=2000) if 0 < clen <= 0x1000 else b""
        log(f"0xDD after crash: length={clen} body={len(body)}")
        res["log_after_crash"] = {"length": clen, "body": body.hex()}
        res["brom_restarted"] = clen == 69 and not crashed
        save()
except Desync as e:
    log("ladder stopped:", e)
    res["stopped"] = str(e)
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    log("\nsummary:", json.dumps({k: res[k] for k in res if k not in ("da", "c6", "read32")})[:500])
    release(P.dev)
    log("result: p31_result.json   log:", log.path)
