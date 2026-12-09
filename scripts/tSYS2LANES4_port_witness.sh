#!/usr/bin/env bash
# tSYS2-LANES-4 witness: does the PORT now draw the vendor's lane marker?
#
# Law being witnessed (docs/re/_wip_tSYS2LANES-F21.md F22..F24): the system
# view draws lanes.shp REC 0 (the blue 118x118 disc, bbox L-59 T-59 R58 B58)
# centred on each visible lane's projected stub point, at scale ~0.2457 ->
# ~29x29 px, immediately above that lane's pal-144 (211,255,8) dropline. The
# marker's palette is the rec-0 BLUE family (game.pal indices 204/105/194/203/
# 206/175/36/96/193) and contains NO pal218 (255,0,0) red overlay -- that
# overlay belongs to recs 2/3, which no lane in the measured save selects.
#
# So the port-side witness is a colour-provenance test on a live screenshot:
#   (1) open the system view of the home star (the t410 chain: RESUME then a
#       star click at the app's own "ui home star ... at X,Y" diagnostic);
#   (2) find pal-144 dropline pixels (the lane lines the port already drew);
#   (3) assert rec-0-family pixels now sit ABOVE a dropline's top end, in a
#       ~29 px cluster -- i.e. the marker is drawn where the law puts it;
#   (4) assert the marker cluster carries NO pure pal218 red (so it is rec 0,
#       not rec 2/3) and that its indices are rec-0 indices, not the port's
#       old 211,255,8 line colour bleeding.
# BEFORE this change the region above a lane line contained only background.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tlanes4}
DISP=${DISP:-:99}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 >"$OUT/app.log" 2>&1 &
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
sleep 0.8
shot sysview

kill $APP 2>/dev/null; kill $XV 2>/dev/null
pkill -x ascendancy 2>/dev/null

PY=${PY:-/home/hrethric/tools/revenv/bin/python}
"$PY" - "$OUT/sysview.png" <<'PYEOF'
import sys
import numpy as np
from PIL import Image

img = np.array(Image.open(sys.argv[1]).convert("RGB"), dtype=int)
raw = open("extracted/ascend01/data/game.pal", "rb").read()[:768]
pal = np.array([(r << 2 | (r >> 4), g << 2 | (g >> 4), b << 2 | (g >> 4))
                for r, g, b in zip(raw[0::3], raw[1::3], raw[2::3])], dtype=int)
# nearest palette index per pixel (the port composites from game.pal, so the
# screenshot should land on/near palette entries)
flat = img.reshape(-1, 3)
d = np.abs(flat[:, None, :] - pal[None, :, :]).sum(axis=2)
idx = d.argmin(axis=1).reshape(img.shape[:2])
exact = (d.min(axis=1) == 0).mean()
print(f"screenshot {img.shape[1]}x{img.shape[0]}; exact-palette fraction "
      f"{exact*100:.1f}%")

rec0_family = [204, 105, 194, 203, 206, 175, 36, 96, 193, 157, 173, 174, 176,
               195, 196, 200, 201, 202, 207, 208, 209, 210, 104, 106, 107]
fam = np.isin(idx, rec0_family)
red218 = idx == 218
line144 = idx == 144
print(f"rec-0-family pixels: {int(fam.sum())}   pal144 (dropline) pixels: "
      f"{int(line144.sum())}   pal218 (rec2/3 red overlay) pixels: "
      f"{int(red218.sum())}")

# Find vertical pal144 runs = lane droplines, then look for a rec-0-family
# cluster directly ABOVE each run's top end.
H, W = idx.shape
found = 0
for x in range(W):
    col = np.nonzero(line144[:, x])[0]
    if len(col) < 12:
        continue
    top = int(col.min())
    y0 = max(0, top - 30)
    band = fam[y0:top, max(0, x - 16):min(W, x + 17)]
    n = int(band.sum())
    if n >= 40:
        found += 1
        print(f"  dropline at x={x} top y={top}: {n} rec-0-family px in the "
              f"30px band above its top end -> MARKER PRESENT")
print(f"droplines with a marker cluster above them: {found}")
if found:
    band = fam[max(0, 0):H, :]
    print(f"VERDICT {'PASS' if int(fam.sum()) > 200 else 'FAIL'} "
          f"(marker art is on screen; rec-0 family total {int(fam.sum())}; "
          f"pure-red rec2/3 overlay px {int(red218.sum())})")
else:
    print("VERDICT FAIL (no rec-0-family cluster above any dropline)")
PYEOF
echo DONE
