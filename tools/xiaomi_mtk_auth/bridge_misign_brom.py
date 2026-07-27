"""Single-shot BROM SLA capture through Xiaomi account_auth.

The bridge deliberately returns failure after BROM validates the remote
signature.  That prevents mtkclient from uploading DA bytes or reaching
storage access.
"""

from __future__ import annotations

import hashlib
import json
import struct
import sys
from datetime import datetime
from pathlib import Path


# ---------------------------------------------------------------------------
# Run the proven duchamp loader path with a one-shot online SLA handler.
# ---------------------------------------------------------------------------
def main() -> int:
    workspace = Path(__file__).resolve().parents[2]
    mtk_root = Path(r"C:\mtkclient")
    loader = workspace / "tools" / "duchamp_kit" / "DA_DUCHAMP_OS1.0.12.0.bin"
    preloader = workspace / "tools" / "duchamp_kit" / "preloader_duchamp.bin"
    output_dir = workspace / "tools" / "xiaomi_mtk_auth" / "out"

    for required in (mtk_root / "mtk.py", loader, preloader):
        if not required.is_file():
            raise SystemExit(f"Required file is missing: {required}")

    output_dir.mkdir(parents=True, exist_ok=True)
    timestamp = datetime.now().strftime("%M-%H-%d-%m-%Y")
    artifact_prefix = output_dir / f"{timestamp}-original-misign-brom"

    sys.path.insert(0, str(mtk_root))
    from mtkclient.Library.mtk_preloader import Preloader
    import mtk as mtk_cli

    def online_sla_then_stop(self, func=None, isbrom: bool = True) -> bool:
        result = {
            "timestamp": datetime.now().astimezone().isoformat(),
            "mode": "brom_sla_original_misign",
            "is_brom": bool(isbrom),
            "da_upload_allowed": False,
            "storage_access_allowed": False,
        }

        if not isbrom:
            result["error"] = "Unexpected non-BROM SLA request"
            artifact_prefix.with_suffix(".json").write_text(
                json.dumps(result, indent=2), encoding="utf-8"
            )
            return False

        if not self.echo(self.Cmd.SLA.value):
            result["error"] = "BROM rejected SLA command"
            artifact_prefix.with_suffix(".json").write_text(
                json.dumps(result, indent=2), encoding="utf-8"
            )
            return False

        initial_status = self.rword()
        result["initial_status"] = int(initial_status)
        if initial_status == 0x7017:
            print("[misign] BROM XML initialization probe completed (0x7017).")
            return True
        if initial_status > 0xFF:
            result["error"] = f"BROM SLA setup status 0x{initial_status:04x}"
            artifact_prefix.with_suffix(".json").write_text(
                json.dumps(result, indent=2), encoding="utf-8"
            )
            return False

        challenge_length = self.rdword()
        challenge = self.rbyte(challenge_length)
        result["challenge_length"] = len(challenge)
        result["challenge_sha256"] = hashlib.sha256(challenge).hexdigest()
        artifact_prefix.with_name(artifact_prefix.name + "-challenge.bin").write_bytes(
            challenge
        )
        artifact_prefix.with_suffix(".json").write_text(
            json.dumps(result, indent=2), encoding="utf-8"
        )
        print(
            f"[misign] Captured BROM challenge: {len(challenge)} bytes, "
            f"sha256={result['challenge_sha256']}"
        )

        def read_exact(stream, length: int) -> bytes:
            data = bytearray()
            while len(data) < length:
                chunk = stream.read(length - len(data))
                if not chunk:
                    raise EOFError("Xiaomi signer pipe closed early")
                data.extend(chunk)
            return bytes(data)

        try:
            with open(r"\\.\pipe\misignserver", "r+b", buffering=0) as signer:
                signer.write(struct.pack("<I", 1))
                signer.write(struct.pack("<I", len(challenge)))
                signer.write(challenge)
                signer.flush()
                signature_length = struct.unpack("<I", read_exact(signer, 4))[0]
                signature = read_exact(signer, signature_length)
        except Exception as error:
            result["error"] = f"Xiaomi signer pipe failed: {error}"
            artifact_prefix.with_suffix(".json").write_text(
                json.dumps(result, indent=2), encoding="utf-8"
            )
            print(f"[misign] {result['error']}")
            return False

        result["signature_length"] = len(signature)
        result["signature_sha256"] = hashlib.sha256(signature).hexdigest()
        if not signature:
            result["remote_signature_received"] = False
            result["error"] = "Original Xiaomi signer returned an empty response"
            artifact_prefix.with_suffix(".json").write_text(
                json.dumps(result, indent=2), encoding="utf-8"
            )
            print(f"[misign] {result['error']}")
            return False

        result["remote_signature_received"] = True
        artifact_prefix.with_name(artifact_prefix.name + "-signature.bin").write_bytes(
            signature
        )
        print(
            f"[misign] Original signer returned {len(signature)} bytes, "
            f"sha256={result['signature_sha256']}"
        )

        self.usbwrite(struct.pack("<I", len(signature)))
        requested_length = self.rdword()
        length_status = self.rword()
        result["brom_requested_signature_length"] = int(requested_length)
        result["brom_length_status"] = int(length_status)
        if requested_length != len(signature) or length_status > 0xFF:
            result["brom_signature_accepted"] = False
            result["error"] = "BROM rejected the remote signature length"
            artifact_prefix.with_suffix(".json").write_text(
                json.dumps(result, indent=2), encoding="utf-8"
            )
            return False

        self.usbwrite(signature)
        final_status = self.rdword()
        result["brom_final_status"] = int(final_status)
        result["brom_signature_accepted"] = final_status < 0xFF
        result["intentional_stop_before_da_upload"] = True
        artifact_prefix.with_suffix(".json").write_text(
            json.dumps(result, indent=2), encoding="utf-8"
        )
        print(
            "[misign] BROM signature status="
            f"0x{final_status:08x}; stopping before DA upload by design."
        )
        return False

    Preloader.handle_sla = online_sla_then_stop
    sys.argv = [
        "mtk.py",
        "printgpt",
        "--loader",
        str(loader),
        "--preloader",
        str(preloader),
        "--skipwdt",
        "--debugmode",
    ]
    return int(mtk_cli.main() or 0)


# End single-shot duchamp BROM/SLA bridge.


if __name__ == "__main__":
    raise SystemExit(main())
