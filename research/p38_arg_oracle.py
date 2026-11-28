"""Probe 38 - read-only. Is 0xE4's second field an echo or a value?

p37 found that `0xE4 + u32` returns `703a`, then two bytes, then `0000`, and
that `0x02000000` produced `0200` where `0` produced `0000`. That is consistent
with two very different things:

  a) echo  - the two bytes are the HIGH half of the argument, so the command is
             refused and merely quotes the request back
  b) value - the two bytes are a 16-bit register value read at the address we
             named, and `0x0200` happened to match

Arguments chosen so the two hypotheses cannot agree: `0xDEADBEEF` gives high
half `DEAD` and low half `BEEF`; `0x0000FFFF` gives high `0000` and low `FFFF`.
If (a) holds the replies read `703a DEAD` and `703a 0000`; if (b) holds they
will not track the argument at all. Same for `0xE6`/`7054`.

Then the argument shapes that were never varied:

  0xDB + u32    it returned 0000 bare
  0xD0 READ16   length bands against READ32's (1d09 / 1d08 / 1d0a / 1d19)
  0xC4 + u32    three different PWR_INIT arguments, then a 0xC6 read after each
  0xEB + u32    echo-only bare
  0xE3 + u32    does 7017 depend on an argument

No writes of any kind.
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

log = Log("p38_arg_oracle")
res = {}


def save():
    with open("p38_result.json", "w") as f:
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


def cmd(c, words=(), nbytes=8, wait=1200):
    """Send a command and N big-endian dwords, return everything that follows."""
    if not alive():
        raise Desync(f"{c:#04x} sync before")
    P.write(bytes([c]))
    e = P.read(1, timeout=700)
    if e != bytes([c]):
        log(f"{c:#04x} no echo ({e.hex() or 'NONE'})")
        raise Desync(f"{c:#04x} echo")
    for w in words:
        blob = struct.pack(">I", w)
        P.write(blob)
        back = P.read(4, timeout=800)
        if back != blob:
            log(f"{c:#04x} arg {w:#010x} -> {back.hex() or 'NONE'} (not echoed)")
            res.setdefault("arg_mismatch", []).append({"cmd": f"{c:#04x}", "w": f"{w:#x}",
                                                       "back": back.hex()})
            save()
    return P.read(nbytes, timeout=wait)


try:
    log("\n########## A - baseline ##########")
    log(f"hw_code: {alive()}")

    log("\n########## B - 0xE4: echo or value? ##########")
    for w in (0xDEADBEEF, 0x0000FFFF, 0xFFFF0000, 0x12345678, 0x00000000):
        try:
            d = cmd(0xE4, (w,), nbytes=8)
            hi, lo = (w >> 16) & 0xFFFF, w & 0xFFFF
            log(f"0xE4 arg={w:#010x}  reply={d.hex() or '-'}"
                f"   (arg hi={hi:04x} lo={lo:04x})")
            res.setdefault("e4", []).append({"arg": f"{w:#x}", "reply": d.hex()})
            save()
        except Desync as e:
            log("   stopped:", e)
            if not recover(f"0xE4 {w:#x}"):
                raise

    log("\n########## C - 0xE6: same test ##########")
    for w in (0xDEADBEEF, 0x0000FFFF, 0x12345678):
        try:
            d = cmd(0xE6, (w,), nbytes=8)
            log(f"0xE6 arg={w:#010x}  reply={d.hex() or '-'}")
            res.setdefault("e6", []).append({"arg": f"{w:#x}", "reply": d.hex()})
            save()
        except Desync as e:
            log("   stopped:", e)
            if not recover(f"0xE6 {w:#x}"):
                raise

    log("\n########## D - 0xDB with arguments ##########")
    for w in (0x00000000, 0x00000001, 0x02000000, 0xFFFFFFFF):
        try:
            d = cmd(0xDB, (w,), nbytes=8)
            log(f"0xDB arg={w:#010x}  reply={d.hex() or '-'}")
            res.setdefault("db", []).append({"arg": f"{w:#x}", "reply": d.hex()})
            save()
        except Desync as e:
            log("   stopped:", e)
            if not recover(f"0xDB {w:#x}"):
                raise

    log("\n########## E - 0xD0 READ16 length bands ##########")
    for length in (0x0, 0x1, 0x2, 0x4, 0x200, 0x400, 0x1000, 0x40000000):
        try:
            if not alive():
                raise Desync("0xD0 sync")
            P.write(b"\xD0")
            if P.read(1, timeout=700) != b"\xD0":
                raise Desync("0xD0 echo")
            for blob in (struct.pack(">I", 0x02000000), struct.pack(">I", length)):
                P.write(blob)
                if P.read(4, timeout=800) != blob:
                    raise Desync("0xD0 arg echo")
            st = P.read(2, timeout=1200)
            log(f"0xD0 @0x02000000 len {length:#09x}  status={st.hex() or 'NONE'}")
            res.setdefault("d0", []).append({"len": f"{length:#x}", "status": st.hex()})
            save()
        except Desync as e:
            log("   stopped:", e)
            if not recover(f"0xD0 {length:#x}"):
                raise

    log("\n########## F - 0xC4 init argument, then a 0xC6 read ##########")
    for init in (0x00000000, 0x00000001, 0xFFFFFFFF):
        try:
            d = cmd(0xC4, (init,), nbytes=8)
            log(f"0xC4 arg={init:#010x}  reply={d.hex() or '-'}")
            res.setdefault("c4", []).append({"arg": f"{init:#x}", "reply": d.hex()})
            save()
            if not alive():
                raise Desync("0xC6 sync after init")
            P.write(b"\xC6")
            e = P.read(1, timeout=700)
            P.write(struct.pack(">I", 0x02005E80))
            a = P.read(4, timeout=900)
            p = P.read(8, timeout=1200)
            log(f"   0xC6 @0x02005E80 after init  echo={a.hex() or 'NONE'} payload={p.hex() or '-'}")
            res["c6_after_init" + f"_{init:x}"] = {"echo": a.hex(), "payload": p.hex()}
            save()
            if not alive():
                raise Desync("0xC6 killed the pipe")
            cmd(0xC5, (), nbytes=8)   # deinit between tries
        except Desync as e:
            log("   stopped:", e)
            if not recover(f"0xC4 {init:#x}"):
                raise

    log("\n########## G - 0xEB and 0xE3 with an argument ##########")
    try:
        d = cmd(0xEB, (0x00000000,), nbytes=8)
        log(f"0xEB arg=0  reply={d.hex() or '-'}")
        res["eb"] = d.hex()
    except Desync as e:
        log("   0xEB stopped:", e)
    for w in (0x00000000, 0x00000001, 0x00000100):
        try:
            d = cmd(0xE3, (w,), nbytes=8)
            log(f"0xE3 arg={w:#010x}  reply={d.hex() or '-'}")
            res.setdefault("e3", []).append({"arg": f"{w:#x}", "reply": d.hex()})
            save()
        except Desync as e:
            log("   0xE3 stopped:", e)
            if not recover(f"0xE3 {w:#x}"):
                raise

    log("\n########## H - state ##########")
    ok = alive()
    log(f"pipe alive: {ok}")
    res["alive_final"] = ok
    save()
    if ok:
        for part in (b"\xD1", struct.pack(">I", 0x02000000), struct.pack(">I", 1)):
            echo(part)
        st = P.read(2, timeout=900)
        log(f"READ32: {st.hex() or 'NONE'}")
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
    log("\nsummary:", json.dumps(res)[:600])
    release(P.dev)
    log("result: p38_result.json   log:", log.path)
