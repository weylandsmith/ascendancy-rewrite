#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# tP9MUSICCYCLE-3 relaunch loop (t319/r322 pattern): the BREAK lottery is a
# per-attempt coin (docs/re/dosbox-debugger.md t286 law 2 — lethal variant
# prints 'corrupted double-linked list' on the pty). Attempt-1 short-circuit:
# rc=0 => stop; rc=2 => never retry.
set -u
cd "$(dirname "$0")/.."
OUTDIR=work/r1/tP9M3
mkdir -p "$OUTDIR"
for i in 1 2 3 4; do
  echo "=== ATTEMPT $i $(date +%H:%M:%S) ==="
  ~/.hermes/hermes-agent/venv/bin/python scripts/tP9M3_music_session.py \
    --disp 97 --port 55997 --tl 3000 --window 1500 --events 8 \
    > "$OUTDIR/attempt-$i-console.log" 2>&1
  rc=$?
  echo "attempt $i rc=$rc"
  if [ "$rc" -eq 0 ]; then echo "MEASURED — stopping loop"; break; fi
  if [ "$rc" -eq 2 ]; then echo "harness error — NOT retrying"; break; fi
  sleep 5
done
echo "=== LOOP DONE $(date +%H:%M:%S) ==="
