#!/usr/bin/env bash
# tP14-HOTFACE LIVE WITNESS (task tP14-PRESSEDFACE, 2026-12-28).
# Proves the port's system-console HOT FACE against the vendor law measured in
# docs/re/_wip_tP14PANEPIC.md F9: the console button UNDER THE POINTER repaints
# its SHAPEFRAME with well idx 242 -> 150 (navy (12,32,48) -> teal (16,69,77)),
# and goes cold the moment the pointer leaves. The face is NOT a pane-mode or
# pressed face (F9.1: the vendor keeps BOTH pane buttons cold with the mode
# unchanged whenever the pointer is off them).
#
# Steps: boot -> load slot 1 -> home star system view -> WARP (no click) over
# My^Items / Other^Items / BATROTLEFT / TOGGRID, and park the pointer OFF all
# buttons. Census script: scripts/tP14HOTFACE_census.py.
#
# Scratch save dir only ($OUT/saves); NEVER mounts game/. Headless Xvfb.
set -u
cd /home/hrethric/projects/ascendancy
OUT=${OUT:-/tmp/p14hot}
DISP=${DISP:-:97}
# The Xvfb lock/socket name follows DISP; leaving a stale lock makes Xvfb
# silently fail and the run dies with "no home star diag" (measured).
DL=${DISP#:}
rm -f "/tmp/.X${DL}-lock" "/tmp/.X11-unix/X${DL}" 2>/dev/null
mkdir -p "$OUT/saves"
# The save slot the witness navigates from (slot 03.sav: Crell, day 391,
# species 19 — the tP13 playtest save). Copy it in rather than depending on a
# previous run's scratch dir.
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
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/app.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
echo "HOME STAR PX: $HS"
[ -z "$HS" ] && { echo "FAIL no home star diag"; kill $APP $XV; exit 2; }
WARP "${HS%,*}" "${HS#*,}"
X "${HS%,*}" "${HS#*,}"; sleep 1
grep -E 'ui system view' "$OUT/app.log" | tail -2

# --- the witness: WARP ONLY (no click) so the pane mode never changes -------
WARP 300 300;  sleep 0.6; shot 01-off            # pointer off every button
WARP 513 118;  sleep 0.6; shot 02-hover-myitems  # My^Items  rect 479,103-548,133
WARP 591 118;  sleep 0.6; shot 03-hover-other    # Other^Items 557,103-626,133
WARP 486 418;  sleep 0.6; shot 04-hover-rotleft  # BATROTLEFT  479,403-493,433
WARP 533 410;  sleep 0.6; shot 05-hover-zoomin   # BATZOOMIN   518,403-548,418
WARP 572 418;  sleep 0.6; shot 06-hover-toggrid  # TOGGRID     557,403-587,433 (ON)
WARP 611 418;  sleep 0.6; shot 07-hover-togelev  # TOGELEV     596,403-626,433
WARP 500 70;   sleep 0.6; shot 08-hover-pass     # Pass        479,55-522,85
WARP 300 300;  sleep 0.6; shot 09-off-again      # pointer away again
WARP 591 118;  sleep 0.6; shot 10-hover-other-2  # back to Other^Items
kill $APP $XV 2>/dev/null
pkill -x ascendancy 2>/dev/null
echo "--- pane mode log (must stay mode 1: warps only, no clicks) ---"
grep -E 'ui sysview pane|ui system view' "$OUT/app.log" | tail -6
echo "OUT=$OUT"; ls -la "$OUT"/*.png | awk '{print $5, $9}'
