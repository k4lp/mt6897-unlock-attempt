from __future__ import annotations

import json
import time
from pathlib import Path
from typing import Any, Dict, Optional


class SessionStore:
    def __init__(self, path: Path):
        self.path = Path(path)
        self.path.parent.mkdir(parents=True, exist_ok=True)
        self.data: Dict[str, Any] = {}
        if self.path.exists():
            self.data = json.loads(self.path.read_text(encoding="utf-8"))

    def save(self) -> None:
        self.data["saved_at"] = time.strftime("%Y-%m-%dT%H:%M:%S")
        self.path.write_text(json.dumps(self.data, indent=2), encoding="utf-8")

    def update(self, **kwargs: Any) -> None:
        self.data.update(kwargs)
        self.save()

    def get(self, key: str, default: Any = None) -> Any:
        return self.data.get(key, default)
