#!/usr/bin/env bash
# tLAUNCH-0ARGS witness (docs/re/_wip_tLAUNCH0ARGS.md F3): the D47 sentence
# end-to-end. From a launch dir holding ONLY a ./data symlink, run the
# binary with ZERO arguments, click RESUME, press Alt+S (synthetic Mod1Mask
# via xsend keyalt), click save row 1, and prove <launch>/savegames/01.sav
# exists with the CSAV magic. Exit 0 = the user's sentence works.
set -u
ROOT=/home/hrethric/projects/ascendancy
BIN="$ROOT/rewrite/build/ascendancy"
L=/tmp/tl0_launch
X=:88
LOG=/tmp/tl0_bare.log
rm -rf "$L" && mkdir -p "$L"
ln -sfn "$ROOT" "$L/data"
rm -f /tmp/.X88-lock /tmp/.X11-unix/X88
Xvfb $X -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
cd "$L"
DISPLAY=$X SDL_AUDIODRIVER=dummy timeout 40 "$BIN" >"$LOG" 2>&1 &
APP=$!
sleep 7
fail() { echo "FAIL: $1"; tail -25 "$LOG"; kill $APP $XV 2>/dev/null; exit 1; }
grep -q "launch: data $L/data" "$LOG" || fail "zero-switch data search did not pick launch-dir ./data"
grep -q "saves $L/savegames" "$LOG" || fail "default saves dir not launch-dir savegames"
grep -q "ui default-on" "$LOG" || fail "bare launch did not default the UI on"
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 335 || fail "xsend resume failed"
sleep 1.5
grep -q "ui title click RESUME -> campaign" "$LOG" || fail "RESUME click never routed (no campaign)"
# Alt+S opens the save screen (ui.cpp KMOD_ALT branch). The keyalt mode sets
# Mod1Mask on the KeyPress state field — the leg this witness exists to prove.
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" keyalt s s || fail "xsend keyalt failed"
sleep 1.5
grep -q "ui save open slots=" "$LOG" || fail "Alt+S chord did not open the save screen (keyalt leg)"
# Row 1 of LOADLIST (7,46)-(632,472), pitch 39, row height 30: centre (318,61).
DISPLAY=$X "$ROOT/tools/xsend" "Ascendancy" 318 61 || fail "xsend slot click failed"
sleep 2
grep -q "ui save wrote 01.sav" "$LOG" || fail "slot pick did not write (no 'ui save wrote 01.sav')"
[ -f "$L/savegames/01.sav" ] || fail "savegames/01.sav missing in the launch dir"
# CSAV image layout (game/camsave.cpp writer, reader at :717-723): day u32@0
# (the Observer rawDay law), magic 'CSAV' u32@4, version u32@8.
head -c 8 "$L/savegames/01.sav" | od -An -c | grep -q "C   S   A   V" || fail "01.sav lacks the CSAV magic at offset 4"
kill $APP $XV 2>/dev/null
echo "WITNESS OK: zero-arg launch found ./data, opened the UI, Alt+S saved to $L/savegames/01.sav ($(stat -c%s "$L/savegames/01.sav") bytes)"
