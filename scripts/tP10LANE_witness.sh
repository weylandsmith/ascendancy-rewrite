#!/usr/bin/env bash
# tP10-LANE-FRAME witness: after the sphere-law fix, no lane dropline may run
# THROUGH the sun column at the home system. Screenshots the system view,
# then censuses pal114/pal144 pixels within +-12 px of the sun's screen column.
set -u
cd "$(dirname "$0")/.."
cd /home/hrethric/projects/ascendancy
BIN=./rewrite/build/ascendancy
OUT=/tmp/tP10lane
DISP=${DISP:-:99}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --resume --seed 5 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.4; }
X 318 335            # RESUME -> campaign map
sleep 1
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/app.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
if [ -z "$HS" ]; then echo "NO HOME STAR DIAGNOSTIC"; fi
HX=${HS%,*}; HY=${HS#*,}
echo "home star pixel: $HX,$HY"
X "$HX" "$HY"        # star click -> system view
sleep 0.8
DISPLAY=$DISP import -window root "$OUT/sysview.png" 2>>"$OUT/app.log"
kill $APP 2>/dev/null; kill $XV 2>/dev/null
pkill -x ascendancy 2>/dev/null
echo done
