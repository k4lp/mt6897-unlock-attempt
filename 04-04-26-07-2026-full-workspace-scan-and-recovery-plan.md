# POCO X6 Pro full workspace scan and recovery plan

Scan timestamp: 26 July 2026, 04:04 IST  
Workspace: `C:\UnlockPOCOX6Pro`  
Device project: `duchamp` / MediaTek MT6897

## Decision

Do not flash anything from this workspace in its present state.

The phone reaches MediaTek BootROM, but the security chain stops the session before a Download Agent is accepted. The workspace also contains no complete `duchamp` stock ROM. Every available local flash route therefore fails a mandatory prerequisite:

- mtkclient route: BootROM is detected, then SLA blocks DA upload.
- bundled SP Flash Tool route: the bundle is mixed, partly unsigned, credential-risky, and includes a DA/configuration for the wrong chipset.
- factory fastboot route: fastboot USB is not usable and 32 of the 33 unique required images are absent.

The lowest-risk path is an authorized Xiaomi/POCO service flash using the exact regional build. A controlled lab attempt remains possible only after obtaining a complete exact-build ROM and a legitimate SLA/DAA authorization method.

## Queries fired and results

All actions in this scan were read-only except creation of this report. No firmware write, partition format, device erase, deployment, Salesforce retrieval, Git pull, or account-authentication flow was run.

### README-first result

`README.txt` was read before the rest of the workspace. Its instructions established:

- Ghidra is installed at `C:\Ghidra`.
- mtkclient is installed and locally editable at `C:\mtkclient`.
- findings must be written to a Markdown file with a `mm-hh-DD-MM-YYYY` prefix.
- the target is a POCO X6 Pro that panics in LK after a modified modem was flashed.
- Vol Up + Vol Down reaches the MediaTek USB path.

### Point-in-time workspace inventory

The final scan snapshot contained 3,297 files in 432 directories, totaling 1,455,001,353 bytes.

| Area | Files | Bytes | Result |
|---|---:|---:|---|
| `tools` | 2,935 | 1,115,135,812 | Mostly generic DA/preloader collections plus local authentication experiments |
| `AAA-NEWFILES` | 299 | 312,495,415 | Mixed MediaTek V6 bundle and reverse-engineering artifacts |
| `firmware` | 27 | 23,776,831 | Factory scaffold, scatter, DA files, and preloader; not a ROM |
| `security` | 29 | 3,573,440 | Logs and candidates; the `working` labels overstate the evidence |

The workspace changed while the scan was running. A new `tools\xiaomi_mtk_auth` project, root notes, and plaintext session artifacts were created by another active workflow. Those additions were included in the final inventory.

### Firmware and archive result

The factory scatter describes 94 partitions for each supported storage layout. It references 34 downloadable entries and 33 unique image filenames. Only `preloader_duchamp.bin` is present. The other 32 required image files are absent.

Exact-name and archive inventory checks found zero copies of:

- `modem.img` or `md1img.img`
- `lk.img`
- `boot.img`
- `init_boot.img`
- `vendor_boot.img`
- `super.img`
- `vbmeta.img`
- `dtbo.img`
- `rescue.img`
- `userdata.img`

The packages labeled as HyperOS `OS1.0.8.0`, `OS1.0.9.0`, `OS1.0.10.0`, and `OS1.0.12.0` do not contain those operating-system builds. Most contain only a Download Agent binary; one contains an encrypted or wrapped binary that mtkclient cannot parse as a normal MTK Download Agent. They are not stock ROM archives.

The local factory files identify `duchamp`, but represent an incomplete 16 November 2023 factory scaffold. `flash_all.bat` cannot complete because its images are missing. `flash_all_lock.bat` also relocks the bootloader and must not be run.

### DA, preloader, and authentication result

The reusable device-specific materials are:

- a 768,316-byte `duchamp` preloader, duplicated four times with the same SHA-256;
- a 1,209,044-byte retail MTK DA v6, duplicated six times under misleading build labels;
- a 1,194,924-byte engineering MTK DA v6;
- an exact MT6897 DA entry matching hardware code `0x1203`, sub-code `0x8A00`, and hardware version `0xCA00`.

Those matches prove structural compatibility only. They do not prove authorization.

Every captured DA upload attempt failed. The decisive log sequence is:

1. BootROM connects and target identity is read.
2. SBC, SLA, and DAA are reported active.
3. DA stage-one upload begins.
4. BootROM returns SLA-required status `0x1D0D`.
5. built-in or supplied SLA material is rejected.
6. DA upload fails.
7. no DA2 session starts.
8. GPT is never read.
9. no partition read or write becomes available.

`security\DAA\working\printgpt_duchamp_da.log` ends with an I/O error, `Error on DA_Send`, and `Failed to upload da`. The DAA folder is therefore not working. The same correction applies to the generic SLA candidate folder: it contains failed candidates, not a successful SLA implementation.

No log contains a successful GPT read, DA session, partition backup, or flash.

### Generic BFT collection result

The 1.1 GB `Preloader-Auth-DA-Files-BFT` collection contains no filename or searchable binary/text reference to `duchamp`, MT6897, hardware code `0x1203`, POCO X6 Pro, or Redmi K70E.

The collection is dominated by generic and unrelated-vendor files. It adds no verified device-specific capability. The brute script enumerates 82 DAs and four auth variants, repeatedly sends unverified loaders, and never records success. Its locally defined DLL SLA experiment is not called by its main flow.

Do not rerun the brute script.

### MediaTek V6 bundle result

The `AAA-NEWFILES\Mediatek V6` bundle is not a trustworthy recovery environment:

- its included `emerald` DA targets hardware code `0x1208` / MT6789, not this MT6897 device;
- its `download.xml` identifies a different project and includes `efuse`;
- its configuration enables `Format_All_Download`;
- `SPFlashToolV6.exe`, `auth.exe`, `flash.dll`, and several challenge components are unsigned;
- the unsigned SP Flash Tool executable contains third-party Telegram and unofficial authentication-service indicators;
- Xiaomi-signed login helpers sit beside unsigned DLLs and executables in the same directory.

The signature scan covered 64 PE files: 40 had valid signatures, 21 were unsigned, and 3 returned signature-check errors. A valid signature on selected helpers does not make the mixed launch directory safe for Xiaomi credentials.

Do not execute this bundle, do not select Format All, and do not enter an account password into it.

### mtkclient result

`C:\mtkclient` is on local commit `382fb302f31c...` dated 21 July 2026 and has uncommitted changes:

- `mtkclient\Library\Port.py`
- `mtkclient\Library\DA\daconfig.py`
- `mtkclient\Library\DA\mtk_da_handler.py`
- untracked `hwparam.json` and logs

The forced-loader fallback in `daconfig.py` selects the numerically closest hardware code when an exact selection fails. That behavior is unsafe and already permitted a wrong `0x1208` loader to be attempted against `0x1203`. It must be removed before another live test.

The handshake edit in `Port.py` retries indefinitely against an already-open USB connection and does not re-establish stale transport state. The 69 MB mtkclient log contains repeated invalid-argument, no-device, and handshake failures consistent with that loop.

Earlier in the scan, multiple Python waiters were competing for the USB path. The final check found no remaining Python waiter. Future tests must use exactly one process.

`WAIT_BROM.ps1` invokes the currently modified mtkclient tree and inherits these defects. Do not use it until the local changes are reviewed and the unsafe fallback is removed.

### Current device visibility

The final Windows device query found no present MediaTek, Xiaomi, Android, or fastboot device. No live flash test was attempted.

### Credential safety finding

`tools\xiaomi_mtk_auth\try_session.py`, `sessions\cookies_browser.txt`, and `sessions\passport.json` contain live Xiaomi session material in plaintext. The values were exposed to the current tooling session during inspection. The session must be treated as compromised.

Immediate user action:

1. revoke Xiaomi account sessions or sign out other devices;
2. change the Xiaomi account password;
3. do not reuse the captured cookies or tokens;
4. remove the plaintext files after confirming they are no longer needed.

No secret values are reproduced in this report. The files were not deleted because deletion was not requested.

The Python authentication project is not a verified Xiaomi MTK authorization implementation. It infers protocol behavior from strings, stores tokens without access-control hardening, exposes secrets through command-line arguments, invokes an account-bind operation in its run flow, and calls native DLL exports using guessed function signatures. Its captured session also lacks the security material required by its own API flow.

Do not run it against the account or phone.

## Execution path trace

### Existing mtkclient path

`Vol Up + Vol Down and USB`  
→ Windows UsbDk/libusb transport  
→ MediaTek BootROM handshake  
→ MT6897 target configuration  
→ DA selection  
→ DA stage-one send  
→ BootROM SLA challenge  
→ all available local authorization material rejected  
→ transport/DA-send failure  
→ no DA session  
→ no GPT  
→ no partition access

This path is blocked at SLA authorization, before any recovery image can be written.

### Existing fastboot factory path

LK panic  
→ fastboot is visible briefly on the phone  
→ Windows never exposes a usable fastboot device  
→ factory script cannot identify product or anti-rollback state  
→ 32 required images are absent  
→ script cannot proceed

This path is blocked by both USB access and missing firmware.

### Existing bundled SP Flash Tool path

Unsigned launcher  
→ mixed local DLL search path  
→ unofficial network/authentication indicators  
→ wrong-chipset DA and project configuration  
→ Format All and efuse hazards  
→ unacceptable credential and device risk

This path is rejected, not merely blocked.

### Authorized recovery path

Exact device/region/build identification  
→ independently sourced complete `duchamp` firmware  
→ verified checksums and package contents  
→ authorized Xiaomi MTK service authentication  
→ read GPT first  
→ preserve calibration and identity partitions  
→ verify A/B partition mapping and anti-rollback level  
→ flash one internally consistent build  
→ boot verification

This is the only complete recovery workflow supported by the current evidence.

## Reuse check

Reuse:

- `README.txt` and the prior timestamped reports as the evidence trail;
- the exact `duchamp` preloader and scatter for identification and partition-map reference only;
- the retail and engineering DAs only after legitimate authorization is available;
- mtkclient's proven BootROM detection after the unsafe local modifications are corrected;
- Ghidra for bounded static analysis only when an authorization artifact with a defined question exists.

Do not reuse:

- the BFT brute-force loop;
- `emerald` / MT6789 assets;
- the mixed MediaTek V6 executable directory;
- Format All settings;
- any efuse image;
- the incomplete factory flash scripts;
- the speculative Xiaomi authentication Python project;
- plaintext cookies or session tokens.

The duplicate hash scan identified at least 299,189,191 bytes of duplicate data. Deduplication is housekeeping, not recovery work, and no files should be deleted until the evidence set is archived.

## How to proceed

### Recommended route: authorized service flash

Use an authorized Xiaomi/POCO service center and request a software recovery using the exact regional `duchamp` package and authorized MTK flashing account. State:

> POCO X6 Pro / duchamp. A modified modem was flashed, after which LK panics. MediaTek BootROM was detected as hardware code 0x1203, but SLA/DAA prevents a DA session. Please perform an authorized software flash and preserve NVRAM/NVDATA/IMEI/calibration partitions where possible.

Xiaomi's own guidance warns that flashing, rollback, and unlocking can render a device inoperable. Its startup guidance directs unrecoverable locked-device cases to authorized service. Official references:

- [Xiaomi flashing warning](https://www.mi.com/global/support/faq/details/KA-523727/)
- [Xiaomi startup recovery guidance](https://www.mi.com/service/support/startup)
- [Xiaomi India service centers](https://www.mi.com/in/service/service-center/)
- [Xiaomi international warranty/service locations](https://www.mi.com/global/support/xiaomi-iws/)

### Controlled lab route: prerequisites before one more USB attempt

Proceed only after all of these are satisfied:

1. identify purchase region, exact model/SKU, last known HyperOS build, and prior bootloader-lock state;
2. obtain a complete exact-region `duchamp` ROM containing the boot chain, modem, verified-boot metadata, and `super`;
3. verify source, archive integrity, hashes, partition filenames, and anti-rollback compatibility;
4. archive the current evidence and revoke the exposed Xiaomi session;
5. remove the forced wrong-loader fallback and review all three mtkclient edits;
6. run one process and one cable/USB port with no competing waiters;
7. require a read-only `printgpt` success before approving any write;
8. back up `nvram`, `nvdata`, `nvcfg`, `persist`, `proinfo`, `seccfg`, protection partitions, and other readable calibration/identity data;
9. compare the live GPT with the scatter before selecting any partition;
10. flash only one internally consistent build.

Because the observed failure began after a modem modification, the smallest repair target starts with the matching A/B modem partitions. That target is approved only after live GPT mapping and the complete same-build dependency set are verified. Mixing modem, LK, verified-boot metadata, and system components from different builds is not approved.

Never flash or erase `efuse`, `nvram`, `nvdata`, `nvcfg`, `proinfo`, `persist`, `seccfg`, `protect1`, `protect2`, `otp`, or `metadata` as a generic repair step. Never use Format All.

## Surgical diff only

Added this dated findings report. No source code, scripts, firmware, archives, configuration, account state, device partition, or mtkclient file was changed by this scan.

Files created concurrently by another workflow were inspected but not edited.

## Verify-before-deploy list

There is no approved deployment or flash yet.

- [ ] Xiaomi sessions revoked and password rotated
- [ ] purchase region and exact SKU recorded
- [ ] last known build and bootloader-lock state recorded
- [ ] complete exact-region `duchamp` ROM obtained
- [ ] package source and hashes verified
- [ ] all referenced images present
- [ ] anti-rollback compatibility verified
- [ ] unsafe mtkclient fallback removed
- [ ] one USB owner/process confirmed
- [ ] authorized SLA/DAA method available
- [ ] read-only GPT succeeds
- [ ] calibration and identity backup succeeds
- [ ] live GPT matches the intended partition plan
- [ ] dry-run command and selected partitions peer-reviewed
- [ ] explicit user instruction to flash received

Until every applicable box is checked, keep the phone disconnected and perform no write.
