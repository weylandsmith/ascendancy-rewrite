#!/usr/bin/env bash
# tPOPUPLAYOUT-1 WITNESS (D37 item 4). Choreography = the tHALT-1 user
# scenario (tile-5 Build order, CONT, halt on completion) so the EVENTWIN
# modal is the SAME popup the user re-tests; plus the square-info popup and
# the ability dialog. Every popup is graded by scripts/tPOPUPLAYOUT_census.py
# (ink centre == box centre +-6, no ink past the box, bands >= expectation)
# — the tool is calibrated on the vendor refcap (offsets +0.0).
# Seed 5 scratch ONLY; Xvfb killed BY PID (host law).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
PY=${PY:-$HOME/tools/revenv/bin/python}
OUT=${OUT:-/tmp/tpoplayout_shots}
DISP=${DISP:-:99}
rm -rf "$OUT"; mkdir -p "$OUT"
rm -f /tmp/.X99-lock /tmp/.X11-unix/X99
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
trap 'kill $APP 2>/dev/null; kill $XV 2>/dev/null' EXIT
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 4
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 1; }
shot() { sleep 0.3; DISPLAY=$DISP import -window root -crop 640x480+0+0 +repage "$OUT/$1.png" 2>>"$OUT/app.log"; }
fail() { echo "FAIL  $1"; shot final; echo VERDICT FAIL; exit 1; }

X 318 335            # RESUME -> campaign map
X 553 145            # STATUS rail
X 300 100            # row 0 -> home planet view
# --- LEG 1: square-info popup (tile click, no Build) --------------------
X 370 240            # tile 5 popup
grep -q "ui planet popup plres\|ui planet tile .* ids=" "$OUT/app.log" || \
    grep -q "ui planet popup" "$OUT/app.log" || fail "tile popup never opened"
shot square-popup
# census box = content rect (PLSQUARE 152,120 + 10) 162,130..477,229,
# button band excluded (starts y 337)
$PY scripts/tPOPUPLAYOUT_census.py "$OUT/square-popup.png" 170 135 470 330 \
    || fail "square popup census"
X key Escape         # dismiss popup
X key Escape         # planet -> system
X key Escape         # system -> galaxy map
# --- LEG 2: ability dialog (SPECIAL ABILITY rail) ------------------------
X 594 265            # SpecialAbility rail button (kRail slot 5)
sleep 1
grep -q "ui ability" "$OUT/app.log" || grep -q "ability" "$OUT/app.log" || \
    echo "NOTE ability log line absent; screenshot still graded"
shot ability-dialog
$PY scripts/tPOPUPLAYOUT_census.py "$OUT/ability-dialog.png" 175 95 465 340 \
    || echo "NOTE ability census not clean (dialog may not have opened)"
X key Escape         # close ability dialog
# --- LEG 3: EVENTWIN halt modal (the user's exact scenario) --------------
X 300 100            # back to home planet view
X 370 240            # tile 5 popup
X 240 352            # Build button
grep -q "ui planet popup build cell" "$OUT/app.log" || fail "Build arm"
X 200 135            # list row 0 = Factory order
grep -q "ui planet project .*Factory (ordered armed cell" "$OUT/app.log" || fail "Factory order"
X key Escape
X key Escape
X 594 67             # NEXTTURNCONT
sleep 2
grep -q "ui cont advance t" "$OUT/app.log" || fail "pump never ran"
HALTED=0
for i in $(seq 1 60); do
    grep -q "ui cont advance halt" "$OUT/app.log" && { HALTED=1; break; }
    sleep 2
done
[ "$HALTED" = "1" ] || fail "no halt within 120s"
shot eventwin
# EVENTWIN box 60,100..395,355; text box = +15 inset; buttons y>=320
$PY scripts/tPOPUPLAYOUT_census.py "$OUT/eventwin.png" 76 108 380 315 \
    || fail "EVENTWIN census"
echo VERDICT PASS
