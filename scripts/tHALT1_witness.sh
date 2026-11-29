#!/usr/bin/env bash
# tHALT-1 WITNESS (D37 item 2 — the user's verbatim report): "I queue up a
# structure ... click continuous advance, it stops the counter on day 30 (or
# whatever day the project is complete) with an event popup".
# Law: docs/re/_wip_tHALT1.md H4/H5. Choreography: the popup-BUILD armed-cell
# leg (tPF-2) is the order path — pixel (370,240) MEASURED to open the tile-5
# popup with Build (ids=54) on seed 5; the tPLB1b tilepx lattice geometry has
# DRIFTED from tileHitFor/tileCenter (its witness is red at HEAD — banked
# residue, not this task). Legs:
#   1  tile popup -> Build -> list row 0 (Factory) = ORDER (armed cell)
#   2  NEXTTURNCONT -> pump latches ("ui cont advance tN")
#   3  ON the completion turn: "ui cont advance halt tN notice: Construction
#      of Factory is complete on ..." appears; tick stream FREEZES there;
#      EVENTWIN on screen (screenshot halt-modal.png for user grading)
#   4  OK (330,332) dismisses; NO ticks resume (modal runner disarms, H4/L3)
#   5  CONT again -> ticks resume ("I continuous advance again")
# Seed 5 scratch ONLY; Xvfb :99 killed BY PID (host law).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/thalt1_shots}
DISP=${DISP:-:99}
rm -rf "$OUT"; mkdir -p "$OUT"
rm -f /tmp/.X99-lock /tmp/.X11-unix/X99
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 4
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 1; }
shot() { sleep 0.3; DISPLAY=$DISP import -window root -crop 640x480+0+0 +repage "$OUT/$1.png" 2>>"$OUT/app.log"; }
fail() { echo "FAIL  $1"; shot final; kill $APP 2>/dev/null; kill $XV 2>/dev/null; echo VERDICT FAIL; exit 1; }

X 318 335            # RESUME -> campaign map
X 553 145            # STATUS rail
X 300 100            # row 0 -> home planet view
X 370 240            # tile 5 popup (MEASURED ids=54,51 -> Build+Cancel)
grep -q "ui planet tile .* ids=54" "$OUT/app.log" || fail "tile-5 Build popup did not open"
X 240 352            # Build button (rect 160,337-319,367)
grep -q "ui planet popup build cell" "$OUT/app.log" || fail "Build button did not arm the cell"
X 200 135            # list row 0 = Factory -> ORDER on the armed cell
grep -q "ui planet project .*Factory (ordered armed cell" "$OUT/app.log" || fail "Factory order leg"
X key Escape         # planet -> system
X key Escape         # system -> galaxy map

X 594 67             # NEXTTURNCONT -> latch ON
sleep 2
grep -q "ui cont advance t" "$OUT/app.log" || fail "pump never ran"
HALTED=0
for i in $(seq 1 60); do
    grep -q "ui cont advance halt" "$OUT/app.log" && { HALTED=1; break; }
    sleep 2
done
[ "$HALTED" = "1" ] || { tail -5 "$OUT/app.log"; fail "no halt line within 120s of CONT"; }
grep "ui cont advance halt" "$OUT/app.log"
grep -q "Construction of Factory is complete on" "$OUT/app.log" || fail "halt notice is not the completion event"
shot halt-modal
T_HALT=$(grep -c "ui cont advance t" "$OUT/app.log")
sleep 3
T_AFTER=$(grep -c "ui cont advance t" "$OUT/app.log")
[ "$T_AFTER" = "$T_HALT" ] || fail "ticks kept coming AFTER the halt ($T_HALT -> $T_AFTER)"
kill -0 $APP 2>/dev/null || fail "app died at the halt"

X 330 332            # EVENTWIN OK (rect 275,320-385,345)
grep -q "ui notice dismiss (ok)" "$OUT/app.log" || fail "OK did not dismiss the notice"
sleep 2
T_OK=$(grep -c "ui cont advance t" "$OUT/app.log")
[ "$T_OK" = "$T_HALT" ] || fail "motion resumed by itself after OK (latch must stay disarmed, H4/L3)"

X 594 67             # "I continuous advance again"
sleep 2
T_RES=$(grep -c "ui cont advance t" "$OUT/app.log")
[ "$T_RES" -gt "$T_HALT" ] || fail "CONT again did not resume motion"
kill -0 $APP 2>/dev/null || fail "app died after resume"
kill $APP 2>/dev/null; kill $XV 2>/dev/null
wait 2>/dev/null
echo "halt ticks frozen at $T_HALT; resumed after second CONT to $T_RES"
echo VERDICT PASS
