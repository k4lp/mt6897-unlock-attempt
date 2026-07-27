"""Xiaomi MTK authorized-flash HTTP API traced from account_auth.exe.

Reverse of account_auth.exe (MTKAuthServerApi):
  POST /api/v2/nonce
  POST /api/v2/flash/userStatus
  POST /api/v1/flash/applyBind
  POST /api/v1/flash/unbindPc
  POST /api/v1/flash/ahaFlash
  POST /api/v1/mtk/flash/ahaFlash

Every outer field is signed, AES-encrypted, form-escaped, and posted with the
unlock STS cookies. The response is decrypted, Base64-decoded, then parsed.
"""

from __future__ import annotations

import hashlib
import json
import secrets
import string
import uuid
from typing import Any, Dict, Optional

import requests

from .crypto_util import (
    b64decode_padded,
    b64encode,
    build_api_request,
    decrypt_api_value,
    form_body,
)
from .passport import PassportSession, XiaomiPassport


HOSTS = {
    "cn": "https://unlock.update.miui.com",
    "global": "https://unlock.update.intl.miui.com",
    "eu": "https://eu-unlock.update.intl.miui.com",
    "in": "https://in-unlock.update.intl.miui.com",
    "ru": "https://ru-unlock.update.intl.miui.com",
}


class XiaomiFlashAuthAPI:
    def __init__(
        self,
        passport: XiaomiPassport,
        session: PassportSession,
        region: str = "global",
        client_id: str = "mtkFlash",
        client_version: str = "6.3.706.22",
        user_agent: str = "XiaomiPCSuite",
        sign_algo: str = "sha1",
        sign_key_mode: str = "ssecurity_b64",
        timeout: int = 45,
    ):
        self.passport = passport
        self.ps = session
        self.base = HOSTS.get(region, HOSTS["global"]).rstrip("/")
        self.client_id = client_id
        self.client_version = client_version
        self.user_agent = user_agent
        self.sign_algo = sign_algo
        self.sign_key_mode = sign_key_mode
        self.timeout = timeout
        self.pc_id = self._stable_pc_id()
        self.http = requests.Session()
        self.http.headers.update(
            {
                "User-Agent": user_agent,
                "Content-Type": "application/x-www-form-urlencoded",
                "Accept": "application/json, text/plain, */*",
            }
        )
        if session.cookies:
            for k, v in session.cookies.items():
                self.http.cookies.set(k, v)
        self.last_nonce: Optional[str] = None
        self.last_raw: Dict[str, Any] = {}

    def _stable_pc_id(self) -> str:
        # account_auth: MD5("device0" + first adapter MAC as uppercase hex).
        seed = f"device0{uuid.getnode():012X}"
        return hashlib.md5(seed.encode()).hexdigest()

    def _headers(self) -> Dict[str, str]:
        service_token = self.ps.service_token or self.ps.cookies.get("serviceToken", "")
        user_id = self.ps.user_id or self.ps.cookies.get("userId", "")
        slh = self.ps.cookies.get("unlockApi_slh", "")
        ph = self.ps.cookies.get("unlockApi_ph", "")
        return {
            "User-Agent": self.user_agent,
            "Content-Type": "application/x-www-form-urlencoded",
            "Cookie": (
                f"serviceToken={service_token};userId={user_id};"
                f"unlockApi_slh={slh};unlockApi_ph={ph};"
            ),
        }

    @staticmethod
    def _styled_json(payload: Dict[str, Any]) -> str:
        # Json::StyledWriter emits sorted object keys and a final newline.
        return json.dumps(
            payload,
            ensure_ascii=True,
            indent=3,
            separators=(",", " : "),
            sort_keys=True,
        ) + "\n"

    def _post(self, path: str, params: Dict[str, Any]) -> Dict[str, Any]:
        if not self.ps.ssecurity:
            raise RuntimeError("ssecurity missing — complete passport login first")

        encrypted, _, _ = build_api_request(path, params, self.ps.ssecurity)
        url = self.base + path
        data = form_body(encrypted, sort=True)

        r = self.http.post(
            url,
            data=data,
            headers=self._headers(),
            timeout=self.timeout,
        )
        self.last_raw = {
            "url": url,
            "joinedStr": f"POST\\n{path}\\n<redacted:{','.join(sorted(params))}>",
            "outer_fields": sorted(params),
            "form_fields": sorted(encrypted),
            "status": r.status_code,
            "response_bytes": len(r.content),
            "www_authenticate": r.headers.get("WWW-Authenticate", ""),
        }
        raw = r.text.strip()
        decode_errors = []
        try:
            decrypted = decrypt_api_value(raw, self.ps.ssecurity)
            decoded = b64decode_padded(decrypted.decode("ascii"))
            j = json.loads(decoded.decode("utf-8"))
        except Exception as exc:
            decode_errors.append(f"encrypted: {type(exc).__name__}")
            try:
                decoded = b64decode_padded(raw)
                j = json.loads(decoded.decode("utf-8"))
            except Exception as exc:
                decode_errors.append(f"base64: {type(exc).__name__}")
                try:
                    j = r.json()
                except Exception as exc:
                    decode_errors.append(f"json: {type(exc).__name__}")
                    raise RuntimeError(
                        f"undecodable response status={r.status_code} "
                        f"bytes={len(r.content)} ({'; '.join(decode_errors)})"
                    ) from exc

        # refresh nonce if server returns one
        if isinstance(j, dict):
            n = j.get("nonce") or (j.get("data") or {}).get("nonce")
            if n:
                self.last_nonce = str(n)
        return j

    # --- API steps ---

    def get_nonce(self) -> Dict[str, Any]:
        random_value = "".join(secrets.choice(string.ascii_lowercase) for _ in range(16))
        j = self._post(
            "/api/v2/nonce",
            {"r": random_value, "sid": "miui_unlocktool_client"},
        )
        data = j.get("data") if isinstance(j.get("data"), dict) else j
        n = (data or {}).get("nonce") or j.get("nonce")
        if n:
            self.last_nonce = str(n)
        return j

    def _require_nonce(self, path: str) -> str:
        if not self.last_nonce:
            raise RuntimeError(f"{path} requires get_nonce() first")
        return self.last_nonce

    def user_status(self) -> Dict[str, Any]:
        path = "/api/v2/flash/userStatus"
        return self._post(
            path,
            {
                "sid": "miui_unlocktool_client",
                "data": self._styled_json(
                    {
                        "pcId": self.pc_id,
                        "clientVersion": self.client_version,
                        "clientId": self.client_id,
                    }
                ),
                "nonce": self._require_nonce(path),
            },
        )

    def apply_bind(self, shop_phone: str = "", shop_address: str = "") -> Dict[str, Any]:
        path = "/api/v1/flash/applyBind"
        j = self._post(
            path,
            {
                "sid": "miui_unlocktool_client",
                "data": self._styled_json(
                    {
                        "pcId": self.pc_id,
                        "shopAddress": shop_address,
                        "shopPhone": shop_phone,
                        "clientVersion": self.client_version,
                        "clientId": self.client_id,
                    }
                ),
                "nonce": self._require_nonce(path),
            },
        )
        return j

    def unbind_pc(self) -> Dict[str, Any]:
        path = "/api/v1/flash/unbindPc"
        return self._post(
            path,
            {
                "sid": "miui_unlocktool_client",
                "data": self._styled_json(
                    {
                        "pcId": self.pc_id,
                        "clientVersion": self.client_version,
                        "clientId": self.client_id,
                    }
                ),
                "nonce": self._require_nonce(path),
            },
        )

    def aha_flash(
        self,
        request_hex: str,
        *,
        mtk: bool = True,
        flash_token: Optional[str] = None,
        extra: Optional[Dict[str, Any]] = None,
    ) -> Dict[str, Any]:
        """Submit a DA/SLA challenge exactly as account_auth's ``flashToken``."""
        path = "/api/v1/mtk/flash/ahaFlash" if mtk else "/api/v1/flash/ahaFlash"
        cleaned = request_hex.strip().replace(" ", "")
        if cleaned.lower().startswith("0x"):
            cleaned = cleaned[2:]
        try:
            challenge_token = b64encode(bytes.fromhex(cleaned))
        except ValueError as exc:
            raise ValueError("request_hex must contain an even-length hex challenge") from exc

        payload: Dict[str, Any] = {
            "pcId": self.pc_id,
            "flashToken": flash_token or challenge_token,
            "clientVersion": self.client_version,
            "clientId": self.client_id,
        }
        if extra:
            payload.update(extra)
        return self._post(
            path,
            {
                "sid": "miui_unlocktool_client",
                "data": self._styled_json(payload),
                "nonce": self._require_nonce(path),
            },
        )

    def extract_result_bytes(self, response: Dict[str, Any]) -> Optional[bytes]:
        """Parse ahaFlash result → raw bytes (HexStringToBytes path)."""
        data = response.get("data") if isinstance(response.get("data"), dict) else response
        if not isinstance(data, dict):
            data = response
        for key in ("result", "output", "sign_data", "data", "token"):
            val = data.get(key) if isinstance(data, dict) else None
            if val is None and key == "data":
                continue
            if isinstance(val, dict):
                for k2 in ("result", "output", "sign"):
                    if k2 in val:
                        val = val[k2]
                        break
            if not val or not isinstance(val, str):
                continue
            s = val.strip()
            # hex?
            try:
                if re_is_hex(s):
                    return bytes.fromhex(s)
            except Exception:
                pass
            # base64?
            try:
                return b64decode_padded(s)
            except Exception:
                pass
        return None


def re_is_hex(s: str) -> bool:
    s2 = s[2:] if s.lower().startswith("0x") else s
    if len(s2) < 8 or len(s2) % 2:
        return False
    return all(c in "0123456789abcdefABCDEF" for c in s2)
