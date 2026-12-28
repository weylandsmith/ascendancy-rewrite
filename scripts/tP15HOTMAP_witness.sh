#!/usr/bin/env bash
# tP15-HOTFACE-MAP LIVE WITNESS (task tP15-HOTFACE-MAP, 2026-12-28).
# Proves the PORT's strategic-map control-row hot face against the vendor law:
# the control UNDER THE POINTER repaints its SHAPEFRAME through the palette
# translation blitter so well idx 242 renders as 150 (teal 16,69,77), and a
# TYPE-25 toggle whose layer is ON renders it as 202 (77,60,85).
# Vendor evidence: docs/re/_wip_tP15HOTMAP.md F13..F16 (direct witness
# work/r1/dbg-t434b-a1-20261120-034442/10_ships_screen.png: TOGSHIPS under the
# pointer reads teal 637 px where the previous frame read maroon 708) +
# docs/re/_wip_tP14PANEPIC.md F9 (the console half of the same widget law).
#
# Steps: boot -> load slot 1 -> the campaign MAP screen -> WARP ONLY (no click,
# so no toggle state changes) over the four layer toggles and three spin/zoom
# controls, plus two pointer-parked frames. Census: scripts/tP15HOTMAP_census.py
# Scratch save dir only ($OUT/saves); NEVER mounts game/. Headless Xvfb.
set -u
cd /home/hrethric/projects/ascendancy
OUT=${OUT:-/tmp/p15hotmap}
DISP=${DISP:-:97}
DL=${DISP#:}
rm -f "/tmp/.X${DL}-lock" "/tmp/.X11-unix/X${DL}" 2>/dev/null
mkdir -p "$OUT/saves"
[ -f "$OUT/saves/03.sav" ] || cp work/r1/evidence/tp10shipcmd_repro_03.sav \
    "$OUT/saves/03.sav" 2>/dev/null || true
pkill -x ascendancy 2>/dev/null; sleep 1
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!; sleep 1.5
DISPLAY=$DISP SDL_AUDIODRIVER=dummy timeout 150 ./rewrite/build/ascendancy \
  --ui --data "$PWD" --saves "$OUT/saves" --no-audio >"$OUT/app.log" 2>&1 &
APP=$!
sleep 7
kill -0 $APP 2>/dev/null || { echo "FAIL app died"; tail -5 "$OUT/app.log"; kill $XV; exit 2; }
X()    { DISPLAY=$DISP ./tools/xsend "Ascendancy" click "$@" >>"$OUT/xsend.log" 2>&1; sleep "${W:-1.2}"; }
WARP() { DISPLAY=$DISP ./tools/xsend "Ascendancy" warp "$@" >>"$OUT/xsend.log" 2>&1; sleep 0.5; }
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/xsend.log"; }

X 318 375                       # title LOAD button
X 318 61;  sleep 2              # slot row 1 -> restore -> campaign map
# Park somewhere harmless first (the map field, no control under it).
WARP 240 240; sleep 0.6; shot 01-off
WARP 494 418;  sleep 0.6; shot 02-hover-toglanes     # TOGLANES    479,403-509,433 (ON)
WARP 533 418;  sleep 0.6; shot 03-hover-togempire    # TOGEMPIRE   518,403-548,433 (OFF)
WARP 572 418;  sleep 0.6; shot 04-hover-togships     # TOGSHIPS    557,403-587,433 (ON)
WARP 611 418;  sleep 0.6; shot 05-hover-togcolonies  # TOGCOLONIES 596,403-626,433 (ON)
WARP 486 379;  sleep 0.6; shot 06-hover-rotleft      # ROTLEFT     479,364-494,394 (TYPE 0)
WARP 572 371;  sleep 0.6; shot 07-hover-zoomin       # ZOOMIN      557,364-587,379 (TYPE 0)
WARP 611 379;  sleep 0.6; shot 08-hover-centerholo   # CENTERHOLO  596,364-626,394 (TYPE 0)
WARP 240 240;  sleep 0.6; shot 09-off-again
kill $APP $XV 2>/dev/null
pkill -x ascendancy 2>/dev/null
echo "--- screen log (must stay on the map: no 'ui system view' lines) ---"
grep -cE 'ui system view' "$OUT/app.log" || true
tail -3 "$OUT/app.log"
echo "OUT=$OUT"; ls -la "$OUT"/*.png | awk '{print $5, $9}'
