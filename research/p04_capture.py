"""Probe 04 - capture everything the BROM emits, read-only.

After the USB handshake the BROM pushes a boot log over the bulk IN pipe on
its own. Probe 03 caught a fragment of it ("F0: ... / F7: ... / V0: ... / DC: ...").
This probe captures that stream in full, then asks for the same log through
the official commands (0xDD / 0xDF) and for the unauthenticated identifiers
(0xE1 / 0xE7) that CVE-2026-20435 is about.

No writes, no DA, no jumps.
"""
import sys
import time

from brom_usb import Log, bulk_read, bulk_write, hx, release, wait_device

log = Log("p04_capture")

dev = wait_device(log=log)
if dev is None:
    log("no device")
    sys.exit(1)
log("device open")

try:
    import usb.util
    usb.util.claim_interface(dev, 1)
except Exception as e:
    log("claim interface 1 failed:", repr(e))


def rd(n=0x200, t=1000):
    try:
        return bytes(dev.read(0x81, 0x200, timeout=t))
    except Exception:
        return b""


def dump(tag, data):
    if not data:
        log(f"{tag}: <empty>")
        return
    txt = "".join(chr(b) if 32 <= b < 127 else "." for b in data)
    log(f"{tag}: {len(data)} bytes")
    log(f"{tag} hex : {hx(data, 512)}")
    log(f"{tag} ascii: {txt}")


def handshake():
    seq = b"\xA0\x0A\x50\x05"
    i = 0
    tries = 0
    while i < 4 and tries < 40:
        tries += 1
        try:
            bulk_write(dev, seq[i:i + 1], timeout=500)
            r = bulk_read(dev, 1, timeout=500)
        except Exception:
            return False
        if r and r[-1] == (~seq[i] & 0xFF):
            i += 1
        else:
            i = 0
    return i == 4


def cmd(byte, arg=None):
    """Send a command byte (plus optional 4-byte big-endian argument),
    return the echoed byte and everything else the device sent."""
    bulk_write(dev, bytes([byte]), timeout=500)
    echo = rd(1, 1000)
    if arg is not None:
        bulk_write(dev, arg.to_bytes(4, "big"), timeout=500)
    return echo


# ------------------------------------------------------ unsolicited capture
log("\n## unsolicited stream right after the handshake")
if not handshake():
    log("handshake FAILED")
    release(dev)
    sys.exit(2)
log("handshake ok")

stream = b""
t0 = time.time()
while time.time() - t0 < 4.0:
    d = rd(0x200, 400)
    if not d:
        continue
    stream += d
dump("unsolicited", stream)
with open("brom_unsolicited.bin", "wb") as f:
    f.write(stream)

# ----------------------------------------------------------- official logs
for cmdbyte, tag in ((0xDD, "BROM_DEBUGLOG(0xDD)"), (0xDF, "GET_BROM_LOG_NEW(0xDF)")):
    log(f"\n## {tag}")
    if not handshake():
        log("handshake FAILED, skip")
        continue
    echo = cmd(cmdbyte)
    log(f"{tag} echo: {hx(echo, 8)}")
    ln = rd(4, 1500)
    dump(f"{tag} len", ln)
    if len(ln) == 4:
        n = int.from_bytes(ln, "big")
        log(f"{tag} announced length {n}")
        if 0 < n <= 0x100000:
            body = b""
            t0 = time.time()
            while len(body) < n and time.time() - t0 < 5:
                body += rd(0x200, 600)
            dump(f"{tag} body", body)
            with open(f"brom_{cmdbyte:02x}_log.bin", "wb") as f:
                f.write(body)

# -------------------------------------------------------------- identifiers
for cmdbyte, tag in ((0xE1, "GET_ME_ID(0xE1)"), (0xE7, "GET_SOC_ID(0xE7)")):
    log(f"\n## {tag}")
    if not handshake():
        log("handshake FAILED, skip")
        continue
    echo = cmd(0xFE)
    log(f"{tag} preamble echo: {hx(echo, 8)}")
    echo = cmd(cmdbyte)
    log(f"{tag} echo: {hx(echo, 8)}")
    ln = rd(4, 1500)
    dump(f"{tag} len", ln)
    if len(ln) == 4:
        n = int.from_bytes(ln, "big")
        log(f"{tag} announced length {n}")
        if 0 < n <= 0x100000:
            body = b""
            t0 = time.time()
            while len(body) < n and time.time() - t0 < 5:
                body += rd(0x200, 600)
            dump(f"{tag} body", body)
    st = rd(2, 1000)
    dump(f"{tag} status", st)

release(dev)
log("log:", log.path)
