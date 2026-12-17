#!/usr/bin/env bash
# THROWAWAY PROBE (t631-SHIPBUILD2-R1W): drive the CURRENT build to the ship
# design screen through the vendor's own affordances only (research row 0 ->
# build Shipyard -> order Ship on an orbital slot -> design screen opens),
# screenshotting the design screen. No debug hooks, no injected state.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/r1w_drydock}
DISP=${DISP:-:97}
SEED=${SEED:-5}
MAXTURNS=${MAXTURNS:-200}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed "$SEED" --no-audio >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.05; }
XS() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.6; }
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; }

XS 318 335            # RESUME -> campaign map
XS 553 223            # rail RESEARCH
sleep 1
# The research screen logs the on-frame centre node: "ui research center R X Y available"
CENT=$(grep -oE 'ui research center [0-9]+ [0-9]+ [0-9]+ available' "$OUT/app.log" | tail -1)
echo "CENTRE: $CENT"
read -r _ CR CX CY <<< "$CENT"
if [ -n "${CX:-}" ]; then XS "$CX" "$CY"; fi
grep -E "ui research (study|readout)" "$OUT/app.log" | tail -3
XS key Escape         # back to map

# Advance turns in batches, polling the project list for the Ship row (23).
found=0
for batch in $(seq 1 $((MAXTURNS / 20))); do
    for i in $(seq 1 20); do X 511 67; done   # NEXT TURN
    XS 553 145          # rail STATUS -> planets list
    XS 300 100          # row 0 -> home planet view
    XS 547 57           # PLBUILD -> project list
    if grep -qE 'ui planlist opts n=[0-9]+ \[[0-9,]*23,' "$OUT/app.log"; then
        found=1; break
    fi
    XS key Escape       # close list / planet view back toward map
    XS key Escape
done
echo "SHIP ROW FOUND=$found after ~$((batch*20)) turns"
grep -E "ui planlist opts|build complete" "$OUT/app.log" | tail -6
shot 01-planlist.png
# Click the Ship row: rows start at y=122 pitch 72, x < 482. Find its index.
OPTS=$(grep -oE 'ui planlist opts n=[0-9]+ \[[0-9,]*' "$OUT/app.log" | tail -1 | grep -oE '\[[0-9,]*' | tr -d '[,')
idx=-1; i=0
for o in $OPTS; do if [ "$o" = "23" ]; then idx=$i; fi; i=$((i+1)); done
echo "OPTS=[$OPTS] ship row index=$idx"
if [ "$idx" -ge 0 ]; then
    RY=$((122 + idx*72 + 30))
    XS 300 "$RY"        # click the Ship row -> PICK
    grep -E "ui planet pick" "$OUT/app.log" | tail -2
    # orbital slot 0: origin (13,119) + 35,35 -> inside the slot
    XS 48 154
    sleep 0.5
    shot 02-design.png
    grep -E "ui ship-design open|ui planet project Ship" "$OUT/app.log" | tail -3
    # HULL button (tab rect 524,7..593,37 centre 558,22) -> cycle the class
    XS 558 22
    shot 03-design-hull1.png
    grep -E "ui ship-design hull cycle" "$OUT/app.log" | tail -2
    XS 558 22
    shot 04-design-hull2.png
    grep -E "ui ship-design hull cycle" "$OUT/app.log" | tail -2
fi
kill $APP 2>/dev/null; kill $XV 2>/dev/null
echo DONE seed=$SEED
