#!/usr/bin/env bash
# tPROJNONE runtime witness (D38 item 3, 2026-11-30): with a project COMPLETED
# and NO free population, the Current-Project box (PLBUILD) renders the
# TWO-LINE pair — "No Project" (getter 36, y-anchor +10) plus
# "(No Free Population)" (getter 40, y-anchor +25) — law
# rewrite/src/ui/projbox.h, docs/re/planets-ui.md S23, working log
# docs/re/_wip_tPROJNONE.md F0-F9.
# Legs:
#   L1 order a Factory on the home world (tPLACE1 choreography) so a project
#      completes and consumes the last free pop (home pop=2, used=1, Factory
#      UPOP=1 -> used==pop at completion; seed-5 probe: pop stays 2 for 40
#      turns, no growth interference);
#   L2 pump NEXT TURN until 'build complete star <home> item 0' logs;
#   L3 re-enter the planet view: the app logs
#      ui planet projectbox "(No Free Population)" (the line-2 witness fires
#      once per rendered string).
# Harness laws honoured: settle to wall-clock t>=80s before the FIRST click
# (r1_adcapture); NEXTTURN escape leg is TWO presses (planet view -> Planets
# -> map, tPLACE-1 trap); PID-only kills; never :9.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tprojnone_shots}
DISP=${DISP:-:97}
rm -rf "$OUT"; mkdir -p "$OUT"
rm -f /tmp/.X97-lock /tmp/.X11-unix/X97 2>/dev/null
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

# --- L1: order a Factory through the tile popup (tPLACE1 choreography) ------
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
X 227 353                     # Build bar (tPLACE1 law: left quarter)
sleep 0.5
X 300 130                     # PLANLIST row 0 == Factory
ORDER_LINE=$(grep 'ui planet project .*ordered' "$OUT/app.log" | tail -1)
echo "ORDER LINE: $ORDER_LINE"
[ -n "$ORDER_LINE" ] || { echo "WITNESS FAIL: order did not land"; kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }

# --- L2/L3: pump days, re-entering the planet view until the PAIR renders.
# "build complete star N item 0" fires for AI colonies too, so the needle is
# POSITIONAL: it must appear AFTER the newest "ui status select Amoroso <orbit>"
# (the home planet view), else another colony's identical box could
# false-positive. tSYSSCR-16: the orbit NUMERAL is now the drawn home orbit
# (0x239af law; seed 5 draws Amoroso II), so the anchor matches the star BASE
# name only — never the numeral (witness health law, research.md S20). ESCAPE DISCIPLINE (run 2 died at turn 30 exactly this way):
# a completion NOTICE is modal over the map; Escape DISMISSES it and the NEXT
# Escape hits the map-quit ("ui quit cause=escape-key-at-bottom", tPF-1d). So
# notices are dismissed ONLY via the OK button rect 275,320-385,345 (center
# 330,332, windows.txt via ships.md:1338) — a click can never quit — and
# Escape is pressed ONLY when the screen oracle says we are off-map: the
# newest "ui screen X -> Y" line's Y must contain "map", else ONE Escape per
# step (planet -> Planets -> map), max 4, abort on quit.
dismissNotices() {  # OK-spot clicks until no new "dismiss (ok)" appears
  local k n0 n1
  for k in 1 2 3 4 5; do
    n0=$(grep -c 'notice dismiss (ok)' "$OUT/app.log")
    X 330 332
    n1=$(grep -c 'notice dismiss (ok)' "$OUT/app.log")
    [ "$n1" = "$n0" ] && return 0
  done
}
onMap() {
  local last; last=$(grep 'ui screen ' "$OUT/app.log" | tail -1)
  case "$last" in *"-> map "*) return 0;; esac
  grep -q 'ui quit cause' "$OUT/app.log" && return 2
  return 1
}
ensureMap() {
  local e rc
  for e in 1 2 3 4; do
    onMap; rc=$?
    [ $rc -ne 1 ] && return $rc
    X key Escape
  done
  onMap
}
FOUND=0
ensureMap || { echo "WITNESS ABORT: could not reach map after order"; kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }
for round in $(seq 1 14); do
  for i in $(seq 1 8); do
    X 510 66                # NEXT TURN (map chrome kNextTurnBtn 474,52..548,82)
  done
  grep -q "ui quit cause" "$OUT/app.log" && { echo "ABORT: quit mid-pump round $round"; kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }
  dismissNotices
  ensureMap || { echo "WITNESS ABORT: off-map round $round"; kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }
  X 553 145                   # STATUS rail -> planets list
  sleep 1
  X 300 100                   # ROW 0 -> home planet view
  # needle AFTER the newest home-planet entry (positional, home-specific)
  if awk '/ui status select Amoroso/{n=NR} /ui planet projectbox "\(No Free Population\)"/{if(NR>n)hit=1} END {exit !hit}' "$OUT/app.log"; then
    FOUND=1; break
  fi
  ensureMap || { echo "WITNESS ABORT: app quit or stuck off-map at round $round"; kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }
done
echo "rounds: $round; pair-witness seen: $FOUND"
[ "$FOUND" = 1 ] || { echo "WITNESS FAIL: pair never rendered in 96 days"; kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }
grep 'ui planet projectbox' "$OUT/app.log" | tail -3
grep 'build complete' "$OUT/app.log" | tail -3
kill $APP $XV 2>/dev/null
echo VERDICT PASS
