"""Minimal raw-USB access to the MediaTek BROM (0e8d:0003) through libusb + UsbDk.

Research helper for the owner's own device. Nothing here touches flash storage:
the BROM has no storage command reachable before a DA is running.
"""
import datetime
import os
import time
from ctypes import c_int, c_void_p

import usb.core
import usb.util
import usb.backend.libusb1

DLL = r"C:\Users\Admin\Documents\BTROM\mtkclient\mtkclient\Windows\libusb-1.0.dll"
USBDK = r"C:\Program Files\UsbDk Runtime Library"
LOGDIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "logs")
VID, PID = 0x0E8D, 0x0003

_backend = None


def backend():
    global _backend
    if _backend is None:
        os.environ["PATH"] = USBDK + ";" + os.environ.get("PATH", "")
        be = usb.backend.libusb1.get_backend(find_library=lambda x: DLL)
        be.lib.libusb_set_option.argtypes = [c_void_p, c_int]
        be.lib.libusb_set_option(be.ctx, 1)  # LIBUSB_OPTION_USE_USBDK
        _backend = be
    return _backend


class Log:
    def __init__(self, name):
        os.makedirs(LOGDIR, exist_ok=True)
        stamp = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
        self.path = os.path.join(LOGDIR, f"{stamp}-{name}.log")
        self.f = open(self.path, "w", encoding="utf-8")

    def __call__(self, *a):
        line = " ".join(str(x) for x in a)
        print(line, flush=True)
        self.f.write(line + "\n")
        self.f.flush()


def wait_device(timeout=60.0, log=print):
    """Wait for the BROM to enumerate, return an opened, configured device."""
    t0 = time.time()
    told = False
    while time.time() - t0 < timeout:
        try:
            dev = usb.core.find(idVendor=VID, idProduct=PID, backend=backend())
        except Exception:
            dev = None
        if dev is not None:
            try:
                try:
                    dev.set_configuration()
                except Exception:
                    pass
                return dev
            except Exception as e:
                log("open error", repr(e))
        if not told:
            log("waiting for 0e8d:0003 ...")
            told = True
        time.sleep(0.05)
    return None


def release(dev):
    try:
        usb.util.dispose_resources(dev)
    except Exception:
        pass


def ctrl_in(dev, rt, req, val, idx, length, timeout=300):
    """Return (bytes|None, errstr|None)."""
    try:
        d = dev.ctrl_transfer(rt, req, val, idx, length, timeout=timeout)
        return bytes(d), None
    except usb.core.USBError as e:
        return None, f"{type(e).__name__}:{e.errno}:{e.strerror}"


def ctrl_out(dev, rt, req, val, idx, data=b"", timeout=300):
    """Return (bytes_written|None, errstr|None)."""
    try:
        n = dev.ctrl_transfer(rt, req, val, idx, data, timeout=timeout)
        return n, None
    except usb.core.USBError as e:
        return None, f"{type(e).__name__}:{e.errno}:{e.strerror}"


def bulk_write(dev, data, timeout=500):
    return dev.write(0x01, data, timeout=timeout)


def bulk_read(dev, n, timeout=500):
    """Read exactly n bytes (or fewer on timeout)."""
    out = b""
    t0 = time.time()
    while len(out) < n and (time.time() - t0) * 1000 < timeout:
        try:
            out += bytes(dev.read(0x81, 0x200, timeout=timeout))
        except usb.core.USBError:
            break
    return out


def handshake(dev, log=print, tries=40):
    """BROM start sequence A0 0A 50 05 -> 5F F5 AF FA."""
    seq = b"\xA0\x0A\x50\x05"
    i = 0
    n = 0
    while i < 4 and n < tries:
        n += 1
        try:
            bulk_write(dev, seq[i:i + 1], timeout=200)
            r = bulk_read(dev, 1, timeout=200)
        except usb.core.USBError as e:
            log("handshake usb error", repr(e))
            return False
        if r and r[-1] == (~seq[i] & 0xFF):
            i += 1
        else:
            i = 0
    return i == 4


def hx(b, limit=64):
    if b is None:
        return "None"
    s = b[:limit].hex()
    return s + ("…" if len(b) > limit else "")

class Port:
    """Byte-exact buffered view of the BROM bulk pipe.

    dev.read() returns whole USB packets, and the BROM often puts an echo and
    the response that follows it in separate packets (or several fields in
    one). Reading by packet desynchronises the conversation; this reads by
    byte count instead.
    """

    def __init__(self, dev, log=print):
        self.dev = dev
        self.log = log
        self.buf = b""

    def write(self, data, timeout=1000):
        if isinstance(data, int):
            data = bytes([data])
        return self.dev.write(0x01, data, timeout=timeout)

    def read(self, n, timeout=1500):
        """Return up to n bytes; fewer only if the device stops sending."""
        t0 = time.time()
        while len(self.buf) < n and (time.time() - t0) * 1000 < timeout:
            try:
                self.buf += bytes(self.dev.read(0x81, 0x400, timeout=min(timeout, 300)))
            except usb.core.USBError:
                pass
        out, self.buf = self.buf[:n], self.buf[n:]
        return out

    def drain(self, timeout=300):
        out = self.buf
        self.buf = b""
        while True:
            try:
                out += bytes(self.dev.read(0x81, 0x400, timeout=timeout))
            except usb.core.USBError:
                return out

    def echo(self, data):
        if isinstance(data, int):
            data = bytes([data])
        self.write(data)
        back = self.read(len(data))
        if back != data:
            self.log(f"  echo mismatch sent={data.hex()} got={back.hex()}")
        return back == data


def wait_session(wait_minutes=45.0, gap=5.0, log=print):
    """Sit and wait for the owner's power cycle, then take one BROM session.

    Polls quietly and makes exactly ONE handshake attempt per appearance. This
    matters: a wedged BROM stays on the USB bus with a dead bulk pipe while its
    handshake times out (p31), so retrying the handshake against a device that
    already refused would spam the wire and make the wedge worse (§8 note 2).
    After a refusal the loop goes quiet until the device leaves the bus and
    comes back - that is what a real power cycle looks like. Returns Port|None.
    """
    t0 = time.time()
    poll = 0
    blocked = False          # this device already refused a handshake
    log(f"waiting up to {wait_minutes:g} min for a power cycle (0e8d:0003)")
    while (time.time() - t0) / 60.0 < wait_minutes:
        poll += 1
        dev = wait_device(timeout=3, log=lambda *a: None)
        if dev is None:
            if blocked:
                log("wedged device left the bus - a fresh one can be used")
            blocked = False
            time.sleep(gap)
            continue
        if blocked:
            # still the same device that refused: do not touch it again
            release(dev)
            time.sleep(gap)
            continue
        log(f"device on the bus (poll {poll}, +{time.time() - t0:.0f}s)")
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
            log(f"session up at +{time.time() - t0:.0f}s")
            return Port(dev, log)
        release(dev)
        blocked = True
        log("handshake refused; quiet until the device is replugged")
        time.sleep(gap)
    log("gave up waiting")
    return None


def open_session(log=print, timeout=600.0):
    """Wait for the BROM, set CDC state, handshake. Returns Port or None."""
    dev = wait_device(timeout=timeout, log=log)
    if dev is None:
        return None
    try:
        usb.util.claim_interface(dev, 1)
    except Exception:
        pass
    try:
        dev.ctrl_transfer(0x21, 0x20, 0, 0, bytes([0x00, 0x60, 0x24, 0x00, 0x00, 0x00, 0x08]), timeout=500)
        dev.ctrl_transfer(0x21, 0x22, 0x03, 0, b"", timeout=500)
    except Exception:
        pass
    if not handshake(dev, log=log):
        release(dev)
        return None
    return Port(dev, log)
