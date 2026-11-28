"""Probe 02 - full EP0 IN sweep (device-to-host only). Logs only non-STALL results.

Skips bRequest 0x09/0x0B on standard types: probe 01 showed the BROM dispatches
standard requests on bRequest alone, so those would act as SET_CONFIGURATION /
SET_INTERFACE regardless of the direction bit.
"""
import sys

from brom_usb import Log, ctrl_in, hx, release, wait_device

log = Log("p02_ep0_in_sweep")
dev = wait_device(log=log)
if dev is None:
    log("no device")
    sys.exit(1)

STALL = "USBError:5:"
answered = stalls = 0
for rt in (0x80, 0x81, 0x82, 0x83, 0xA0, 0xA1, 0xA2, 0xA3, 0xC0, 0xC1, 0xC2, 0xC3, 0xE0, 0xE1):
    for rq in range(256):
        if (rt & 0x60) == 0 and rq in (0x05, 0x06, 0x09, 0x0B):
            continue
        d, e = ctrl_in(dev, rt, rq, 0, 0, 0x40, timeout=150)
        if d is not None:
            answered += 1
            log(f"rt={rt:#04x} req={rq:#04x} -> got {len(d)}: {hx(d)}")
        elif e.startswith(STALL):
            stalls += 1
        else:
            log(f"rt={rt:#04x} req={rq:#04x} -> {e}")
            if ":19:" in e or ":2:" in e:
                log("device gone, stopping")
                release(dev)
                sys.exit(2)
    log(f"-- rt={rt:#04x} done (answered so far {answered}, stalls {stalls})")

log("\n## string descriptor index 0..255 (len 0xFF)")
for i in range(256):
    d, e = ctrl_in(dev, 0x80, 0x06, 0x0300 | i, 0x409, 0xFF, timeout=150)
    if d is not None:
        log(f"str idx={i:#04x} -> got {len(d)}: {hx(d, 128)}")
    elif not e.startswith(STALL):
        log(f"str idx={i:#04x} -> {e}")

log("\n## config descriptor index 0..255 (len 0xFFFF)")
for i in range(256):
    d, e = ctrl_in(dev, 0x80, 0x06, 0x0200 | i, 0, 0xFFFF, timeout=150)
    if d is not None and i:
        log(f"cfg idx={i:#04x} -> got {len(d)}: {hx(d, 128)}")
    elif d is None and not e.startswith(STALL):
        log(f"cfg idx={i:#04x} -> {e}")

log("\n## GET_DESCRIPTOR via interface/endpoint recipients")
for rt in (0x81, 0x82, 0xA1, 0xC0):
    for t in (1, 2, 3, 0x21, 0x22, 0x24):
        d, e = ctrl_in(dev, rt, 0x06, t << 8, 0, 0x400, timeout=150)
        if d is not None:
            log(f"rt={rt:#04x} type={t:#04x} -> got {len(d)}: {hx(d, 96)}")

d, e = ctrl_in(dev, 0xA1, 0x21, 0, 0, 7)
log("final GET_LINE_CODING ->", hx(d) if d is not None else e)
release(dev)
log("log:", log.path)
