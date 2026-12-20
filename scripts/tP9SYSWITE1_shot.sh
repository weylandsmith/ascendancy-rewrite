#!/usr/bin/env bash
# tP9SYSWITE-1 WITNESS (playtest-9 "strange white circles over everything").
# Boots the port's UI headless under Xvfb, enters the system view of the HOME
# star, screenshots it, and reports the PURE-WHITE cluster census of the field
# (the witness shape the player photographed). No game/ access, no capture:
# this is the port's own renderer.
#
# Usage: scripts/tP9SYSWITE1_shot.sh [OUTdir] [DISPLAYnum] [SEED] [build-starve]
#   build-starve = pass "starve" to queue nothing (default) — the point of the
#   run is whether white discs appear with NO build in progress.
set -u
cd "$(dirname "$0")/.."
OUT=${1:-/tmp/tp9sw1}
DISP=${2:-:97}
SEED=${3:-5}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb "$DISP" -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY="$DISP" SDL_AUDIODRIVER=dummy timeout 40 ./rewrite/build/ascendancy ${EXTRA:-} --ui --seed "$SEED" >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
X() { DISPLAY="$DISP" ./tools/xsend "Ascendancy" "$@"; sleep 0.4; }
shot() { DISPLAY="$DISP" import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; sleep 0.6; }

X 318 335            # RESUME -> campaign map
sleep 1.2
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/app.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
if [ -z "$HS" ]; then echo "NO HOME STAR DIAGNOSTIC"; cat "$OUT/app.log" | tail -20; kill $APP 2>/dev/null; kill $XV 2>/dev/null; exit 2; fi
HX=${HS%,*}; HY=${HS#*,}
echo "home star pixel: $HX,$HY"
X "$HX" "$HY"        # STAR CLICK -> system view (state 16)
sleep 1.5
shot sysview
kill $APP 2>/dev/null; sleep 0.4
kill $XV 2>/dev/null
echo "shot: $OUT/sysview.png"
/home/hrethric/tools/revenv/bin/python scripts/tP9SYSWITE1_scan.py "$OUT/sysview.png"
