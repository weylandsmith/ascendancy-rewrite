#!/usr/bin/env bash
# tSYSSCR-9i witness (D38 item 7 / OQ-SYSSCR S3b residue R1): THE SHIP ROW
# PAINTS THROUGH THE MEASURED TEAM BLOCK. Law ui/sysview.h + ui/teamblock_law.h
# + docs/re/_wip_tSYSSCR9i.md F1..F5 (block [ds:0x48c33]+0x600 read from 602
# banked saves, byte-identical across 30 run dirs; blit direction
# screen := TABLE[src] verified in bytes 0x5cf77 install + 0x5d1c1 read;
# offline fit 0.7579 exact / 0.9455 with the post-blit painters masked vs
# 0.0427 for the raw draw, on dbg-tSYSSCR9gA-a1/79_crell_after.png).
# PROVES on the LIVE port render (seed 5 + --dbg-fleet-home hook, as t9h):
#   1 the log line reports team block 0x600 (rec33's selector arm: c88=1,
#     c8c=c98=0x28, T17[race0]=19 -> 0x14ecc -> +0x600);
#   2 the rendered ship-row pixels equal game.pal[BLOCK6[src]] on >=95% of the
#     opaque px at the law dest (name-text band masked per F4: the vendor
#     paints the row name AFTER the blit at 0x14f2d, so those px are text, not
#     sprite);
#   3 NEGATIVE CONTROL: the same pixels do NOT match the RAW (identity) draw on
#     >=95% — i.e. the translation is doing real work, the t9H raw draw would
#     FAIL this assertion (t9H measured 0.0427 raw agreement offline);
#   4 the planet row still paints at row 1 (t8 law regression, unchanged).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tsysscr9i_shots}
DISP=${DISP:-:99}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 --dbg-fleet-home --audio-trace >"$OUT/app.log" 2>&1 &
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
import sys, struct, re, glob, os, zipfile
from PIL import Image
import numpy as np
out = sys.argv[1]
fails = []
def need(cond, msg):
    print(("PASS " if cond else "FAIL ") + msg)
    if not cond: fails.append(msg)

log = open(out + "/app.log", errors="replace").read()
m = re.search(r"ui sysview row(\d+) ship art smship(\d+) rec (\d+) dest (-?\d+),(-?\d+) (\d+)x(\d+) \(team block 0x([0-9a-f]+)\)", log)
need(m is not None, "log line 'ui sysview rowN ship art smshipNN rec 3 dest X,Y WxH (team block 0xNN)' present")
if not m:
    print("VERDICT", "FAIL" if fails else "PASS"); sys.exit(1)
rowi, libn, rec, dx, dy, W, H, blk = m.groups()
rowi, libn, rec, dx, dy, W, H = (int(v) for v in (rowi, libn, rec, dx, dy, W, H))
need(rowi == 0, f"ship row is idx 0 (LOOP A ships-first), got {rowi}")
need(libn == 19 and rec == 3, f"art = smship19 rec 3, got smship{libn:02d} rec {rec}")
need(blk == "600", f"selector arm = team block 0x600 (rec33 law), got 0x{blk}")
def off(dim):
    dd = 37 - dim
    return (dd - (dd >> 31)) >> 1
need(dx == 525 + off(W) and dy == 166 + 84*rowi + off(H),
     f"law dest ({dx},{dy}) == ({525+off(W)},{166+84*rowi+off(H)})")

# THE TABLE: read block +0x600 the same way the generator did (pointer law).
D_BASE, SIG = 0x242000, (639, 479, 640, 480)
savd = None
for cand in sorted(glob.glob("work/r1/dbg-tSYSSCR9g*-*/save")):
    savd = cand
if not savd:
    print("FAIL no banked save dir to read block +0x600 from"); print("VERDICT FAIL"); sys.exit(1)
slot = sorted(glob.glob(os.path.join(savd, "*.sav")), key=os.path.getmtime)[-1]
mem = zipfile.ZipFile(slot).read("Memory")
hs = [h for h in range(0, 0x2000)
      if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
      and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
need(len(hs) == 1, f"BDA signature H unique in {os.path.basename(slot)}")
Hh_ = hs[0]
need(tuple(struct.unpack_from("<4I", mem, D_BASE + 0x48518 + Hh_)) == SIG,
     "surface-descriptor signature 639/479/640/480 verifies (pointer law self-check)")
base = struct.unpack_from("<I", mem, D_BASE + 0x48c33 + Hh_)[0]
blk6 = mem[base + 0x600 + Hh_: base + 0x600 + Hh_ + 256]
need(len(blk6) == 256, f"block +0x600 read (256 B) from base {hex(base)}")

lib = open("extracted/ascend01/data/smship19.shp", "rb").read()
count, tsz = struct.unpack_from("<II", lib, 4)
starts = [0x10 + tsz] + [struct.unpack_from("<I", lib, 0x10 + (j-1)*8)[0] for j in range(1, count)] + [len(lib)]
r0 = starts[rec]
b_off, s_off = r0 + 8, r0 + 0x18
L, T, R, B = struct.unpack_from("<4i", lib, b_off)
RW, RH = R - L + 1, B - T + 1
need((RW, RH) == (W, H), f"record {rec} file dims {RW}x{RH} == logged {W}x{H}")
def walk(buf, i, W, rows):
    grid = []
    for r in range(rows):
        row = []; p = 0
        while True:
            C = buf[i]; i += 1
            if C == 0: break
            if C == 1:
                p += buf[i]; i += 1
                row += [None]*buf[i-1]
                continue
            n = C >> 1
            if C & 1:
                row += list(buf[i:i+n]); i += n; p += n
            else:
                v = buf[i]; i += 1
                row += [v]*n; p += n
        grid.append(row[:W])
    return grid
grid = walk(lib, s_off, RW, RH)
pal = open("extracted/ascend01/data/game.pal", "rb").read()
lut = np.array([[(v << 2) | (v >> 4) for v in pal[i*3:i*3+3]] for i in range(256)], dtype=np.int32)
shot = np.array(Image.open(out + "/sysview.png").convert("RGB"), dtype=np.int32)
# NAME-TEXT BAND MASK (F4: the vendor paints the row name AFTER the blit at
# 0x14f2d; row-0 band y=147..162 per the 147+84*i law) — those px are text.
tot = okT = okR = 0
for r_ in range(RH):
    sy = dy + r_
    if 146 <= sy <= 162:
        continue
    for c_ in range(RW):
        v = grid[r_][c_] if c_ < len(grid[r_]) else None
        if v is None: continue
        sx = dx + c_
        if not (0 <= sx < 640 and 0 <= sy < 480): continue
        # t9j owner-flag overlay mask: raceflag rec19 14x24 at (477,147)
        # paints AFTER the blit (vendor order art->flag->name->pips,
        # _wip_tSYSSCR9j F11/F13) — those px are flag, not BLOCK6.
        if 147 <= sy <= 170 and 477 <= sx <= 491: continue
        tot += 1
        if tuple(shot[sy, sx]) == tuple(lut[blk6[v]]): okT += 1
        if tuple(shot[sy, sx]) == tuple(lut[v]): okR += 1
fT = okT / tot if tot else 0
fR = okR / tot if tot else 0
need(tot > 3000, f"opaque px in scope {tot} (> 3000)")
need(fT >= 0.95, f"TRANSLATED render game.pal[BLOCK6[src]] matches {okT}/{tot} = {fT:.3f} (>=0.95 required)")
need(fR < 0.95, f"NEGATIVE CONTROL: raw identity draw matches only {okR}/{tot} = {fR:.3f} (< 0.95, so the translation is doing the work)")

# planet row shifted to row 1: green name pixels in band y231..243 x477..520
band = shot[231:244, 494:521]  # t9j: x>=494 (owner flag glyph now occupies 477..491, green ramp)
green = int(((band[:,:,1] > 120) & (band[:,:,0] < 100) & (band[:,:,2] < 140)).sum())
need(green > 20, f"row-1 planet name band y231 has green text ({green} px) — t8 law at row 1")
band0 = shot[147:160, 494:521]  # t9j: x>=494 (flag 477..491 is legitimately green now)
green0 = int(((band0[:,:,1] > 120) & (band0[:,:,0] < 100) & (band0[:,:,2] < 140)).sum())
need(green0 < 5, f"row-0 name band EMPTY (ship row, name seam) got {green0} green px")
print("VERDICT", "FAIL" if fails else "PASS")
sys.exit(1 if fails else 0)
PYEOF
