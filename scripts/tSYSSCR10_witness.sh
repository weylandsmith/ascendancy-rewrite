#!/usr/bin/env bash
# tSYSSCR-10 witness (D38 item 7 / OQ-SYSSCR S2): THE SYSTEM-VIEW HEADER
# PAINTS THE OWNER EMBLEM raceflag.shp rec T17[owner] AT (615,10).
# Law ui/sysview.h + docs/re/_wip_tSYSSCR10.md F1-F7: fn 0x16420 tail
# 0x16672 -> helper 0x53dd8 -> raceflag.shp (lib slot [0x6fd84]) rec
# T17[race]=byte[0x12e17+494*race] TRANSLATED blit 0x5cf96 through
# TABLE[0x10..0x13]=(c-3..c), c=0x13+4*T18[race]; race 0 (T18=0, t9M census
# 622/622) -> IDENTITY -> a raw blitShape IS race-0-exact. DEST = header
# rect (474,7) + (X 0x8d, Y 3) = (615,10) SCREEN; witness fit vs
# dbg-tSYSSCR9gA-a1/79_crell_after.png = 375/375 opaque px EXACT at
# (615,10) (scripts/tSYSSCR10_flagfit.py).
# PROVES on the LIVE port render (seed 5, home star owned by the player):
#   1 the log line 'ui sysview emblem rec 19 at 615,10' (T17[race0]=19);
#   2 the rendered px at (615..629, 10..34) equal game.pal[rec19] through
#     the identity ramp on >=95% of the record's opaque pixels;
#   3 the name text at the (515,10) band still paints GREEN for the owned
#     star (ink law: owner -> 0x13 pal19; unowned would be 0xf3 white).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tsysscr10_shots}
DISP=${DISP:-:99}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 --audio-trace >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; sleep 1.2; }
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.4; }
X 318 335            # RESUME -> campaign map (tSYSSCR1 nav law)
sleep 1
X 553 145            # STATUS rail -> status screen
sleep 1
X 80 121             # ROW 0 sun art centre -> SYSTEM view (home system)
sleep 1.5
shot sysview
kill $APP 2>/dev/null; kill $XV 2>/dev/null; wait 2>/dev/null

~/tools/revenv/bin/python - "$OUT" <<'PYEOF'
import sys, struct, re
from PIL import Image
import numpy as np
out = sys.argv[1]
fails = []
def need(cond, msg):
    print(("PASS " if cond else "FAIL ") + msg)
    if not cond: fails.append(msg)

log = open(out + "/app.log", errors="replace").read()
m = re.search(r"ui sysview emblem rec (\d+) at (\d+),(\d+)", log)
need(m is not None, "log line 'ui sysview emblem rec 19 at 615,10' present")
if not m:
    print("VERDICT", "FAIL" if fails else "PASS"); sys.exit(1)
rec, dx, dy = (int(v) for v in m.groups())
need(rec == 19, f"emblem rec == T17[race0] == 19, got {rec}")
need((dx, dy) == (615, 10), f"emblem dest == (615,10), got {(dx,dy)}")

# decode raceflag rec19 with the PORT law (bbox-diff dims, stream rec+0x18)
d = open("extracted/ascend01/data/raceflag.shp", "rb").read()
n = struct.unpack_from("<I", d, 4)[0]
tsz = struct.unpack_from("<I", d, 8)[0]
starts = [0x10 + tsz] + [struct.unpack_from("<Q", d, 0x10 + 8 * k)[0]
                         for k in range(n - 1)]
o = starts[19]
L, T, R, B = struct.unpack_from("<iiii", d, o + 8)
W, H = R - L + 1, B - T + 1
grid = np.full((H, W), -1, np.int32)
i = o + 0x18
for r in range(H):
    p = 0
    while True:
        C = d[i]; i += 1
        if C == 0: break
        if C == 1: p += d[i]; i += 1; continue
        cnt = C >> 1
        if C & 1:
            for _ in range(cnt):
                if 0 <= p < W: grid[r, p] = d[i]
                p += 1; i += 1
        else:
            v = d[i]; i += 1
            for _ in range(cnt):
                if 0 <= p < W: grid[r, p] = v
                p += 1
palraw = open("extracted/ascend01/data/game.pal", "rb").read()[:768]
pal = [tuple(int((v << 2) | (v >> 4)) for v in palraw[3 * i2:3 * i2 + 3])
       for i2 in range(256)]
a = np.array(Image.open(out + "/sysview.png").convert("RGB"), dtype=np.int32)
ok = tot = 0
for r in range(H):
    for c in range(W):
        v = grid[r, c]
        if v < 0: continue
        tot += 1
        if tuple(a[dy + r, dx + c]) == pal[int(v)]: ok += 1
f = ok / tot if tot else 0.0
need(f >= 0.95, f"emblem px game.pal[rec19] match {ok}/{tot} = {f:.3f} (>=0.95)")

# name band green check (owned star -> ink 0x13 = pal19 (0,170,81))
band = a[8:20, 500:610]
green = int(((band[:,:,1] > 120) & (band[:,:,0] < 90) & (band[:,:,2] < 120)).sum())
need(green > 20, f"owned-star name band paints green (px {green})")
print("VERDICT", "FAIL" if fails else "PASS")
sys.exit(1 if fails else 0)
PYEOF
