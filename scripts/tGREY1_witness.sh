#!/usr/bin/env bash
# tGREY-1 WITNESS (D37 item 3): planet view must show the PLANET PICTURE
# through the tile grid — the flat per-cell pal-150 fill is deleted
# (docs/re/_wip_tGREY1.md). Choreography = tPOPUPLAYOUT_witness.sh facts:
# seed 5, --species 0, RESUME -> STATUS rail -> row 0; TWO-pop escape chain
# is NOT needed here (one screen). Graded by scripts/tGREY1_census.py
# (flat conv150 fraction inside the grid box + class-pen px survival).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
PY=${PY:-$HOME/tools/revenv/bin/python}
OUT=${OUT:-/tmp/tgrey1_shots}
DISP=${DISP:-:99}
rm -rf "$OUT"; mkdir -p "$OUT"
rm -f /tmp/.X99-lock /tmp/.X11-unix/X99
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
trap 'kill $APP 2>/dev/null; kill $XV 2>/dev/null' EXIT
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 --species 0 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 4
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 1; }
shot() { sleep 0.3; DISPLAY=$DISP import -window root -crop 640x480+0+0 +repage "$OUT/$1.png" 2>>"$OUT/app.log"; }
fail() { echo "FAIL  $1"; shot final; echo VERDICT FAIL; exit 1; }

X 318 335            # RESUME -> campaign map
X 553 145            # STATUS rail
X 300 100            # row 0 -> home planet view
shot planet
# Grid box (F6 logical field over the seed-5 size-2 lattice; centres
# x 410+34c-34r, y 127+17c+17r — the box covers all valid cells).
$PY scripts/tGREY1_census.py "$OUT/planet.png" 250 150 580 420 --max-flat 0.05 \
    || fail "flat-fill census"
echo VERDICT PASS
