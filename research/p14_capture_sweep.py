"""Probe 14 - passive capture + full remaining command sweep, one session.

Two jobs:

A  Passive capture. The BROM pushes its boot log over the bulk IN pipe on its
   own; in p03 that log arrived unsolicited and out of band. This is the
   USBPcap substitute: read the pipe for 20 s without sending anything and
   keep every byte. (USBPcap's driver is installed on this box but no capture
   tool is, so the traffic is recorded here instead.)

B  Sweep every command byte the BROM might still answer that has not been
   tried yet, and keep anything that comes back. Deliberately skipped:
     0x70/0x71  (partition jump / partition data)
     0xD5/0xDE  (jump to DA / jump to DA64)
     0xF0       (zeroization)
     0xB2/0xB8  (I2C writes - they can poke a PMIC)

C  0xE8 again, with arguments: it echoes but returns nothing bare, so try
   the address/length shapes mtkclient's DA-side GET_CERT uses.

D  0xE3 SLA challenge (read-only: fetch the challenge, do not answer it) and
   0xE2 SEND_AUTH with a zero-filled dummy (the Xiaomi trick mtkclient uses
   when no SLA key matches), then re-test the memory gate.
"""
import json
import struct
import sys
import time

from brom_usb import Log, Port, hx, release

log = Log("p14_capture_sweep")
res = {}
P = None
DEV = None


def save():
    with open("p14_result.json", "w") as f:
        json.dump(res, f, indent=2)


def connect(max_wait=1200):
    from brom_usb import handshake, wait_device
    import usb.util
    for attempt in range(1, max_wait):
        time.sleep(25.0)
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
        if handshake(dev, log=log, tries=6):
            log(f"session up (attempt {attempt})")
            return Port(dev, log)
        log(f"  handshake refused (attempt {attempt})")
        release(dev)
    return None


def echo(data):
    if isinstance(data, int):
        data = bytes([data])
    P.write(data)
    back = P.read(len(data))
    if back != data:
        log(f"  echo mismatch sent={data.hex()} got={back.hex()}")
    return back == data


def txt(b):
    return "".join(chr(c) if 32 <= c < 127 else ("\n" if c in (10, 13) else ".") for c in b)


def sweep_cmd(cmd, name):
    """Write a command byte, collect whatever the device says back."""
    try:
        P.write(bytes([cmd]))
    except Exception as e:
        log(f"{name}: write failed {repr(e)}")
        return b""
    got = b""
    t0 = time.time()
    while time.time() - t0 < 1.2:
        try:
            got += P.read(0x200, timeout=400)
        except Exception:
            break
        if got:
            break
    if got:
        log(f"{name}: {len(got)} bytes: {hx(got, 128)}")
        log(f"{name} text: {txt(got)[:400]}")
        res[name] = got.hex()
    else:
        log(f"{name}: nothing")
    P.drain(200)
    return got


P = connect()
if P is None:
    log("no BROM session")
    sys.exit(1)
DEV = P.dev

try:
    # ------------------------------------------------------- phase A
    log("\n########## PHASE A - passive capture (20 s, send nothing) ##########")
    cap = b""
    t0 = time.time()
    while time.time() - t0 < 20:
        try:
            cap += P.read(0x400, timeout=500)
        except Exception:
            pass
    log(f"captured {len(cap)} bytes")
    if cap:
        log(f"hex : {hx(cap, 512)}")
        log(f"text:\n{txt(cap)[:3000]}")
    res["passive_capture"] = cap.hex()
    with open("p14_passive_capture.bin", "wb") as f:
        f.write(cap)

    # ------------------------------------------------------- phase B
    log("\n########## PHASE B - remaining command sweep ##########")
    cmds = (0x72, 0x80, 0x88, 0xA0, 0xA1, 0xA2, 0xB0, 0xB1, 0xB3, 0xB6, 0xB9,
            0xBA, 0xBF, 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7,
            0xC8, 0xD9, 0xDF, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF)
    for cmd in cmds:
        sweep_cmd(cmd, f"cmd_{cmd:02x}")
    save()

    # ------------------------------------------------------- phase C
    log("\n########## PHASE C - 0xE8 with arguments ##########")
    for label, args in (("addr_0x100a00", [0x100A00]),
                        ("addr0_len0x100", [0x0, 0x100]),
                        ("len_only", [0x100]),
                        ("zero", [0x0])):
        if not echo(0xE8):
            log(f"0xE8 {label}: no echo")
            P.drain(300)
            continue
        for a in args:
            echo(struct.pack(">I", a))
        d = P.read(0x200, timeout=2500)
        log(f"0xE8 {label}: {len(d)} bytes: {hx(d, 96)}")
        res[f"e8_{label}"] = d.hex()
        P.drain(300)

    # ------------------------------------------------------- phase D
    log("\n########## PHASE D - SLA challenge read + dummy auth ##########")
    if echo(0xE3):
        st = P.read(2, timeout=2000)
        log(f"SLA (0xE3) status: {st.hex()}")
        res["sla_status"] = st.hex()
        if len(st) == 2 and int.from_bytes(st, "big") <= 0xFF:
            n = P.read(4, timeout=2000)
            log(f"SLA challenge length field: {hx(n, 8)}")
            res["sla_challenge_len_field"] = n.hex()
            if len(n) == 4:
                clen = int.from_bytes(n, "big")
                if 0 < clen <= 0x1000:
                    ch = P.read(clen, timeout=2500)
                    log(f"SLA challenge ({clen} bytes): {hx(ch, 96)}")
                    res["sla_challenge"] = ch.hex()
                    with open("p14_sla_challenge.bin", "wb") as f:
                        f.write(ch)
                    # tell the device we are not answering
                    P.write((0).to_bytes(4, "little"))
                    P.read(4, timeout=1000)
                    P.drain(300)
    else:
        log("SLA (0xE3): no echo")
        P.drain(300)

    log("\n### SEND_AUTH (0xE2) with a zero-filled dummy (Xiaomi style)")
    if echo(0xE2):
        payload = b"\x00" * 0x100
        P.write(len(payload).to_bytes(4, "big"))
        rlen = P.read(4, timeout=2000)
        log(f"  send_auth rlen={rlen.hex()}")
        st = P.read(2, timeout=2000)
        log(f"  send_auth status={st.hex()}")
        res["send_auth_status"] = st.hex()
        if len(st) == 2 and st == b"\x00\x00":
            P.write(payload)
            P.write(b"")
            time.sleep(0.05)
            crc = P.read(2, timeout=1500)
            st2 = P.read(2, timeout=1500)
            log(f"  send_auth crc={crc.hex()} status={st2.hex()}")
            res["send_auth_status2"] = st2.hex()
    else:
        log("SEND_AUTH: no echo")
        P.drain(300)

    log("\n### memory gate re-test after SLA challenge / dummy auth")
    for addr in (0x0, 0x10000, 0x02000000):
        if not echo(0xDA):
            log("0xDA: no echo")
            break
        echo(struct.pack(">I", 0))
        echo(struct.pack(">I", addr))
        echo(struct.pack(">I", 0x10))
        st = P.read(2)
        data = b""
        if st == b"\x00\x00":
            data = P.read(0x10, timeout=1500)
            P.read(2)
        log(f"0xDA {addr:#x}: status={st.hex() if st else None} data={hx(data, 32)}")
        res[f"post_auth_da_{addr:x}"] = data.hex()
    if echo(0xD1):
        echo(struct.pack(">I", 0x02000000))
        echo(struct.pack(">I", 4))
        st = P.read(2)
        log(f"READ32 0x02000000: status={st.hex() if st else None}")
        res["post_auth_read32"] = st.hex() if st else None
    save()

    alive = echo(0xFD) and len(P.read(4)) == 4
    log(f"final pipe alive: {alive}")
    res["alive_final"] = alive
except Exception as e:
    log("aborted:", repr(e))
finally:
    save()
    release(P.dev)
    log("result: p14_result.json   log:", log.path)
