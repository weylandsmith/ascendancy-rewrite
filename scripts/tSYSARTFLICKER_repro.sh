#!/usr/bin/env bash
# t631-SYSARTFLICKER reproduction (user note System-1: "It showed the planet
# art at the beginning of the game, but somewhere along the line it stopped
# drawing it. Then later, it started drawing it again.").
#
# HYPOTHESIS UNDER TEST (port side, enumerated from ui.cpp 5967..6110 +
# sysview.cpp systemOrbits): the port's ONLY state-dependent way to lose the
# system-view planet art is CAMERA PROJECTION, not a visibility gate.
# systemOrbits() has no gate at all (one dot per star planet, always), and
# blitShapeScaleF returns false only for scale <= 0, while
# sysFieldSpriteScale(zs) = clamp(0.25*zs, .., 2.0) can never be <= 0. But
# ui.cpp:7180 advances zoom as `systemCam.zs *= 1.0/sysZoomF` with NO CLAMP,
# and fieldRowY = H + zs*B/(DC+Y) with H = -4.50 (ABOVE the window top y=7):
#   zs -> 0   => every body collapses to row -4.5  (off the TOP of BatModeWnd)
#   zs -> inf => every body runs past row 473     (off the BOTTOM)
# Either way the field clip rect (ui.cpp 5803) discards the whole body pass:
# no stalks, no sprites. The vendor CANNOT do this: the zoom handler 0x1ce68
# clamps the zoom scalar (0x1ced2..0x1cef6, docs/re/_wip_tSYS2BG.md F8).
#
# MEASUREMENT: the field interior's DISTINCT-COLOUR count. Planet sprites are
# terrain art (dozens of palette colours); an empty field is black + grid
# blue pal97 + stalk yellow pal144 + the 3-colour sun + bg star tints. So the
# count is a robust present/absent discriminator without needing the exact
# sprite footprint.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tflicker}
DISP=${DISP:-:98}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; sleep 1.0; }
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.35; }
# HOLD = press, keep held (xsend -h holds), release later. Zoom buttons
# (windows.txt, ui/sysview.h SysCtl): ZoomIn 518,403-548,418 -> centre 533,410
# ZoomOut 518,419-548,433 -> centre 533,426. The port pumps ONE step per
# 34 ms while the hold bits are set, so a click yields ~one step.
X 318 335            # RESUME -> campaign map
sleep 1
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/app.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
if [ -z "$HS" ]; then echo "NO HOME STAR DIAGNOSTIC"; kill $APP 2>/dev/null; kill $XV 2>/dev/null; exit 2; fi
HX=${HS%,*}; HY=${HS#*,}
echo "home star pixel: $HX,$HY"
X "$HX" "$HY"        # STAR CLICK -> system view (state 16)
sleep 1.2
shot s0_default
for i in $(seq 1 12); do X 533 426; done   # ZOOM OUT x12
sleep 1.2
shot s1_zoomout12
for i in $(seq 1 18); do X 533 410; done   # ZOOM IN x18 (net +6 in)
sleep 1.2
shot s2_zoomin18
for i in $(seq 1 25); do X 533 410; done   # ZOOM IN more
sleep 1.2
shot s3_zoomin43
X 611 457            # RECENTER (596,442-626,472) -> systemCam = SysFieldCam()
sleep 1.2
shot s4_recenter
kill $APP 2>/dev/null; sleep 0.4
kill $XV 2>/dev/null
grep -c "ui sysview pump" "$OUT/app.log" | sed 's/^/pump ticks: /'
grep -oE "ui sysview pump yaw [-0-9.]+" "$OUT/app.log" | tail -1
echo "--- distinct-colour census over the field interior (x10..460 y20..460) ---"
PY=/home/hrethric/tools/revenv/bin/python   # PIL lives in the RE venv (t631-
#SYSZOOM: system python3 has no PIL; the old ImportError fallback never fired
# because the exec line itself ran under the broken interpreter)
"$PY" - "$OUT" <<'PY'
import sys, os, collections
from PIL import Image
out = sys.argv[1]
for name in ("s0_default","s1_zoomout12","s2_zoomin18","s3_zoomin43","s4_recenter"):
    p = os.path.join(out, name+".png")
    if not os.path.exists(p):
        print(f"{name:14s} MISSING"); continue
    im = Image.open(p).convert("RGB").crop((10, 20, 460, 460))
    c = collections.Counter(im.getdata())
    nonblack = sum(v for k, v in c.items() if sum(k) > 30)
    print(f"{name:14s} distinct={len(c):5d} nonblack_px={nonblack:7d} "
          f"top={c.most_common(4)}")
PY
