import sys
from brom_usb import bulk_read, bulk_write, hx, release, wait_device
dev = wait_device(timeout=20)
if dev is None:
    print("no device"); sys.exit(1)
try:
    import usb.util; usb.util.claim_interface(dev, 1)
except Exception as e: print("claim:", e)
def rd(n, t=1000):
    try: return bytes(dev.read(0x81, 0x200, timeout=t))
    except Exception: return b""
seq = b"\xA0\x0A\x50\x05"
i = 0
for _ in range(40):
    bulk_write(dev, seq[i:i+1], timeout=500)
    r = bulk_read(dev, 1, timeout=500)
    if r and r[-1] == (~seq[i] & 0xFF): i += 1
    else: i = 0
    if i == 4: break
print("handshake:", "ok" if i == 4 else "FAILED")
bulk_write(dev, b"\xFD", timeout=500)
print("echo:", hx(rd(1), 8))
print("payload:", hx(rd(0x200), 64))
release(dev)
