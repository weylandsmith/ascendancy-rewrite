#!/usr/bin/env bash
# tP10-SHIPCMD F1 REPRO (durable driver, D48 L1/L3 witness).
#
# Boots the port onto the USER'S OWN save (work/r1/evidence/
# tp10shipcmd_repro_03.sav, 'CSAV' v4, day 391, ship "Enterprise", star
# "Crell"), enters the Crell system view, and exercises the D48 legs in order,
# logging every port diagnostic + a screenshot per step:
#   S1 title LOAD -> slot row -> enters the saved game (tP10-LOAD law)
#   S2 map click on the home star (Crell) -> system view
#   S3 click the right-hand fleet-list row (D48 L1 second half)
#   S4 click the ship sprite in the field (D48 L1 first half) at $SHIPXY
#   S5 click a planet dot with a ship selected (D48 L3 move-to-object)
#   S6 right-click (D48 L5 cancel)
# Usage: SHIPXY=500,300 [PLANETXY=430,250] bash scripts/tP10SHIPCMD_repro.sh
set -u
cd /home/hrethric/projects/ascendancy
OUT=${OUT:-/tmp/tp10sc}
BIN=./rewrite/build/ascendancy
DISP=${DISP:-:97}
SHIPXY=${SHIPXY:-}
PLANETXY=${PLANETXY:-}
rm -rf "$OUT"; mkdir -p "$OUT/saves"
cp work/r1/evidence/tp10shipcmd_repro_03.sav "$OUT/saves/03.sav"
pkill -x ascendancy 2>/dev/null || true
rm -f /tmp/.X${DISP#:}-lock /tmp/.X11-unix/X${DISP#:}
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1.5
DISPLAY=$DISP SDL_AUDIODRIVER=dummy timeout 180 "$BIN" --ui --data "$PWD" \
  --saves "$OUT/saves" --seed 5 --no-audio >"$OUT/a.log" 2>&1 &
APP=$!
sleep 7
kill -0 $APP 2>/dev/null || { echo "FAIL: app died at boot"; tail -20 "$OUT/a.log"; exit 2; }
X()  { DISPLAY=$DISP ./tools/xsend "Ascendancy" click "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-1.2}"; }
XR() { DISPLAY=$DISP ./tools/xsend "Ascendancy" click3 "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-1.2}"; }
XW() { DISPLAY=$DISP ./tools/xsend "Ascendancy" warp "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-0.6}"; }
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/xsend.log"; }
step() { echo; echo "=== $* ==="; }

step "S1 title LOAD -> slot row 1"
X 318 375;  shot 01-loadscreen
X 318 61;   shot 02-entered
grep -nE "load restore|ui title load pick|ui home star" "$OUT/a.log" | tail -4

step "S2 map click home star -> system view"
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/a.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
HX=${HS%,*}; HY=${HS#*,}
echo "home star pixel: $HX,$HY"
X "$HX" "$HY"; shot 03-sysview
grep -nE "ui system view" "$OUT/a.log" | tail -2

step "S3 fleet-list row click (D48 L1b)"
X 553 200; shot 04-rowclick
grep -nE "ui sysview row|ui system select" "$OUT/a.log" | tail -3

step "S4 field ship-sprite click (D48 L1a) at ${SHIPXY:-none}"
if [ -n "$SHIPXY" ]; then X "${SHIPXY%,*}" "${SHIPXY#*,}"; shot 05-shipclick
  grep -nE "ui system select ship|not selectable|ui sysview hover" "$OUT/a.log" | tail -4
fi

step "S5 planet click with a ship selected (D48 L3)"
if [ -n "$PLANETXY" ]; then X "${PLANETXY%,*}" "${PLANETXY#*,}"; shot 06-planetclick
  grep -nE "ui ship order|ui system select dot|planet view" "$OUT/a.log" | tail -4
fi

step "S6 right-click (D48 L5)"
XR 500 250; shot 07-rightclick
grep -nE "ui system|ui ship order" "$OUT/a.log" | tail -3

kill $APP $XV 2>/dev/null
echo; echo "OUT=$OUT"
