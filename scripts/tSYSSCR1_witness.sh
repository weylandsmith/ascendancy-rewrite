#!/usr/bin/env bash
# tSYSSCR-1 witness (D38 item 7): the SYSTEM DISPLAY (state 16) chrome.
# LAW (docs/re/_wip_tSYSSCR1.md F3/F4/F5/F9/F12/F13/F17):
#   - 16battle.tmp rec0 IS the state-16 backdrop (frame x0..6/x633..639/
#     y0..6/y473..479, divider x466..473, console bezels y403..472);
#   - field interior PURE BLACK (BACKGRNDCOLOR 0), grid pal97 (20,93,142),
#     stalks pal144 (211,255,8);
#   - toggles TOGGRID/TOGELEV ON = well maroon (89,24,56) (t425c swap
#     242->80, fit 1.00);
#   - object-mode faces k7 MyItems @479,103(+3,+1) + k9 OtherItems
#     @557,103 paint the 103..133 row (the four device faces k12..15 are
#     NOT painted — seam S1);
#   - header: star NAME green (0,170,81) at (515,10), CLASS white at
#     (515,19); list interior black + owned-planet row pal19 at (477,147).
# PROVES (pixel assertions on the live port render):
#   1 backdrop frame/divider/console painted on state 16 (not on the map);
#   2 field interior black + pal97 grid pixels present;
#   3 BOTH toggle wells read maroon ON at their rects;
#   4 the wide object-mode faces paint the W/S/Z/I row (navy well px at
#     495,118 inside the old W rect = k7 content, not the vector box);
#   5 header name/class text bands at (515,10)/(515,19);
#   6 list interior black with a green name row at y147 (owned home star).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tsysscr1_shots}
DISP=${DISP:-:97}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 --audio-trace >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; sleep 1.2; }
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.4; }
K() { DISPLAY=$DISP ./tools/xsend "Ascendancy" key "$1"; sleep 0.4; }

X 318 335            # RESUME -> campaign map
sleep 1
shot map-before
X 553 145            # STATUS rail -> status screen
sleep 1
# ROW 0 sun art centre (tSTARCLICK law) -> SYSTEM view (state 16).
X 80 121
sleep 1
shot sysview
# TWO-CLICK SELECT LAW (planet.txt info01): the colonised dot 0 rides the
# tSYSSCR-2 measured field camera (docs/re/_wip_tSYSSCR2.md F8): layout r =
# 3+2*i cells golden-angle, projected y = H + B/(DC+Y) => dot 0 sphere centre
# (288,284) (base (286,322); python-computed from the pinned constants).
# Click 1 SELECTS (log "ui system select dot 0", NO open line); click 2 OPENS
# (log "-> planet view (state 17)").
X 288 284
sleep 0.5
shot sysview-sel1
X 288 284
sleep 0.5
shot sysview-open
K Escape
shot back

kill $APP 2>/dev/null; kill $XV 2>/dev/null; wait 2>/dev/null

~/tools/revenv/bin/python - "$OUT" <<'PYEOF'
import sys
from PIL import Image
out = sys.argv[1]
def px(im): return im.load()
fails = []
def need(cond, msg):
    print(("PASS " if cond else "FAIL ") + msg)
    if not cond: fails.append(msg)

m = Image.open(out + "/map-before.png").convert("RGB")
s = Image.open(out + "/sysview.png").convert("RGB")
mp, sp = px(m), px(s)

def near(c, t, tol=6): return all(abs(a-b) <= tol for a, b in zip(c, t))

# 1 backdrop: frame + divider + console bezels painted on the sysview and
#   NOT identically on the map (the .tmp is state-16-only).
frame_ok = sum(1 for x in range(0,7) for y in range(0,480,7) if sp[x,y] != (0,0,0) and sp[x,y] != (16,16,24)) >= 50
need(frame_ok, "backdrop left frame band x0..6 painted on sysview")
div = sum(1 for y in range(0,480,7) if sp[466,y] != (0,0,0) and sp[466,y] != (16,16,24))
need(div >= 60, f"divider x466 painted full-height ({div}/69 samples)")
con = sum(1 for x in range(474,633,7) for y in (403,440,471) if sp[x,y] != (0,0,0) and sp[x,y] != (16,16,24))
need(con >= 50, f"console bezel band painted ({con}/69)")
# F18 witness-law note: the map screen's OWN chrome also paints a gray
# divider at x466 — "absent on map" is the WRONG discriminator. The .tmp
# divider column is the vendor gray-bevel family (r==g==b, 60..130:
# (89,89,89)/(81,81,81) dominant in the capture); the port must LAND in
# that family on the sysview.
fam = sum(1 for y in range(0,480,7)
          if sp[466,y][0] == sp[466,y][1] == sp[466,y][2] and 60 <= sp[466,y][0] <= 130)
need(fam >= 40, f"divider x466 in the vendor gray-bevel family ({fam}/69)")

# 2 field interior black + pal97 grid present
black = sum(1 for x in range(20,450,13) for y in range(20,460,13) if sp[x,y] == (0,0,0))
need(black > 0.6*33*34, f"field interior majority black ({black}/{33*34})")
grid = sum(1 for x in range(7,466) for y in range(7,473) if near(sp[x,y], (20,93,142), 4))
need(grid > 500, f"pal97 grid pixels present ({grid})")

# 3 toggle wells maroon ON (TOGGRID 557,403-587,433; TOGELEV 596,403-626,433)
tg = sum(1 for x in range(557,588) for y in range(403,434) if near(sp[x,y], (89,24,56), 4))
te = sum(1 for x in range(596,627) for y in range(403,434) if near(sp[x,y], (89,24,56), 4))
need(tg > 100, f"TOGGRID ON well maroon ({tg} px)")
need(te > 100, f"TOGELEV ON well maroon ({te} px)")

# 4 object-mode wide faces on the 103..133 row: k7/k9 navy-well (12,32,48)
#   content px inside the old W rect (479..509) and Z rect (557..587).
w7 = sum(1 for x in range(482,549) for y in range(104,131) if near(sp[x,y], (12,32,48), 4))
w9 = sum(1 for x in range(557,627) for y in range(104,131) if near(sp[x,y], (12,32,48), 4))
need(w7 > 200, f"wide MyItems face k7 paints the W+S row ({w7} navy px)")
need(w9 > 200, f"wide OtherItems face k9 paints the Z+I row ({w9} navy px)")

# 5 header text bands: green name row y10..18, white class row y19..31
gn = sum(1 for x in range(515,634) for y in range(8,19) if near(sp[x,y], (0,170,81), 30) and sp[x,y][1] > 120)
wh = sum(1 for x in range(515,634) for y in range(19,32) if all(v > 200 for v in sp[x,y]))
need(gn > 20, f"header NAME green px band y8..18 ({gn})")
need(wh > 20, f"header CLASS white px band y19..31 ({wh})")

# 6 list interior black + green row at y147
lb = sum(1 for x in range(480,630,5) for y in range(150,392,5) if sp[x,y] == (0,0,0))
need(lb > 0.8*30*49, f"list interior black ({lb}/{30*49})")
gr = sum(1 for x in range(477,632) for y in range(147,160) if near(sp[x,y], (0,170,81), 30) and sp[x,y][1] > 120)
need(gr > 10, f"owned-planet row green text at y147 ({gr})")

# 8 tSYSSCR-2 FIELD LAW (docs/re/_wip_tSYSSCR2.md F5/F8): the grid is the
#   measured square-grid-in-perspective: constant-depth rows at
#   y = H + B/(DC+Y) (H=-26.11 B=18004.5 DC=51.76, 27 rows j=-13..13).
#   Assert the ladder rows in the CENTRAL column x=238 (grid-blue within 30
#   of pal97 ramp OR pal98/99) and the measured fan spacing at row 346 (~17px).
LAD = [252,256,261,265,270,275,280,286,291,297,303,309,315,322,329,336,343,
       351,359,367,376,385,395,405,416,427,438]
def gridish(p):
    r,g,b = p
    return b > 90 and b > r + 40 and g > r + 20 and r < 160
hit = sum(1 for yy in LAD if any(gridish(sp[x,y]) for x in (228,233,238,243,248)
                                 for y in (yy-1,yy,yy+1)))
need(hit >= 24, f"ladder rows present at x=238 (+-1px) ({hit}/27)")
row346 = [x for x in range(60,420) if gridish(sp[x,346])]
gaps = [b-a for a,b in zip(row346, row346[1:]) if 5 < b-a < 40]
med = sorted(gaps)[len(gaps)//2] if gaps else 0
need(len(gaps) >= 15 and 14 <= med <= 20,
     f"fan spacing at row 346 ~17px (median {med}, {len(gaps)} gaps)")
# sun core near (238,237) (F8: white core centroid (234,237); port lift 5.4
# cells -> (238,237)); assert a bright core within +-6 px of (238,237).
sun = [(x,y) for y in range(225,250) for x in range(222,255)
       if min(sp[x,y]) > 170]
need(len(sun) >= 4, f"sun white core near (238,237) ({len(sun)} px)")
# stalk verticality: pal144 (211,255,8) run of >=10 px in ONE column
best_run, col = 0, -1
for x in range(20, 460):
    run = 0
    for y in range(150, 460):
        if near(sp[x,y], (211,255,8), 30):
            run += 1; best_run = max(best_run, run); col = x
        else:
            run = 0
need(best_run >= 10, f"vertical pal144 stalk exists (col {col}, {best_run}px)")

# 7 TWO-CLICK SELECT LAW (planet.txt info01): log order — exactly ONE
#   "select dot" line before the FIRST "-> planet view", and the open line
#   appears only AFTER the second click (open count == 1 after 2 clicks).
log = open(out + "/app.log").read()
lines = log.splitlines()
sel_idx = [i for i,l in enumerate(lines) if "ui system select dot" in l]
open_idx = [i for i,l in enumerate(lines) if "-> planet view (state 17)" in l and "ui system" in l]
need(len(sel_idx) >= 1, f"first dot click SELECTS (log has select line: {len(sel_idx)})")
need(len(open_idx) == 1 and sel_idx and open_idx[0] > sel_idx[0],
     f"planet opens ONLY on the SECOND click (select@{sel_idx[:2]} open@{open_idx})")
# the shot after click 2 is the planet screen (state 17): its chrome is the
# 17np backdrop, NOT the state-16 console bezels (console gap y434..441
# painted only on state 16).
o = Image.open(out + "/sysview-open.png").convert("RGB"); op = px(o)
gap = sum(1 for x in range(474,633,7) for y in (434,437,440) if op[x,y] != (0,0,0) and op[x,y] != (16,16,24))
need(gap < 30, f"after click 2 the view LEFT state 16 (console-gap painted {gap}/174)")

print("T438-WITNESS" if False else ("WITNESS PASS" if not fails else "WITNESS FAIL: " + "; ".join(fails)))
sys.exit(1 if fails else 0)
PYEOF
RC=$?
echo "WITNESS_RC=$RC"
exit $RC
