"""Probe 10 - complete unauthenticated BROM disclosure harvest.

One clean session, read-only. Collects every identifier/config/cert the BROM
will hand out before any SLA, DA or AUTH_FILE step:

  0xFF GET_VERSION      BROM version byte
  0xFE GET_BL_VER       BROM vs preloader marker
  0xFD GET_HW_CODE      hw code + hw ver
  0xFC GET_HW_SW_VER    hw subcode / hw ver / sw ver
  0xFB GET_PL_CAP       preloader capability flags
  0xD8 GET_TARGET_CONFIG  sbc / sla / daa / memread / memwrite / cmdC8
  0xE1 GET_ME_ID        16-byte ME_ID
  0xE7 GET_SOC_ID       32-byte SOC_ID
  0xDD BROM_DEBUGLOG    boot log text
  0xDF GET_BROM_LOG_NEW new boot log text
  0xE8                  undocumented: mtkclient notes it returns the 0x100A00
                        cert content and "checks similar to SLA"
  0xE4 / 0xE5 / 0xE6   undocumented echo/status probes
"""
import json
import struct
import sys
import time

from brom_usb import Log, Port, hx, release

log = Log("p10_harvest")
res = {}


def connect(max_wait=900):
    from brom_usb import handshake, wait_device
    import usb.util
    for attempt in range(1, max_wait):
        time.sleep(20.0)
        dev = wait_device(timeout=10, log=log)
        if dev is None:
            log(f"  device not present (attempt {attempt})")
            continue
        try:
            usb.util.claim_interface(dev, 1)
        except Exception:
            pass
        try:
            dev.ctrl_transfer(0x21, 0x20, 0, 0, bytes([0x00, 0x60, 0x24, 0x00, 0x00, 0x00, 0x08]), timeout=500)
            dev.ctrl_transfer(0x21, 0x22, 0x03, 0, b"", timeout=500)
        except Exception:
            pass
        if handshake(dev, log=log, tries=6):
            log(f"session up (attempt {attempt})")
            return Port(dev, log)
        log(f"  handshake refused (attempt {attempt})")
        release(dev)
    return None


def echo(data):
    if isinstance(data, int):
        data = bytes([data])
    P.write(data)
    back = P.read(len(data))
    if back != data:
        log(f"  echo mismatch sent={data.hex()} got={back.hex()}")
    return back == data


def txt(b):
    return "".join(chr(c) if 32 <= c < 127 else ("\n" if c in (10, 13) else ".") for c in b)


def get_fixed(cmd, n, name):
    """Command that answers with a fixed-size payload."""
    if not echo(cmd):
        log(f"{name}: no echo")
        res[name] = None
        return None
    d = P.read(n, timeout=2500)
    log(f"{name}: {len(d)} bytes: {hx(d, 96)}")
    res[name] = d.hex()
    return d


def get_len_prefixed(cmd, name, maxlen=0x100000):
    """Command that answers with a u32 length + payload."""
    if not echo(cmd):
        log(f"{name}: no echo")
        res[name] = None
        return None
    ln = P.read(4, timeout=2500)
    log(f"{name} length field: {hx(ln, 8)}")
    if len(ln) != 4:
        res[name] = None
        return None
    n = int.from_bytes(ln, "big")
    log(f"{name}: announced length {n}")
    if not (0 < n <= maxlen):
        res[name + "_len"] = n
        return b""
    body = b""
    t0 = time.time()
    while len(body) < n and time.time() - t0 < 6:
        body += P.read(n - len(body), timeout=1000)
    log(f"{name}: {len(body)} bytes: {hx(body, 256)}")
    if body:
        log(f"{name} text:\n{txt(body)[:2000]}")
    res[name] = body.hex()
    res[name + "_len"] = n
    with open(f"{name}.bin", "wb") as f:
        f.write(body)
    return body


P = connect()
if P is None:
    log("no BROM session")
    sys.exit(1)

try:
    log("\n### version / identity")
    get_fixed(0xFF, 1, "brom_version")
    get_fixed(0xFE, 1, "bl_ver")
    get_fixed(0xFD, 4, "hw_code")
    get_fixed(0xFC, 8, "hw_sw_ver")
    get_fixed(0xFB, 9, "pl_cap")
    get_fixed(0xD8, 6, "target_config")

    log("\n### identifiers")
    get_len_prefixed(0xE1, "me_id")
    get_len_prefixed(0xE7, "soc_id")

    log("\n### logs")
    get_len_prefixed(0xDD, "brom_log_dd")
    get_len_prefixed(0xDF, "brom_log_df")

    log("\n### 0xE8 - cert content at 0x100A00")
    for attempt in range(3):
        if not echo(0xE8):
            log(f"0xE8 attempt {attempt}: no echo")
            P.drain(300)
            continue
        head = P.read(16, timeout=2500)
        log(f"0xE8 attempt {attempt} head ({len(head)} bytes): {hx(head, 64)}")
        log(f"0xE8 attempt {attempt} head text: {txt(head)}")
        # try to pull a length-prefixed or fixed blob
        blob = P.read(0x200, timeout=2000)
        log(f"0xE8 attempt {attempt} body ({len(blob)} bytes): {hx(blob, 128)}")
        res["e8_attempt_%d" % attempt] = (head + blob).hex()
        P.drain(300)

    log("\n### undocumented probes 0xE4 / 0xE5 / 0xE6 / 0xE9 / 0xEA")
    for cmd in (0xE4, 0xE5, 0xE6, 0xE9, 0xEA):
        if not echo(cmd):
            log(f"cmd {cmd:#x}: no echo")
            P.drain(300)
            continue
        d = P.read(0x40, timeout=1500)
        log(f"cmd {cmd:#x}: {len(d)} bytes: {hx(d, 64)} text={txt(d)}")
        res["cmd_%02x" % cmd] = d.hex()
        P.drain(300)

    log("\n### liveness")
    alive = echo(0xFD) and len(P.read(4)) == 4
    log(f"pipe alive: {alive}")
    res["alive"] = alive
except Exception as e:
    log("aborted:", repr(e))
finally:
    with open("p10_result.json", "w") as f:
        json.dump(res, f, indent=2)
    release(P.dev)
    log("result: p10_result.json   log:", log.path)
