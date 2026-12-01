#!/usr/bin/env bash
# tSTARCLICK witness (D38 item 6): the PLANETS/STATUS row click is KIND-TYPED.
# LAW (docs/re/_wip_tSTARCLICK.md F1/F7/F10): vendor fn 0x51cc7 msg-0x1c01 arm
# 0x51f3b dispatches the clicked row ITEM by kind byte — kinds 1/2/3 (planet)
# -> 0x51fb5 RING-A STATE 17 (planet screen); kind 4 (the sun/star item, the
# DAT_43504 selected-star datum, same datum the map star-click fn 0x28e70
# stores) -> 0x51ff6 RING-A STATE 16 (SYSTEM screen). help planet.txt info12:
# "click on either the planet or the star to go directly to them".
# PROVES: (1) clicking the row's SUN art (measured bbox x16..145,
#            rowTop+2..rowTop+127, t427 F5/F6) opens the SYSTEM view (state 16);
#        (2) clicking the row's PLANET/text zone still opens the PLANET view
#            (state 17) — the t406 route is untouched;
#        (3) Escape from the sun-opened system view returns to the status
#            screen (stack pop, t410/t252 law);
#        (4) zero laser01 anywhere (t404 silent-map law holds through the new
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
# ROW 0 sun art centre: rowTop = kStatusRowsTop(57) + 64 = 121, sun centre x=80.
X 80 121             # SUN click -> system view (state 16) [the D38-6 fix]
sleep 0.5
shot sun-open
K Escape             # system view -> back to status (stack pop)
sleep 0.5
# ROW 0 planet-sphere zone: x=300 (right of the sun bbox 145, inside the row
# band 57..197) -> the t406 planet route must still fire.
X 300 100            # PLANET/text zone -> planet view (state 17)
sleep 0.5
shot planet-open
K Escape
shot back

kill $APP 2>/dev/null; kill $XV 2>/dev/null
wait 2>/dev/null

L="$OUT/app.log"
pass=1
chk() { n=$(grep -cE "$2" "$L"); if [ "$n" -ge "${3:-1}" ]; then echo "PASS  $1 ($n)"; else echo "FAIL  $1 (got $n, want >=${3:-1})"; pass=0; fi; }
chkzero() { n=$(grep -cE "$2" "$L"); if [ "$n" -eq 0 ]; then echo "PASS  $1 (0)"; else echo "FAIL  $1 (got $n, want 0)"; pass=0; fi; }
chk  "rail opened status"        'ui screen map -> Planets \(STATUS\)' 1
chk  "SUN click -> system view"  'ui status sun .* -> system view \(state 16\)' 1
chk  "PLANET-zone click -> planet view" 'ui status select .* -> planet view \(state 17\)' 1
chk  "escaped back"              'esc' 2
chkzero "no laser01 anywhere"    'laser01' 0
# ORDERING: the sun line must precede the planet line (the sun click was first).
sunl=$(grep -nE 'ui status sun' "$L" | head -1 | cut -d: -f1)
plnl=$(grep -nE 'ui status select' "$L" | head -1 | cut -d: -f1)
if [ -n "$sunl" ] && [ -n "$plnl" ] && [ "$sunl" -lt "$plnl" ]; then
  echo "PASS  sun before planet ($sunl < $plnl)"
else
  echo "FAIL  sun-before-planet (sun=$sunl planet=$plnl)"; pass=0
fi
[ $pass -eq 1 ] && echo "VERDICT PASS" || echo "VERDICT FAIL"
echo DONE
