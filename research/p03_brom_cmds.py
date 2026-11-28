"""Probe 03 - BROM command loop, read-only.

The BROM answers the preloader-style command protocol over the CDC bulk pipes
(EP 0x01 out / 0x81 in). Every command is echoed back by the device before it
answers. This probe only issues commands that READ state: identity, version,
target config, debug log and register/memory reads.

It never writes device memory, never downloads a DA, never jumps.
"""
import sys
import time

from brom_usb import Log, bulk_read, bulk_write, hx, release, wait_device

log = Log("p03_brom_cmds")

dev = wait_device(log=log)
if dev is None:
    log("no device")
    sys.exit(1)
log("device open")

try:
    import usb.util
    usb.util.claim_interface(dev, 1)
    log("claimed interface 1")
except Exception as e:
    log("claim interface 1 failed:", repr(e))


def rd(n, timeout=1000):
    """Read whatever the device queued (up to n bytes) as bytes."""
    try:
        return bytes(dev.read(0x81, 0x200, timeout=timeout))
    except Exception:
        return b""


def drain(tag=""):
    out = rd(0x200, timeout=150)
    if out:
        log(f"  drain{tag}: {len(out)} bytes: {hx(out, 128)}")
    return out


def ctrl_out(rt, req, val, idx, data=b""):
    try:
        dev.ctrl_transfer(rt, req, val, idx, data, timeout=500)
    except Exception as e:
        log(f"  ctrl {req:#x} failed: {repr(e)}")


def echo(data, tag=""):
    """Write data, read the echo back. Returns (ok, echoed_bytes)."""
    if isinstance(data, int):
        data = bytes([data])
    try:
        bulk_write(dev, data)
    except Exception as e:
        log(f"  write failed: {repr(e)}")
        return False, b""
    back = b""
    t0 = time.time()
    while len(back) < len(data) and time.time() - t0 < 1.5:
        back += rd(len(data) - len(back), timeout=1000)
        if back:
            break
    ok = back == data
    if not ok:
        log(f"  echo mismatch sent={hx(data)} got={hx(back)}")
    return ok, back


def show(tag, data):
    if data is None:
        log(f"{tag}: <none>")
        return
    txt = "".join(chr(b) if 32 <= b < 127 else "." for b in data)
    log(f"{tag}: {len(data)} bytes: {hx(data, 256)}")
    log(f"{tag} ascii: {txt}")


# ------------------------------------------------------------ CDC line state
log("\n## CDC state (as mtkclient does before the handshake)")
ctrl_out(0x21, 0x20, 0, 0, bytes([0x00, 0x60, 0x24, 0x00, 0x00, 0x00, 0x08]))  # 921600 8N1
ctrl_out(0x21, 0x22, 0x03, 0, b"")  # SET_CONTROL_LINE_STATE (DTR|RTS)
log("line coding + control line state sent")

# ---------------------------------------------------------------- handshake
log("\n## BROM handshake (A0 0A 50 05)")
seq = b"\xA0\x0A\x50\x05"
i = 0
tries = 0
while i < 4 and tries < 40:
    tries += 1
    try:
        bulk_write(dev, seq[i:i + 1], timeout=500)
        r = bulk_read(dev, 1, timeout=500)
    except Exception as e:
        log("handshake usb error", repr(e))
        break
    if r and r[-1] == (~seq[i] & 0xFF):
        i += 1
    else:
        i = 0
log(f"handshake {'ok' if i == 4 else 'FAILED'} after {tries} tries")

if i != 4:
    log("no handshake, stopping")
    release(dev)
    sys.exit(2)

# ------------------------------------------------------------- simple reads
log("\n## identity / version commands")
for cmd, tag in ((0xFE, "GET_BL_VER(0xFE)"),
                 (0xFF, "GET_VERSION(0xFF)"),
                 (0xFD, "GET_HW_CODE(0xFD)"),
                 (0xFC, "GET_HW_SW_VER(0xFC)"),
                 (0xFB, "GET_PL_CAP(0xFB)"),
                 (0xD8, "GET_TARGET_CONFIG(0xD8)")):
    ok, _ = echo(cmd)
    if not ok:
        log(f"{tag}: no echo")
        drain(tag)
        continue
    show(tag, rd(0x200))
    drain(tag)

log("\n## debug log commands")
for cmd, tag in ((0xDD, "BROM_DEBUGLOG(0xDD)"), (0xDF, "GET_BROM_LOG_NEW(0xDF)")):
    ok, _ = echo(cmd)
    if not ok:
        log(f"{tag}: no echo")
        drain(tag)
        continue
    length = rd(4)
    show(tag + " len", length)
    if len(length) == 4:
        n = int.from_bytes(length, "big")
        log(f"{tag}: announced length {n}")
        if 0 < n <= 0x10000:
            show(tag, rd(n, timeout=2000))
    drain(tag)

log("\n## identifier commands (GET_BL_VER first, as mtkclient does)")
for cmd, tag in ((0xE1, "GET_ME_ID(0xE1)"), (0xE7, "GET_SOC_ID(0xE7)")):
    ok, _ = echo(0xFE)
    if not ok:
        log(f"{tag}: preamble no echo")
        drain(tag)
        continue
    ok, _ = echo(cmd)
    if not ok:
        log(f"{tag}: no echo")
        drain(tag)
        continue
    length = rd(4)
    show(tag + " len", length)
    if len(length) == 4:
        n = int.from_bytes(length, "big")
        log(f"{tag}: announced length {n}")
        if 0 < n <= 0x10000:
            show(tag, rd(n, timeout=2000))
            show(tag + " status", rd(2))
    drain(tag)

log("\n## undetermined command echo probes")
for cmd in (0xE4, 0xE5, 0xE6, 0xE8, 0xFA, 0x70, 0x71, 0x72, 0x80, 0x88):
    ok, _ = echo(cmd)
    if not ok:
        log(f"cmd {cmd:#04x}: no echo")
        drain()
        continue
    show(f"cmd {cmd:#04x}", rd(0x200))
    drain()

log("\n## BROM register/memory read (0xDA, mode 0 = read)")
for addr, length in ((0x0, 0x40), (0x100030, 0x40), (0x02000000, 0x40)):
    ok, _ = echo(0xDA)
    if not ok:
        log("0xDA: no echo")
        drain("0xDA")
        continue
    for arg in ((0).to_bytes(4, "big"), addr.to_bytes(4, "big"), length.to_bytes(4, "big")):
        echo(arg)
    status = rd(2)
    show(f"0xDA addr={addr:#x} len={length:#x} status", status)
    if len(status) == 2 and int.from_bytes(status, "little") == 0:
        show(f"0xDA addr={addr:#x} data", rd(length, timeout=2000))
    drain("0xDA")

log("\n## final sanity: GET_HW_CODE again")
ok, _ = echo(0xFD)
if ok:
    show("GET_HW_CODE(0xFD) final", rd(0x200))

release(dev)
log("log:", log.path)
