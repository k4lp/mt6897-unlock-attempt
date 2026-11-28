# MT6897 BROM: unauthenticated identifier disclosure

Standalone report. Companion working document:
`14-11-14-11-2026-brom-unauthenticated-disclosure-and-memory-gate.md`
(machine-readable: `ctf_harvest.json`, which is **not** for publication — it
contains the unredacted identifiers).

Date: 2026-11-14
Class: CWE-522 (insufficiently protected credentials) / unauthenticated
information disclosure from a pre-boot component.
Status: reproduced on one owned device. No vendor contact has been made.

---

## 1. Summary

The MediaTek MT6897 boot ROM exposes device-unique identifiers over USB with
**no authentication of any kind** — no Download Agent, no SLA signature, no
auth file. A host that can hold `Vol Up + Vol Down` while plugging the phone in
reaches BROM mode `0E8D:0003` and reads:

* `ME_ID` — 16 bytes, unique per device
* `SOC_ID` — 32 bytes, unique per device
* hardware code, hardware subcode, hardware version, software version
* target configuration (security flag byte)
* a 69-byte boot log

Every read completes with status `0000`. Nothing in the exchange is gated.

## 2. Affected

| item | value |
|------|-------|
| SoC | MediaTek MT6897 (Dimensity 8300 Ultra) |
| device | POCO X6 Pro 5G ("duchamp") |
| component | BOOTROM, `VID_0E8D PID_0003`, USB CDC ACM |
| transport | bulk EP `0x01` out / `0x81` in, 512 B |
| BROM version byte | `05` |
| target config | `e7` (SBC on, SLA on, DAA on, mem-read auth on, mem-write auth on, CMD_C8 blocked) |

One device was tested. Whether other MT6897 devices or other MTK parts in the
same BROM generation behave identically was not verified.

## 3. Data disclosed

Redacted forms below; full values are in `ctf_harvest.json`.

```
ME_ID      xxxxxxxxxxxxxxxxxxxxxxxxdf6e32ff           (16 bytes)
SOC_ID     xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx9a041fb6   (32 bytes)
hw code    1203        hw ver 0000
hw subcode 8a00        sw ver 0000
target cfg e7
boot log   \r\nF0: 102B 0000\r\nF7: 0000 0000\r\nV0: 0000 0000 [0001]\r\nDC: 0000 0000\r\n
```

## 4. Impact

Device-unique, stable, offline-readable identifiers. They do not change across
power cycles and do not require a booted OS, so they are readable from a
powered-off phone with only the button combo.

Consequences worth stating plainly:

* **Fingerprinting that survives a wipe.** The values are in the SoC, not in
  storage, so reflashing does not change them.
* **Correlation.** `ME_ID`/`SOC_ID` are used inside MTK provisioning and
  attestation flows; anything downstream that treats them as secret inherits
  this exposure.
* **No memory access follows from it.** This is disclosure only. See §5.

## 5. What is *not* affected

Measured on the same device, same session class, each refusing independently:

| path | command | result |
|------|---------|--------|
| memory read | `0xD1`, `0xD0` | `1d08` at every address and length band |
| register access | `0xDA` modes 0/2/3 | a private `0x2C`-byte byte-offset buffer; bounds-checked in both directions |
| memory write | `0xD2`, `0xD4` | `1d04` / `1d02` / `1d01` / `706b`; never accepted |
| SLA | `0xE3` | `7017`, gate unmoved |
| auth file | `0xE2` | length accepted, payload refused at verification with `8005` |
| certificate | `0xE8` | `700F`, then the bulk endpoint stalls |
| PWR block | `0xC4`-`0xC8` | echoes arguments, returns no data, no read-back exists |
| transport | Kamakiri1/2, CDC over-read | bRequest `0x25` not implemented; string descriptors fixed at 38 bytes |

So the exposure is the identifier surface, not flash or memory contents.

## 6. Reproduction

### 6.1 Hardware

Phone powered off. Hold **Vol Up + Vol Down**, then connect USB. It enumerates
as `0E8D:0003`. On Windows the device binds to `usbser`; raw access requires
libusb with `LIBUSB_OPTION_USE_USBDK` (UsbDk runtime). Linux needs no such
shim.

### 6.2 Session start

CDC state first (this exact sequence is what the stock driver leaves behind):

```
bmRequestType 0x21  bRequest 0x20  wValue 0  wIndex 0
  data 00 60 24 00 00 00 08
bmRequestType 0x21  bRequest 0x22  wValue 0x03  wIndex 0
```

Then the BROM start handshake, one byte at a time, each answered with its
complement:

```
send A0 -> expect 5F      send 50 -> expect AF
send 0A -> expect F5      send 05 -> expect FA
```

The handshake is accepted **only** in the BROM's initial state. After any
command exchange it is ignored, and a cable replug does not restore it — a full
power-off cycle does. Do not retry it in a loop against one device.

### 6.3 Reads

Command byte is echoed first unless stated. Length-prefixed replies carry a
4-byte big-endian length.

| what | bytes to send | reply |
|------|---------------|-------|
| BROM version | `FF` | `05`, no echo |
| BROM marker | `FE` | echo |
| hw code / hw ver | `FD` | echo + `1203` + `0000` |
| hw subcode / hw ver / sw ver | `FC` | echo + `8a00` + `ca00` + `0000` |
| target config | `D8` | echo + 6 bytes, `000000e70000` |
| ME_ID | `E1` | echo + `00000010` + 16 bytes + `0000` |
| SOC_ID | `E7` | echo + `00000020` + 32 bytes + `0000` |
| boot log | `DF` | echo + `00000045` + 69 bytes + `0000` |

`0xDD` returns the same 69-byte log **without** the trailing status word, and
shares one buffer with `0xDF`: whichever is read first gets the log, the second
returns length 0. Mixing up the trailer desynchronises the pipe.

### 6.4 Reference implementation

`research/brom_usb.py` (`wait_session`, `Port`) plus the probes
`p06`/`p07`/`p13` for the harvest, `p26` for framing. `research/run_probes.sh`
runs a probe and waits for the power cycle.

## 7. Limitations

* One device, one firmware build. Not generalised.
* The boot-log fields (`F0`, `F7`, `V0`, `DC`) are not decoded.
* Status codes `1d01 1d02 1d04 1d08 1d09 1d0a 1d0c 1d19 7016 706b 700F 8005`
  are not in mtkclient's error table; their triggers are measured, their names
  are not known.
* No attempt was made to reach flash, and no fault-injection attempt was made.

## 8. Suggested remediation (for the vendor side)

* Gate identifier reads behind the same SLA/DAA state that gates memory.
* If `ME_ID`/`SOC_ID` must stay readable for provisioning, return derived or
  per-boot values rather than the raw identifiers to an unauthenticated host.
* The boot log is lower value but is also unauthenticated; consider whether its
  field set is worth exposing pre-auth.

## 9. Artefacts

| file | contents |
|------|----------|
| `research/me_id.bin`, `soc_id.bin`, `brom_log_dd.bin` | raw captures |
| `research/ctf_harvest.json` | machine-readable record, **unredacted** |
| `research/14-11-14-11-2026-...md` | full working notes, 25 corrections |
| `research/p13_result.json` | clean harvest run |
| `research/logs/` | raw session logs for every probe |
