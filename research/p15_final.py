"""Probe 15 - final tight session.

p14 died because it idled for 20 s with the pipe open: after the handshake the
BROM does not keep the endpoint alive, and every later write came back with a
pipe stall (errno 5). p13 survived only because it commanded straight away.

So this probe never idles: every read is short, every command is issued
immediately after the handshake, and the whole session is under a minute.

Priority order:
  1  0xE8 with arguments - mtkclient says it returns the cert content at
     0x100A00, and the cert is the one remaining input of the CVE-2026-20435
     disclosure set (ME_ID, SOC_ID, hw codes, target config are already in)
  2  0xE3 SLA challenge, read only - fetch the challenge, do not answer it
  3  the remaining command bytes, one short read each
  4  0xE2 zero-filled dummy auth (the Xiaomi trick), then a memory-gate
     re-test in case the gate moved
"""
import json
import struct
import sys
import time

from brom_usb import Log, Port, hx, release

log = Log("p15_final")
res = {}
P = None
DEV = None


def save():
    with open("p15_result.json", "w") as f:
        json.dump(res, f, indent=2)


def connect(max_wait=1200):
    from brom_usb import handshake, wait_device
    import usb.util
    for attempt in range(1, max_wait):
        time.sleep(8.0)
        dev = wait_device(timeout=8, log=log)
        if dev is None:
            log(f"  device not present (attempt {attempt})")
            continue
        try:
            usb.util.claim_interface(dev, 1)
        except Exception:
            pass
        try:
            dev.ctrl_transfer(0x21, 0x20, 0, 0, bytes([0x00, 0x60, 0x24, 0x00, 0x00, 0x00, 0x08]), timeout=500)
            dev.ctrl_transfer(0x21, 0x22, 0x03, 0, b"", timeout=500)
        except Exception:
            pass
        if handshake(dev, log=log, tries=4):
            log(f"session up (attempt {attempt})")
            return Port(dev, log)
        log(f"  handshake refused (attempt {attempt})")
        release(dev)
    return None


def echo(data):
    if isinstance(data, int):
        data = bytes([data])
    P.write(data)
    back = P.read(len(data), timeout=600)
    if back != data:
        log(f"  echo mismatch sent={data.hex()} got={back.hex()}")
    return back == data


def peek(n=16, t=600):
    """Short read; never idle long."""
    try:
        return P.read(n, timeout=t)
    except Exception:
        return b""


def txt(b):
    return "".join(chr(c) if 32 <= c < 127 else ("\n" if c in (10, 13) else ".") for c in b)


P = connect()
if P is None:
    log("no BROM session")
    sys.exit(1)
DEV = P.dev

try:
    # ---------------------------------------------------------- 1
    log("\n########## 0xE8 with arguments ##########")
    for label, args in (("addr_100a00", [0x100A00]),
                        ("addr0_len100", [0x0, 0x100]),
                        ("len100", [0x100]),
                        ("zero", [0x0]),
                        ("addr_1000d000", [0x1000D000])):
        if not echo(0xE8):
            log(f"0xE8 {label}: no echo")
            continue
        for a in args:
            echo(struct.pack(">I", a))
        d = peek(0x100, 900)
        log(f"0xE8 {label}: {len(d)} bytes: {hx(d, 96)}")
        if d:
            log(f"0xE8 {label} text: {txt(d)[:300]}")
        res[f"e8_{label}"] = d.hex()
        with open(f"p15_e8_{label}.bin", "wb") as f:
            f.write(d)

    # ---------------------------------------------------------- 2
    log("\n########## 0xE3 SLA challenge (read only) ##########")
    if echo(0xE3):
        st = peek(2, 900)
        log(f"SLA status: {st.hex()}")
        res["sla_status"] = st.hex()
        if len(st) == 2:
            n = peek(4, 900)
            log(f"SLA length field: {hx(n, 8)}")
            res["sla_len_field"] = n.hex()
            if len(n) == 4:
                clen = int.from_bytes(n, "big")
                if 0 < clen <= 0x1000:
                    ch = peek(clen, 1200)
                    log(f"SLA challenge ({clen}): {hx(ch, 96)}")
                    res["sla_challenge"] = ch.hex()
                    with open("p15_sla_challenge.bin", "wb") as f:
                        f.write(ch)
    else:
        log("SLA: no echo")
    save()

    # ---------------------------------------------------------- 3
    log("\n########## remaining command bytes ##########")
    for cmd in (0x72, 0x80, 0x88, 0xB0, 0xB1, 0xB3, 0xB9, 0xBA, 0xBF, 0xC0,
                0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xD9, 0xDF,
                0xE4, 0xE6, 0xE9, 0xEA, 0xFA, 0xFB, 0xFC, 0xFE):
        try:
            P.write(bytes([cmd]))
        except Exception as e:
            log(f"cmd {cmd:#04x}: write failed {repr(e)}")
            break
        d = peek(24, 500)
        if d:
            log(f"cmd {cmd:#04x}: {len(d)} bytes: {hx(d, 48)} text={txt(d)[:120]}")
            res[f"cmd_{cmd:02x}"] = d.hex()
        else:
            log(f"cmd {cmd:#04x}: nothing")
    save()

    # ---------------------------------------------------------- 4
    log("\n########## dummy auth (0xE2, zero filled) + gate re-test ##########")
    if echo(0xE2):
        payload = b"\x00" * 0x100
        P.write(len(payload).to_bytes(4, "big"))
        rlen = peek(4, 900)
        log(f"  send_auth rlen={rlen.hex()}")
        st = peek(2, 900)
        log(f"  send_auth status={st.hex()}")
        res["send_auth_status"] = st.hex()
        if st == b"\x00\x00":
            P.write(payload)
            P.write(b"")
            crc = peek(2, 900)
            st2 = peek(2, 900)
            log(f"  send_auth crc={crc.hex()} status={st2.hex()}")
            res["send_auth_status2"] = st2.hex()
    else:
        log("SEND_AUTH: no echo")

    for addr in (0x0, 0x10000, 0x02000000):
        if not echo(0xDA):
            log("0xDA: no echo")
            break
        echo(struct.pack(">I", 0))
        echo(struct.pack(">I", addr))
        echo(struct.pack(">I", 0x10))
        st = peek(2, 900)
        data = b""
        if st == b"\x00\x00":
            data = peek(0x10, 900)
        log(f"0xDA {addr:#x}: status={st.hex() if st else None} data={hx(data, 32)}")
        res[f"post_auth_da_{addr:x}"] = data.hex()
    if echo(0xD1):
        echo(struct.pack(">I", 0x02000000))
        echo(struct.pack(">I", 4))
        st = peek(2, 900)
        log(f"READ32 0x02000000: status={st.hex() if st else None}")
        res["post_auth_read32"] = st.hex() if st else None
    alive = echo(0xFD) and len(peek(4, 600)) == 4
    log(f"final pipe alive: {alive}")
    res["alive_final"] = alive
except Exception as e:
    log("aborted:", repr(e))
finally:
    save()
    release(P.dev)
    log("result: p15_result.json   log:", log.path)
