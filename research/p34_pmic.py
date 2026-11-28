"""Probe 34 - PMIC / PWR block. Owner-authorised.

p33 established that 0xC7 PWR_WRITE16 completes its argument echo and then
kills the bulk pipe, at address 0x02004000. That address is not in any plausible
PMIC register space, so a fault there is expected: it is probably an address
range the PWR block refuses to handle. This probe asks the narrower question -
does 0xC7 work at all when the "register" is a small index, which is where a
PMIC register space actually lives (MT6359/6363 class parts sit around
0x0000-0x2FFF)?

What is observable, since 0xC6 returns no data: whether the BROM survives the
transaction, whether the device leaves the USB bus (a rail dropping shows up as
a disappearing device, not as a dead pipe), and how long the transaction takes.

Value policy: ZERO only, everywhere. A zero write to a buck VOSEL register
browns the core out, which costs a power cycle. A non-zero value can set an
over-voltage, which costs the phone. There is no read-back on this block, so a
non-zero write cannot be made safe by reading first - it is not in this script.

Each register index gets a 0xC6 read first (calibration: reads at index space
have not killed the pipe before) and then a 0xC7 write of zero, each bracketed
by a sync check.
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
import usb.core  # noqa: E402
import brom_usb  # noqa: E402

log = Log("p34_pmic")
res = {}


def save():
    with open("p34_result.json", "w") as f:
        json.dump(res, f, indent=2)


P = wait_session(log=log, wait_minutes=45)
if P is None:
    log("no BROM session")
    sys.exit(1)


class Desync(Exception):
    pass


def present():
    try:
        return usb.core.find(idVendor=brom_usb.VID, idProduct=brom_usb.PID,
                             backend=brom_usb.backend()) is not None
    except Exception:
        return False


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


def pwr_read(reg):
    t0 = time.time()
    if not alive():
        raise Desync(f"0xC6 @{reg:#06x} sync before")
    P.write(b"\xC6")
    e = P.read(1, timeout=800)
    if e != b"\xC6":
        raise Desync(f"0xC6 echo {e.hex() or 'NONE'}")
    P.write(struct.pack(">I", reg))
    a = P.read(4, timeout=1200)
    d = P.read(8, timeout=1200)
    dt = time.time() - t0
    log(f"0xC6 @{reg:#06x}  echo={a.hex() or 'NONE'}  payload={d.hex() or '-'}  {dt*1000:.0f}ms")
    res.setdefault("reads", []).append({"reg": f"{reg:#x}", "echo": a.hex(),
                                        "payload": d.hex(), "ms": round(dt * 1000)})
    save()
    if a != struct.pack(">I", reg):
        raise Desync(f"0xC6 @{reg:#x} echo truncated/wrong")


def pwr_write(reg, value=0x0000):
    t0 = time.time()
    if not alive():
        raise Desync(f"0xC7 @{reg:#06x} sync before")
    P.write(b"\xC7")
    e = P.read(1, timeout=800)
    if e != b"\xC7":
        raise Desync(f"0xC7 echo {e.hex() or 'NONE'}")
    P.write(struct.pack(">I", reg))
    a = P.read(4, timeout=1200)
    P.write(struct.pack(">H", value))
    v = P.read(2, timeout=1200)
    d = P.read(8, timeout=1200)
    dt = time.time() - t0
    log(f"0xC7 @{reg:#06x} = {value:#06x}  echo={a.hex() or 'NONE'}/{v.hex() or 'NONE'}"
        f"  payload={d.hex() or '-'}  {dt*1000:.0f}ms")
    res.setdefault("writes", []).append({"reg": f"{reg:#x}", "value": value,
                                        "addr_echo": a.hex(), "val_echo": v.hex(),
                                        "payload": d.hex(), "ms": round(dt * 1000)})
    save()
    if not alive():
        still = present()
        res.setdefault("writes", [])[-1]["device_still_on_bus"] = still
        res["fatal_reg"] = f"{reg:#x}"
        save()
        log(f"   pipe dead after write; device still enumerating={still}"
            f" ({'pipe wedge' if still else 'DEVICE GONE - possible rail drop'})")
        raise Desync(f"0xC7 @{reg:#x} killed the pipe")


try:
    log("\n########## 1 - baseline ##########")
    log(f"hw_code: {alive()}")
    res["baseline"] = True

    log("\n########## 2 - 0xC4 PWR_INIT with an argument ##########")
    try:
        if alive():
            P.write(b"\xC4")
            e = P.read(1, timeout=800)
            P.write(struct.pack(">I", 0))
            a = P.read(4, timeout=1200)
            d = P.read(8, timeout=1200)
            log(f"0xC4 + u32 0: echo={e.hex() or 'NONE'}/{a.hex() or 'NONE'} payload={d.hex() or '-'}")
            res["c4"] = {"echo": e.hex(), "arg": a.hex(), "payload": d.hex()}
            save()
            log(f"   pipe after init: {'alive' if alive() else 'DEAD'}")
    except Exception as e:
        log("0xC4 init raised:", repr(e))

    log("\n########## 3 - PMIC index space, read then zero-write ##########")
    for reg in (0x0000, 0x0001, 0x0010, 0x0100, 0x1A00, 0x1B00, 0x2000):
        log(f"\n-- register {reg:#06x}")
        try:
            pwr_read(reg)
        except Desync as e:
            log(f"   read stopped: {e}")
            if not recover(f"0xC6 @{reg:#x}"):
                raise
            continue
        try:
            pwr_write(reg, 0x0000)
        except Desync as e:
            log(f"   write stopped: {e}")
            if not recover(f"0xC7 @{reg:#x}"):
                raise

    log("\n########## 4 - 0xC5 PWR_DEINIT and survival ##########")
    try:
        if alive():
            P.write(b"\xC5")
            e = P.read(1, timeout=800)
            d = P.read(8, timeout=1200)
            log(f"0xC5: echo={e.hex() or 'NONE'} payload={d.hex() or '-'}")
            res["c5"] = {"echo": e.hex(), "payload": d.hex()}
            save()
    except Exception as e:
        log("0xC5 raised:", repr(e))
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
        if body:
            P.read(2, timeout=900)
        log(f"ME_ID: length={clen} body={len(body)}")
        res["me_id_after"] = {"length": clen, "body": body.hex()}
        save()
except Desync as e:
    log("ladder stopped:", e)
    res["stopped"] = str(e)
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    log("\nsummary:", json.dumps({k: res[k] for k in res if k not in ("reads", "writes")})[:600])
    release(P.dev)
    log("result: p34_result.json   log:", log.path)
