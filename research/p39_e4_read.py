"""Probe 39 - is 0xE4 a 16-bit read that the READ32 gate does not cover?

p37 saw `0xE4 + u32` reply `703a`, two bytes, `0000`. With argument 0x02000000
those two bytes were `0200`; with 0 it was `0000`. That looked like the high
half of the argument, i.e. an echo. p38 then sent 0xDEADBEEF and the BROM
echoed only three bytes and stopped answering - the same failure 0xC6 produced
at 0x1000D000, and that failure is caused by dereferencing the argument.

So the echo reading is suspect. The two hypotheses are cleanly separable:
read consecutive addresses that share a high half.

  0x02000000, 0x02000002, 0x02000004, 0x02000006, 0x02000008

Echo  -> every reply carries `0200`, because the high half never changes.
Value -> the two bytes move from address to address, and 0xE4 is a 16-bit
         memory read that bypasses READ32 entirely.

Each reply is parsed as status(2) + value(2) + trailer(2). A short read means
the dereference faulted; that address is recorded and the probe recovers and
moves on. Addresses are all inside the BROM's own SRAM, which is where the
leaked pointers live, so a fault is unlikely and a fault there is informative
in itself.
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

log = Log("p39_e4_read")
res = {}


def save():
    with open("p39_result.json", "w") as f:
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


def wide_read(cmd, addr):
    """cmd + u32 addr -> status(2) + value(2) + trailer(2), or a fault."""
    if not alive():
        raise Desync(f"{cmd:#04x} @{addr:#x} sync before")
    P.write(bytes([cmd]))
    e = P.read(1, timeout=700)
    if e != bytes([cmd]):
        raise Desync(f"{cmd:#04x} echo {e.hex() or 'NONE'}")
    P.write(struct.pack(">I", addr))
    d = P.read(6, timeout=1500)
    if len(d) < 6:
        log(f"{cmd:#04x} @{addr:#010x}  SHORT REPLY {d.hex() or '-'} -> fault")
        res.setdefault("faults", []).append({"cmd": f"{cmd:#04x}", "addr": f"{addr:#x}",
                                             "reply": d.hex()})
        save()
        raise Desync(f"{cmd:#04x} @{addr:#x} short reply")
    st, val, tr = d[0:2], d[2:4], d[4:6]
    log(f"{cmd:#04x} @{addr:#010x}  status={st.hex()} value={val.hex()} trailer={tr.hex()}")
    res.setdefault(f"{cmd:02x}", []).append({"addr": f"{addr:#x}", "status": st.hex(),
                                             "value": val.hex(), "trailer": tr.hex()})
    save()
    return st, val, tr


try:
    log("\n########## A - baseline ##########")
    log(f"hw_code: {alive()}")

    log("\n########## B - 0xE4 across consecutive addresses (same high half) ##########")
    for addr in (0x02000000, 0x02000002, 0x02000004, 0x02000006,
                 0x02000008, 0x0200000A, 0x02000010):
        try:
            wide_read(0xE4, addr)
        except Desync as e:
            log("   stopped:", e)
            if not recover(f"0xE4 @{addr:#x}"):
                raise

    log("\n########## C - 0xE6 across the same addresses ##########")
    for addr in (0x02000000, 0x02000002, 0x02000004, 0x02000008):
        try:
            wide_read(0xE6, addr)
        except Desync as e:
            log("   stopped:", e)
            if not recover(f"0xE6 @{addr:#x}"):
                raise

    log("\n########## D - the leaked-pointer addresses ##########")
    for addr in (0x02005E80, 0x02005E60, 0x00100A00):
        try:
            wide_read(0xE4, addr)
        except Desync as e:
            log("   stopped:", e)
            if not recover(f"0xE4 @{addr:#x}"):
                raise

    log("\n########## E - verdict ##########")
    vals = [e["value"] for e in res.get("e4", [])[:7]]
    log(f"0xE4 values so far: {vals}")
    distinct = len(set(vals))
    verdict = ("ECHO - all replies quote the argument's high half"
               if distinct <= 1 else "VALUES TRACK THE ADDRESS - 0xE4 reads memory")
    log(f"verdict: {verdict}  (distinct values: {distinct})")
    res["verdict"] = verdict
    save()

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
    log("probe stopped:", e)
    res["stopped"] = str(e)
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    log("\nsummary:", json.dumps({k: res[k] for k in res if k not in ("faults",)})[:700])
    release(P.dev)
    log("result: p39_result.json   log:", log.path)
