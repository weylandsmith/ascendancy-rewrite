#!/usr/bin/env bash
# tP10-LOAD witness (user ruling 2026-12-24, playtest-10 General-2):
# "When I load a save, it should go to the galaxy screen. In this build, it
# drops back to the title screen, and I can't actually access the saved game.
# When I click return to current game in the title screen, it returns to a
# different game that's at day 0 [with] no species selected."
#
# The sentence this script proves end-to-end on the REAL binary under Xvfb:
#   1. fresh game via RESUME (no saves yet — the pre-fix default leg stays);
#   2. advance ONE turn, Alt-S save row 1 (tLAUNCH-0ARGS chord law);
#   3. Escape at the map ejects to the TITLE with the game alive;
#   4. LOAD button -> load screen -> click row 1 -> the game ENTERS at the
#      SAVED turn ('load restore ... turn 1' — the defect was returning to
#      the title instead);
#   5. Escape back to the title, EXIT, and relaunch COLD;
#   6. cold RESUME -> 'ui title resume restore' + 'load restore ... turn 1'
#      — Return-to-Current-Game resumes the SAVED game, not a day-0
#      no-species default.
# Exit 0 = the user's sentence works.
set -u
ROOT=/home/hrethric/projects/ascendancy
BIN="$ROOT/rewrite/build/ascendancy"
L=/tmp/tp10load_witness
X=:89
LOG=/tmp/tp10load_a.log
LOG2=/tmp/tp10load_b.log
rm -rf "$L" && mkdir -p "$L"
rm -f /tmp/.X89-lock /tmp/.X11-unix/X89
Xvfb $X -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
fail() { echo "FAIL: $1"; tail -30 "$2" 2>/dev/null; kill $APP $XV 2>/dev/null; exit 1; }

DISPLAY=$X SDL_AUDIODRIVER=dummy timeout 60 "$BIN" --ui --data "$ROOT" \
    --saves "$L" --seed 5 >/tmp/tp10load_a.log 2>&1 &
APP=$!
sleep 6
# 1) cold title with NO saves: RESUME must still enter the fresh default
#    (gate 4c-b law preserved: no loadable save -> no restore line).
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 335 || fail "xsend resume" "$LOG"
sleep 1.5
grep -q "ui title click RESUME -> campaign" "$LOG" || fail "RESUME never routed" "$LOG"
grep -q "ui title resume restore" "$LOG" && fail "cold RESUME restored with NO saves on disk" "$LOG"
# 2) one turn, then Alt-S save row 1 (tLAUNCH-0ARGS keyalt law).
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 510 66 || fail "xsend next-turn" "$LOG"
sleep 1
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" keyalt s s || fail "xsend keyalt s" "$LOG"
sleep 1.5
grep -q "ui save open slots=" "$LOG" || fail "Alt+S save screen never opened" "$LOG"
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 61 || fail "xsend save row" "$LOG"
sleep 2
grep -q "ui save wrote 01.sav" "$LOG" || fail "save row never wrote" "$LOG"
[ -f "$L/01.sav" ] || fail "01.sav missing" "$LOG"
# 3) Escape at the map ejects to the title with the game alive (tESC-1).
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" key Escape || fail "xsend esc map" "$LOG"
sleep 1.5
grep -q "ui to title" "$LOG" || fail "Escape never ejected to title" "$LOG"
# 4) LOAD button (159,360)-(477,390) -> load screen -> row 1 -> ENTER.
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 375 || fail "xsend load btn" "$LOG"
sleep 1.5
grep -q "ui load open slots=1" "$LOG" || fail "load screen did not open with the slot" "$LOG"
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 61 || fail "xsend load row" "$LOG"
sleep 2
grep -q "ui title load pick 01.sav -> restore" "$LOG" || fail "load pick never routed to restore" "$LOG"
grep -q "load restore .*turn 1 " "$LOG" || fail "restore never entered the saved turn" "$LOG"
# 5) eject to title, exit, relaunch cold.
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" key Escape || fail "xsend esc map2" "$LOG"
sleep 1.5
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 455 || fail "xsend exit" "$LOG"
sleep 1.5
kill $APP 2>/dev/null; wait $APP 2>/dev/null
# 6) COLD relaunch: RESUME must restore the saved game, not a day-0 default.
DISPLAY=$X SDL_AUDIODRIVER=dummy timeout 40 "$BIN" --ui --data "$ROOT" \
    --saves "$L" --seed 5 >/tmp/tp10load_b.log 2>&1 &
APP=$!
sleep 6
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 335 || fail "xsend resume cold" "$LOG2"
sleep 2
grep -q "ui title resume restore" "$LOG2" || fail "cold RESUME did not restore the newest save" "$LOG2"
grep -q "load restore .*turn 1 " "$LOG2" || fail "cold RESUME restore never entered turn 1" "$LOG2"
grep -q "ui title click RESUME -> campaign" "$LOG2" || fail "cold RESUME never entered campaign" "$LOG2"
kill $APP $XV 2>/dev/null
echo "WITNESS OK: load-from-title ENTERS the game at the saved turn, and a"
echo "cold RESUME restores the newest save instead of a day-0 default."
