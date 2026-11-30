#!/usr/bin/env bash
# tPLB-R2 probe: does the CURRENT tileCenter law (410+34c-34r, 127+17c+17r)
# make a click at the derived pixel hit the cell? seed 5 scratch only.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=/tmp/tplb_r2_probe
DISP=:99
rm -rf "$OUT"; mkdir -p "$OUT"
rm -f /tmp/.X99-lock /tmp/.X11-unix/X99
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
trap 'kill $APP 2>/dev/null; kill $XV 2>/dev/null' EXIT
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --campaign 1 --seed 5 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 4
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 1; }
X 318 335; X 553 145; X 300 100
grep "home-cb" "$OUT/app.log"
X 410 263    # NEW-law center of CB cell 6 -> square popup expected
X 376 246    # NEW-law center of cell 5 (adjacent)
X 547 57     # PLBUILD open
X 200 135    # pick list row 0
X 376 246    # tile click with pick -> project line expected
grep -n "ui planet" "$OUT/app.log"
