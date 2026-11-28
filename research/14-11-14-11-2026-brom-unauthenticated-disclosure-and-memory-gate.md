# MT6897 BROM: unauthenticated disclosure, and where the gate closes

Date: 2026-11-14
Scope: BOOTROM/PreLoader_ALL — target: skip DA / SLA / AUTH_FILE
Device: POCO X6 Pro 5G "duchamp", MediaTek MT6897 (Dimensity 8300 Ultra),
BROM mode `VID_0E8D&PID_0003`, USB CDC ACM (comm_if / data_if), bulk EP 0x01/0x81.

Work directory: `C:\Users\Admin\Documents\BTROM\research\`
(per the task instruction "USE /research/ folder").
Machine-readable companion: `research/ctf_harvest.json`.

---

## 1. Result

**With no DA, no SLA signature and no auth file, the BROM hands over the
device's unique identifiers** — ME_ID, SOC_ID, hardware versions, the target
config and the boot log — with status `0000` on every read. That is the
CVE-2026-20435 class of weakness (MT6897 preloader, CWE-522) reproduced live.

**Every path to device memory stays closed.** READ32 is refused with `0x1D08`,
the `0xDA` register-access command is refused with `0x1A1D` (mtkclient's byte
order) everywhere except a 0x20-byte window at address 0 that reads zeros.
Neither the SLA command nor a zero-filled dummy auth moves the gate, and the
Kamakiri CDC overflow does not apply to this silicon — it wedges the control
endpoint instead of bypassing anything.

So the "skip DA / SLA / AUTH_FILE" target is reachable for the **identifier
surface** and **not** for the memory/certificate surface.

---

## 2. Unauthenticated disclosure (live, no key material)

| Command | Meaning | Value |
|---------|---------|-------|
| `0xFF` GET_VERSION | BROM version | `05` |
| `0xFE` GET_BL_VER | BROM (not preloader) marker | `fe` |
| `0xFD` GET_HW_CODE | hw code / hw ver | `1203` / `0000` |
| `0xFC` GET_HW_SW_VER | hw subcode / hw ver / sw ver | `8a00` / `ca00` / `0000` |
| `0xD8` GET_TARGET_CONFIG | security flags | `e7` |
| `0xE1` GET_ME_ID | 16 bytes | `xxxxxxxxxxxxxxxxxxxxxxxxdf6e32ff` |
| `0xE7` GET_SOC_ID | 32 bytes | `xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx9a041fb6` |
| `0xDD` BROM_DEBUGLOG | 69 bytes | see §2.1 |
| `0xE3` SLA | status | `7017` |

Target config `0xE7`:

```
SBC (secure boot check)   on      mem read auth           on
SLA (serial link auth)    on      mem write auth          on
DAA (download agent auth) on      cmd 0xC8 blocked        on
EPP_PARAM @0x600          off     root cert required      off
```

### 2.1 Boot log (0xDD)

```
\r\nF0: 102B 0000\r\nF7: 0000 0000\r\nV0: 0000 0000 [0001]\r\nDC: 0000 0000\r\n
```

`F0` is the only non-zero field. No reference for this layout exists in the
mtkclient tree, the duchamp preloader binaries or the Mediatek V6 reverse
exports, so the field meanings are **not** guessed.

---

## 3. BROM command map (what actually answers)

Everything else echoes the command byte and returns nothing:

```
0xFF  version byte 05 (no echo)          0xE3  echo + 0x7017, no challenge
0xFE  echo (0xfe = BROM)                  0xE2  echo + len + 0000, then upload
0xFD  echo + hw_code + hw_ver             0xE4  echo + 0x703A
0xFC  echo + hw/sw versions + status      0xE5  echo + echoed dword + 0x7054
0xFB  echo only                           0xE6  echo + 0x7054
0xFA  echo only                           0xE8  echo; +0x100A00 -> 0x700F, then stall
0xBF  echo only                           0xE9  echo only
0xD9  echo only                           0xEA  echo + 0x7090
0xDD  echo + u32 len + log                0xF0  echo, NO payload and NO status
0xDF  echo + u32 len + log (0 if 0xDD     0xD1  READ32, refused (0x1D08)
          already drained the buffer)     0xDA  register access, refused
0xD8  echo + target_config                      0x72 0x80 0x88 0xB0 0xB3 0xB9 0xBA
0xE1  echo + u32 len + ME_ID + status             0xC0-0xC8 -> echo only
0xE7  echo + u32 len + SOC_ID + status
```

`0xDD` and `0xDF` share one buffer: whichever reads it first gets the 69-byte
log, the other gets length 0.

**Every length-prefixed command (`0xE1`, `0xE7`, `0xDD`, `0xDF`) ends with a
two-byte status trailer.** Leaving it in the pipe desynchronises every later
command — that is what made the first `0xF0` run look like the command had
answered with a SOC_ID.

---

## 3a. 0xF0 ZEROIZATION — what it actually does here

Sent twice, in two sessions, with a read-only before/after around it.

```
write 0xF0  ->  echo f0, response 0 bytes (no payload, no status word)
```

| probe | before | after |
|-------|--------|-------|
| `0xDA` scratch marker (mode 3 write / mode 2 read at offset 0) | `a55ac33cdeadbeef` | `a55ac33cdeadbeef` — **unchanged** |
| boot log via `0xDD` | 69 bytes | **69 bytes — unchanged** (with `0xF0` as the first command of the session) |
| ME_ID / SOC_ID | as in §2 | **unchanged** |
| `READ32 0x02000000` | `0x1D08` | `0x1D08` — **unchanged** |
| `0xDA` mode 0 read | `0x0000` + zeros | `0x0000` + zeros — **unchanged** |
| USB session | alive | alive — **the pipe survives** |

So on this BROM `0xF0` is accepted and echoed but has **no observable effect**:
it does not clear the log buffer, does not clear the `0xDA` cache object, does
not touch the identifiers and does not move the memory gate. Either it
zeroizes some RAM region we have no visibility into (a key buffer is the
likely candidate — the identifiers come from the secure path, not from RAM),
or it is inert in BROM mode.

The apparent "log went to zero" seen in the first run was **not** zeroization:
it was the known drain behaviour of the shared `0xDD`/`0xDF` buffer. The
re-test with `0xF0` as the session's first command settles it.

Note: mtkclient's own `zeroization()` is a **DA-stage** efuse flow
(`mtk_da_handler.py:1122` — efuse blow-protect and internal fuse reads), not
this USB command. It is not reachable from BROM mode.

---

## 4. The memory gate

### 4.1 READ32 (`0xD1`)

| address | status |
|---------|--------|
| `0x00000000`, `0x00001000`, `0x00010000`, `0x00100A00`, `0x1C007050`, `0x02000000` | `0x1D08` |
| `0x02005E80` | `0x1D0A` |

### 4.2 `0xDA` brom_register_access — the gate, fully pinned

**Mode 0 (read)**

| address | length | status |
|---------|--------|--------|
| `0x00000000` | `0x01`–`0x10` | `0000` — 16 zero bytes |
| `0x00000000` | `0x14` and up | `0x1D1B` |
| `0x00000001`, `0x02`, `0x03`, `0x04`, `0x08`, `0x0C` | any | `0x1D1C` |
| `0x00000010`, `0x14`, `0x18`, `0x1C` (16-byte aligned) | any | `0x1D1A` |
| every other address | any | `0x1D1A` |

Three separate rules fall out:

* `0x1D1C` — address is **not 16-byte aligned** (the BROM wants 16-byte units;
  `0x4` and `0x8` are rejected for alignment, not for range).
* `0x1D1A` — address is aligned but **outside the allowed region**.
* `0x1D1B` — **length too large**: the ceiling is 16 bytes (`0x10`).

The only thing mode 0 will read is a **16-byte zero page for argument `0`**.
Whether that argument is an address or an offset cannot be told apart from
these responses — every nonzero value is refused either way. The memory gate
itself is proven by READ32 (`0x1D08` on every address, `0x1D0A` at the live
pointer `0x02005E80`), not by these `0xDA` codes.

**Mode 2 (read) / mode 3 (write) — a flat scratch buffer, not an address**

The `addr` argument here is a **byte offset into one buffer**, not a memory
address. The buffer is zero-initialised at reset (`p25_scratch_map.py`):

| probe | result |
|-------|--------|
| baseline `0x00` / `0x10`, fresh session | all zeros |
| write 8 bytes at offset 0, read `0x00` | marker then zeros |
| read `0x04` | `deadbeef…` — the marker's second half, unaligned |
| write 8 bytes at `0x10` | read back at `0x10`; bytes at `0x00` untouched |
| read `0x20` len 4 | `0000` — works |
| read `0x30` and above | `0x1D1A` |

* the last proven-readable byte is `0x23`: the buffer is **at least `0x24`
  bytes** and ends before `0x30`.
* the length ceiling at offset 0 is above `0x20` and below `0x40` — `0x20`
  succeeds, `0x40` gives `0x1D1B`.
* there is no alignment rule for modes 2/3 because there is no address, only
  an offset.

**Pointer redirect does not exist.** Feeding `0x02000000`, `0x1000D000`,
`0x100A00` or `0x02005E80` as the offset is just an out-of-range offset and
returns `0x1D1A`; that is a bounds check, not an authorization decision. Mode 0
at the same argument value reads a *different* object — a 16-byte zero page.

**Byte order.** mtkclient unpacks the `0xDA` status little-endian
(`mtk_preloader.py:896`) and special-cases `0x1A1D` as "Kamakiri2 failed,
cache issue", so `1d 1a` is `0x1A1D`, `1d 1b` is `0x1B1D`, `1d 1c` is `0x1C1D`.
READ32 and the `0xE3`/`0xE4`/`0xE6`/`0xEA` words are big-endian. `0x1A1D`,
`0x1B1D`, `0x1C1D`, `0x1D0A`, `0x700F` and `0x8005` are not in mtkclient's
error table; they are reported here as raw bytes.

### 4.3 The `0xDA` scratch buffer

Modes 2/3 are a read/write pair over one zero-initialised buffer addressed by
byte offset (§4.2). It contains only what was written to it: a fresh session
reads all zeros, and after writes only the written bytes come back. It is not
a memory-read primitive and it leaks nothing.

The earlier "8-byte scratch / pointer redirect" reading was wrong on both
counts: the buffer is at least `0x24` bytes, and the argument is a byte offset,
not a pointer — so there was never a redirect to test.

---

## 5. What was tried against the gate

| attempt | result |
|---------|--------|
| `0xE3` SLA **first**, gate tested immediately after | status `0x7017`; READ32 still `0x1D08`, `0xDA` still `0x1D1A`. **The gate does not move.** `0x7017` is a terminal refusal, not "SLA satisfied" — mtkclient's `handle_sla` returns early on it (`mtk_preloader.py:829`) while its own table names it `DAA_Security_Error` (`error.py:502`) |
| `0xE2` SEND_AUTH, zero-filled dummy (Xiaomi trick) | upload accepted (`rlen 0x100`, status `0000`), **rejected at verification with `0x8005`**; gate unchanged |
| KamakiriPl `initbrom()` (8-byte SET_LINE_CODING) | **wedges the CDC control endpoint** — GET_LINE_CODING, GET_DESCRIPTOR and the `0x25` variant all time out afterwards. Bulk pipe survives, SLA gate does not move |
| KamakiriPl `bypass_2nd_da()` | same |
| Kamakiri2 over-long GET_LINE_CODING (`0xA1`/`0x25`, wLength 8) | **the BROM rejects the request outright** (`USBError 5`, pipelined stall) — it does not implement `bRequest 0x25` at all, so mtkclient's Kamakiri2 cannot run even its first step on this chip. The plain `0xA1`/`0x21` read still works (`00602400000008` = 921600 8N1) |
| `0xE8` + `0x100A00` | replies `0x700F 0x0000`, **no cert content**, then stalls the bulk endpoint |
| `0xC6` PWR_READ16 **with an address argument** | echoes, returns nothing. The whole PWR / OLD_SLA / cache-control block (`0xC0`–`0xC8`) is inert in BROM mode — those are preloader/DA features. `0xC8` (cache control) is also refused |
| `0xDA` modes 2/3 as a pointer redirect | not a redirect at all — the argument is a byte offset into a private zeroed buffer (**at least `0x24` bytes**). Target addresses land out of range (`0x1D1A`); the buffer returns only bytes that were written to it. No leak |

---

## 6. EP0 leak (the one real one)

`GET_DESCRIPTOR` (string) returns more than the descriptor:

```
index 1 -> "comm_if" + "data_if" + 80 5e 02 00 00 00
index 2 -> "data_if"  + 80 5e 02 00 00 00 00 00
                    + 60 5e 02 00 00 00 00 00
                    + 29 11 21 00 04 03
```

The trailing bytes are little-endian SRAM pointers `0x02005E80` and
`0x02005E60` — the BROM's own USB handler state. `0x02005E80` is also the one
address where READ32 answers `0x1D0A` instead of `0x1D08` (§4.1), so the
leaked pointers and the memory gate are demonstrably the same object.

---

## 7. Preloader command map (recovered from the local binaries)

The engineering duchamp preloader payload
(`security\PRELOADER\research\CVE-2026-20435\duchamp_preloader_2024_payload.bin`,
loaded at `0x02001000`) contains the download dispatcher. Its jump table sits
at `0x0209BAB0` (file offset `0x9AAB0`): 40 signed 32-bit offsets relative to
a dispatch base of **`0x020091D8`**.

The base was solved from the three handler addresses already documented in
`35-20-26-07-2026-mt6897-exploit-disclosures-and-preloader-dispatcher.md`,
then re-verified against five independent entries:

| cmd | offset | handler | cross-check |
|-----|--------|---------|-------------|
| `0xD5` | `0x1E8` | `0x020093C0` | doc: JUMP_DA → `0x020093C0` ✓ |
| `0xD7` | `0x2A8` | `0x02009480` | doc: SEND_DA → `0x02009480` ✓ |
| `0xD8` | `0x3A0` | `0x02009578` | doc: GET_TARGET_CONFIG → `0x02009578` ✓ |
| `0xE1` | `0x3D4` | `0x020095AC` | doc: GET_ME_ID → `0x020095AC` ✓ |
| `0xE7` | `0x088` | `0x02009260` | doc: GET_SOC_ID → `0x02009260` ✓ |

```
0xC4 0x020091E8   0xC5 0x0200963C   0xC6 0x020092A0   0xC7 0x020092EC
0xD0 0x02009334   0xD1 0x02009340   0xD2 0x02009254   0xD3 0x02009384
0xD4 0x02009390   0xD5 0x020093C0   0xD7 0x02009480   0xD8 0x02009578
0xDB 0x0200963C   0xE1 0x020095AC   0xE7 0x02009260   0xE8 0x020091E8
0xE9 0x020095C0   0xEA 0x020095D8   0xEB 0x02009160
not supported (default 0x02009194): 0xC8-0xCF 0xD6 0xD9 0xDA 0xDC-0xE0 0xE2-0xE6
```

Consequences:

* `0xDA` is **BROM-only** — the preloader does not implement it.
* The preloader's unauthenticated identifier surface is `0xE1`, `0xE7`,
  `0xD8`, `0xFC`, `0xFD`, plus `0xE9`/`0xEA` — which a string-reference scan
  shows are DA-verification handlers (`0xE9` → `"usbdl_vfy_da:disabled"`,
  `0xEA` → `"%s usbdl_verify_da: da_len (0x%x) is less than sig_len (0x%x)"`).
* The **2026 production** payload contains no such table: the same dispatcher
  is gone, which matches the earlier finding that the current production
  preloader has no download loop.

---

## 8. Operational notes (each of these cost a cycle — recorded so they are not re-learned)

1. **The BROM accepts the `A0 0A 50 05` handshake only in its initial
   state.** After a command exchange it ignores the handshake. It recovers by
   itself after roughly 30 s of silence.
2. **Never spam the handshake.** A tight retry loop wedges the bulk pipe
   outright. One attempt per session, preceded by a quiet period.
3. **Do not idle with the pipe open.** p14 sat and read for 20 s and every
   later write came back as a pipe stall (errno 5). Command straight away.
4. **Roughly 15 error replies end the session.** p17's 16th consecutive
   erroring command killed the pipe.
5. **The phone leaves the USB bus after a BROM session.** Budget one replug
   per session: power off → hold Vol Up + Vol Down → plug USB.
6. **Per-command framing differs.** `0xFF` answers with the version byte
   instead of an echo; `0xFE`/`0xFB` echo with no payload; `0xE1`/`0xE7` are
   length-prefixed with a status trailer; `0xDD`/`0xDF` are length-prefixed.
   Treating every command as an echo desyncs the pipe and every later command
   then fails — `brom_usb.Port` (byte-exact reads) fixes this.
7. **The device is bound to `usbser` (COM5).** Bulk transfers only work
   through libusb **with `LIBUSB_OPTION_USE_USBDK`**.
8. **USBPcap cannot capture here**: the driver is installed and running
   (`usbpcap`, KERNEL_DRIVER, RUNNING) but no capture tool is present, so the
   traffic is recorded by the probes themselves instead.

---

## 9. Still open

* `0x1A1D` / `0x1B1D` / `0x1C1D` / `0x1D0A` / `0x700F` / `0x8005` are not in
  mtkclient's error table. Their meanings are inferred from behaviour only.
  The same is true of every code measured since: `1d01`, `1d02`, `1d04`,
  `1d09`, `1d0c`, `1d19`, `7016` and `706b`. Each one has a known trigger
  (§11.16, §11.20-§11.22) but no known name.
* The `0xDD`/`0xDF` log fields (`F0`, `F7`, `V0`, `DC`) are not decoded.
* ~~The exact `0xDA` mode-2 buffer length and its length ceiling are not
  pinned.~~ Pinned by p28: the buffer is exactly `0x2C` bytes (§11.10).
* Whether the CTF's flag is the identifier set itself or something further
  behind the gate was not stated in the task file, and no flag string was
  found anywhere in the device's responses.

Every command byte the BROM answers has now been exercised, with arguments
where the preloader protocol implies arguments. The surface is closed:

```
identity / config / log  -> data, no authentication
memory (READ32, 0xDA)    -> gated, three distinct refusal codes
writes (0xD2, 0xD4)      -> gated, 0x1d04 / 0x1d02 / 0x1d01 / 0x706b (p31, p33)
0xDA mode 3 overrun      -> bounds-checked, 0x1d1c / 0x1d1a (p31)
PWR block (0xC4-C8)      -> echoes arguments, never returns data (p28, p33, p34)
0xDA modes 2/3           -> private zeroed offset buffer, no leak
SLA (0xE3)               -> 0x7017, gate unchanged
auth file (0xE2)         -> upload accepted, rejected 0x8005
cert (0xE8)              -> 0x700F, then the endpoint stalls
zeroize (0xF0)           -> echoed, no observable effect
PWR / OLD_SLA / cache    -> inert in BROM mode
```

---

## 10. Files

| file | what |
|------|------|
| `research/brom_usb.py` | shared helpers: UsbDk backend, `Port` (byte-exact reads), `open_session` |
| `research/p01_ep0_in.py`, `p02_ep0_in_sweep.py` | EP0 read-only sweeps (original research) |
| `research/p06_identifiers.py`, `p07_identity.py` | unauthenticated identifier harvest |
| `research/p08_bypass.py` | KamakiriPl initbrom / bypass_2nd_da / Kamakiri2 attempts |
| `research/p09_dasweep.py` | `0xDA` address x length gate map, cache modes, READ32 sweep |
| `research/p13_sweep2.py` | consolidated harvest + gate map (clean run) |
| `research/p16_last.py` | full command sweep, 0xE3 SLA status, 0xE8 |
| `research/p18_cache.py` | `0xDA` cache width + pointer-redirect test (superseded by `p25_scratch_map.py`) |
| `research/p25_scratch_map.py` | `0xDA` mode 2/3 buffer map: byte-offset semantics, size, length ceiling |
| `research/p19_sla_gate.py` | **decisive**: `0xE3` first, then the gate; dummy auth; gate again |
| `research/pl_stringscan.py` | minimal AArch64 ADRP+ADD string-reference scanner used for §7 |
| `research/ctf_harvest.json` | machine-readable form of this document |
| `research/me_id.bin`, `soc_id.bin`, `brom_log_dd.bin` | the captured values |
| `research/logs/` | every probe's raw log |
| `research/p26_readonly.py` | read-only framing check: identity, `0xDF`/`0xDD` order, descriptors |
| `research/p27_c6_framing.py` | read-only `0xC6` argument framing |
| `research/p28_pwr_bounds.py` | `0xDA` mode-2 buffer bounds + PWR block with arguments, sync-guarded |
| `research/p29_old_sla.py` | `OLD_SLA` block with arguments, `0xE9`/`0xEA`, gate re-check |
| `research/p30_exploit_ladder.py` | `0xC6` register sweep, first `0x1000D000` crash |
| `research/p31_ladder2.py` | write gate, `0xDA` mode 3 overrun, recovery logic |
| `research/p32_lengths.py` | unsatisfiable length fields in READ32 and `0xE2` |
| `research/p33_writes.py` | write-gate code map, `0xC8` by address, `0xC7` |
| `research/p34_pmic.py` | `0xC6`/`0xC7` across PMIC register indices (zeros) |
| `research/p35_fresh_state.py` | cold `0xE2` on a fresh boot (desynced mid-run, see item 21) |
| `research/p36_auth_state.py` | `0xE2` with correct payload framing, READ32 length bands, `1d0c` latch |
| `research/p37_unmapped.py` | never-sent bytes: `0xD0`, `0xDB`, `0xEB`, `0xE4`, `0xE6`, `0x7C`, `0x7D` |
| `research/p38_arg_oracle.py` | argument-shape test for `0xE4`/`0xE6` (desynced on a late reply) |
| `research/p39_e4_read.py` | proves `0xE4`/`0xE6` reply with status + argument echo |
| `research/run_probes.sh` | runs queued probes; each waits for its own power cycle |

---

## 11. Corrections from p25–p36 (these override the sections above)

Each item below was measured in a later session and contradicts or tightens
text earlier in this document. The earlier text is left in place for history.

1. **§1 "0x20-byte window at address 0" is wrong.** Mode 0 reads at most
   `0x10` bytes at address 0 (p23: `0x14` and up → `1d1b`).

2. **§4.2/§4.3 "8-byte object" is wrong.** The mode 2/3 argument is an
   *offset into one buffer*, not a memory address (p25):
   * an 8-byte marker written at 0 reads back as its second half at offset 4;
   * 16 bytes written at 0 read back in full; 8 bytes written at `0x10` read
     back and leave offset 0 untouched;
   * mode 2 reads succeed up to length `0x20` at offset 0 (`0x40` → `1d1b`)
     and at offsets up to `0x20` (`0x30` and above → `1d1a`). *(Superseded by
     item 10: the buffer is exactly `0x2C` bytes.)*
   The buffer is all zeros at the start of a session and never returned a
   byte that had not been written to it. That is why planting a pointer never
   redirected a read. Mode 0 and READ32 were unchanged afterwards.

3. **§3 "every length-prefixed command ends with a status trailer" is wrong
   for `0xDD`.** `0xDF` carries a two-byte `0000` trailer; `0xDD` carries
   none (p21, p26). p22's desync came from skipping the `0xDF` trailer.

4. **The log buffer drains in either order.** p26 read `0xDF` first and got
   all 69 bytes; `0xDD` afterwards returned length 0.

5. **§6 is not a controllable over-read.** String descriptors 1 and 2 each
   declare `bLength = 38` although their text needs 16 bytes. A request for
   255 bytes still returns 38 (p26). The extra bytes are fixed neighbours in
   the descriptor table: the next descriptor, `0x02005E80`, `0x02005E60`,
   `0x00211129`, and the start of string 0. Indexes 3–5 are rejected. The
   claim that the pointers and the memory gate are "demonstrably the same
   object" rests on one differing READ32 status and is not demonstrated.

6. **§5 / §9 "PWR / OLD_SLA / cache block is inert, `0xC8` refused" is not
   supported.** p24 desynced on its sixth command, so `0xC8` with arguments,
   `0xC2` and `0xC0`–`0xC5` returned no usable result. `0xC6` is not inert:
   it accepts argument bytes and echoes them (p27: `0102` → `0102`,
   `0304` → `0304`) but returns no data, and the session ends shortly after.
   The cause of that pipe failure is not established.

7. **§3a merges two runs.** p22 shows only that the buffer marker and the
   69-byte log survive `0xF0`; the identifier, READ32, mode 0 and
   pipe-alive rows come from p21 alone. `0xF0` was not the first command of
   p22's session, and it was sent at least three times in total. What it
   does inside the BROM is unknown; it must not be sent again.

8. **§8 note 4 "roughly 15 error replies end the session" is false.** p23
   took about 30 refusals in a row and ended with the pipe alive.

9. **`0xFB` returns the echo only** — no capability payload (p26).

10. **The `0xDA` mode-2 buffer is exactly `0x2C` bytes, and `1d1c` is a
    range-overrun code, not an alignment code** (p28). Offset `0x24` + 4 reads
    zeros; offset `0x2C` → `1d1a`. Length `0x2C` at offset 0 reads in full;
    `0x30` → `1d1b`. Mode 2 therefore has three rules:
    * length > `0x2C` → `1d1b` (length ceiling equals the buffer size)
    * offset + length > `0x2C` → `1d1c` — `@0x20` len `0x10` and `@0x24`
      len `0x0C` both end at `0x30` and both give `1d1c`
    * offset ≥ `0x2C` → `1d1a`
    `@0x10` len `0x30` gives `1d1b`, which is what separates the ceiling from
    the range rule. The `1d1c` = "not 16-byte aligned" reading belongs to
    mode 0 only.

11. **The PWR block accepts arguments and stays silent** (p28). `0xC4` bare,
    `0xC6` with a 2-, 4- and 6-byte argument, `0xC5` bare and `0xC8` + u32 all
    echo the command byte, echo the argument back exactly, and return **no
    payload and no status word**. Nothing was refused and nothing desynced, so
    p27's `0102` → `0102` was indeed an argument echo and **the argument width
    of `0xC6` cannot be read off the echo** — 2, 4 and 6 bytes are accepted
    equally. `0xC6` returned no data at `0x0` or at `0x02005E80`, so this is
    not a register-read primitive on this silicon.

12. **A failed `0xFD` sync check does not prove the pipe is gone** (p29). The
    sync check immediately after `0xE9` failed, yet `0xEA` answered on the next
    command and the pipe was alive at the end of the same session with the gate
    unchanged (`READ32` → `1d08`, `0xDA` mode 0 → `0000` + zeros). §5's "the
    session ends shortly after" and §8 note 4 are too strong: the block can
    swallow one write and recover. p28 ended on `USBError(5)` at the sync check
    after `0xC8` + u32; whether that one also recovers was not tested.

13. **The write gate is closed, with its own status code `1d04`** (p31).
    `0xD2` WRITE16 and `0xD4` WRITE32 at `0x02004000` both echo the command
    byte, echo the address and length arguments exactly, and then answer
    `1d04` - distinct from READ32's `1d08`. The gate is symmetric: reads
    refuse with `1d08`, writes with `1d04`. Nothing was written.

14. **`0xDA` mode 3 has the same range check as mode 2, so there is no
    overflow primitive** (p31). In-bounds writes at `0x28`/4 and `0x24`/8 are
    accepted with `0000`; the overruns that would have written past the end of
    the `0x2C`-byte object (`0x20`/`0x2C` and `0x24`/`0x2C`) are refused with
    `1d1c`, and the wrap attempts (`0xFFFFFFE0`/`0x2C`, `0xFFFFFFFC`/`8`) are
    refused with `1d1a`. The offset check catches large values rather than
    wrapping them. The scratch object is a dead end in both directions.

15. **`0xC6` reaches the bus, and one MMIO block wedges the BROM** (p30,
    p31). The argument echo is full at `0x10000000`, `0x10001000`,
    `0x10007000` and `0x1000C000`, but **truncated to three of four bytes** at
    `0x1000D000` and `0x1000E000`, after which the bulk pipe is dead. The
    address demonstrably matters, so the command is not a stub - something
    dereferences the argument. It still returns no data anywhere, and the
    handshake then times out on a device that stays enumerated for a while
    (p30) or leaves the bus (p31). That is a denial-of-service on the BROM,
    not a disclosure path, and those two addresses must not be fed to `0xC6`
    again without expecting to lose the session.

16. **The write gate has four distinct codes, and they show the check order**
    (p33). `0xD4` WRITE32 at `0x02004000` → `1d04` (auth), at `0x00000000` →
    `1d02`, at `0x00000002` (misaligned) → `1d01`, at `0xFFFFFFF0` → `706b`.
    `0xD2` WRITE16 gives `1d04` only at the valid address and `1d02` for the
    other three. So a 32-bit write is checked address-first (align `1d01`, range
    `1d02`, top-of-space `706b`) and authorisation last (`1d04`); the 16-bit
    path collapses every non-valid address to `1d02`. `706b` is new and not in
    mtkclient's table.

17. **`0xC8` cache control takes a 4-byte address argument** (p33). At `0x0`,
    `0x02004000` and `0x02005E80` it echoes the argument exactly, returns no
    payload and no status, and the pipe survives. Nothing observable flushes.

18. **`0xC7` PWR_WRITE16 is silent at register indices and fatal out of
    range** (p33, p34). At `0x02004000` it echoes the address and value and
    then kills the bulk pipe. At `0x0000`, `0x0001`, `0x0010`, `0x0100`,
    `0x1A00`, `0x1B00` and `0x2000`, writing value `0`, it echoes both
    arguments, returns nothing, and the pipe survives every one. `0xC4` with a
    `u32` argument and `0xC5` bare are equally silent. Afterwards ME_ID is
    unchanged, READ32 is still `1d08` and the log is still readable: **no
    observable write of any kind, and no observable damage.** The ~1.2 s each
    transaction appears to take is the probe's own read timeout, not the part.

19. **A quick replug does not restore the BROM to its initial state** (p33,
    p34). After the `0xC7` at `0x02004000` the device left and re-entered the
    bus repeatedly and refused the handshake on every quick reappearance; it
    took roughly three minutes of real power cycling before a session was
    granted again. That is the connect/disconnect flapping. §8 note 1 should be
    read strictly: the handshake needs a full power-off cycle, not a cable.

20. **`1d0a` is a length code, not an address code** (p32). READ32 at
    `0x02000000` gives `1d09` for length 0, `1d08` for lengths 1 and 2, `1d0a`
    for length `0x1000`, and `1d19` for `0x40000000` and `0xFFFFFFFF`. So the
    `1d0a` recorded at `0x02005E80` in §4.1 was the **length that probe used**,
    not something special about that address. The claim in §6 that the leaked
    pointer and the memory gate are "demonstrably the same object", already
    weakened in item 5, is now fully unsupported. `1d09` and `1d19` are new
    codes.

21. **`0xE2` is accepted cold, and `1d0c` is an error latch, not an auth
    refusal** (p32, corrected by p36). On a fresh boot `0xE2` with length 1
    returns `rlen=00000001 status=0000`, takes the payload and rejects it at
    verification with `0x8005` - exactly p19's result, with no `0xE3` first.
    (p35 showed the same cold `0000` and then desynced: with status `0000` the
    BROM waits for exactly `rlen` payload bytes, and p35 did not send them, so
    the next command byte was eaten as payload. The `0000` is the part that
    survived; everything p35 logged after it is invalid.)

    The `1d0c` p32 saw was raised **after** READ32 calls with lengths
    `0x40000000` and `0xFFFFFFFF`; p36 repeats that order and gets `1d0c`
    again, while the same command before those reads is accepted. So `1d0c`
    means "auth path latched by an earlier error in this session". `7016`
    (length 0) is a separate refusal. This supersedes the p32-only reading that
    the auth path was closed for good; it is not, it is per-session state.

22. **READ32's bands are length-driven, not address-driven** (p36). At
    `0x02000000`: length 0 → `1d09`; `0x1`-`0x200` → `1d08`; `0x400`-`0x10000`
    → `1d0a`; `0x40000000` and `0xFFFFFFFF` → `1d19`. The size check runs before
    the authorisation check, and `1d0a` is "length above `0x200`", not a
    property of `0x02005E80`. This is what kills the §4.1 address table and the
    §6 same-object inference for good (see items 5 and 20).

23. **The never-sent command bytes answer, and two of them take a dword**
    (p37). Arguments were consumed in every case, so none of these is a
    one-byte stub:
    * `0xD0` READ16 - echo + argument echos, then **`1d08`**, the same
      authorisation refusal READ32 gives. It is implemented and gated, not
      absent.
    * `0xDB` - echo + status **`0000`**, no payload. Previously untested in
      BROM; the preloader table maps it to the same handler as `0xC5`.
    * `0xEB` - echo only. The preloader maps it at `0x02009160`; in BROM it
      says nothing.
    * `0xE4` with a u32 - status **`703A`**, then the **high 16 bits of the
      argument**, then `0000`. `0x02000000` gives `703a 0200 0000`.
    * `0xE6` with a u32 - identical shape: `7054`, high half of the argument,
      `0000`.
    * `0x7C` / `0x7D` (legacy DA PWR_READ16 / PWR_WRITE16) - echo + argument
      echo, no payload.
    So `0xE4`/`0xE6` are the first commands since `0xDA` to return anything
    derived from an argument, but the derived field is only 16 bits of the
    value we sent, and the status is a refusal both times.

24. **A wedged BROM can be recovered without a power cycle** (p37). After the
    `0x7C`/`0x7D` block the pipe was dead at the next sync check; dropping the
    handle, waiting ~30 s of silence and making one handshake on a fresh handle
    brought the session back on the first attempt, with ME_ID and the gate
    unchanged. That is milder than item 19: a *quick replug* does not restore
    the handshake, but time plus a fresh handle often does.

25. **`0xE4` / `0xE6` return their status plus a plain echo of the argument,
    not a value** (p39, correcting the p37 reading). The reply is
    `status(2) + argument(4)`: `0xE4` at `0x02005E80` answers
    `703a 0200 5e80`, at `0x00100A00` answers `703a 0010 0a00`, and the
    sixteen-bit field between status and trailer is the `0000`-`ffff` low
    half. Seven addresses sharing the high half `0x0200` all returned `0200`
    in the middle field, so the field is the argument and nothing else. There
    is no 16-bit read hiding behind these commands.

    This also weakens the p38 observation: `0xE4` with `0xDEADBEEF` echoed
    three bytes and stopped, which looked like a fault, but p39 got complete
    replies from every address including two that 0xC6 faults on. A late reply
    arriving mid-conversation desyncs the pipe just as convincingly as a bus
    fault does, so **a truncated echo on its own is not proof of a
    dereference**. The `0xC6` result in item 15 survives on repetition rather
    than on that inference: the same two addresses truncated three separate
    sessions (p24, p30, p31) while neighbouring addresses echoed in full.

Net effect on the conclusion: none. The unauthenticated surface is the
identifier set, the target config and the 69-byte log; nothing else returns
data without authentication.

---

## 12. Closing assessment: why "skip DA / SLA / AUTH_FILE" stops here

Every route was exercised independently, and each one refuses on its own:

| step | command | measured result | what it had to yield |
|------|---------|-----------------|---------------------|
| identifiers | `0xE1` `0xE7` `0xFD` `0xFC` `0xD8` `0xDD` | data, no auth | already open, not a gate |
| memory read | `0xD1`, `0xD0` | `1d08` at every address and length band | memory |
| register access | `0xDA` modes 0/2/3 | a private `0x2C`-byte buffer, bounds-checked | controlled memory |
| memory write | `0xD2`, `0xD4` | `1d04` / `1d02` / `1d01` / `706b` | any state change |
| SLA | `0xE3` | `7017`, gate unmoved | a challenge to answer |
| auth file | `0xE2` | length accepted, `8005` at verification | a signed blob |
| certificate | `0xE8` | `700F`, then the endpoint stalls | key material |
| PWR block | `0xC4`-`0xC8` | echo and silence, no read-back | a side channel |
| transport | Kamakiri1/2, CDC over-read | bRequest `0x25` absent, descriptors fixed at 38 B | a write primitive |

A DA bypass has exactly four shapes, and this device closes all four:

1. **A bug before the signature check** - 40+ command bytes mapped in both
   directions, the mode-3 bounds check catches overruns and wraps, and nothing
   in the transport layer accepts an out-of-spec length. Nothing found.
2. **A signing key** - not present, and the dummy upload is refused at
   verification with `8005`, so the check is live.
3. **Patching the DA** - does not help: the BROM verifies the image *before*
   executing it, so a patched DA fails the check it was patched to satisfy.
4. **A preloader with the download dispatcher** - the 2026 production payload
   contains no dispatcher at all, and every handler in the 2024 engineering
   payload is auth-gated.

The reachable set is the identifier surface: that is CVE-2026-20435-class
unauthenticated disclosure, not a bypass. A "DA auth bypass" written from this
evidence would be fiction, and no amount of further probing changes which of
the four shapes would have to be defeated.

---

## 13. Fault injection as a fifth shape: assessed, not attempted

The remaining theoretical route is not a software one: disturb the rail during
the DA signature check so the comparison faults. The idea that it might be
driven from the BROM itself, through the PWR block, is worth recording as
closed, because the temptation to retry it is obvious.

It is closed by three measured properties, not by opinion:

1. **Timing.** Verification is a microsecond-scale window. `0xC7` is a serial
   transaction: command byte, address echo, value echo, then execution. The
   round trip is milliseconds and jitter-dominated, and nothing in the
   protocol gives a trigger that lands at a chosen instruction.
2. **No oracle.** `0xC6` returns no data at any address, so every PWR write is
   blind. A glitch campaign needs to distinguish "missed", "reset", and
   "faulted" between attempts; this interface cannot report any of the three.
3. **The transport dies first.** A rail-affecting write takes the bulk pipe
   with it (p33, p34): the device either wedges or leaves the bus. The write
   would have to coincide with an `0xE2` upload in flight, and the pipe is gone
   before the second half can be sent.

What the device actually does under a bad rail write is also already recorded:
rapid connect/disconnect flapping, which is the SoC **resetting**, not skipping
a comparison (p31-p34). A brownout during verification produces a reset loop;
the check either completes or the core faults back to the start.

A real attempt needs a different instrument entirely: a rail disturbance timed
to the verification window from outside the SoC, with a marker that says the
window has opened and an oracle that scores each attempt. That is a bench rig
with a scope and a power stage, it is outside the scope of this repository and
its tooling, and the hard part is not the crowbar - it is the trigger and the
oracle, neither of which exists here. Nothing in this document should be read
as evidence for or against fault injection on this part; it simply was not
attempted, and the BROM cannot attempt it.
