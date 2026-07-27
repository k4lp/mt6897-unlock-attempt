"""Xiaomi passport login (sid=unlockApi) — reverse of LoginPro / account_auth.

Full password login often hits captcha; preferred paths:
  1) Import cookies / passToken from a browser or LoginPro session
  2) Optional password attempt (may require captcha handling)
"""

from __future__ import annotations

import json
import re
import uuid
from dataclasses import dataclass, asdict
from typing import Any, Dict, Optional
from urllib.parse import urlencode, urlparse, parse_qs

import requests

from .crypto_util import md5_hex


@dataclass
class PassportSession:
    user_id: str = ""
    pass_token: str = ""
    service_token: str = ""
    ssecurity: str = ""
    nonce: str = ""
    region: str = ""
    cookies: Dict[str, str] = None  # type: ignore

    def __post_init__(self):
        if self.cookies is None:
            self.cookies = {}

    def to_dict(self) -> Dict[str, Any]:
        return asdict(self)

    @classmethod
    def from_dict(cls, d: Dict[str, Any]) -> "PassportSession":
        return cls(
            user_id=str(d.get("user_id") or d.get("userId") or ""),
            pass_token=str(d.get("pass_token") or d.get("passToken") or ""),
            service_token=str(d.get("service_token") or d.get("serviceToken") or ""),
            ssecurity=str(d.get("ssecurity") or ""),
            nonce=str(d.get("nonce") or ""),
            region=str(d.get("region") or ""),
            cookies=dict(d.get("cookies") or {}),
        )

    def ok(self) -> bool:
        return bool(self.user_id and (self.service_token or self.pass_token) and self.ssecurity)


class XiaomiPassport:
    def __init__(
        self,
        passport_base: str = "https://account.xiaomi.com",
        sid: str = "unlockApi",
        user_agent: str = "XiaomiPCSuite",
        timeout: int = 30,
    ):
        self.passport_base = passport_base.rstrip("/")
        self.sid = sid
        self.timeout = timeout
        self.session = requests.Session()
        self.session.headers.update(
            {
                "User-Agent": user_agent,
                "Accept": "*/*",
            }
        )
        self.device_id = uuid.uuid4().hex[:16]

    def login_service_url(self, locale: str = "en") -> str:
        # Exact pattern from LoginPro strings
        return (
            f"{self.passport_base}/pass/serviceLogin"
            f"?sid={self.sid}&json=false&passive=true&hidden=false"
            f"&_locale={locale}&checkSafePhone=true"
        )

    def login_with_password(self, user: str, password: str) -> PassportSession:
        """Best-effort password login (often blocked by captcha)."""
        # Step 1: get serviceLogin page / sign
        r = self.session.get(self.login_service_url(), timeout=self.timeout)
        r.raise_for_status()
        # Try JSON serviceLogin with &_json=true
        r2 = self.session.get(
            f"{self.passport_base}/pass/serviceLogin",
            params={"sid": self.sid, "_json": "true", "passive": "true", "hidden": "false"},
            timeout=self.timeout,
        )
        text = r2.text
        # Sometimes response is &&&START&&&{json}
        m = re.search(r"\{.*\}", text, re.S)
        meta = json.loads(m.group(0)) if m else {}
        qs = meta.get("_sign") or meta.get("qs") or ""
        callback = meta.get("callback") or ""
        # serviceLoginAuth2
        pwd_hash = md5_hex(password)
        data = {
            "user": user,
            "hash": pwd_hash,
            "sid": self.sid,
            "_json": "true",
            "callback": callback,
            "qs": qs,
            "_sign": meta.get("_sign", ""),
            "serviceParam": json.dumps({"checkSafePhone": True}),
        }
        # strings also show captCode, pwd fields
        r3 = self.session.post(
            f"{self.passport_base}/pass/serviceLoginAuth2",
            data=data,
            headers={"Content-Type": "application/x-www-form-urlencoded"},
            timeout=self.timeout,
        )
        body = r3.text
        m = re.search(r"\{.*\}", body, re.S)
        if not m:
            raise RuntimeError(f"login failed, non-json: {body[:300]}")
        j = json.loads(m.group(0))
        if str(j.get("code")) not in ("0", "0.0") and j.get("result") not in ("ok", "OK", None):
            # Xiaomi uses code==0 success; some responses use security status
            if "ssecurity" not in j and "passToken" not in j:
                raise RuntimeError(f"login rejected: {j}")
        return self._session_from_auth_json(j)

    def login_with_passtoken(self, user_id: str, pass_token: str) -> PassportSession:
        """Login using existing passToken (LoginMgr::LoginByPasstoken)."""
        data = {
            "userId": user_id,
            "passToken": pass_token,
            "sid": self.sid,
            "_json": "true",
        }
        r = self.session.post(
            f"{self.passport_base}/pass/serviceLoginAuth2",
            data=data,
            headers={"Content-Type": "application/x-www-form-urlencoded"},
            cookies={"userId": user_id, "passToken": pass_token},
            timeout=self.timeout,
        )
        body = r.text
        m = re.search(r"\{.*\}", body, re.S)
        if not m:
            raise RuntimeError(f"passtoken login failed: {body[:300]}")
        j = json.loads(m.group(0))
        if "ssecurity" not in j and "serviceToken" not in j:
            # follow location if present
            loc = j.get("location")
            if loc:
                r2 = self.session.get(loc, timeout=self.timeout)
                return self._session_from_cookies(user_id=user_id, pass_token=pass_token, extra=j)
            raise RuntimeError(f"passtoken login rejected: {j}")
        return self._session_from_auth_json(j)

    def import_manual(
        self,
        user_id: str,
        ssecurity: str,
        service_token: str = "",
        pass_token: str = "",
        cookies: Optional[Dict[str, str]] = None,
    ) -> PassportSession:
        """Manual session import (recommended when webview login already done)."""
        c = dict(cookies or {})
        if user_id:
            c.setdefault("userId", user_id)
        if service_token:
            c.setdefault("serviceToken", service_token)
        if pass_token:
            c.setdefault("passToken", pass_token)
        for k, v in c.items():
            self.session.cookies.set(k, v)
        return PassportSession(
            user_id=user_id,
            pass_token=pass_token or c.get("passToken", ""),
            service_token=service_token or c.get("serviceToken", ""),
            ssecurity=ssecurity,
            cookies=c,
        )

    def _session_from_auth_json(self, j: Dict[str, Any]) -> PassportSession:
        user_id = str(j.get("userId") or j.get("userid") or "")
        pass_token = str(j.get("passToken") or "")
        ssecurity = str(j.get("ssecurity") or "")
        nonce = str(j.get("nonce") or "")
        service_token = str(j.get("serviceToken") or "")
        # location redirect often sets serviceToken cookie
        loc = j.get("location")
        if loc and not service_token:
            try:
                r = self.session.get(loc, timeout=self.timeout, allow_redirects=True)
                service_token = self.session.cookies.get("serviceToken", service_token)
            except Exception:
                pass
        cookies = {c.name: c.value for c in self.session.cookies}
        if user_id:
            cookies.setdefault("userId", user_id)
        if pass_token:
            cookies.setdefault("passToken", pass_token)
        if service_token:
            cookies.setdefault("serviceToken", service_token)
        return PassportSession(
            user_id=user_id,
            pass_token=pass_token,
            service_token=service_token,
            ssecurity=ssecurity,
            nonce=nonce,
            cookies=cookies,
        )

    def _session_from_cookies(
        self, user_id: str, pass_token: str = "", extra: Optional[Dict] = None
    ) -> PassportSession:
        extra = extra or {}
        cookies = {c.name: c.value for c in self.session.cookies}
        return PassportSession(
            user_id=user_id,
            pass_token=pass_token or cookies.get("passToken", ""),
            service_token=cookies.get("serviceToken", ""),
            ssecurity=str(extra.get("ssecurity") or ""),
            nonce=str(extra.get("nonce") or ""),
            cookies=cookies,
        )

    def cookie_header(self, ps: PassportSession) -> str:
        """Build Cookie header like account_auth: serviceToken / userId / passToken / ick."""
        parts = []
        if ps.service_token:
            parts.append(f"serviceToken={ps.service_token}")
        if ps.user_id:
            parts.append(f"userId={ps.user_id}")
        if ps.pass_token:
            parts.append(f"passToken={ps.pass_token}")
        ick = ps.cookies.get("ick") or ps.cookies.get("ICK")
        if ick:
            parts.append(f"ick={ick}")
        # merge remaining
        for k, v in ps.cookies.items():
            if k in ("serviceToken", "userId", "passToken", "ick", "ICK"):
                continue
            parts.append(f"{k}={v}")
        return "; ".join(parts)
