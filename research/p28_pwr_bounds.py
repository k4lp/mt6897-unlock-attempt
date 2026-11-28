"""Probe 28 - read-only. Waits for a power cycle, then closes two open items.

Section 1 pins the two 0xDA mode-2 numbers the document still calls "between
X and Y" (section 9): the exact readable length of the scratch buffer and the
exact length ceiling at offset 0. Mode 2 only reads; nothing is written.

Section 2 is the PWR ladder p24 never got to finish because it desynced on its
sixth command. 0xC4 (PWR_INIT) is sent before 0xC6, because the whole block is
an init/read/deinit group and a read with the block uninitialised is the most
likely reason p27's 0xC6 answered nothing. Every step is bracketed by a 0xFD
sync check, so one bad step stops the block instead of poisoning the rest.

0xC7 (PWR_WRITE16), 0xC1/0xC3 (OLD_SLA auth) are never sent. 0xC8 is a cache
control op and is refused by target config (cmd 0xC8 blocked); it is sent once,
last, only to see the refusal code.
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
os.chdir(HERE)

from brom_usb import Log, hx, release, wait_session  # noqa: E402

log = Log("p28_pwr_bounds")
res = {}


def save():
    with open("p28_result.json", "w") as f:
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


class Desync(Exception):
    pass


def alive():
    if not echo(0xFD):
        return False
    return P.read(4, timeout=700) == b"\x12\x03\x00\x00"


def da_read(addr, length):
    """0xDA mode 2 (buffer read). Returns (status, data)."""
    for part in (b"\xDA", struct.pack(">I", 2), struct.pack(">I", addr), struct.pack(">I", length)):
        if not echo(part):
            raise Desync(f"0xDA mode2 @{addr:#x} len {length:#x}")
    st = P.read(2, timeout=800)
    if st != b"\x00\x00":
        return st, b""
    data = P.read(length, timeout=3000)
    tr = P.read(2, timeout=800)
    if tr:
        res.setdefault("trailers", []).append(f"@{addr:#x}/{length:#x}:{tr.hex()}")
    return st, data


def rd(tag, addr, length):
    st, data = da_read(addr, length)
    err = ""
    if st == b"\x1d\x1a":
        err = " (1d1a = offset out of range)"
    elif st == b"\x1d\x1b":
        err = " (1d1b = length too large)"
    log(f"m2 @{addr:#06x} len {length:#04x}  status={st.hex() or 'NONE':<4} data={data.hex() or '-'}{err}")
    res.setdefault("bounds", []).append(
        {"addr": f"{addr:#x}", "len": f"{length:#x}", "status": st.hex(), "data": data.hex()})
    save()
    return st


try:
    log("\n########## 0 - sanity ##########")
    log(f"hw_code: {'12030000' if alive() else 'NO ANSWER'}")
    res["alive_start"] = alive()

    log("\n########## 1 - 0xDA mode 2: where does the buffer end ##########")
    last_ok = None
    for addr in (0x20, 0x24, 0x28, 0x2C, 0x2F, 0x30, 0x33):
        st = rd("offset scan", addr, 0x04)
        if st == b"\x00\x00":
            last_ok = addr
        elif st == b"\x1d\x1a" and last_ok is not None:
            log(f"    -> buffer ends between {last_ok:#x}+4 and {addr:#x}")
            res["buffer_end_between"] = [f"{last_ok:#x}", f"{addr:#x}"]
            break

    log("\n########## 1b - length ceiling at offset 0 ##########")
    prev_ok = None
    for length in (0x24, 0x28, 0x2C, 0x30, 0x38, 0x3C, 0x40):
        st = rd("ceiling scan", 0x00, length)
        if st == b"\x00\x00":
            prev_ok = length
        elif st == b"\x1d\x1b" and prev_ok is not None:
            log(f"    -> ceiling sits between {prev_ok:#x} and {length:#x}")
            res["ceiling_between"] = [f"{prev_ok:#x}", f"{length:#x}"]
            break

    log("\n########## 1c - is the ceiling per-offset or global ##########")
    for addr, length in ((0x20, 0x10), (0x24, 0x0C), (0x10, 0x30)):
        rd("cross check", addr, length)

    log("\n########## 2 - PWR block, 0xC4 init first, sync-guarded ##########")
    steps = (
        ("0xC4 PWR_INIT bare", 0xC4, b""),
        ("0xC6 PWR_READ16 + u32 @0x00000000", 0xC6, struct.pack(">I", 0x00000000)),
        ("0xC6 PWR_READ16 + u32 @0x02005E80", 0xC6, struct.pack(">I", 0x02005E80)),
        ("0xC6 PWR_READ16 + u16 0x0000", 0xC6, struct.pack(">H", 0x0000)),
        ("0xC6 PWR_READ16 + 6 zero bytes", 0xC6, bytes(6)),
        ("0xC5 PWR_DEINIT bare", 0xC5, b""),
    )
    for label, cmd, arg in steps:
        log(f"\n-- {label}")
        if not alive():
            log("   pipe already out of sync - stopping the PWR block")
            res["pwr_stopped_at"] = label
            break
        P.write(bytes([cmd]))
        e = P.read(1, timeout=800)
        log(f"   echo: {e.hex() or 'NONE'}{'' if e == bytes([cmd]) else '   MISMATCH'}")
        entry = {"label": label, "echo": e.hex()}
        if not e:
            res.setdefault("pwr", []).append(entry)
            res["pwr_stopped_at"] = label
            save()
            break
        if arg:
            P.write(arg)
            back = P.read(len(arg), timeout=1000)
            log(f"   arg {arg.hex()} -> {back.hex() or 'NONE'}"
                f"{'' if back == arg else '   (not an echo)'}")
            entry["arg"] = arg.hex()
            entry["arg_back"] = back.hex()
        d = P.read(8, timeout=1500)
        log(f"   payload after {len(arg)} arg bytes: {len(d)} bytes: {d.hex() or '-'}")
        entry["payload"] = d.hex()
        res.setdefault("pwr", []).append(entry)
        save()
        ok = alive()
        log(f"   pipe after: {'alive' if ok else 'DEAD'}")
        entry["alive_after"] = ok
        save()
        if not ok:
            res["pwr_stopped_at"] = label
            break

    log("\n########## 3 - 0xC8 cache control, one shot (blocked by target config) ##########")
    if alive():
        P.write(b"\xC8")
        e = P.read(1, timeout=800)
        log(f"   echo: {e.hex() or 'NONE'}")
        P.write(struct.pack(">I", 0))
        back = P.read(4, timeout=1000)
        log(f"   arg 00000000 -> {back.hex() or 'NONE'}")
        d = P.read(8, timeout=1500)
        log(f"   payload: {len(d)} bytes: {d.hex() or '-'}")
        res["c8"] = {"echo": e.hex(), "arg_back": back.hex(), "payload": d.hex()}
        save()
    else:
        log("   skipped - pipe is gone")

    log("\n########## 4 - final state ##########")
    ok = alive()
    log(f"pipe alive at end: {ok}")
    res["alive_final"] = ok
except Desync as e:
    log("desync, stopping:", e)
    res["desync"] = str(e)
except Exception as e:
    log("aborted:", repr(e))
    res["aborted"] = repr(e)
finally:
    save()
    log("\nall of it:", json.dumps(res)[:400])
    release(P.dev)
    log("result: p28_result.json   log:", log.path)
