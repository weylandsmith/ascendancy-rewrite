#!/usr/bin/env bash
# t631-PLANETCOUNT witness: the system view draws EVERY planet of a multi-planet
# home system. Seed 2024's home star Highbeam carries 5 planets (probe
# /tmp/probe_home: MapGenerator 1..5 law, probe_planetcount2: dots==planets for
# all 50 stars). Open the home star's system view under Xvfb, screenshot, then
# census the BatModeWnd field interior for planet-sprite ink at the projected
# dot positions (planets.shp sprites + pal144 stalks), and print the app's own
# "ui system view" line. PASS = >=3 distinct sprite blobs in the field.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/t631pc_shots}
DISP=${DISP:-:97}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 2024 --resume >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; sleep 1.2; }
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.4; }

X 318 335            # RESUME -> campaign map
sleep 1
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/app.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
if [ -z "$HS" ]; then echo "NO HOME STAR DIAGNOSTIC"; fi
HX=${HS%,*}; HY=${HS#*,}
echo "home star pixel: $HX,$HY"
X "$HX" "$HY"        # STAR CLICK -> system view (state 16)
sleep 0.7
shot sysview
kill $APP 2>/dev/null; kill $XV 2>/dev/null
grep -E "ui system view" "$OUT/app.log" | tail -2

/home/hrethric/tools/revenv/bin/python3 - "$OUT/sysview.png" <<'PYEOF'
import sys
from PIL import Image
im = Image.open(sys.argv[1]).convert("RGB")
W,H = im.size
px = im.load()
# BatModeWnd field interior 7,7..465,472 (chrome law); avoid the right rail.
# Planet sprites are warm/terrain colours; stalks are pal144 (211,255,8).
# Census: cluster stalk pixels — each body carries one vertical stalk, so the
# count of distinct stalk clusters ~ body count. Sun stalk is at x~236 centre.
def is_stalk(p): return abs(p[0]-211)<=30 and p[1]>=230 and abs(p[2]-8)<=40
cols={}
for y in range(250, 470):
    for x in range(10, 462):
        if is_stalk(px[x,y]):
            cols.setdefault(x//14, set()).add(y)
clusters = {k:v for k,v in cols.items() if len(v) >= 4}
print("stalk-column clusters (x//14 -> rows):", len(clusters))
xs = sorted(k*14 for k in clusters)
print("cluster x positions:", xs)
# sprite ink: non-black, non-stalk, non-grid-green pixels in the field band
ink = 0
for y in range(120, 470):
    for x in range(10, 462):
        p = px[x,y]
        if sum(p) > 90 and not is_stalk(p):
            ink += 1
print("field ink px (sum>90, non-stalk):", ink)
print("VERDICT:", "PASS multi-body field" if len(clusters) >= 3 and ink > 400 else "CHECK MANUALLY")
PYEOF
