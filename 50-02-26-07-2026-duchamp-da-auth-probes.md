# Duchamp DA + auth probes (AAA-NEWFILES)

**When:** 2026-07-26 ~02:50 local  
**Trigger:** README points to `AAA-NEWFILES` for new materials; Vol Up+Down only.

## Resources found (organized)

| Material | Path | Role |
|----------|------|------|
| Preloader | `tools/duchamp_kit/preloader_duchamp.bin` / `firmware/stock/duchamp_da_materials/` | DRAM EMI for DA |
| **DA (retail OS builds)** | `DA_DUCHAMP_OS1.0.12.0.bin`, `DA_duchamp_OS1.0.8.0.bin` | MTK_DA_v6, **hwcode 0x1203** |
| **DA ENG** | `eng_preloader/.../DA_BR.bin` | MTK_DA_v6, **0x1203 / hwver 0xca00 / sub 0x8a00** (exact match to live chip) |
| Scatter (ENG) | `MT6897_Android_scatter.txt/xml` | Partition map only (no full images in eng pack) |
| Generic auth | `security/SLA/working/candidates/{auth_sv5,new_auth_sv5,old_auth_sv5}.auth` | DAA SEND_AUTH files (not device-bound) |
| Full BFT pack | `AAA-NEWFILES/Preloader-Auth-DA-Files-BFT/` | Multi-vendor DA/auth archive |

Source tree still in `AAA-NEWFILES` (large); working copies under `firmware/stock/duchamp_da_materials`, `tools/duchamp_kit`, `security/*/candidates`.

## Live chip (reconfirmed)

- MT6897 / `0x1203`
- HW Ver `0xca00`, sub `0x8a00`
- BROM, SBC+SLA+DAA all **True**
- ME_ID `<ME_ID>`
- SOC_ID `<SOC_ID>`

## Probe matrix

| Attempt | Loader | Preloader | Auth | Result | Folder |
|---------|--------|-----------|------|--------|--------|
| A | stock mtkclient DA_V6 | — | — | **No da_loader** for 0x1203 | SLA/not_working |
| B | DA_DUCHAMP_OS1.0.12.0 | yes | auth_sv5.auth | Auth TX accepted; then USB die; **DA_Send fail** | DAA/working (log) + fail |
| C | DA_DUCHAMP_OS1.0.12.0 | yes | none | **SLA required** → **Bad sla challenge** | DAA/not_working |
| D | DA_DUCHAMP_OS1.0.12.0 | yes | new_auth_sv5.auth | Same as B: auth path then USB die / DA_Send fail | SLA/not_working |
| E | ENG DA_BR | yes | none | (in progress / same SLA wall expected) | DAA/not_working |

### Interpretation

1. **Correct DA is no longer the blocker.** Xiaomi duchamp `MTK_DA_v6` files parse and match `0x1203` (ENG matches ver/sub exactly).
2. **SLA is the active wall.** `send_da` returns `0x1D0D` → mtkclient’s built-in BROM SLA key list fails (`Bad sla challenge`).
3. **Generic `auth_sv5.auth` is DAA tool-auth**, not a proven SLA key for this ME_ID. Device accepts the transfer then USB drops (likely reject/reset). Not “working” SLA bypass.
4. **Preloader is useful and correct** for this model (EMI/DRAM path); keep using it.
5. **Still no full stock ROM images** in the eng package (preloader + DA + scatter only). Cannot reflash modem/OS until images + DA session exist.

## Security layer status

| Layer | Status | Notes |
|-------|--------|-------|
| BROM USB/handshake | **working** | UsbDk + libusb |
| Preloader file | **working** (as input) | `preloader_duchamp.bin` |
| DA file selection | **working** (file found) | Duchamp / ENG DA_BR |
| DAA signed DA upload | **blocked by SLA first** | Never stable DA_Send |
| SLA | **not_working** | Bad challenge / bad generic auth |
| SBC | **not_working** | No payload exploit for MT6897 |

## Best command once SLA is solved

```powershell
cd C:\mtkclient
$env:PATH = "C:\mtkclient\mtkclient\Windows;C:\Program Files\UsbDk Runtime Library;" + $env:PATH
$da = "C:\UnlockPOCOX6Pro\firmware\stock\duchamp_da_materials\eng_preloader\duchamp eng preloader\images\download_agent\DA_BR.bin"
$pl = "C:\UnlockPOCOX6Pro\firmware\stock\duchamp_da_materials\preloader_duchamp.bin"
# Prefer ENG DA_BR (exact hwver/sub). Or DA_DUCHAMP_OS1.0.12.0.bin
python mtk.py printgpt --loader $da --preloader $pl --auth <DEVICE_MATCHED_AUTH> --skipwdt
```

## Next levers

1. **Device-matched auth** from AuthFlashTool / Needrom paid auth (bound to ME_ID), not generic `auth_sv5.auth`.
2. **SLA key / online SLA** for Xiaomi MT6897 (mtkclient Xiaomi AuthKey in `sla_keys.py` insufficient on this unit).
3. Drop **full stock fastboot/scatter images** into `firmware/stock` for actual modem+OS write after DA works.
4. Optional: RE ENG DA / preloader in Ghidra; try AuthFlashTool GUI while mtkclient logs USB.

## README compliance

- Findings file: this document (`mm-hh-DD-MM-YYYY-…`).
- Layer folders updated with candidates + probe logs.
- `AAA-NEWFILES` consumed; key duchamp bits copied to `tools/duchamp_kit` and `firmware/stock/duchamp_da_materials`.
