#!/usr/bin/env bash
# tRIG-1 phase-A relaunch loop (tP9M3_relaunch.sh pattern): the BREAK lottery
# is a per-attempt coin; rc=0 => stop, rc=2 => harness error, never retry.
set -u
cd "$(dirname "$0")/.."
OUTDIR=work/r1/tRIG1-A
mkdir -p "$OUTDIR"
for i in 1 2 3 4; do
  echo "=== ATTEMPT $i $(date +%H:%M:%S) ==="
  /home/hrethric/tools/revenv/bin/python scripts/tRIG1_session.py \
    --phase A --disp 98 --port 55991 --tl 900 --stops 2 \
    > "$OUTDIR/attempt-$i-console.log" 2>&1
  rc=$?
  echo "attempt $i rc=$rc"
  if [ "$rc" -eq 0 ]; then echo "MEASURED — stopping loop"; break; fi
  if [ "$rc" -eq 2 ]; then echo "harness error — NOT retrying"; break; fi
  sleep 5
done
echo "=== LOOP DONE $(date +%H:%M:%S) ==="
