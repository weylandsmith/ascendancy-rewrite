#!/usr/bin/env bash
# tFLEETROW-2-WITNESS blocker probe: does a UI-picked research topic make the
# PLAYER's (owner 0) RES channel accrue? The player's idle leg continues at
# campaign.cpp:2583 BEFORE the dbg-res print, so owner-0 lines appear ONLY when
# the queue is non-idle. If they never appear after a real research-screen
# click, the player can never finish a tech in --ui and the driven fleet
# witness is impossible by this route.
set -u
cd /home/hrethric/projects/ascendancy
export DISPLAY=${DISPLAY:-:97}
export SDL_AUDIODRIVER=dummy
OUT=${OUT:-/tmp/tfr2_res0}
rm -rf "$OUT"; mkdir -p "$OUT"
./rewrite/build/ascendancy --ui --resume --seed "${SEED:-5}" --species "${SPECIES:-19}" \
    --dbg-res --campaign 40000 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 5
X() { ./tools/xsend Ascendancy "$@" >/dev/null 2>&1; sleep "${2:-0.5}"; }
X 553 223 1.0                      # research rail
grep -m3 'ui research center' "$OUT/app.log"
# click the advertised centre for row 0 if it is on-frame, else pan and re-read
C=$(grep 'ui research center' "$OUT/app.log" | tail -1 | awk '{print $4" "$5}')
set -- $C; CX=${1:-0}; CY=${2:-0}
echo "centre click at $CX $CY"
X "$CX" "$CY" 0.8
grep -m2 'ui research study' "$OUT/app.log"
X key Escape 0.6                   # back to the map (NEXTTURNCONT is map-only)
# arm continuous advance and let the turns run
X 594 67 0.5
for i in $(seq 1 40); do sleep 3; done
kill "$APP" 2>/dev/null; sleep 0.5
echo "=== advance turns: $(grep -c 'ui cont advance t' "$OUT/app.log")"
echo "=== owner-0 dbg-res lines: $(grep -c 'dbg-res t[0-9]* owner 0 ' "$OUT/app.log")"
grep 'dbg-res t[0-9]* owner 0 ' "$OUT/app.log" | head -4
grep 'dbg-res t[0-9]* owner 0 ' "$OUT/app.log" | tail -4
echo "=== player researched lines: $(grep -c 'owner 0 researched' "$OUT/app.log")"
grep 'researched' "$OUT/app.log" | head -4
echo "=== last owner-1 line (control) ==="
grep 'dbg-res t[0-9]* owner 1 ' "$OUT/app.log" | tail -2
