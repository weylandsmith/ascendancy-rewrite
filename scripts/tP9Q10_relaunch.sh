#!/usr/bin/env bash
# tP9-Q10 relaunch loop (tRIG1_relaunch.sh pattern): the BREAK lottery is a
# per-attempt coin; rc=0 => measured, rc=2 => harness error, never retry.
set -u
cd "$(dirname "$0")/.."
OUTDIR=work/r1/tP9Q10
mkdir -p "$OUTDIR"
for i in M1 M2 M3 M4 M5 M6; do
  echo "=== ATTEMPT $i $(date +%H:%M:%S) ==="
  /home/hrethric/tools/revenv/bin/python scripts/tP9Q10_session.py \
    --disp 99 --port 55995 --tl 1200 --cap 5 \
    > "$OUTDIR/attempt-$i-console.log" 2>&1
  rc=$?
  echo "attempt $i rc=$rc"
  if [ "$rc" -eq 0 ]; then echo "MEASURED — stopping loop"; break; fi
  if [ "$rc" -eq 2 ]; then echo "harness error — NOT retrying"; break; fi
  sleep 5
done
echo "=== LOOP DONE $(date +%H:%M:%S) ==="
