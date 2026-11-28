"""Probe 35 - read-only. Why did 0xE2 answer `1d0c` in p32 when p19 got an
accepted upload?

p19 sent 0xE3 (SLA) *before* 0xE2. p32 sent 0xE2 cold and got 1d0c at every
length. So the obvious hypothesis is that 0xE2 needs a challenge in progress and
1d0c means "no SLA challenge outstanding". That is a state difference, not a
firmware difference, and it is testable in one session:

  A  identity baseline (proves this is a fresh boot: ME_ID, target config)
  B  0xE2 COLD, length 1          -> expect 1d0c if the hypothesis holds
  C  0xE3 SLA                     -> expect 0x7017, gate does not move
  D  0xE2 length 1 with 0x100 after it -> 0000/8005 if the hypothesis holds
  E  READ32 length bands at 0x02000000: where 1d08 turns into 1d0a and 1d19
  F  gate re-check, pipe state

Nothing is written anywhere. The only upload is the zero-filled dummy that p19
already sent, and only if the BROM says the length is acceptable.
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
os.chdir(HERE)

from brom_usb import Log, release, wait_session  # noqa: E402

log = Log("p35_fresh_state")
res = {}


def save():
    with open("p35_result.json", "w") as f:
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


def ident(cmd, name, fixed_len=None):
    if not echo(cmd):
        raise Desync(f"{name} no echo")
    if fixed_len:
        d = P.read(fixed_len, timeout=900)
        log(f"{name:<14} {d.hex() or 'NONE'}")
        res[name] = d.hex()
        save()
        return d
    n = P.read(4, timeout=900)
    clen = int.from_bytes(n, "big") if len(n) == 4 else -1
    body = P.read(clen, timeout=2000) if 0 < clen <= 0x100 else b""
    tr = P.read(2, timeout=900) if body else b""
    log(f"{name:<14} length={clen} body={body.hex() or '-'} trailer={tr.hex() or '-'}")
    res[name] = {"length": clen, "body": body.hex(), "trailer": tr.hex()}
    save()
    return body


def sla():
    """0xE3. Returns the 2-byte status."""
    if not echo(0xE3):
        raise Desync("0xE3 no echo")
    d = P.read(32, timeout=1500)
    log(f"0xE3 SLA       {len(d)} bytes: {d.hex() or 'NONE'}")
    res["sla"] = d.hex()
    save()
    return d


def send_auth(lenval, payload=None):
    """0xE2 with a chosen length, reporting exactly how far it got."""
    if not echo(0xE2):
        raise Desync(f"0xE2 len {lenval:#x} no echo")
    P.write(struct.pack(">I", lenval))
    rlen = P.read(4, timeout=1500)
    st = P.read(2, timeout=1500)
    tag = f"0xE2 len {lenval:#x}"
    log(f"{tag:<16} rlen={rlen.hex() or 'NONE'} status={st.hex() or 'NONE'}")
    entry = {"len": f"{lenval:#x}", "rlen": rlen.hex(), "status": st.hex()}
    res.setdefault("e2", []).append(entry)
    save()
    if st != b"\x00\x00" or payload is None:
        return st
    P.write(payload)
    log(f"{'':<16} sent {len(payload)} zero payload bytes")
    crc = P.read(2, timeout=3000)
    st2 = P.read(2, timeout=3000)
    log(f"{'':<16} crc={crc.hex() or 'NONE'} status2={st2.hex() or 'NONE'}")
    entry["crc"] = crc.hex()
    entry["status2"] = st2.hex()
    save()
    return st2


def read32_len(addr, length):
    for part in (b"\xD1", struct.pack(">I", addr), struct.pack(">I", length)):
        if not echo(part):
            raise Desync(f"READ32 @{addr:#x} len {length:#x}")
    st = P.read(2, timeout=1500)
    log(f"READ32 @{addr:#010x} len {length:#09x}  status={st.hex() or 'NONE'}")
    res.setdefault("read32", []).append({"len": f"{length:#x}", "status": st.hex()})
    save()
    return st


try:
    log("\n########## A - is this a fresh boot ##########")
    res["fresh_hw"] = alive()
    log(f"hw_code: {res['fresh_hw']}")
    ident(0xFD, "hw_code_fixed", 4)
    ident(0xE1, "me_id")
    ident(0xD8, "target_config", 6)

    log("\n########## B - 0xE2 COLD (no SLA first) ##########")
    try:
        send_auth(0x1)
    except Desync as e:
        log("cold 0xE2 failed:", e)

    log("\n########## C - 0xE3 SLA challenge ##########")
    try:
        sla()
    except Desync as e:
        log("0xE3 failed:", e)

    log("\n########## D - 0xE2 after 0xE3 ##########")
    try:
        send_auth(0x1)
        send_auth(0x100, b"\x00" * 0x100)
    except Desync as e:
        log("post-SLA 0xE2 failed:", e)

    log("\n########## E - READ32 length bands at 0x02000000 ##########")
    for length in (0x0, 0x1, 0x2, 0x3, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
                   0x100, 0x200, 0x400, 0x800, 0xFFF, 0x1000, 0x1001,
                   0x2000, 0x4000, 0x8000, 0x10000, 0x40000000):
        try:
            read32_len(0x02000000, length)
        except Desync as e:
            log(f"   stopped at len {length:#x}: {e}")
            break

    log("\n########## F - gate re-check ##########")
    ok = alive()
    log(f"pipe alive: {ok}")
    res["alive_final"] = ok
    save()
    if ok:
        try:
            read32_len(0x02000000, 1)
        except Desync:
            pass
except Desync as e:
    log("stopped:", e)
    res["stopped"] = str(e)
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    log("\nsummary:", json.dumps({k: res[k] for k in res if k != "read32"})[:600])
    release(P.dev)
    log("result: p35_result.json   log:", log.path)
