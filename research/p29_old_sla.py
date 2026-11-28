"""Probe 29 - read-only. The OLD_SLA block, with arguments, sync-guarded.

0xC2 (OLD_SLA_GET_RN) is the one command in this block that should answer with
data - a random number - if the old serial-link-auth path is implemented at all
in this BROM. p24 only ever sent these bytes bare and desynced on its sixth
command, so "no usable result" is not a result.

Sent: 0xC0 (OLD_SLA_SEND_AUTH) and 0xC2 (GET_RN) bare and with arguments,
0xE9 / 0xEA bare, then the gate re-check.

NOT sent: 0xC1 (SEND_AUTH payload), 0xC3 (VERIFY_RN), 0xC7 (PWR_WRITE16),
0xD2-0xD4 (writes). Nothing here writes to the device; 0xC0/0xC2/0xE9/0xEA are
read or handshake-shaped, and each step is bracketed by a 0xFD sync check so a
desync stops the block rather than poisoning it.
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
os.chdir(HERE)

from brom_usb import Log, hx, release, wait_session  # noqa: E402

log = Log("p29_old_sla")
res = {}


def save():
    with open("p29_result.json", "w") as f:
        json.dump(res, f, indent=2)


P = wait_session(log=log)
if P is None:
    log("no BROM session")
    sys.exit(1)


def echo(data):
    if isinstance(data, int):
        data = bytes([data])
    P.write(data)
    back = P.read(len(data), timeout=600)
    if back != data:
        log(f"  echo mismatch sent={data.hex()} got={back.hex() or 'NONE'}")
    return back == data


def alive():
    if not echo(0xFD):
        return False
    return P.read(4, timeout=700) == b"\x12\x03\x00\x00"


def txt(b):
    return "".join(chr(c) if 32 <= c < 127 else "." for c in b)


def step(label, cmd, arg=b"", want=32):
    """One command, sync-guarded on both sides."""
    log(f"\n-- {label}")
    if not alive():
        log("   pipe out of sync - stopping")
        return False
    P.write(bytes([cmd]))
    e = P.read(1, timeout=800)
    log(f"   echo: {e.hex() or 'NONE'}{'' if e == bytes([cmd]) else '   MISMATCH'}")
    entry = {"label": label, "echo": e.hex()}
    res.setdefault("steps", []).append(entry)
    if not e:
        save()
        return False
    if arg:
        P.write(arg)
        back = P.read(len(arg), timeout=1000)
        log(f"   arg {arg.hex()} -> {back.hex() or 'NONE'}"
            f"{'' if back == arg else '   (not an echo)'}")
        entry["arg"] = arg.hex()
        entry["arg_back"] = back.hex()
    d = P.read(want, timeout=1500)
    log(f"   payload: {len(d)} bytes: {hx(d, 48) or '-'}")
    if d:
        log(f"   text: {txt(d)}")
    entry["payload"] = d.hex()
    save()
    ok = alive()
    log(f"   pipe after: {'alive' if ok else 'DEAD'}")
    entry["alive_after"] = ok
    save()
    return ok


try:
    log("\n########## 0 - sanity ##########")
    res["alive_start"] = alive()
    log(f"hw_code answer: {res['alive_start']}")

    log("\n########## 1 - 0xC2 OLD_SLA_GET_RN ##########")
    if step("0xC2 bare", 0xC2, b"", want=32):
        step("0xC2 + u32 0x00000000", 0xC2, struct.pack(">I", 0), want=32)
        step("0xC2 + u32 0x00000001", 0xC2, struct.pack(">I", 1), want=32)
        step("0xC2 + u32 0x00000010", 0xC2, struct.pack(">I", 0x10), want=32)

    log("\n########## 2 - 0xC0 OLD_SLA_SEND_AUTH (no payload) ##########")
    step("0xC0 bare", 0xC0, b"", want=8)
    step("0xC0 + u32 0", 0xC0, struct.pack(">I", 0), want=8)

    log("\n########## 3 - 0xE9 / 0xEA verification handlers, bare ##########")
    step("0xE9 bare", 0xE9, b"", want=8)
    step("0xEA bare", 0xEA, b"", want=8)

    log("\n########## 4 - gate re-check ##########")
    if alive():
        for part in (b"\xD1", struct.pack(">I", 0x02000000), struct.pack(">I", 1)):
            echo(part)
        st = P.read(2, timeout=800)
        log(f"READ32 0x02000000: status={st.hex() or 'NONE'}")
        res["read32"] = st.hex()
        for part in (b"\xDA", struct.pack(">I", 0), struct.pack(">I", 0), struct.pack(">I", 0x10)):
            echo(part)
        st = P.read(2, timeout=800)
        d = P.read(0x10, timeout=2000) if st == b"\x00\x00" else b""
        tr = P.read(2, timeout=800) if d else b""
        log(f"0xDA mode0 @0 len 0x10: status={st.hex() or 'NONE'} data={d.hex() or '-'} trailer={tr.hex() or '-'}")
        res["da_mode0"] = {"status": st.hex(), "data": d.hex(), "trailer": tr.hex()}
        save()
    else:
        log("   skipped - pipe is gone")

    log("\n########## 5 - final state ##########")
    ok = alive()
    log(f"pipe alive at end: {ok}")
    res["alive_final"] = ok
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    log("\nall of it:", json.dumps(res)[:400])
    release(P.dev)
    log("result: p29_result.json   log:", log.path)
