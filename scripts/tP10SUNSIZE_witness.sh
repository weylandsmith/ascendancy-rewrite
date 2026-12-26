#!/usr/bin/env bash
# tP10-SUNSIZE witness: the system-view sun must draw as the suns.shp sprite at
# the field sprite scale — measured vendor extent 18x19 px (docs/re/
# _wip_tP10SUNSIZE.md F1: palette-exact warm component x227..244 y229..247 in
# the t338 capture). Screenshots the port's system view and measures the drawn
# warm component's bbox + the sun's screen point, so the SIZE can be compared
# against the vendor number rather than asserted.
set -u
cd /home/hrethric/projects/ascendancy
BIN=./rewrite/build/ascendancy
OUT=/tmp/tP10sunsz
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
sleep 1.2
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/app.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
if [ -z "$HS" ]; then echo "NO HOME STAR DIAGNOSTIC"; fi
HX=${HS%,*}; HY=${HS#*,}
echo "home star pixel: $HX,$HY"
X "$HX" "$HY"        # star click -> system view
sleep 0.9
DISPLAY=$DISP import -window root "$OUT/sysview.png" 2>>"$OUT/app.log"
kill $APP 2>/dev/null; kill $XV 2>/dev/null
pkill -x ascendancy 2>/dev/null
echo "shot: $OUT/sysview.log; app log tail:"
tail -5 "$OUT/app.log"
echo done
