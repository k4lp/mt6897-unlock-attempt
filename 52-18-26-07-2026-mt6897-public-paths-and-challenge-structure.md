# MT6897 public paths and exact SLA challenge structure

Date: 2026-07-26 18:52 IST

## Result

No public offline signer or pre-DA exploit was found for the fused Xiaomi
MT6897 BROM gate observed on this phone. Current public mtkclient contains an
exact `0x1203` chip configuration, but it does not contain an
`mt6897_payload.bin` or a duchamp-specific loader. Its documented V6 route is
preloader mode with a proper signed loader.

The practical technical fork is therefore:

1. Detect whether this phone still exposes a usable preloader connection with
   no hardware buttons. If it does, test the official mtkclient V6/preloader
   route with the known duchamp DA.
2. If the phone exposes only BROM PID `0003`, obtain one legitimate
   challenge-specific response from an admitted Xiaomi service environment or
   use an authorized service centre. The response cannot be precomputed or
   reused across fresh challenges.

No partition or storage operation was performed during this research.

## The 48-byte value is not miIO

Live captured SLA tokens are **personal device material** and are not stored in
this repo. Treat every capture as:

```text
<SLA_TOKEN_48_BYTES>
```

Protocol shape only (no device bytes retained):

```text
bytes 00..31: device-bound identity material (redacted)
bytes 32..47: fresh BROM nonce (redacted)
```

Full personal values, SOC-derived prefixes, nonces, SHA-256 digests, and
`.bin` dumps were removed. A second independent live capture used the same
structural layout with a different nonce; both are stored only as
`<SLA_TOKEN_48_BYTES>`.

The visual resemblance of the identity prefix to a 32-character miIO token is
incidental. Applying miIO's MD5/AES derivation has no protocol basis here.

## Current mtkclient trace

Local checkout:

```text
HEAD: 382fb302f31c442c5c83d4938ee19640d07b3305
date: 2026-07-21
remote HEAD checked 2026-07-26: identical
```

Local user/project patches in `C:\mtkclient` remain untouched.

Exact config:

```text
C:\mtkclient\mtkclient\config\brom_config.py
0x1203 = MT6897 / Dimensity 8300 Ultra
SOC ID address = 0x20E7090
DA mode = XML
loader = commented-out mt6897_payload.bin
```

Loader inventory contains generic `MTK_DA_V6.bin`, but no filename matching
MT6897 or duchamp.

Execution order in
`C:\mtkclient\mtkclient\Library\DA\xmlflash\xml_lib.py` is definitive:

1. `upload_da()` calls `upload_da1()`.
2. `upload_da1()` sends and jumps signed DA stage 1.
3. Only after stage 1 reports success does code construct `Heapbait` and test
   or run that exploit.

The preceding BROM path in
`C:\mtkclient\mtkclient\Library\mtk_preloader.py` is also definitive:

1. `send_da()` sends BROM command `0xD7`.
2. The phone returns `0x1D0D` (`SLA required`) before `upload_data()`.
3. A valid BROM SLA response is required before any DA bytes are uploaded.

HeapBait and DA2 SLA patching are therefore downstream of the exact gate that
stops this BROM session; they do not currently provide entry.

## Public corroboration

- Current mtkclient README says newer V6 boot ROMs are patched and require a
  proper loader in preloader mode:
  https://github.com/bkerler/mtkclient/blob/main/README.md
- mtkclient issue 76 contains the same ordering constraint from a contributor:
  HeapBait requires the ability to load DA2 first:
  https://github.com/bkerler/mtkclient/issues/76
- A March 2026 Hydra log for another POCO X6 Pro reports the exact public
  sequence: MT6897 `0x1203`, target `E7`, `Xiaomi_V6.auth` accepted, a 16-byte
  SLA challenge, then `Currently SLA Offline` and authentication failure:
  https://www.martview-forum.com/threads/poco-x6-pro-frp-help.184725/
- Official India support/service-centre entry points:
  https://www.mi.com/in/service/index.html
  https://www.mi.com/in/service/find-service-center/

Commercial tools that advertise support generally describe remote-credit,
authorized-account, or preloader-only operations. Their claims do not publish
a reusable private key, signer, or demonstrated public pre-DA exploit for
duchamp. Random "auth bypass" downloads are not a trustworthy next step.

## Best next experiment

Perform a read-only USB enumeration test with the phone connected normally and
no volume keys. Do not bind, filter, upload, or flash anything. Record whether
Windows ever exposes MediaTek preloader PID `2000`/`2001` rather than BROM PID
`0003`. A genuine preloader window is the only newly identified public
technical route worth testing locally.

If it never appears, preserve the working native V6 challenge capture and use
it only with an authorized, legitimate signer in the same live BROM session.

