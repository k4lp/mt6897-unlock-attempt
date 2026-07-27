"""Crypto primitives traced from account_auth.exe.

The flash API uses two signatures:
  - ``sign``: empty-key HMAC-SHA1 hex over ``POST\\n<path>\\n<plain form>``
  - ``signature``: raw SHA1 over the encrypted transport canonical string

Every plain form value, including ``sign``, is AES-128-CBC encrypted with the
base64-decoded ``ssecurity`` and IV ``0102030405060708`` before POSTing.
"""

from __future__ import annotations

import base64
import hashlib
import hmac
from typing import Any, Dict, Mapping
from urllib.parse import quote_from_bytes

from Crypto.Cipher import AES
from Crypto.Util.Padding import pad, unpad


API_IV = b"0102030405060708"


def b64decode_padded(data: str) -> bytes:
    s = data.strip().replace("-", "+").replace("_", "/")
    pad = (-len(s)) % 4
    if pad:
        s += "=" * pad
    return base64.b64decode(s)


def b64encode(data: bytes) -> str:
    return base64.b64encode(data).decode("ascii")


def join_params(params: Mapping[str, Any], *, sort: bool = True) -> str:
    """Canonical joined string used before signing (joinedStr)."""
    items = [(str(k), "" if v is None else str(v)) for k, v in params.items()]
    if sort:
        items.sort(key=lambda kv: kv[0])
    return "&".join(f"{k}={v}" for k, v in items)


def form_body(params: Mapping[str, Any], *, sort: bool = True) -> str:
    items = [(str(k), b"" if v is None else v) for k, v in params.items()]
    if sort:
        items.sort(key=lambda kv: kv[0])
    encoded = []
    for key, value in items:
        value_bytes = value if isinstance(value, bytes) else str(value).encode("utf-8")
        encoded.append(
            f"{quote_from_bytes(key.encode('utf-8'), safe='')}="
            f"{quote_from_bytes(value_bytes, safe='')}"
        )
    return "&".join(encoded)


def api_inner_sign(path: str, params: Mapping[str, Any]) -> tuple[str, str]:
    """Return account_auth's lowercase HMAC-SHA1 ``sign`` and canonical text."""
    canonical = f"POST\n{path}\n{join_params(params, sort=True)}"
    signature = hmac.new(b"", canonical.encode("utf-8"), hashlib.sha1).hexdigest()
    return signature, canonical


def encrypt_api_value(value: Any, ssecurity: str) -> str:
    """AES/Base64 transform used on every outer request value."""
    key = b64decode_padded(ssecurity)
    if len(key) != 16:
        raise ValueError(f"ssecurity decoded to {len(key)} bytes; account_auth requires 16")
    plaintext = ("" if value is None else str(value)).encode("utf-8")
    ciphertext = AES.new(key, AES.MODE_CBC, API_IV).encrypt(pad(plaintext, AES.block_size))
    return b64encode(ciphertext)


def decrypt_api_value(value: str, ssecurity: str) -> bytes:
    """Reverse the AES/Base64 response transform used by account_auth."""
    key = b64decode_padded(ssecurity)
    if len(key) != 16:
        raise ValueError(f"ssecurity decoded to {len(key)} bytes; account_auth requires 16")
    ciphertext = b64decode_padded(value)
    plaintext = AES.new(key, AES.MODE_CBC, API_IV).decrypt(ciphertext)
    return unpad(plaintext, AES.block_size)


def build_api_request(
    path: str,
    params: Mapping[str, Any],
    ssecurity: str,
) -> tuple[Dict[str, Any], str, str]:
    """Build the exact encrypted form map posted by account_auth.exe."""
    plain = {str(k): ("" if v is None else str(v)) for k, v in params.items()}
    plain.pop("sign", None)
    plain.pop("signature", None)
    inner_signature, inner_canonical = api_inner_sign(path, plain)
    plain["sign"] = inner_signature

    encrypted = {key: encrypt_api_value(value, ssecurity) for key, value in plain.items()}
    transport_canonical = f"POST&{path}&{join_params(encrypted, sort=True)}&{ssecurity}"
    encrypted["signature"] = hashlib.sha1(
        transport_canonical.encode("utf-8")
    ).digest()
    return encrypted, inner_canonical, transport_canonical


def sign_params(
    params: Mapping[str, Any],
    ssecurity: str,
    *,
    algo: str = "sha1",
    key_mode: str = "ssecurity_b64",
) -> Dict[str, str]:
    """Legacy probe helper retained for reproducibility of earlier experiments.

    key_mode:
      - ssecurity_b64: HMAC key = base64decode(ssecurity)  [classic unlock]
      - ssecurity_raw: HMAC key = ssecurity utf-8 bytes
      - app_salt: HMAC key = miui_unlocktool_client||ssecurity (fallback)
    """
    work = {str(k): ("" if v is None else str(v)) for k, v in params.items()}
    work.pop("sign", None)
    work.pop("signature", None)
    work.pop("clientSign", None)

    joined = join_params(work, sort=True)

    if key_mode == "ssecurity_b64":
        try:
            key = b64decode_padded(ssecurity)
        except Exception:
            key = ssecurity.encode("utf-8")
    elif key_mode == "ssecurity_raw":
        key = ssecurity.encode("utf-8")
    else:
        key = ("miui_unlocktool_client" + ssecurity).encode("utf-8")

    algo = algo.lower()
    if algo == "sha1":
        dig = hmac.new(key, joined.encode("utf-8"), hashlib.sha1).digest()
    elif algo == "sha256":
        dig = hmac.new(key, joined.encode("utf-8"), hashlib.sha256).digest()
    elif algo == "sha512":
        dig = hmac.new(key, joined.encode("utf-8"), hashlib.sha512).digest()
    else:
        raise ValueError(f"unsupported algo {algo}")

    sig = b64encode(dig)
    out = dict(work)
    out["signature"] = sig
    out["sign"] = sig
    out["clientSign"] = sig
    out["_joinedStr"] = joined  # debug only; strip before POST
    return out


def md5_hex(s: str) -> str:
    return hashlib.md5(s.encode("utf-8")).hexdigest().upper()


def sha1_hex(data: bytes) -> str:
    return hashlib.sha1(data).hexdigest()
