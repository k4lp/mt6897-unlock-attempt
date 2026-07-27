"""Bridge to SLA_Challenge*.dll from the Mediatek V6 pack.

Exports observed:
  SLA_Challenge / SLA_Challenge_END
  DA_SLA_Challenge / DA_SLA_Challenge_END / SLA_Feature_Config
  SLA_Challenge1 extras: _SLA_ChallengeEx@24, _can_flash@4, _get_user_info@8
"""

from __future__ import annotations

import ctypes
import logging
from pathlib import Path
from typing import List, Optional, Tuple

log = logging.getLogger("sla_bridge")


def _pe_machine(path: Path) -> int:
    data = path.read_bytes()[:0x400]
    if data[:2] != b"MZ":
        return 0
    import struct

    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    if e_lfanew + 6 > len(data):
        data = path.read_bytes()[: e_lfanew + 0x100]
    return struct.unpack_from("<H", data, e_lfanew + 4)[0]


class SlaChallengeBridge:
    def __init__(self, dll_path: str | Path):
        self.path = Path(dll_path)
        if not self.path.exists():
            raise FileNotFoundError(self.path)
        mach = _pe_machine(self.path)
        # 0x14c = i386, 0x8664 = x64
        import sys

        py_bits = 64 if sys.maxsize > 2**32 else 32
        if mach == 0x14C and py_bits == 64:
            raise OSError(
                f"{self.path.name} is a 32-bit DLL but this Python is 64-bit. "
                "Install 32-bit Python and re-run, e.g. "
                r'"C:\Path\to\Python32\python.exe" cli_sla_challenge.py ...'
            )
        if mach == 0x8664 and py_bits == 32:
            raise OSError(f"{self.path.name} is 64-bit but Python is 32-bit")
        self.dll = ctypes.WinDLL(str(self.path))
        self.exports = self._list_known()

    def _list_known(self) -> List[str]:
        names = []
        for n in (
            "SLA_Challenge",
            "SLA_Challenge_END",
            "DA_SLA_Challenge",
            "DA_SLA_Challenge_END",
            "SLA_Feature_Config",
            "_SLA_ChallengeEx@24",
            "_SLA_Challenge_End@8",
            "_can_flash@4",
            "_get_user_info@8",
            "_free_user_info@8",
        ):
            if hasattr(self.dll, n):
                names.append(n)
        return names

    def can_flash(self) -> Optional[int]:
        if not hasattr(self.dll, "_can_flash@4"):
            return None
        fn = getattr(self.dll, "_can_flash@4")
        fn.argtypes = [ctypes.c_void_p]
        fn.restype = ctypes.c_int
        try:
            return int(fn(None))
        except Exception as e:
            log.warning("can_flash failed: %s", e)
            return None

    def challenge(self, data: bytes, *, prefer_da: bool = True) -> Tuple[str, bytes]:
        """Try multiple calling conventions; return (export_name, response)."""
        errors = []
        order = []
        if prefer_da:
            order += ["DA_SLA_Challenge", "SLA_Challenge", "_SLA_ChallengeEx@24"]
        else:
            order += ["SLA_Challenge", "DA_SLA_Challenge", "_SLA_ChallengeEx@24"]

        for name in order:
            if name not in self.exports and not hasattr(self.dll, name):
                continue
            try:
                resp = self._call(name, data)
                if resp:
                    return name, resp
            except Exception as e:
                errors.append(f"{name}: {e}")

        raise RuntimeError("SLA challenge failed: " + " | ".join(errors) if errors else "no exports")

    def _call(self, name: str, data: bytes) -> bytes:
        inbuf = (ctypes.c_ubyte * len(data)).from_buffer_copy(data)

        # Style A: int f(in*, inlen, out*, outlen*)
        outbuf = (ctypes.c_ubyte * 0x400)()
        outlen = ctypes.c_uint(0x400)
        fn = getattr(self.dll, name)
        try:
            fn.argtypes = [
                ctypes.POINTER(ctypes.c_ubyte),
                ctypes.c_uint,
                ctypes.POINTER(ctypes.c_ubyte),
                ctypes.POINTER(ctypes.c_uint),
            ]
            fn.restype = ctypes.c_int
            rc = fn(inbuf, len(data), outbuf, ctypes.byref(outlen))
            if outlen.value and outlen.value <= 0x400:
                resp = bytes(outbuf[: outlen.value])
                if any(resp):
                    log.info("%s styleA rc=%s len=%s", name, rc, outlen.value)
                    return resp
        except Exception as e:
            log.debug("styleA %s: %s", name, e)

        # Style B: int f(h, u, in*, inlen, out**, outlen*)  [SPFT plugin style]
        try:
            out_ptr = ctypes.POINTER(ctypes.c_ubyte)()
            outlen2 = ctypes.c_uint(0)
            fn.argtypes = [
                ctypes.c_void_p,
                ctypes.c_void_p,
                ctypes.POINTER(ctypes.c_ubyte),
                ctypes.c_uint,
                ctypes.POINTER(ctypes.POINTER(ctypes.c_ubyte)),
                ctypes.POINTER(ctypes.c_uint),
            ]
            fn.restype = ctypes.c_int
            rc = fn(None, None, inbuf, len(data), ctypes.byref(out_ptr), ctypes.byref(outlen2))
            if out_ptr and 0 < outlen2.value < 0x2000:
                resp = ctypes.string_at(out_ptr, outlen2.value)
                if resp:
                    log.info("%s styleB rc=%s len=%s", name, rc, outlen2.value)
                    return resp
        except Exception as e:
            log.debug("styleB %s: %s", name, e)

        # Style C: stdcall Ex@24
        if name.endswith("@24") or name == "_SLA_ChallengeEx@24":
            try:
                outbuf = (ctypes.c_ubyte * 0x400)()
                outlen = ctypes.c_uint(0)
                # void* a, void* b, uchar* in, uint inlen, uchar* out, uint* outlen  (24 bytes of args on x86)
                fn.argtypes = [
                    ctypes.c_void_p,
                    ctypes.c_void_p,
                    ctypes.POINTER(ctypes.c_ubyte),
                    ctypes.c_uint,
                    ctypes.POINTER(ctypes.c_ubyte),
                    ctypes.POINTER(ctypes.c_uint),
                ]
                fn.restype = ctypes.c_int
                rc = fn(None, None, inbuf, len(data), outbuf, ctypes.byref(outlen))
                if outlen.value and outlen.value <= 0x400:
                    resp = bytes(outbuf[: outlen.value])
                    if any(resp):
                        log.info("%s styleC rc=%s len=%s", name, rc, outlen.value)
                        return resp
            except Exception as e:
                log.debug("styleC %s: %s", name, e)

        return b""

    def end(self, prefer_da: bool = True) -> None:
        for name in (
            ("DA_SLA_Challenge_END", "SLA_Challenge_END", "_SLA_Challenge_End@8")
            if prefer_da
            else ("SLA_Challenge_END", "DA_SLA_Challenge_END", "_SLA_Challenge_End@8")
        ):
            if hasattr(self.dll, name):
                try:
                    fn = getattr(self.dll, name)
                    fn.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
                    fn.restype = ctypes.c_int
                    fn(None, None)
                except Exception:
                    try:
                        fn = getattr(self.dll, name)
                        fn.argtypes = []
                        fn.restype = ctypes.c_int
                        fn()
                    except Exception:
                        pass
                return
