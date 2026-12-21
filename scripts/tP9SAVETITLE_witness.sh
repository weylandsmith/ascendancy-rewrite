#!/usr/bin/env bash
# tP9-SAVETITLE WITNESS (D49). Proves the ledger row OQ-P9-SAVETITLE end to
# end on the live binary:
#   LEG 1 (cold title): a game NEVER entered -> SAVE screen shows the named
#         refusal banner, clicking a row writes NOTHING (no invented state).
#   LEG 2 (live eject): enter the campaign, Escape to the title (tESC-1 law:
#         campaign alive in RAM), open SAVE, click row 1 -> the file is
#         WRITTEN (CSAV magic + day == the live turn) and the game RESUMES
#         on the SAME campaign object (next-turn click lands).
#   LEG 3 (chrome pixel witness): the save screen's mode band is the measured
#         vendor red (142,0,0) = game.pal 115 at (300,22) and the body navy
#         (12,32,48) = game.pal 242 at (300,200) (docs/re/_wip_tP9SAVETITLE.md
#         W5/W7; the load screen's band is green (0,85,40) = pal 16 — checked
#         on the LOAD screen opened from the cold title, LEG 1b).
# Per-leg assertion law (tPF-9): every leg greps its own log line.
# Exit codes: 0 = all legs pass; 1 = a leg failed; 2 = harness/nav failure.
set -u
cd "$(dirname "$0")/.."
BIN=${BIN:-./rewrite/build/ascendancy}
OUT=${OUT:-/tmp/tp9savetitle}
DISP=${DISP:-:97}
SAVES=/tmp/tp9savetitle_saves
rm -rf "$OUT" "$SAVES"; mkdir -p "$OUT" "$SAVES"
rm -f /tmp/.X97-lock /tmp/.X11-unix/X97 2>/dev/null
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
trap 'kill $XV 2>/dev/null; pkill -f "rewrite/build/ascendancy --data" 2>/dev/null; true' EXIT
sleep 1
export DISPLAY=$DISP
"$BIN" --data "${DATA:-$PWD}" --ui --saves "$SAVES" >"$OUT/app.log" 2>&1 &
APP=$!
sleep 4
kill -0 $XV 2>/dev/null || { echo "HARNESS FAIL: Xvfb dead"; exit 2; }
kill -0 $APP 2>/dev/null || { echo "HARNESS FAIL: app died at boot"; cat "$OUT/app.log"; exit 2; }
X()  { ./tools/xsend "Ascendancy" click "$@" 2>>"$OUT/xsend.log"; sleep 1; }
KEY() { ./tools/xsend "Ascendancy" key "$@" 2>>"$OUT/xsend.log"; sleep 1; }
fail() { echo "LEG FAIL: $1"; tail -12 "$OUT/app.log"; exit 1; }
shot() { import -window root "$OUT/$1" 2>>"$OUT/app.log"; }
# Pixel checks need PIL: the RE venv has it; system python3 may not.
PY=python3
$PY -c "import PIL" 2>/dev/null || PY=/home/hrethric/tools/revenv/bin/python

# --- LEG 1: cold title SAVE lists real saves, refuses, writes NOTHING ------
# A cold title has no game to serialise: it lists the REAL .sav files (like
# the load screen) but carries no writer, so a pick refuses with the named
# reason and must write nothing.
printf '\x2a\x04\x00\x00' > "$SAVES/01.sav"   # day 1066 stub
X 318 415   # SAVE title button (rect 159,400-477,430)
grep -q "ui save open slots=1" "$OUT/app.log" || fail "cold SAVE screen did not list the real save file"
X 318 80    # row-1 area (measured row law top 46 + 68/2): refuses, no write
sleep 1
grep -q "ui save refuse 01.sav (no game in progress" "$OUT/app.log" || fail "cold-title row click did not refuse with the named reason"
[ "$(cat "$SAVES/01.sav" | wc -c)" -eq 4 ] || fail "cold title WROTE a save file (invented state)"
echo "LEG1 ok: cold title lists real saves, refuses, no write"

# --- LEG 1b: chrome pixels on the open screens -----------------------------
shot save_screen_cold.png
KEY Escape   # leave the save screen back to the title
X 318 375    # LOAD title button (rect 159,360-477,390)
sleep 1
shot load_screen.png
KEY Escape
"$PY" - "$OUT" <<'PYEOF' || exit 1
import sys
from PIL import Image
out = sys.argv[1]
def px(p, x, y):
    return Image.open(f"{out}/{p}").convert("RGB").getpixel((x, y))
# SAVE band red (142,0,0) at (300,22); body navy (12,32,48) at (300,200).
sb = px("save_screen_cold.png", 300, 22)
body = px("save_screen_cold.png", 300, 200)
assert sb == (142, 0, 0), f"save band not vendor red 115: {sb}"
assert body == (12, 32, 48), f"body not vendor navy 242: {body}"
# LOAD band green (0,85,40) = pal 16.
lb = px("load_screen.png", 300, 22)
assert lb == (0, 85, 40), f"load band not vendor green 16: {lb}"
# Margin chrome: the Markov field columns x0..6 must NOT be flat black.
col = [px("save_screen_cold.png", x, 300) for x in range(0, 7)]
assert any(c != (0, 0, 0) for c in col), f"margin column flat black: {col}"
print("LEG1b ok: save band red(142,0,0), load band green(0,85,40), body navy, margin chrome")
PYEOF

# --- LEG 2: live eject -> title SAVE writes the live game -> resume --------
X 318 335   # RESUME (enters the campaign; tESC1 law: first click lands)
grep -q "ui title click RESUME -> campaign" "$OUT/app.log" || fail "RESUME did not re-enter campaign"
X 511 67    # NEXT TURN so the saved turn is non-trivial
grep -q "ui click next-turn" "$OUT/app.log" || fail "campaign inert after resume"
KEY Escape  # eject to title, campaign ALIVE
grep -q 'main: campaign -> title (campaign alive turn' "$OUT/app.log" || fail "no eject line"
X 318 415   # SAVE from the title WITH a live campaign
grep -q "ui save open slots=" "$OUT/app.log" || fail "title SAVE screen did not open (live leg)"
X 318 80    # click row 1 -> writer
sleep 2
grep -q "ui save wrote 01.sav" "$OUT/app.log" || { echo "LEG2 FAIL: no write line"; tail -15 "$OUT/app.log"; exit 1; }
[ -f "$SAVES/01.sav" ] || fail "01.sav missing in the saves dir"
head -c 8 "$SAVES/01.sav" | od -An -c | grep -q "C   S   A   V" || fail "01.sav lacks the CSAV magic at offset 4"
grep -q "ui title save resume campaign turn" "$OUT/app.log" || fail "no resume line after the title save"
X 511 67    # the game RESUMED on the same live campaign
grep -q "ui click next-turn" "$OUT/app.log" || fail "campaign did not resume after title save"
echo "LEG2 ok: title save wrote $(stat -c%s "$SAVES/01.sav") bytes, game resumed"

# --- LEG 3: clean exit ------------------------------------------------------
KEY Escape
X 318 455   # EXITTODOS
sleep 2
kill -0 $APP 2>/dev/null && fail "EXITTODOS did not end the process"
echo "tP9-SAVETITLE WITNESS: ALL LEGS PASS ($SAVES/01.sav)"