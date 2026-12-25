#!/usr/bin/env bash
# tP10-SHIPBGR witness: reach the SHIP DESIGN screen by the FLEET-ROW route
# (right-press on a fleet row body -> 0x51f5d opens SHIPDESSCREEN, ui.cpp
# FleetRightPress::OpenDesign) and screenshot it, so the GIZLIST rail can be
# censused against the vendor law in docs/re/_wip_tP10SHIPBGR.md F2.
#
# WHY THIS ROUTE: the t631-SHIPBUILD2-R1W route drives through the PLANET
# screen, and since tP10-PLANET-ESCAPE (commit 583ccdc9) Escape there closes
# only the open popup and NEVER pops the screen (vendor 0x54e96 gates state
# 0x11 out of the pop 0x57020), so that driver's to_map() loop wedges. The
# fleet route needs no research and no build: --dbg-fleet-home
# (main.cpp:154, tSYSSCR-9h witness hook) installs one ship at the player's
# home star at turn 0.
set -u
cd "$(dirname "$0")/.."
OUT=${OUT:-/tmp/pbgr}
DISP=${DISP:-:95}
rm -rf "$OUT"; mkdir -p "$OUT/saves"
pkill -x ascendancy 2>/dev/null || true
sleep 1
DISPLAY=$DISP xdpyinfo >/dev/null 2>&1 || { echo "NO DISPLAY $DISP"; exit 2; }
DISPLAY=$DISP SDL_AUDIODRIVER=dummy ./rewrite/build/ascendancy --ui --seed 5 \
  --no-audio --dbg-fleet-home --saves "$OUT/saves" >"$OUT/app.log" 2>&1 &
APP=$!
sleep 5
kill -0 $APP 2>/dev/null || { echo "FAIL: app died at boot"; tail -5 "$OUT/app.log"; exit 2; }
X()  { DISPLAY=$DISP ./tools/xsend "Ascendancy" click "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-1.2}"; }
XR() { DISPLAY=$DISP ./tools/xsend "Ascendancy" click3 "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-1.5}"; }
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/xsend.log"; }

X 320 60                # neutral first click (first-click-dropped law)
X 318 295               # FRESHGAME -> race config
X 566 422               # BEGIN NEW GAME
WAIT=3 X 320 450        # dismiss race intro -> map
X 553 169               # rail FLEET (windows.txt 474,169-632,199)
shot 01-fleet
XR 300 100              # right-press the fleet row-0 body (band top 47, pitch 106)
shot 02-design
WAIT=1 X 558 22         # HULL tab (524,7-593,37 centre 558,22) -> repaint
shot 03-hull
kill $APP 2>/dev/null
echo "--- app log tail ---"
grep -vE "^sent " "$OUT/app.log" | tail -8
echo "--- design opened? ---"
grep -c "ui ship-design open" "$OUT/app.log" || true
echo DONE out=$OUT
