#!/usr/bin/env bash
# tGIZMO-TARGETMODE WITNESS: the leader line + cursor swap the hover leg
# paints while a gizmo row arms target mode. Same boot + click chain as
# scripts/tP13_playtest13_witness.sh legs A-C (select ship, open the pane,
# click the weapon row), then WARP (motion, no click) onto the enemy and
# screenshot: the port must draw the ship->enemy leader line in WHITE
# (0xf3 accepted, in range) BEFORE any click commits. A second shot with the
# cursor warped OFF any clip must show NO line (F4: no hovered clip -> no
# line). Cursor pixels are Xvfb-invisible (the cursor is an X overlay, not
# root-window content) — the cursor leg is verified by the app surviving the
# SDL_CreateColorCursor/SetCursor path plus the unit pins on the id law.
set -u
cd "$(dirname "$0")/.."
OUT=${OUT:-/tmp/gtm}
BIN=./rewrite/build/ascendancy
DISP=${DISP:-:98}
SHIPXY=${SHIPXY:-236,239}
FOEXY=${FOEXY:-236,220}
ROWXY=${ROWXY:-553,190}
GIZXY=${GIZXY:-553,190}
EMPTY1=${EMPTY1:-400,300}
rm -rf "$OUT"; mkdir -p "$OUT/saves"
cp work/r1/evidence/tp10shipcmd_repro_03.sav "$OUT/saves/03.sav"
pkill -x ascendancy 2>/dev/null || true
sleep 1
rm -f /tmp/.X${DISP#:}-lock /tmp/.X11-unix/X${DISP#:}
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1.5
DISPLAY=$DISP SDL_AUDIODRIVER=dummy timeout 120 "$BIN" --ui --data "$PWD" \
  --saves "$OUT/saves" --seed 5 --no-audio --dbg-attack-demo >"$OUT/a.log" 2>&1 &
APP=$!
sleep 7
kill -0 $APP 2>/dev/null || { echo "FAIL: app died at boot"; tail -20 "$OUT/a.log"; exit 2; }
X()  { DISPLAY=$DISP ./tools/xsend "Ascendancy" click "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-1.2}"; }
WARP() { DISPLAY=$DISP ./tools/xsend "Ascendancy" warp "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-0.6}"; }
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/xsend.log"; }
fail() { echo "FAIL: $1"; tail -12 "$OUT/a.log"; kill $APP $XV 2>/dev/null; exit 1; }
expect() { grep -q "$2" "$OUT/a.log" && echo "OK: $1" || fail "$1 (missing: $2)"; }

# S1 boot: title LOAD -> slot row 1 (the copied repro save) -> home star ->
# system view (the p13 kit's boot chain; without it leg A clicks the title).
X 318 375
X 318 61
grep -q "load restore .*turn 391" "$OUT/a.log" || fail "load never entered the saved game"
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/a.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
X "${HS%,*}" "${HS#*,}"
grep -q "ui system view" "$OUT/a.log" || fail "system view never opened"

# A/B/C: select my ship on the field, open its rail row, click the weapon
# row -> target mode armed (the p13 C leg's exact clicks).
X "${SHIPXY%,*}" "${SHIPXY#*,}"
expect "A select" "ui system select ship 0"
X "${ROWXY%,*}" "${ROWXY#*,}"
expect "B pane" "ui sysview row 0 select ship"
X "${GIZXY%,*}" "${GIZXY#*,}"
expect "C armed" "ui sysview gizmo row 0 -> giz 0"

# W1: warp ONTO the enemy (no click). Motion -> the hover leg resolves the
# enemy clip and paints the leader line; nothing commits.
WARP "${FOEXY%,*}" "${FOEXY#*,}"
kill -0 $APP 2>/dev/null || fail "W1 app died on the hover leg (cursor/line path)"
shot w1_hover_enemy
grep -q "ui sysview attack" "$OUT/a.log" && fail "W1 hover COMMITTED an attack (must be paint-only)" || echo "OK: W1 hover painted, no commit"

# W2: warp onto empty field -> hovered clip cleared -> no line.
WARP "${EMPTY1%,*}" "${EMPTY1#*,}"
kill -0 $APP 2>/dev/null || fail "W2 app died"
shot w2_hover_empty

# W3: warp back onto the enemy again (cursor id flip 10<->11 path).
WARP "${FOEXY%,*}" "${FOEXY#*,}"
kill -0 $APP 2>/dev/null || fail "W3 app died on the cursor flip"
shot w3_hover_again

# DIFF: the white leader-line pixels between the ship (236,239) and the
# enemy (236,220). A diff-based check: pixels WHITE in w1 (cursor on the
# enemy -> accepted line) and NOT white in w2 (cursor on empty field -> no
# line, F4). Diff-based because the selection marker (25x24 white hollow
# rect centred on the ship) and the ship art are white in BOTH shots —
# only the line appears in w1 alone.
~/tools/revenv/bin/python - "$OUT" <<'EOF'
import sys
from PIL import Image
out = sys.argv[1]
w1 = Image.open(f"{out}/w1_hover_enemy.png").convert("RGB")
w2 = Image.open(f"{out}/w2_hover_empty.png").convert("RGB")
W, H = w1.size
W = min(W, w2.size[0]); H = min(H, w2.size[1])
# Corridor: the column band between the two ships' screen positions.
band = [(x, y) for y in range(222, 238) for x in range(230, 243)]
def px(im, p): return im.getpixel(p) == (255, 255, 255)
added = [p for p in band if px(w1, p) and not px(w2, p)]
removed = [p for p in band if px(w2, p) and not px(w1, p)]
xs = sorted({x for x, _ in added})
print(f"w1-only white px in corridor: {len(added)} at x {xs}")
print(f"w2-only white px: {len(removed)}")
# The line is a VERTICAL at the ships' shared column x=236: every added
# white pixel must sit in columns 235..237 and span most of the 16-row
# corridor (SDL_RenderDrawLine on a vertical line paints one column).
ok = len(added) >= 8 and all(235 <= x <= 237 for x, _ in added) and len(removed) == 0
print("VERDICT", "PASS" if ok else "FAIL",
      "(white leader line on hover-accepted, absent on hover-none)")
sys.exit(0 if ok else 1)
EOF
V=$?
kill $APP $XV 2>/dev/null
echo "OUT=$OUT"
exit $V
