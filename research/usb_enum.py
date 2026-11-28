"""Read-only: can libusb see the MTK BROM device (0e8d:0003), with and without UsbDk?
Prints descriptors only. Sends no class/vendor requests.
"""
import sys
from ctypes import c_int, c_void_p

import usb.core
import usb.util
import usb.backend.libusb1

DLL = r"C:\Users\Admin\Documents\BTROM\mtkclient\mtkclient\Windows\libusb-1.0.dll"


def try_backend(use_usbdk):
    print(f"\n=== libusb1 backend, USE_USBDK={use_usbdk}")
    be = usb.backend.libusb1.get_backend(find_library=lambda x: DLL)
    if be is None:
        print("backend load failed")
        return
    try:
        v = be.lib.libusb_get_version
        print("libusb loaded")
    except Exception as e:
        print("ver err", e)
    if use_usbdk:
        be.lib.libusb_set_option.argtypes = [c_void_p, c_int]
        r = be.lib.libusb_set_option(be.ctx, 1)
        print("set_option(USE_USBDK) ->", r)
    try:
        devs = list(usb.core.find(find_all=True, backend=be))
    except Exception as e:
        print("enumeration error:", repr(e))
        return
    print(f"{len(devs)} devices visible")
    for d in devs:
        tag = "  <-- MTK" if d.idVendor == 0x0E8D else ""
        print(f"  {d.idVendor:04x}:{d.idProduct:04x} class={d.bDeviceClass:#x}{tag}")
        if d.idVendor == 0x0E8D:
            try:
                print(d)
            except Exception as e:
                print("   descriptor read error:", repr(e))


for flag in (False, True):
    try:
        try_backend(flag)
    except Exception as e:
        print("error:", repr(e))
