"""Probe 07 - map the BROM memory-read gate.

0xDA (brom_register_access, mode 0 = read) answers with a status word:
    address 0x00000000 (ROM)  -> 0x1D1B
    address 0x02000000 (SRAM) -> 0x1D1A
0xD1 (READ32) is the ordinary preloader memory read. Both are tried here over
a spread of addresses to find which region, if any, reads without SLA/DA/AUTH.

Every command gets a fresh session (the BROM only accepts the handshake in its
initial state) and the handshake is retried until the device comes back.

Read-only: mode 0 is a read, nothing is written.
"""
import sys
import time

from brom_usb import Log, bulk_read, bulk_write, hx, release, wait_device

log = Log("p07_memmap")


def session():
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


def new_session(retries=12):
    for n in range(retries):
        dev = session()
        if dev is not None:
            return dev
        log(f"  (session attempt {n + 1} failed, waiting)")
        time.sleep(2.0)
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
    return rd(dev, len(data), 1500) == data


def status_name(st):
    if st is None or len(st) != 2:
        return "?"
    v = int.from_bytes(st, "little")
    known = {0x1D0C: "NO_AUTH_NEEDED", 0x1D0D: "SLA_ERROR", 0x1D00: "ADDR_TOO_HIGH_80000000",
             0x1D01: "ADDR_TOO_HIGH_40000000", 0x1D02: "INVALID_ADDRESS"}
    return f"0x{v:04X} ({known.get(v, 'unknown')})"


ADDRS = (0x0, 0x1000, 0x10000, 0x100A00, 0x100000, 0x1000D000, 0x1C007000,
         0x200000, 0x2000000, 0x2005E80, 0x40000000, 0x80000000)


def try_da(addr, length=0x10):
    dev = new_session()
    if dev is None:
        log(f"0xDA {addr:#x}: no session")
        return None
    try:
        if not echo(dev, 0xDA):
            log(f"0xDA {addr:#x}: no echo")
            return None
        for arg in (0, addr, length):
            echo(dev, arg.to_bytes(4, "big"))
        st = rd(dev, 2, 2000)
        name = status_name(st)
        log(f"0xDA read addr={addr:#010x} len={length:#x} -> {name}")
        if len(st) == 2 and int.from_bytes(st, "little") == 0:
            data = b""
            t0 = time.time()
            while len(data) < length and time.time() - t0 < 5:
                data += rd(dev, 0x200, 800)
            log(f"   data: {hx(data, 64)}")
            log(f"   ascii: {''.join(chr(c) if 32 <= c < 127 else '.' for c in data)}")
            return data
        return None
    finally:
        release(dev)


def try_d1(addr, dwords=1):
    dev = new_session()
    if dev is None:
        log(f"0xD1 {addr:#x}: no session")
        return None
    try:
        if not echo(dev, 0xD1):
            log(f"0xD1 {addr:#x}: no echo")
            return None
        echo(dev, addr.to_bytes(4, "big"))
        echo(dev, dwords.to_bytes(4, "big"))
        st = rd(dev, 2, 2000)
        log(f"0xD1 read addr={addr:#010x} -> {status_name(st)}")
        if len(st) == 2 and int.from_bytes(st, "little") == 0:
            data = rd(dev, 0x200, 1500)
            log(f"   data: {hx(data, 64)}")
            return data
        return None
    finally:
        release(dev)


log("## 0xD1 READ32 across addresses")
for a in ADDRS:
    try_d1(a, 1)

log("\n## 0xDA read across addresses")
for a in ADDRS:
    try_da(a, 0x10)

log("log:", log.path)
