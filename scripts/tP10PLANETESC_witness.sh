#!/usr/bin/env bash
# tP10-PLANET-ESCAPE + tP10-ESCPLANET LIVE WITNESS (2026-12-24, corrected
# 2026-12-25). Vendor law (docs/re/_wip_tP10PLANETESC.md F1..F13): Escape at
# state 17 DEFERS the screen pop one pump step so the planet window gets the
# key first. PLANETALLOC's ESC arm 0x3ad05 hides the PLANLIST first, the
# PLSQUARE popup second, and when both are closed QUEUES msg type 3 (0x3ad4c)
# which the queue runner's case-3 arm 0x55ead turns into ONE screen pop
# (call 0x57020, edx=-1) — the same pop every other screen takes.
# Legs (each asserts its OWN log line, tPF-9 per-leg law):
#   L1 open planet view (state 17)
#   L2 PLBUILD -> project list open; ESC -> list closes, NO screen pop
#   L3 PLRES panel -> square popup open;  ESC -> popup closes, NO screen pop
#   L4 idle planet screen;             ESC -> POPS 17 -> 16 (user law + 0x55ead)
# Screenshots -> $OUT for native-vision grading.
# Exit 0 = all legs pass; 1 = a leg failed (port deviates); 2 = harness fail.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tp10_esc_shots}
DISP=${DISP:-:96}
rm -rf "$OUT"; mkdir -p "$OUT"
rm -f /tmp/.X96-lock /tmp/.X11-unix/X96 2>/dev/null
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP "$BIN" --ui --campaign 1 --seed 5 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
kill -0 $APP 2>/dev/null || { echo "HARNESS FAIL: app died at boot"; tail -5 "$OUT/app.log"; kill $XV; exit 2; }
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; }
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 1; }
KEY() { DISPLAY=$DISP ./tools/xsend "Ascendancy" key "$@"; sleep 1; }
pass=1

# --- L1 nav: RESUME -> STATUS rail -> row 0 -> planet view (same nav as t406)
X 318 335
X 553 145
X 300 175
shot l1-planet-view
grep -q "ui status select .* -> planet view (state 17)" "$OUT/app.log" \
  && echo "PASS L1 planet view open" || { echo "FAIL L1 no planet view"; pass=0; }

# --- L2 project list + ESC
N0=$(grep -c "ui screen " "$OUT/app.log")
X 540 55                       # PLBUILD panel -> project list
shot l2-list-open
grep -q "ui planet project-list open" "$OUT/app.log" \
  && echo "ok L2 list opened" || { echo "FAIL L2 list never opened"; pass=0; }
KEY Escape
shot l2-after-esc
grep -q "ui planet project-list closed (esc)" "$OUT/app.log" \
  && echo "ok L2 esc closed the list" || { echo "FAIL L2 esc did not close list"; pass=0; }
N1=$(grep -c "ui screen " "$OUT/app.log")
[ "$N1" = "$N0" ] && echo "ok L2 no screen pop" \
  || { echo "FAIL L2 ESC POPPED THE SCREEN ($N0 -> $N1)"; pass=0; }

# --- L3 square popup + ESC
X 60 56                        # PLRES panel rect (7,7)-(114,106) -> popup
shot l3-popup-open
if grep -q "ui planet popup " "$OUT/app.log"; then
  echo "ok L3 popup opened"
  KEY Escape
  shot l3-after-esc
  grep -q "ui planet popup dismissed (esc)" "$OUT/app.log" \
    && echo "ok L3 esc closed the popup" || { echo "FAIL L3 esc left popup"; pass=0; }
  N2=$(grep -c "ui screen " "$OUT/app.log")
  [ "$N2" = "$N0" ] && echo "ok L3 no screen pop" \
    || { echo "FAIL L3 ESC POPPED THE SCREEN ($N0 -> $N2)"; pass=0; }
else
  echo "FAIL L3 popup never opened (nav geometry?)"; pass=0
fi

# --- L4 idle planet screen + ESC  (tP10-ESCPLANET: must POP one level)
N3=$(grep -c "ui screen " "$OUT/app.log")
KEY Escape
shot l4-idle-esc
N4=$(grep -c "ui screen " "$OUT/app.log")
if [ "$N4" -gt "$N3" ]; then
  echo "ok L4 idle Escape popped the screen ($(grep 'ui screen ' "$OUT/app.log" | tail -1))"
else
  echo "FAIL L4 idle Escape did NOT pop the screen ($N3 -> $N4)"; pass=0
fi
grep -q "ui escape inert on planet screen" "$OUT/app.log" \
  && { echo "FAIL L4 the inert leg is still live"; pass=0; } \
  || echo "ok L4 no inert leg"

kill $APP 2>/dev/null; kill $XV 2>/dev/null
[ $pass = 1 ] && echo VERDICT PASS || echo VERDICT FAIL
[ $pass = 1 ]
