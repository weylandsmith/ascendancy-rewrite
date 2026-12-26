#!/usr/bin/env bash
# tSTARCLICK (D38 item 6) + tP10-SYSROW-DCLICK-B: the PLANETS/STATUS row
# press branches on MOUSE X.
# LAW (docs/re/_wip_tP10SYSROW.md F13/F15/F18/F19, ledger OQ-P10-SYSROW
# clauses (4)-(7); LIVE-witnessed on the vendor in runs
# dbg-tP10SYSROWW2/-W4/-W5): the STATPLANLST row press posts msg 0x1c01 with
# the HOVER row (fn 0x33320; the hover gate 0x33344..0x33350 no-POSTS when no
# row is hovered), and STATUSWND's arm 0x51a67 splits on mouse X at 0x51a78
# (`cmp dword [DS 0x484ec], 0x96 / jle`): X > 150 -> DAT 0x43508 + msg 0x11 ->
# fn 0x56e10 -> SCREEN 17 (the planet allocation screen); X <= 150 -> DAT
# 0x43504 + msg 0x10 -> fn 0x56e10 -> SCREEN 16 (the star-system view).
# Vendor witness: press x=300 -> ebx=0x11 axis 10->17; press x=100 -> ebx=0x10
# axis 10->16. NOT a click count (no timer on the path).
# SUPERSEDED here: the tSTARCLICK sun-art-bbox split (x16..145) — the kind
# table it was fitted to (fn 0x51cc4) belongs to a DIFFERENT window class
# (single pointer at DS 0x247fb8; the STATUS list's parent carries fn 0x51834).
# The sun (centre x=80) sits inside the measured star half, so planet.txt
# info12 ("click on either the planet or the star to go directly to them")
# still holds.
# PROVES: (1) a press on the row's LEFT half (x<=150, where the sun art is)
#            opens the SYSTEM view (state 16);
#        (2) a press on the row's RIGHT half (x>150) opens the PLANET view
#            (state 17) — the t406 route;
#        (3) a press with NO row under it (the y47..56 divider strip) is
#            INERT — the hover gate 0x3334f no-post leg;
#        (4) Escape from the star-opened system view returns to the status
#            screen (stack pop, t410/t252 law);
#        (5) zero laser01 anywhere (t404 silent-map law holds through the new
#            route).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tstarclick_shots}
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
X 553 145            # STATUS rail button -> status screen
sleep 1
shot status-open
# HOVER GATE FIRST (Escape from the planet screen is inert in the port, so
# this check must run while still on the status screen): the divider strip
# y47..56 has no row under the cursor (the vendor's fn 0x3334f no-post leg).
# A press there must open NOTHING.
before=$(grep -cE 'ui status (star|select)' "$OUT/app.log")
X 300 50
sleep 0.5
after=$(grep -cE 'ui status (star|select)' "$OUT/app.log")
echo "hovergate before=$before after=$after" >>"$OUT/app.log"
# ROW 0 LEFT HALF (the sun art; x<=150 is the vendor's STAR half — the
# witness press x=100 fired ebx=0x10): row 0 spans y 57..197.
X 80 121             # x<=150 -> system view (state 16) [the D38-6 fix]
sleep 0.5
shot star-open
K Escape             # system view -> back to status (stack pop)
sleep 0.5
# ROW 0 RIGHT HALF (x>150 = the vendor's PLANET half; witness press x=300
# fired ebx=0x11 -> screen 17).
X 300 100            # x>150 -> planet view (state 17)
sleep 0.5
shot planet-open
K Escape             # the planet screen's Escape: idle -> pops one level
                     # (tP10-ESCPLANET, 0x55ead); the 'escaped back' check
                     # counts both esc lines
shot back

kill $APP 2>/dev/null; kill $XV 2>/dev/null
wait 2>/dev/null

L="$OUT/app.log"
pass=1
chk() { n=$(grep -cE "$2" "$L"); if [ "$n" -ge "${3:-1}" ]; then echo "PASS  $1 ($n)"; else echo "FAIL  $1 (got $n, want >=${3:-1})"; pass=0; fi; }
chkzero() { n=$(grep -cE "$2" "$L"); if [ "$n" -eq 0 ]; then echo "PASS  $1 (0)"; else echo "FAIL  $1 (got $n, want 0)"; pass=0; fi; }
chk  "rail opened status"        'ui screen map -> Planets \(STATUS\)' 1
chk  "LEFT-half press -> system view" 'ui status star .* -> system view \(state 16\)' 1
chk  "RIGHT-half press -> planet view" 'ui status select .* -> planet view \(state 17\)' 1
chk  "escaped back"              'esc' 2
chkzero "no laser01 anywhere"    'laser01' 0
if [ "$(grep -o 'hovergate before=\([0-9]*\)' "$L" | tail -1 | cut -d= -f2)" = \
     "$(grep -o 'after=\([0-9]*\)' "$L" | tail -1 | cut -d= -f2)" ]; then
  echo "PASS  hover gate: the divider-strip press opened nothing"
else
  echo "FAIL  hover gate: a press with no row under it opened a screen"; pass=0
fi
# ORDERING: the star line must precede the planet line (left press was first).
sunl=$(grep -nE 'ui status star' "$L" | head -1 | cut -d: -f1)
plnl=$(grep -nE 'ui status select' "$L" | head -1 | cut -d: -f1)
if [ -n "$sunl" ] && [ -n "$plnl" ] && [ "$sunl" -lt "$plnl" ]; then
  echo "PASS  star before planet ($sunl < $plnl)"
else
  echo "FAIL  star-before-planet (star=$sunl planet=$plnl)"; pass=0
fi
[ $pass -eq 1 ] && echo "VERDICT PASS" || echo "VERDICT FAIL"
echo DONE
