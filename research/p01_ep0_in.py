"""Probe 01 - EP0 IN-direction only.

Every transfer here is device-to-host: the BROM is asked to SEND data, nothing is
written to it. Looks for (a) which requests the BROM answers and (b) whether it
returns more bytes than the object it is supposed to return (over-read).
"""
import sys

from brom_usb import Log, ctrl_in, hx, release, wait_device

log = Log("p01_ep0_in")
dev = wait_device(log=log)
if dev is None:
    log("no device")
    sys.exit(1)
log("device open")

log("\n## GET_LINE_CODING (A1 21) with growing wLength")
for ln in (7, 8, 9, 12, 16, 32, 64, 65, 128, 255, 256, 512, 1024, 4096, 0xFFFF):
    d, e = ctrl_in(dev, 0xA1, 0x21, 0, 0, ln)
    log(f"len={ln:#06x} -> {('got %d: ' % len(d)) + hx(d, 96) if d is not None else e}")

log("\n## GET_LINE_CODING wValue/wIndex variants (len 7)")
for val, idx in ((0, 1), (0, 2), (0, 0xFF), (1, 0), (0xFFFF, 0), (0, 0xFFFF)):
    d, e = ctrl_in(dev, 0xA1, 0x21, val, idx, 7)
    log(f"val={val:#x} idx={idx:#x} -> {hx(d) if d is not None else e}")

log("\n## GET_DESCRIPTOR types 0..0x30, index 0, len 0x400")
for t in range(0x31):
    d, e = ctrl_in(dev, 0x80, 0x06, t << 8, 0, 0x400)
    if d is not None:
        log(f"type={t:#04x} -> got {len(d)}: {hx(d, 80)}")
    elif "Pipe" not in e and "pipe" not in e:
        log(f"type={t:#04x} -> {e}")

log("\n## GET_DESCRIPTOR config/string index sweep, len 0xFFFF")
for t in (1, 2, 3, 6, 7):
    for i in list(range(0, 8)) + [0x7F, 0x80, 0xEE, 0xFF]:
        for lang in ((0,) if t != 3 else (0, 0x409)):
            d, e = ctrl_in(dev, 0x80, 0x06, (t << 8) | i, lang, 0xFFFF)
            if d is not None:
                log(f"type={t} idx={i:#04x} lang={lang:#x} -> got {len(d)}: {hx(d, 80)}")

log("\n## Standard GET_STATUS / GET_CONFIGURATION / GET_INTERFACE with long lengths")
for rt, rq, nm in ((0x80, 0, "GET_STATUS dev"), (0x81, 0, "GET_STATUS if"), (0x82, 0, "GET_STATUS ep"),
                   (0x80, 8, "GET_CONFIGURATION"), (0x81, 10, "GET_INTERFACE")):
    for ln in (2, 64, 0x400):
        d, e = ctrl_in(dev, rt, rq, 0, 0, ln)
        log(f"{nm} len={ln:#x} -> {('got %d: ' % len(d)) + hx(d) if d is not None else e}")

log("\n## Full IN sweep: bmRequestType x bRequest, wLength 0x40 (answers only)")
answered = 0
for rt in (0x80, 0x81, 0x82, 0xA0, 0xA1, 0xA2, 0xC0, 0xC1, 0xC2):
    for rq in range(256):
        if rt == 0x80 and rq == 6:
            continue
        d, e = ctrl_in(dev, rt, rq, 0, 0, 0x40, timeout=200)
        if d is not None:
            answered += 1
            log(f"rt={rt:#04x} req={rq:#04x} -> got {len(d)}: {hx(d)}")
        elif e and "Pipe" not in e and "pipe" not in e:
            log(f"rt={rt:#04x} req={rq:#04x} -> {e}")
            if "No such device" in e or "errno:19" in e or ":19:" in e:
                log("device gone, stopping sweep")
                release(dev)
                sys.exit(2)
log(f"sweep done, {answered} requests answered")

d, e = ctrl_in(dev, 0xA1, 0x21, 0, 0, 7)
log("final GET_LINE_CODING ->", hx(d) if d is not None else e)
release(dev)
log("log:", log.path)
