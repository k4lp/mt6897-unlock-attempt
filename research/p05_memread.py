"""Probe 05 - BROM memory read primitive (0xDA) and register read (0xD1).

The BROM accepts the A0 0A 50 05 handshake only in its initial state, so every
command gets a fresh session: connect -> handshake -> one command -> drop the
session. A failed handshake is retried, the device recovers on its own.

0xDA (brom_register_access) is the command mtkclient's Kamakiri2 exploit uses
to read and write BROM memory. 0xD1 (READ32) is the ordinary preloader memory
read. Both are read-only here: mode 0 is a read, nothing is written.
"""
import sys
import time

from brom_usb import Log, bulk_read, bulk_write, hx, release, wait_device

log = Log("p05_memread")


def session():
    """Open the device, set CDC state, handshake. Returns dev or None."""
    dev = wait_device(timeout=20)
    if dev is None:
        return None
    try:
        import usb.util
        usb.util.claim_interface(dev, 1)
    except Exception:
        pass
    try:
        dev.ctrl_transfer(0x21, 0x20, 0, 0, bytes([0x00, 0x60, 0x24, 0x00, 0x00, 0x00, 0x08]), timeout=500)
        dev.ctrl_transfer(0x21, 0x22, 0x03, 0, b"", timeout=500)
    except Exception:
        pass
    seq = b"\xA0\x0A\x50\x05"
    i = 0
    tries = 0
    while i < 4 and tries < 40:
        tries += 1
        try:
            bulk_write(dev, seq[i:i + 1], timeout=500)
            r = bulk_read(dev, 1, timeout=500)
        except Exception:
            release(dev)
            return None
        if r and r[-1] == (~seq[i] & 0xFF):
            i += 1
        else:
            i = 0
    if i != 4:
        release(dev)
        return None
    return dev


def new_session(retries=8):
    for n in range(retries):
        dev = session()
        if dev is not None:
            return dev
        time.sleep(1.5)
    return None


def rd(dev, n=0x200, t=1500):
    try:
        return bytes(dev.read(0x81, 0x200, timeout=t))
    except Exception:
        return b""


def echo(dev, data):
    if isinstance(data, int):
        data = bytes([data])
    bulk_write(dev, data, timeout=500)
    back = rd(dev, len(data), 1500)
    return back == data, back


def dump(tag, data):
    if not data:
        log(f"{tag}: <empty>")
        return
    txt = "".join(chr(b) if 32 <= b < 127 else "." for b in data)
    log(f"{tag}: {len(data)} bytes")
    log(f"{tag} hex : {hx(data, 256)}")
    log(f"{tag} ascii: {txt}")


# ------------------------------------------------- 0xDA brom_register_access
def try_da(mode, addr, length):
    dev = new_session()
    if dev is None:
        log("no session")
        return None
    ok, back = echo(dev, 0xDA)
    log(f"0xDA cmd echo ok={ok} got={hx(back, 8)}")
    if not ok:
        release(dev)
        return None
    for arg in (mode, addr, length):
        ok, back = echo(dev, arg.to_bytes(4, "big"))
        log(f"0xDA arg {arg:#x} echo ok={ok} got={hx(back, 8)}")
    st = rd(dev, 2, 2000)
    dump(f"0xDA mode={mode} addr={addr:#x} len={length:#x} status", st)
    data = None
    if len(st) == 2 and int.from_bytes(st, "little") == 0:
        data = b""
        t0 = time.time()
        while len(data) < length and time.time() - t0 < 5:
            data += rd(dev, 0x200, 800)
        dump(f"0xDA data", data)
        st2 = rd(dev, 2, 1000)
        dump(f"0xDA status2", st2)
    release(dev)
    return data


# ------------------------------------------------------- 0xD1 READ32 probe
def try_d1(addr, dwords=4):
    dev = new_session()
    if dev is None:
        log("no session")
        return None
    ok, _ = echo(dev, 0xD1)
    log(f"0xD1 cmd echo ok={ok}")
    if not ok:
        release(dev)
        return None
    ok, back = echo(dev, addr.to_bytes(4, "big"))
    log(f"0xD1 addr echo ok={ok} got={hx(back, 8)}")
    ok, back = echo(dev, dwords.to_bytes(4, "big"))
    log(f"0xD1 count echo ok={ok} got={hx(back, 8)}")
    st = rd(dev, 2, 2000)
    dump(f"0xD1 addr={addr:#x} status", st)
    data = rd(dev, 0x200, 1500)
    dump(f"0xD1 data", data)
    release(dev)
    return data


log("## 0xDA read, address 0x0, length 0x40 (BROM ROM base)")
try_da(0, 0x0, 0x40)

log("\n## 0xDA read, address 0x02000000, length 0x40 (SRAM)")
try_da(0, 0x02000000, 0x40)

log("\n## 0xD1 READ32 at 0x0, 4 dwords")
try_d1(0x0, 4)

log("\n## 0xD1 READ32 at 0x02000000, 4 dwords")
try_d1(0x02000000, 4)

log("log:", log.path)
