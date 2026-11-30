#!/usr/bin/env bash
# tPROJ-ETA runtime witness (D38 item 2, 2026-11-30): with a project ORDERED,
# the Current-Project box (PLBUILD, windows.txt 463,8-632,106) must render the
# ETA line — getter(38) "%d day%s until completion" (vendor box body
# 0x3cbb1..0x3d120, law rewrite/src/ui/projbox.h, docs/re/planets-ui.md S22).
# Legs:
#   L1 order a Factory through the tile popup (tPLACE-1 choreography) so the
#      planet has a PENDING project;
#   L2 the box's second line renders and the app logs
#      ui planet projectbox "<n> day(s) until completion";
#   L3 the logged string is the cited format: digits + " day"/" days" +
#      " until completion" (getter 38 + plural pair 28/29).
# Harness laws honoured: settle to wall-clock t>=80s before the FIRST click
# (r1_adcapture), NEXTTURN escape leg is TWO presses (planet view -> Planets
# -> map, tPLACE-1 trap), --campaign must exceed the completion window,
# PID-only kills, never :9.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tprojeta_shots}
DISP=${DISP:-:96}
rm -rf "$OUT"; mkdir -p "$OUT"
rm -f /tmp/.X96-lock /tmp/.X11-unix/X96 2>/dev/null
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
export DISPLAY=$DISP
"$BIN" --ui --campaign 200 --seed 5 >"$OUT/app.log" 2>&1 &
APP=$!
X() { ./tools/xsend "Ascendancy" "$@"; sleep 0.4; }
need() {
  local n=0
  while [ $n -lt 20 ]; do
    grep -q "$1" "$OUT/app.log" 2>/dev/null && return 0
    sleep 0.5; n=$((n+1))
  done
  echo "WITNESS FAIL: no '$1' ($2)" >> "$OUT/app.log"; return 1
}
kill -0 $XV 2>/dev/null || { echo "Xvfb dead at start"; echo VERDICT FAIL; exit 1; }
# settle (wall clock >= 80 s before first click)
T0=$(date +%s)
while [ $(( $(date +%s) - T0 )) -lt 80 ]; do sleep 2; done
X 318 335            # RESUME -> campaign map
X 553 145            # STATUS rail -> planets list
sleep 1
X 300 100            # ROW 0 -> planet view (state 17)
need "ui status select" "row click did not open planet view" || { kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }

# --- order a Factory through the tile popup (tPLACE-1 walk) ------------------
CB_LINE=$(grep 'ui planet home-cb' "$OUT/app.log" | tail -1)
PSIZE=$(echo "$CB_LINE" | sed -n 's/.*size \([0-9]\).*/\1/p')
[ -n "$PSIZE" ] || { echo "no home-cb size"; kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }
CENTERS=$(python3 - "$PSIZE" <<'PY'
import sys
B=[0,0,0,0,4,4,5,0,0,0,0,0,0,0,0,
   0,0,0,4,3,4,5,6,0,0,0,0,0,0,0,
   0,0,0,3,2,3,3,4,5,7,0,0,0,0,0,
   0,1,1,2,2,3,4,5,7,0,0,0,0,0,0,
   1,0,0,0,1,1,2,3,4,5,7,0,0,0,0]
C=[0,0,0,0,2,3,2,0,0,0,0,0,0,0,0,
   0,0,0,1,3,3,3,1,0,0,0,0,0,0,0,
   0,0,0,1,4,4,5,4,4,1,0,0,0,0,0,
   0,0,2,5,6,6,7,6,6,5,2,0,0,0,0,
   3,6,7,8,8,9,8,8,7,6,3,0,0,0,0]
s=int(sys.argv[1]); cum=0
for row in range(15):
    for col in range(B[s*15+row], B[s*15+row]+C[s*15+row]):
        print(410+col*34-row*34, 127+col*17+row*17)
PY
)
BUILD_XY=""
while read -r tx ty; do
  X $tx $ty
  line=$(grep 'ui planet tile' "$OUT/app.log" | tail -1)
  case "$line" in
    *"ids=54"*) BUILD_XY="$tx $ty"; break;;
  esac
done <<< "$CENTERS"
[ -n "$BUILD_XY" ] || { echo "WITNESS FAIL: no BUILD tile (ids=54) found"; kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }
set -- $BUILD_XY
X $1 $2                       # re-open the BUILD popup on the target tile
sleep 0.3
X 227 353                     # Build bar (tPLACE1 law: left quarter 162..477, y 339..367)
sleep 0.5
X 300 130                     # PLANLIST row 0 == Factory
sleep 0.5
ORDER_LINE=$(grep 'ui planet project .*ordered' "$OUT/app.log" | tail -1)
echo "ORDER LINE: $ORDER_LINE"

# --- L2/L3: the box renders the ETA line ------------------------------------
need 'ui planet projectbox "' "no ETA line rendered after ordering" || { kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }
ETA=$(grep -o 'ui planet projectbox "[^"]*"' "$OUT/app.log" | head -1)
echo "ETA LINE: $ETA"
if echo "$ETA" | grep -Eq '"[0-9]+ day(s)? until completion"'; then
  echo "L3 FORMAT OK"
else
  echo "WITNESS FAIL: ETA format not the cited getter(38) shape"; kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1
fi
kill $APP $XV 2>/dev/null
echo VERDICT PASS
