"""Probe 07 - full unauthenticated BROM identity pass in ONE session.

Fixes the framing problem of p03/p06: responses are read by exact byte count
through brom_usb.Port, so an echo and its payload can no longer be confused.
All commands are read-only. Order is safest-first; 0xDF goes last because in
p03 the BROM stopped accepting writes after it.
"""
import json
import struct
import sys
import time

from brom_usb import Log, Port, hx, open_session, release

log = Log("p07_identity")
res = {}


def text(b):
    return "".join(chr(x) if 32 <= x < 127 else ("\n" if x in (10, 13) else ".") for x in b)


def connect():
    for attempt in range(1, 400):
        p = open_session(log=log, timeout=600)
        if p is not None:
            log(f"session up (attempt {attempt})")
            return p
        time.sleep(1.0)
    return None


p = connect()
if p is None:
    log("no BROM session")
    sys.exit(1)

try:
    # ---- GET_VERSION: BROM answers with its version byte, not an echo
    p.write(0xFF)
    v = p.read(1)
    res["brom_version"] = v.hex()
    log(f"GET_VERSION(0xFF) -> {v.hex()}  (0xFF echo would mean preloader)")

    # ---- GET_BL_VER: in BROM this is a plain echo
    p.write(0xFE)
    v = p.read(1)
    res["bl_ver"] = v.hex()
    log(f"GET_BL_VER(0xFE) -> {v.hex()}  (0xFE = BROM, anything else = preloader version)")

    # ---- GET_HW_CODE
    if p.echo(0xFD):
        d = p.read(4)
        log(f"GET_HW_CODE raw {d.hex()}")
        if len(d) == 4:
            hw, st = struct.unpack(">HH", d)
            res["hw_code"] = hex(hw)
            log(f"  hw_code={hw:#06x} status={st:#06x}")

    # ---- GET_HW_SW_VER
    if p.echo(0xFC):
        d = p.read(8)
        log(f"GET_HW_SW_VER raw {d.hex()}")
        if len(d) == 8:
            sub, hwv, swv, st = struct.unpack(">HHHH", d)
            res.update(hw_subcode=hex(sub), hw_ver=hex(hwv), sw_ver=hex(swv))
            log(f"  hw_subcode={sub:#06x} hw_ver={hwv:#06x} sw_ver={swv:#06x} status={st:#06x}")

    # ---- GET_TARGET_CONFIG
    if p.echo(0xD8):
        d = p.read(6)
        log(f"GET_TARGET_CONFIG raw {d.hex()}")
        if len(d) == 6:
            cfg, st = struct.unpack(">IH", d)
            res["target_config"] = hex(cfg)
            names = ["SBC", "SLA", "DAA", "EPP", "ROOT_CERT_REQUIRED", "MEM_READ_AUTH",
                     "MEM_WRITE_AUTH", "CMD_C8_BLOCKED"]
            flags = {n: bool(cfg >> i & 1) for i, n in enumerate(names)}
            res["target_flags"] = flags
            log(f"  target_config={cfg:#x} status={st:#06x}")
            for n, f in flags.items():
                log(f"    {n:<20}{f}")

    # ---- GET_ME_ID / GET_SOC_ID (length-prefixed, status trailer)
    for cmd, name in ((0xE1, "me_id"), (0xE7, "soc_id")):
        if not p.echo(cmd):
            log(f"{name}: no echo, leftover {p.drain().hex()}")
            continue
        ln = p.read(4)
        n = int.from_bytes(ln, "big") if len(ln) == 4 else -1
        log(f"{name} length field {ln.hex()} -> {n}")
        if 0 < n <= 0x400:
            body = p.read(n, timeout=3000)
            st = p.read(2)
            res[name] = body.hex()
            log(f"  {name} = {body.hex()} status={st.hex()}")
            with open(f"{name}.bin", "wb") as f:
                f.write(body)
        else:
            log(f"  {name}: trailing {p.read(2).hex()}")

    # ---- GET_PL_CAP: p03 showed echo only in BROM; confirm
    p.write(0xFB)
    d = p.read(9, timeout=800)
    res["pl_cap_raw"] = d.hex()
    log(f"GET_PL_CAP(0xFB) raw (echo+payload) {d.hex()}")

    # ---- BROM_DEBUGLOG 0xDD: echo, u32 length, text
    if p.echo(0xDD):
        ln = p.read(4)
        n = int.from_bytes(ln, "big") if len(ln) == 4 else -1
        log(f"BROM_DEBUGLOG length field {ln.hex()} -> {n}")
        if 0 < n <= 0x10000:
            body = p.read(n, timeout=4000)
            res["brom_log_dd"] = body.hex()
            with open("brom_log_dd.bin", "wb") as f:
                f.write(body)
            log(f"  {len(body)} bytes:\n{text(body)}")
        extra = p.drain(200)
        if extra:
            log(f"  after-log bytes: {extra.hex()}")

    # ---- READ32 0xD1 at the chip-id register: is plain memory read gated?
    if p.echo(0xD1):
        a = p.echo(struct.pack(">I", 0x08000000))
        c = p.echo(struct.pack(">I", 1))
        st = p.read(2)
        log(f"READ32 0x08000000 addr_echo={a} count_echo={c} status={st.hex()}")
        res["read32_status"] = st.hex()
        if st == b"\x00\x00":
            d = p.read(4)
            st2 = p.read(2)
            res["read32_data"] = d.hex()
            log(f"  data={d.hex()} status2={st2.hex()}")
        else:
            log(f"  leftover {p.drain(200).hex()}")

    # ---- liveness check before the risky one
    alive = p.echo(0xFD) and len(p.read(4)) == 4
    log(f"still in sync after READ32: {alive}")

    # ---- GET_BROM_LOG_NEW 0xDF (last: p03 lost the pipe after it)
    if alive and p.echo(0xDF):
        ln = p.read(4)
        n = int.from_bytes(ln, "big") if len(ln) == 4 else -1
        log(f"GET_BROM_LOG_NEW length field {ln.hex()} -> {n}")
        body = b""
        if 0 < n <= 0x100000:
            body = p.read(n, timeout=6000)
            with open("brom_log_df.bin", "wb") as f:
                f.write(body)
            log(f"  {len(body)} bytes:\n{text(body)[:4000]}")
        tail = p.drain(500)
        log(f"  trailer {tail.hex()}")
        res["brom_log_df_len"] = n
        try:
            ok = p.echo(0xFD) and len(p.read(4)) == 4
        except Exception as e:
            ok = repr(e)
        log(f"  pipe alive after 0xDF: {ok}")
        res["alive_after_df"] = str(ok)
except Exception as e:
    log("aborted:", repr(e))
finally:
    with open("p07_result.json", "w") as f:
        json.dump(res, f, indent=2)
    release(p.dev)
    log("result: p07_result.json   log:", log.path)
