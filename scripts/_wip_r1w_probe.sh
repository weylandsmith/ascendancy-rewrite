#!/usr/bin/env bash
# THROWAWAY PROBE (t631-SHIPBUILD2-R1W): what does the project list offer the
# home planet at turn 1, and can the Ship row be reached without a debug hook?
# Prints the planlist option ids and the planet-view log lines. Seed from $1.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/r1w_probe}
DISP=${DISP:-:97}
SEED=${1:-5}
TURNS=${2:-0}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed "$SEED" --no-audio ${EXTRA:-} >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.35; }
X 318 335            # RESUME -> campaign map
sleep 1
for i in $(seq 1 "$TURNS"); do X 511 67; done
X 553 145            # STATUS rail
sleep 0.6
X 300 100            # row 0 -> home planet view
sleep 0.6
X 547 57             # PLBUILD -> project list
sleep 0.6
DISPLAY=$DISP import -window root "$OUT/planet-list.png" 2>>"$OUT/app.log"
grep -E "ui planlist opts|ui home star|ui status select|ui planet" "$OUT/app.log" | tail -12
kill $APP 2>/dev/null; kill $XV 2>/dev/null
echo DONE seed=$SEED turns=$TURNS
