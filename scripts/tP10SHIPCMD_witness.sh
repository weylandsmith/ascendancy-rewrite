#!/usr/bin/env bash
# tP10-SHIPCMD WITNESS (D48 L1, user law "I am still unable to select a ship
# in the system view, or issue orders to it").
#
# Boots the port onto the REPORTER'S OWN SAVE (work/r1/evidence/
# tp10shipcmd_repro_03.sav, 'CSAV' v4, day 391, ship "Enterprise", star
# "Crell") through the title LOAD route, opens the Crell system view, and
# drives the D48 legs, logging the port's own diagnostics + a screenshot each:
#   S1 title LOAD -> slot row -> enters the saved game (tP10-LOAD law)
#   S2 map click on the home star -> system view
#   S3 FIELD CLICK on the ship sprite (D48 L1a) -> "ui system select ship"
#   S4 the selection MARKER is on screen (pixel check for the 25x24 white
#      hollow rect, sysSelBox law)
#   S5 right-hand fleet-list row click (D48 L1b) -> "ui sysview row N select"
#   S6 right-click (D48 L5, the leg whose scope the reporter could not recall)
# Ship/planet screen points are MEASURED from the probe
# (scripts/tP10SHIPCMD_probe.sh) rather than guessed: SHIPXY defaults to the
# probe's projected ship point for this very save.
set -u
cd "$(dirname "$0")/.."
OUT=${OUT:-/tmp/tp10sc}
BIN=./rewrite/build/ascendancy
DISP=${DISP:-:97}
SHIPXY=${SHIPXY:-236,239}
ROWXY=${ROWXY:-553,200}
rm -rf "$OUT"; mkdir -p "$OUT/saves"
cp work/r1/evidence/tp10shipcmd_repro_03.sav "$OUT/saves/03.sav"
pkill -x ascendancy 2>/dev/null || true
rm -f /tmp/.X${DISP#:}-lock /tmp/.X11-unix/X${DISP#:}
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1.5
DISPLAY=$DISP SDL_AUDIODRIVER=dummy timeout 180 "$BIN" --ui --data "$PWD" \
  --saves "$OUT/saves" --seed 5 --no-audio >"$OUT/a.log" 2>&1 &
APP=$!
sleep 7
kill -0 $APP 2>/dev/null || { echo "FAIL: app died at boot"; tail -20 "$OUT/a.log"; exit 2; }
X()  { DISPLAY=$DISP ./tools/xsend "Ascendancy" click "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-1.2}"; }
XR() { DISPLAY=$DISP ./tools/xsend "Ascendancy" click3 "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-1.2}"; }
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/xsend.log"; }
step() { echo; echo "=== $* ==="; }
fail() { echo "FAIL: $1"; tail -12 "$OUT/a.log"; kill $APP $XV 2>/dev/null; exit 1; }

step "S1 title LOAD -> slot row 1 (the reporter's route)"
X 318 375
X 318 61
grep -q "load restore .*turn 391" "$OUT/a.log" || fail "load never entered the saved game"
grep -oE "ui home star [A-Za-z]+ at [0-9]+,[0-9]+" "$OUT/a.log" | tail -1

step "S2 map click home star -> system view"
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/a.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
X "${HS%,*}" "${HS#*,}"
shot 02-sysview
grep -q "ui system view" "$OUT/a.log" || fail "system view never opened"
grep -oE "ui system view [A-Za-z]+ \(state 16\)" "$OUT/a.log" | tail -1

step "S3 FIELD CLICK on the ship sprite at $SHIPXY (D48 L1a)"
X "${SHIPXY%,*}" "${SHIPXY#*,}"
shot 03-shipclick
if grep -q "ui system select ship" "$OUT/a.log"; then
  grep -oE "ui system select ship [0-9]+" "$OUT/a.log" | tail -1
else
  echo "NOT SELECTED — last diagnostics:"; tail -4 "$OUT/a.log"
fi

step "S4 selection marker pixels (25x24 white hollow rect centred on the ship)"
/home/hrethric/tools/revenv/bin/python - "$OUT/03-shipclick.png" "${SHIPXY%,*}" "${SHIPXY#*,}" <<'PY'
import sys
from PIL import Image
im = Image.open(sys.argv[1]).convert("RGB"); px = im.load()
cx, cy = int(float(sys.argv[2])), int(float(sys.argv[3]))
# sysSelBox: 25x24 1-px hollow rect centred on the ship's projected point.
want, got = [], 0
for dx in range(-12, 13):
    want.append((cx+dx, cy-12)); want.append((cx+dx, cy+11))
for dy in range(-11, 12):
    want.append((cx-12, cy+dy)); want.append((cx+12, cy+dy))
for (x, y) in want:
    if 0 <= x < im.width and 0 <= y < im.height and px[x, y] == (255, 255, 255):
        got += 1
print(f"marker border px white {got}/{len(want)}")
print("MARKER PRESENT" if got >= len(want)//2 else "MARKER ABSENT")
PY

step "S5 fleet-list row click (D48 L1b) at $ROWXY"
X "$ROWXY"
shot 05-rowclick
grep -oE "ui sysview row [0-9]+ select (ship|planet)" "$OUT/a.log" | tail -1

step "S3b re-select ship in field, then LANE CLICK (D48 L3)"
X "${SHIPXY%,*}" "${SHIPXY#*,}"
grep -oE "ui system select ship [0-9]+" "$OUT/a.log" | tail -1
# Crell lane drops at default cam (probe_tp10lanehit): the lane SPRITE's
# 118x118 bbox at scale 0.25 (~30px) is centred on the STUB point, so lane 6
# (far star 18) is hittable within ~15px of (34,393). Mid-dropline (31,369)
# is OUTSIDE the sprite — measured kind -1.
LANEXY=${LANEXY:-34,393}
X "${LANEXY%,*}" "${LANEXY#*,}"
shot 07-laneorder
grep -oE "ui sysview lane order (ship [0-9]+|refused) -> [A-Za-z]+" "$OUT/a.log" | tail -1

step "S6 right-click in the field (D48 L5 — scope is what we measure)"
BEFORE=$(grep -c "ui system select ship" "$OUT/a.log")
XR 400 300
shot 06-rightclick
AFTER=$(grep -c "ui system select ship" "$OUT/a.log")
echo "select-ship log lines before right-click $BEFORE after $AFTER"
tail -3 "$OUT/a.log"

kill $APP $XV 2>/dev/null
echo; echo "OUT=$OUT"
