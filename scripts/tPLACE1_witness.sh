#!/usr/bin/env bash
# tPLACE-1 witness (D38 item 4, 2026-11-30): the human build order must RECORD
# the clicked square at order time (UI msg 0x1c01 -> fn 0x38840 cmd2 leg
# 0x3b482 passes the widget cell; writer 0x38af5/0x38b12 stores it into +0x52)
# and carry it to COMPLETION (completion tail 0x3913d reads +0x52, 0x3917a
# activates that slot, 0x39290 resets it) — so the structure stands on the
# square the player picked. The D38 defect: it stood on a different one, which
# also loses the terrain boost (class 2 red = Factory IND, 3 green = Agriplot
# PROS, 4 blue = Laboratory RES; income-law.md S8 + planets-ui.md S14).
#
# Flow (Xvfb, PID-only kills, never :9): RESUME -> STATUS -> row 0 (planet view
# state 17) -> walk tile centres to the first BUILD-popup (ids=54) cell -> Build
# bar -> PLANLIST row 0 (Factory) -> the armed-cell order logs
#   "ui planet project <planet> Factory (ordered armed cell N class C)"
# -> advance days (NEXT TURN) until
#   "build complete star S item 0 cell N"
# -> assert the completed cell == the ordered cell, and that the class in the
#    log matches the app's OWN terrain array line.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tplace1_shots}
DISP=${DISP:-:97}
DAYS=${DAYS:-140}   # Factory cost 30 at IND ~1/turn; --campaign cap must exceed it
rm -rf "$OUT"; mkdir -p "$OUT"
rm -f /tmp/.X97-lock /tmp/.X11-unix/X97 2>/dev/null
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
export DISPLAY=$DISP
"$BIN" --ui --campaign $((DAYS+20)) --seed 5 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
shot() {
  local g; g=$(./tools/winpos "Ascendancy") || { echo "winpos FAIL $1" >>"$OUT/app.log"; return 1; }
  local X=${g%% *} rest=${g#* }; local Y=${rest%% *} rest2=${rest#* }; local W=${rest2%% *} rest3=${rest2#* }; local H=${rest3%% *}
  [ "$W" = 640 ] && [ "$H" = 480 ] || { echo "shot FAIL $1 geometry $g" >>"$OUT/app.log"; return 1; }
  timeout 15 import -window root -crop "${W}x${H}+${X}+${Y}" +repage "$OUT/$1.png" 2>>"$OUT/app.log"
}
X() { ./tools/xsend "Ascendancy" "$@"; sleep 0.4; }
need() {
  local n=0
  while [ $n -lt 6 ]; do
    grep -q "$1" "$OUT/app.log" 2>/dev/null && return 0
    sleep 0.5; n=$((n+1))
  done
  echo "WITNESS FAIL: no '$1' ($2)" >> "$OUT/app.log"; return 1
}
kill -0 $XV 2>/dev/null || { echo "WITNESS FAIL: Xvfb dead at start" >>"$OUT/app.log"; exit 1; }
X 318 335            # RESUME -> campaign map
X 553 145            # STATUS rail -> planets list
sleep 1
X 300 100            # ROW 0 band -> planet view (state 17)
need "ui status select" "row click did not open planet view" || { kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }

# --- find a BUILD-eligible tile (adjacent empty -> popup ids contain 54) ----
CB_LINE=$(grep 'ui planet home-cb' "$OUT/app.log" | tail -1)
PSIZE=$(echo "$CB_LINE" | sed -n 's/.*size \([0-9]\).*/\1/p')
[ -n "$PSIZE" ] || { echo "WITNESS FAIL: no size in home-cb line" >>"$OUT/app.log"; kill $APP $XV 2>/dev/null; exit 1; }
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
[ -n "$BUILD_XY" ] || { echo "WITNESS FAIL: no BUILD tile found" >>"$OUT/app.log"; kill $APP $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }
TILE_LINE=$(grep 'ui planet tile' "$OUT/app.log" | tail -1)
echo "TILE LINE: $TILE_LINE" >> "$OUT/app.log"
set -- $BUILD_XY
X $1 $2                       # re-open the BUILD popup on the target tile
sleep 0.3
shot popup-build
X 227 353                     # Build bar (left quarter of 162..477, y 339..367)
sleep 0.5
shot list-open
X 300 130                     # PLANLIST row 0 == Factory
sleep 0.5
shot after-order
ORDER_LINE=$(grep 'ui planet project .*ordered' "$OUT/app.log" | tail -1)
echo "ORDER LINE: $ORDER_LINE" >> "$OUT/app.log"

# --- advance to completion --------------------------------------------------
# NEXTTURN's STATE is "1 1" (map-only, ui.cpp kNextTurnBtn gate), so leave the
# planet view first (escapeToMap law) before pumping days.
X key Escape        # planet view -> Planets (the vendor returns to the OPENER)
sleep 0.5
X key Escape        # Planets -> map (NEXTTURN is map-only)
sleep 0.5
for i in $(seq 1 "$DAYS"); do
  grep -q "build complete" "$OUT/app.log" && break
  X 510 66                    # NEXT TURN (gate.sh law)
done
DONE_LINE=$(grep 'build complete' "$OUT/app.log" | tail -1)
echo "DONE LINE: $DONE_LINE" >> "$OUT/app.log"
shot completed

pass=1
echo "$ORDER_LINE" | grep -q "ordered" \
  && echo "PASS  the armed-cell order landed" \
  || { echo "FAIL  no ordered line: $ORDER_LINE"; pass=0; }
OCELL=$(echo "$ORDER_LINE" | sed -n 's/.*armed cell \([0-9]*\).*/\1/p')
OCLASS=$(echo "$ORDER_LINE" | sed -n 's/.*class \([0-9-]*\)).*/\1/p')
DCELL=$(echo "$DONE_LINE" | sed -n 's/.*item [0-9]* cell \([0-9-]*\).*/\1/p')
[ -n "$OCELL" ] || { echo "FAIL  order logged no cell"; pass=0; }
[ -n "$DCELL" ] || { echo "FAIL  no completion line within $DAYS days"; pass=0; }
if [ -n "$OCELL" ] && [ "$OCELL" = "$DCELL" ]; then
  echo "PASS  the structure completed on the ORDERED cell $OCELL (class $OCLASS)"
else
  echo "FAIL  ordered cell '$OCELL' != completed cell '$DCELL'"; pass=0
fi
# class cross-check against the app's OWN terrain array (the byte the tile
# EDGE COLOUR law renders: 2 red / 3 green / 4 blue, planets-ui.md S14)
if [ -n "$OCELL" ] && [ -n "$OCLASS" ]; then
  # tokens: "ui planet classes c0 c1 ..." -> cell n is field n+4
  WANT=$(grep 'ui planet classes' "$OUT/app.log" | tail -1 | awk -v n=$((OCELL+4)) '{print $n}')
  if [ "$WANT" = "$OCLASS" ]; then
    echo "PASS  class $OCLASS matches the app's terrain array at cell $OCELL"
  else
    echo "FAIL  class '$OCLASS' != terrain array '$WANT' at cell $OCELL"; pass=0
  fi
fi
kill $APP 2>/dev/null; kill $XV 2>/dev/null   # PID-only kill law
echo "VERDICT $([ $pass = 1 ] && echo PASS || echo FAIL)"
