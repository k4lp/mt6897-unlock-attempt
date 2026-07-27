# Mediatek V6 reverse — servers & requests

**When:** 2026-07-26  
**Tree:** `AAA-NEWFILES\Mediatek V6\REVERSE\`  
**Full writeup:** `AAA-NEWFILES\Mediatek V6\REVERSE\SERVERS_AND_REQUESTS.md`

## What was done

1. Created `REVERSE/` with `strings/`, `network/`, `exports/`, `ghidra/`, `decomp/`
2. String/UTF-16 IOC scrape of all relevant PE files (not Qt fluff)
3. PE export dump of SLA + flash DLLs
4. .NET IL dump of `auth.exe` (obfuscated “authv5”, anti-debug)
5. Ghidra headless **import + analyze** of key EXEs/DLLs (decomp scripts under `REVERSE\ghidra\`)

## Servers → requests (short)

### Xiaomi passport
- `https://account.xiaomi.com/pass/serviceLogin?sid=unlockApi&…`
- `…/serviceLoginAuth2`, `…/loginStep2`, `…/logout`, `…/usersCard`

### Xiaomi unlock / MTK authorized flash
Bases: `unlock.update.miui.com`, `unlock.update.intl.miui.com`, `eu-/in-/ru-unlock.update.intl.miui.com`

| Path | Role |
|------|------|
| `POST /api/v2/nonce` | nonce for signing |
| `POST /api/v2/flash/userStatus` | bind/status (`pcId`, `clientVersion`, …) |
| `POST /api/v1/flash/applyBind` | PC bind → `flashToken` |
| `POST /api/v1/flash/unbindPc` | unbind |
| `POST /api/v1/flash/ahaFlash` | authorized flash |
| `POST /api/v1/mtk/flash/ahaFlash` | **MTK** authorized flash / signature |

Client string: `miui_unlocktool_client`. Signs with sha1/256/… over `joinedStr`.

### MediaTek internal (usually unreachable)
- `http://mcdat06.gcn.mediatek.inc:8083/api/flash/`

### Third-party (in this cracked pack)
- `https://matauthtool.com/Api/V2/mtkfile/devices.xml`
- `https://user.matauthtool.com/register.php`
- `https://xiaomiauth.net/apiv3/mtkengfile/` (+ model `.zip`)
- `https://xiaomiauth.org/serverstatus`
- Telegram bot notify (`api.telegram.org`, `t.me/ammargsm`)

### Local SLA (no server if offline key works)
`SLA_Challenge*.dll`: `SLA_Challenge` / `DA_SLA_Challenge` (+ cracked `_can_flash`, `_get_user_info` on `SLA_Challenge1.dll`)

## Implication
Real online auth for flash is **Xiaomi ahaFlash after unlockApi login**, not the generic `auth_sv5.auth` file sitting in the folder.
