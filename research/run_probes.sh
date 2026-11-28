#!/usr/bin/env bash
# Runs probes back to back. Each probe waits for its own power cycle, so the
# phone is plugged in once per "=== starting ===" line, not once for the queue.
set -u
cd "$(dirname "$0")" || exit 1
PY=${PY:-python}
for p in "$@"; do
  echo "=== starting $p at $(date +%H:%M:%S) - power cycle the phone now ==="
  "$PY" "$p"
  echo "=== $p finished (exit $?) at $(date +%H:%M:%S) ==="
  sleep 2
done
echo "=== queue empty ==="
