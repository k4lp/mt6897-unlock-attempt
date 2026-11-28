"""Probe 16 - last session: command sweep, SLA challenge, then 0xE8.

Order is deliberate: 0xE8 with an argument replies 0x700F and then stalls the
bulk endpoint, so it runs last. Reads are short (0x40) and short-timeout
(300 ms) because an idle pipe does not survive on this device.

Status words are big-endian (mtkclient's rword/rdword default to ">").
"""
import json
import struct
import sys
import time

from brom_usb import Log, Port, hx, release

log = Log("p16_last")
res = {}
P = None
DEV = None


def save():
    with open("p16_result.json", "w") as f:
        json.dump(res, f, indent=2)


def connect(max_wait=1800):
    from brom_usb import handshake, wait_device
    import usb.util
    for attempt in range(1, max_wait):
        time.sleep(8.0)
        dev = wait_device(timeout=6, log=log)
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
    back = P.read(len(data), timeout=500)
    if back != data:
        log(f"  echo mismatch sent={data.hex()} got={back.hex()}")
    return back == data


def peek(n=0x40, t=300):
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
    log("\n########## 1 - command sweep ##########")
    for cmd in (0xBF, 0xD9, 0xFA, 0xFB, 0xFC, 0xFE, 0x72, 0x80, 0x88,
                0xB0, 0xB1, 0xB3, 0xB9, 0xBA,
                0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8,
                0xDF, 0xE4, 0xE6, 0xE9, 0xEA):
        try:
            P.write(bytes([cmd]))
        except Exception as e:
            log(f"cmd {cmd:#04x}: write failed {repr(e)}")
            break
        d = peek(0x40, 300)
        if d:
            log(f"cmd {cmd:#04x}: {len(d)} bytes: {hx(d, 64)} text={txt(d)[:160]}")
            res[f"cmd_{cmd:02x}"] = d.hex()
            with open(f"p16_cmd_{cmd:02x}.bin", "wb") as f:
                f.write(d)
        else:
            log(f"cmd {cmd:#04x}: nothing")
    save()

    log("\n########## 2 - SLA challenge (read only) ##########")
    if echo(0xE3):
        st = peek(2, 600)
        log(f"SLA status: {st.hex()}")
        res["sla_status"] = st.hex()
        if len(st) == 2:
            v = int.from_bytes(st, "big")
            log(f"SLA status value: {v:#06x}")
            if v <= 0xFF:
                n = peek(4, 600)
                log(f"SLA length field: {hx(n, 8)}")
                res["sla_len_field"] = n.hex()
                if len(n) == 4:
                    clen = int.from_bytes(n, "big")
                    log(f"SLA challenge length: {clen}")
                    if 0 < clen <= 0x1000:
                        ch = peek(clen, 1500)
                        log(f"SLA challenge: {len(ch)} bytes: {hx(ch, 96)}")
                        res["sla_challenge"] = ch.hex()
                        with open("p16_sla_challenge.bin", "wb") as f:
                            f.write(ch)
    else:
        log("SLA: no echo")
    save()

    log("\n########## 3 - 0xE8 (last: it stalls the endpoint) ##########")
    for label, args in (("addr_100a00", [0x100A00]), ("bare", [])):
        if not echo(0xE8):
            log(f"0xE8 {label}: no echo")
            continue
        for a in args:
            echo(struct.pack(">I", a))
        d = peek(0x40, 800)
        log(f"0xE8 {label}: {len(d)} bytes: {hx(d, 64)}")
        res[f"e8_{label}"] = d.hex()

    log("\n########## 4 - memory gate ##########")
    for addr in (0x0, 0x10000, 0x02000000):
        if not echo(0xDA):
            log("0xDA: no echo")
            break
        echo(struct.pack(">I", 0))
        echo(struct.pack(">I", addr))
        echo(struct.pack(">I", 0x10))
        st = peek(2, 600)
        data = b""
        if st == b"\x00\x00":
            data = peek(0x10, 600)
        log(f"0xDA {addr:#x}: status={st.hex() if st else None} data={hx(data, 32)}")
        res[f"da_{addr:x}"] = data.hex()
    alive = echo(0xFD) and len(peek(4, 500)) == 4
    log(f"final pipe alive: {alive}")
    res["alive_final"] = alive
except Exception as e:
    log("aborted:", repr(e))
finally:
    save()
    release(P.dev)
    log("result: p16_result.json   log:", log.path)
