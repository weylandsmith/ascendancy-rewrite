#!/usr/bin/env bash
# tSYS2-ROWCLICK witness (D44 item 6) — does a planet ROW click in the port's
# system view still blank the right-hand button art?
#
# LAW being witnessed (docs/re/_wip_tSYS2ROWCLICK.md F2, measured on the banked
# VENDOR pair work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png ->
# 81_row_after.png): the vendor's detail repaint is structurally bounded to the
# UPPER rail. Per-band changed-pixel counts in x466..639 across a vendor row
# click:
#     hdr   0-49    6146   (detail header repaint)
#     row1  55-85   5194   (button faces gone)
#     row2  103-133 4885   (k19 chrome replaces the faces)
#     list  142-394 16286  (build-slot list swap)
#     gap   395-402    0
#     row4  403-433    0   *** the console rows are NOT touched
#     row5  442-472    0   ***
#
# Assertions on the PORT (post-fix):
#   (1) row4/row5 changed px == 0 and their non-bg face px survive the click
#       (pre-fix the port lost 3844 + 3131 px to the (16,16,24) backdrop);
#   (2) the UPPER-rail detail laws are UNCHANGED: row1 loses its faces to black
#       and row2 is replaced by k19 chrome (changed px in the same order of
#       magnitude as the vendor's 5194 / 4885);
#   (3) the console is still LIVE after a row click: clicking BATROTLEFT
#       (windows.txt rect 479,403-493,433) after the row click must move the
#       system camera yaw ("ui sysview cam yaw" in the app log).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/trowclick2}
DISP=${DISP:-:99}
rm -rf "$OUT"; mkdir -p "$OUT"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/app.log"; sleep 1.0; }
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.4; }

X 318 335            # RESUME -> campaign map
sleep 1
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/app.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
if [ -z "$HS" ]; then echo "NO HOME STAR DIAGNOSTIC"; fi
HX=${HS%,*}; HY=${HS#*,}
echo "home star pixel: $HX,$HY"
X "$HX" "$HY"        # STAR CLICK -> system view (state 16)
sleep 0.8
shot before
# ROW CLICK: BatListWnd interior 474,142-632,394; row band 0 = y142..226.
X "${ROWX:-543}" "${ROWY:-180}"
sleep 0.8
shot after_rowclick
# CONSOLE STILL LIVE: BATROTLEFT rect 479,403-493,433 -> click its centre.
YAW_BEFORE=$(grep -oE 'ui sysview cam yaw [-0-9.]+' "$OUT/app.log" | tail -1 | grep -oE '[-0-9.]+$')
X 486 418            # rotate-left button centre
sleep 1.2
X 486 418
sleep 1.2
YAW_AFTER=$(grep -oE 'ui sysview cam yaw [-0-9.]+' "$OUT/app.log" | tail -1 | grep -oE '[-0-9.]+$')
shot after_rotate
echo "yaw before console-click: ${YAW_BEFORE:-none}  after: ${YAW_AFTER:-none}"
grep -n "ui sysview cam yaw\|ui sysview row" "$OUT/app.log" | tail -8
# ASSERT (3): the console is still LIVE after the row click — the yaw moved.
if [ -z "$YAW_BEFORE" ]; then YAW_BEFORE=0.0; fi
if [ -z "$YAW_AFTER" ]; then echo "assert(3) rotate-after-rowclick: FAIL (no yaw log at all)"; else
  if [ "$YAW_BEFORE" != "$YAW_AFTER" ]; then
    echo "assert(3) rotate-after-rowclick: PASS (yaw $YAW_BEFORE -> $YAW_AFTER)"
  else
    echo "assert(3) rotate-after-rowclick: FAIL (yaw unchanged $YAW_AFTER)"
  fi
fi

kill $APP 2>/dev/null; kill $XV 2>/dev/null
pkill -x ascendancy 2>/dev/null

PY=${PY:-/home/hrethric/tools/revenv/bin/python}
"$PY" - "$OUT/before.png" "$OUT/after_rowclick.png" <<'PYEOF'
import sys
import numpy as np
from PIL import Image

a = np.array(Image.open(sys.argv[1]).convert("RGB"), dtype=int)
b = np.array(Image.open(sys.argv[2]).convert("RGB"), dtype=int)
h = min(a.shape[0], b.shape[0]); w = min(a.shape[1], b.shape[1])
a, b = a[:h, :w], b[:h, :w]
d = (a != b).any(axis=2)
bg = np.array([16, 16, 24])
# vendor numbers measured off 79_crell_after -> 81_row_after (x466..639)
vendor = {"hdr 0-49": 6146, "row1 55-85": 5194, "row2 103-133": 4885,
          "list 142-394": 16286, "gap 395-402": 0, "row4 403-433": 0,
          "row5 442-472": 0}
print(f"{'band':16s} {'port changed':>12s} {'vendor changed':>14s}  non-bg before -> after")
ok_bottom = True
for n, y0, y1 in [("hdr 0-49", 0, 49), ("row1 55-85", 55, 85),
                  ("row2 103-133", 103, 133), ("list 142-394", 142, 394),
                  ("gap 395-402", 395, 402), ("row4 403-433", 403, 433),
                  ("row5 442-472", 442, 472)]:
    ch = int(d[y0:y1 + 1, 466:640].sum())
    nba = int((np.abs(a[y0:y1 + 1, 466:640] - bg).sum(axis=2) > 0).sum())
    nbb = int((np.abs(b[y0:y1 + 1, 466:640] - bg).sum(axis=2) > 0).sum())
    print(f"{n:16s} {ch:12d} {vendor[n]:14d}  {nba:6d} -> {nbb}")
    if n in ("row4 403-433", "row5 442-472"):
        ok_bottom = ok_bottom and ch == 0 and nbb == nba
print("assert(1) bottom console rows survive the row click:",
      "PASS" if ok_bottom else "FAIL")
r1 = int(d[55:86, 466:640].sum()); r2 = int(d[103:134, 466:640].sum())
ok_upper = r1 > 2000 and r2 > 2000
print(f"assert(2) upper-rail detail laws still fire (row1 {r1} > 2000, "
      f"row2 {r2} > 2000):", "PASS" if ok_upper else "FAIL")
print("VERDICT", "PASS" if (ok_bottom and ok_upper) else "FAIL")
PYEOF
echo DONE
