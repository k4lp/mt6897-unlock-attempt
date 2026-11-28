"""Probe 37 - read-only. The command bytes that were never sent at all.

The map covers what answers and what refuses, but several bytes have only ever
been listed as "not tried" or were swept bare years-of-session ago. Each one
gets its plausible argument shape rather than a single byte, because every
0xC-block command turned out to demand arguments:

  0xD0 READ16      addr + len, mirroring 0xD1 (preloader table maps 0xD0)
  0xEB bare        preloader table maps it at 0x02009160; never sent in BROM
  0xDB bare        preloader maps it to the same handler as 0xC5
  0xE5 + u32       it echoed a dword and returned 7054 in the old sweep
  0xE4 + u32       status 703A bare, argument shape unknown
  0xE6 + u32       status 7054 bare
  0x7C / 0x7D      legacy DA PWR_READ16 / PWR_WRITE16 (0x7D value is 0 only)
  0xC8 + 0xB1      mtkclient's run_ext_cmd shape (0xC8, subcmd, echo, 1 + 2)

Order puts the likelier wedges last (0x7D, 0xC8). Any desync stops the sweep
and one recovery is attempted; a wedge costs a power cycle.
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

log = Log("p37_unmapped")
res = {}


def save():
    with open("p37_result.json", "w") as f:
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


def probe(cmd, name, args=(), want=16, wait=1200):
    """echo cmd, echo each arg, then see what follows."""
    if not alive():
        raise Desync(f"{name} sync before")
    P.write(bytes([cmd]))
    e = P.read(1, timeout=700)
    if e != bytes([cmd]):
        log(f"{name:<16} echo={e.hex() or 'NONE'} (no echo)")
        res.setdefault("steps", []).append({"name": name, "echo": e.hex(), "args": []})
        save()
        if not e:
            raise Desync(name)
        return b""
    entry = {"name": name, "echo": e.hex(), "args": []}
    for blob in args:
        P.write(blob)
        back = P.read(len(blob), timeout=800)
        entry["args"].append({"sent": blob.hex(), "back": back.hex()})
        if back != blob:
            log(f"{name:<16} arg {blob.hex()} -> {back.hex() or 'NONE'} (not an echo)")
    d = P.read(want, timeout=wait)
    entry["payload"] = d.hex()
    res.setdefault("steps", []).append(entry)
    save()
    shown = " ".join(f"{a['sent']}->{a['back'] or '-'}" for a in entry["args"])
    log(f"{name:<16} args[{shown}]  payload={d.hex() or '-'}")
    return d


try:
    log("\n########## A - baseline ##########")
    log(f"hw_code: {alive()}")

    log("\n########## B - 0xD0 READ16 ##########")
    for addr in (0x02000000, 0x00000000):
        try:
            probe(0xD0, f"0xD0 @{addr:#x}", (struct.pack(">I", addr), struct.pack(">I", 1)))
        except Desync as e:
            log("   stopped:", e)
            if not recover("0xD0"):
                raise

    log("\n########## C - 0xEB / 0xDB bare ##########")
    for cmd, name in ((0xEB, "0xEB bare"), (0xDB, "0xDB bare")):
        try:
            probe(cmd, name, (), want=8)
        except Desync as e:
            log("   stopped:", e)
            if not recover(name):
                raise

    log("\n########## D - 0xE5 / 0xE4 / 0xE6 with a dword argument ##########")
    for cmd, name in ((0xE5, "0xE5"), (0xE4, "0xE4"), (0xE6, "0xE6")):
        for val in (0x00000000, 0x02000000):
            try:
                probe(cmd, f"{name} + {val:#010x}", (struct.pack(">I", val),), want=8)
            except Desync as e:
                log("   stopped:", e)
                if not recover(f"{name} {val:#x}"):
                    raise

    log("\n########## E - legacy 0x7C / 0x7D (value 0 only) ##########")
    try:
        probe(0x7C, "0x7C @0", (struct.pack(">I", 0),), want=8)
    except Desync as e:
        log("   stopped:", e)
        if not recover("0x7C"):
            raise
    try:
        probe(0x7D, "0x7D @0 = 0", (struct.pack(">I", 0), struct.pack(">H", 0)), want=8)
    except Desync as e:
        log("   stopped:", e)
        if not recover("0x7D"):
            raise

    log("\n########## F - 0xC8 + 0xB1 (run_ext_cmd shape) ##########")
    try:
        if not alive():
            raise Desync("0xC8 sync before")
        P.write(b"\xC8")
        e1 = P.read(1, timeout=800)
        P.write(b"\xB1")
        e2 = P.read(1, timeout=800)
        d = P.read(8, timeout=1500)
        log(f"0xC8/0xB1 echo={e1.hex() or 'NONE'}/{e2.hex() or 'NONE'} payload={d.hex() or '-'}")
        res["c8_b1"] = {"echo1": e1.hex(), "echo2": e2.hex(), "payload": d.hex()}
        save()
    except Desync as e:
        log("   stopped:", e)
        if not recover("0xC8/0xB1"):
            raise

    log("\n########## G - state ##########")
    ok = alive()
    log(f"pipe alive: {ok}")
    res["alive_final"] = ok
    save()
    if ok:
        for part in (b"\xD1", struct.pack(">I", 0x02000000), struct.pack(">I", 1)):
            echo(part)
        st = P.read(2, timeout=900)
        log(f"READ32 0x02000000: {st.hex() or 'NONE'}")
        res["read32_final"] = st.hex()
        echo(0xE1)
        n = P.read(4, timeout=900)
        clen = int.from_bytes(n, "big") if len(n) == 4 else -1
        body = P.read(clen, timeout=2000) if 0 < clen <= 0x100 else b""
        if body:
            P.read(2, timeout=900)
        log(f"ME_ID length={clen} body={body.hex() or '-'}")
        res["me_id_after"] = body.hex()
        save()
except Desync as e:
    log("sweep stopped:", e)
    res["stopped"] = str(e)
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    log("\nsummary:", json.dumps({k: res[k] for k in res if k != "steps"})[:500])
    release(P.dev)
    log("result: p37_result.json   log:", log.path)
