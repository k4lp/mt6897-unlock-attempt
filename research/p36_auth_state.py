"""Probe 36 - read-only. What produced 0xE2's `1d0c` in p32?

p35 answered the headline question by accident and then desynced: with a fresh
boot, 0xE2 with length 1 comes back `rlen=00000001 status=0000` - the upload is
accepted COLD. So it does not need 0xE3 first, and the p32 `1d0c` has another
cause. p35's own desync was a framing bug in that probe: when the status is
0000 the BROM is waiting for exactly `rlen` payload bytes, and p35 did not send
them, so the next command byte became the payload.

The difference between p35-B and p32-C is what ran in between: p32 sent READ32
with lengths 0x40000000 and 0xFFFFFFFF (both 1d19) immediately before 0xE2.
This probe tests that directly:

  A  baseline (hw code, ME_ID) - fresh boot
  B  0xE2 len 1, and this time SEND the payload, then read crc/status2
  C  READ32 length bands at 0x02000000 (0 -> 0x40000000), mapping 1d08/1d0a/1d19
  D  0xE2 len 1 again: 1d0c now means an erroring READ32 latches the auth path;
     0000 means the latch is something else and the upload is simply accepted
  E  gate re-check

Only the zero-filled dummy auth p19 already sent is uploaded, and only when the
BROM accepts the length.
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
os.chdir(HERE)

from brom_usb import Log, release, wait_session  # noqa: E402

log = Log("p36_auth_state")
res = {}


def save():
    with open("p36_result.json", "w") as f:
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


def send_auth(lenval, tag=""):
    """0xE2. Sends exactly lenval payload bytes when the BROM accepts."""
    if not echo(0xE2):
        raise Desync(f"0xE2 {tag} no echo")
    P.write(struct.pack(">I", lenval))
    rlen = P.read(4, timeout=1500)
    st = P.read(2, timeout=1500)
    label = f"0xE2 len {lenval:#x} {tag}".rstrip()
    log(f"{label:<26} rlen={rlen.hex() or 'NONE'} status={st.hex() or 'NONE'}")
    entry = {"len": f"{lenval:#x}", "tag": tag, "rlen": rlen.hex(), "status": st.hex()}
    res.setdefault("e2", []).append(entry)
    save()
    if st != b"\x00\x00":
        return st
    if lenval > 0x1000:
        entry["note"] = "accepted a length above 0x1000; not feeding it"
        save()
        raise Desync(f"0xE2 accepted len {lenval:#x}; it now waits for that many bytes")
    log(f"{'':<26} accepted - sending {lenval} zero bytes")
    P.write(bytes(lenval))
    crc = P.read(2, timeout=4000)
    st2 = P.read(2, timeout=4000)
    log(f"{'':<26} crc={crc.hex() or 'NONE'} status2={st2.hex() or 'NONE'}")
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
    log("\n########## A - baseline ##########")
    log(f"hw_code: {alive()}")
    echo(0xE1)
    n = P.read(4, timeout=900)
    clen = int.from_bytes(n, "big") if len(n) == 4 else -1
    body = P.read(clen, timeout=2000) if 0 < clen <= 0x100 else b""
    if body:
        P.read(2, timeout=900)
    log(f"ME_ID length={clen} body={body.hex() or '-'}")
    res["me_id"] = body.hex()

    log("\n########## B - 0xE2 len 1, payload sent this time ##########")
    try:
        send_auth(0x1, "cold")
    except Desync as e:
        log("   stopped:", e)

    log("\n########## C - READ32 length bands ##########")
    for length in (0x0, 0x1, 0x2, 0x3, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
                   0x100, 0x200, 0x400, 0x800, 0xFFF, 0x1000, 0x1001,
                   0x2000, 0x4000, 0x10000, 0x40000000, 0xFFFFFFFF):
        if not alive():
            log("   pipe lost during the band sweep")
            raise Desync("band sweep")
        read32_len(0x02000000, length)

    log("\n########## D - 0xE2 len 1 again, after the erroring reads ##########")
    try:
        send_auth(0x1, "after 1d19 reads")
    except Desync as e:
        log("   stopped:", e)

    log("\n########## E - gate re-check ##########")
    ok = alive()
    log(f"pipe alive: {ok}")
    res["alive_final"] = ok
    save()
    if ok:
        read32_len(0x02000000, 1)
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
    log("result: p36_result.json   log:", log.path)
