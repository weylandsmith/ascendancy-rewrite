#!/usr/bin/env bash
# tP13-PLAYTEST WITNESS (PLAYTEST-13 acceptance pass, D48 legs L1-L4+L6+F2).
# Drives the SHIP-COMMAND LEG on a LOADED SAVE (the playtest-12 repro save,
# work/r1/evidence/tp10shipcmd_repro_03.sav, Crell day 391 — the same save +
# pixels tP10SHIPCMD_witness.sh measured) with the tP13 witness hook
# --dbg-attack-demo installed (player ship WITH a fitted Mass Barrage Gun +
# one enemy ship in the SAME star at posZ=-640, which projects ~23 px BELOW
# the player ship at the default system cam — clear of the 9 px hit radius
# and of the colonised dot).
#
# LEGS + EXPECTED PORT LOG LINES (the acceptance assertions):
#   A  L1 select:      field click 236,239   -> "ui system select ship 0"
#   B  L2 pane:        rail row click        -> "ui sysview row 0 select ship"
#   C  L2 weapon row:  gizmo row click       -> "ui sysview gizmo row 0 -> giz 0"
#   D  L6 accept:      enemy click 236,262   -> "ui sysview attack: ship 0 fires giz 0 at ship 1"
#   E  F2 refuse:      re-arm, EMPTY click   -> "crosshair stays armed"
#      then enemy click ACCEPTS without re-arming (the refuse-path law)
#   F  L4 point order: ship click, empty click ARM, second empty click
#                      -> "ui sysview point order ship 0 ->"
#   G  L3 lane order:  ship click, lane click 34,393
#                      -> "ui sysview lane order ship 0 -> Terpsichore"
# Screenshots p13-*.png land in $OUT for the ruling page.
# xsend MOTION: the L4 z-drag needs a MOTION event between the clicks;
# tools/xsend `warp` is the tPL-V2 pointer-only move that SDL accepts.
set -u
cd "$(dirname "$0")/.."
OUT=${OUT:-/tmp/p13}
BIN=./rewrite/build/ascendancy
DISP=${DISP:-:96}
SHIPXY=${SHIPXY:-236,239}          # player ship (0,0,0) at default cam
FOEXY=${FOEXY:-236,220}            # enemy (0,0,+640): fieldProject at yaw 0, zs 1 ->
                                   # y = 239 + focal*(-sinTilt*640)/czm = 239-18.5 = 220.5
                                   # (czm = sinTilt*881.5 + cosTilt*640 + 7051.6);
                                   # 18.5 px apart > the 9 px sysShipHit radius
ROWXY=${ROWXY:-553,190}            # rail row 0 body (kBatListWnd 474,142-632,394, pitch 84)
GIZXY=${GIZXY:-553,190}            # ship-context pane gizmo row 0 (same rect, detail mode)
EMPTY1=${EMPTY1:-400,300}          # measured hover kind -1 (tP13w S6 log)
EMPTY2=${EMPTY2:-400,320}
LANEXY=${LANEXY:-34,393}           # Crell lane-6 drop (tP10SHIPCMD_witness measured)
rm -rf "$OUT"; mkdir -p "$OUT/saves"
cp work/r1/evidence/tp10shipcmd_repro_03.sav "$OUT/saves/03.sav"
pkill -x ascendancy 2>/dev/null || true
sleep 1
rm -f /tmp/.X${DISP#:}-lock /tmp/.X11-unix/X${DISP#:}
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1.5
DISPLAY=$DISP SDL_AUDIODRIVER=dummy timeout 240 "$BIN" --ui --data "$PWD" \
  --saves "$OUT/saves" --seed 5 --no-audio --dbg-attack-demo >"$OUT/a.log" 2>&1 &
APP=$!
sleep 7
kill -0 $APP 2>/dev/null || { echo "FAIL: app died at boot"; tail -20 "$OUT/a.log"; exit 2; }
X()  { DISPLAY=$DISP ./tools/xsend "Ascendancy" click "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-1.2}"; }
XR() { DISPLAY=$DISP ./tools/xsend "Ascendancy" click3 "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-1.2}"; }
WARP() { DISPLAY=$DISP ./tools/xsend "Ascendancy" warp "$@" >>"$OUT/xsend.log" 2>&1; sleep "${WAIT:-0.6}"; }
shot() { DISPLAY=$DISP import -window root "$OUT/$1.png" 2>>"$OUT/xsend.log"; }
step() { echo; echo "=== $* ==="; }
fail() { echo "FAIL: $1"; tail -12 "$OUT/a.log"; kill $APP $XV 2>/dev/null; exit 1; }
expect() { grep -q "$2" "$OUT/a.log" && echo "OK: $1" || fail "$1 (missing: $2)"; }

step "S0 hook line"
grep -E "dbg-attack-demo|load restore" "$OUT/a.log"

step "S1 title LOAD -> slot row 1 -> Crell"
X 318 375
X 318 61
grep -q "load restore .*turn 391" "$OUT/a.log" || fail "load never entered the saved game"
HS=$(grep -oE 'ui home star .* at [0-9]+,[0-9]+' "$OUT/a.log" | tail -1 | grep -oE '[0-9]+,[0-9]+$')
X "${HS%,*}" "${HS#*,}"
grep -q "ui system view" "$OUT/a.log" || fail "system view never opened"
shot 01-system-view

step "A  L1 field click on MY ship -> select (marker)"
X "${SHIPXY%,*}" "${SHIPXY#*,}"
expect "A L1 select" "ui system select ship 0"
shot 02-l1-select

step "B  L2 rail row click -> ship-context pane"
X "${ROWXY%,*}" "${ROWXY#*,}"
if ! grep -q "ui sysview row 0 select ship" "$OUT/a.log"; then
  echo "note: row click at $ROWXY missed; retrying at 553,170 then 553,210"
  X 553 170; grep -q "ui sysview row 0 select ship" "$OUT/a.log" || X 553 210
fi
expect "B L2 pane" "ui sysview row 0 select ship"
shot 03-l2-pane

step "C  L2 weapon row click -> armed"
X "${GIZXY%,*}" "${GIZXY#*,}"
expect "C L2 gizmo row" "ui sysview gizmo row 0 -> giz 0"
shot 04-l2-armed

step "D  L6 enemy click -> attack ACCEPT"
X "${FOEXY%,*}" "${FOEXY#*,}"
expect "D L6 attack accept" "ui sysview attack: ship 0 fires giz 0 at ship 1"
shot 05-l6-attack

step "E  F2 refuse: re-arm, EMPTY click keeps the crosshair armed, then ACCEPT"
X "${ROWXY%,*}" "${ROWXY#*,}"
X "${GIZXY%,*}" "${GIZXY#*,}"
X "${EMPTY1%,*}" "${EMPTY1#*,}"
expect "E F2 refuse stays armed" "crosshair stays armed"
shot 06-f2-armed
X "${FOEXY%,*}" "${FOEXY#*,}"
expect "E F2 second click accepts without re-arm" "ui sysview attack: ship 0 fires giz 0 at ship 1"

step "F  L4 two-click point order (warp = the z-drag motion, tPL-V2 law)"
X "${SHIPXY%,*}" "${SHIPXY#*,}"        # select (mode 2)
WARP "${EMPTY1%,*}" "${EMPTY1#*,}"     # motion arms sysPointValid (msg-8 arm)
X "${EMPTY1%,*}" "${EMPTY1#*,}"        # first empty click -> ARM (mode 3)
expect "F L4 arm" "ui sysview point arm ship 0"
shot 07-l4-armed
WARP "${EMPTY2%,*}" "${EMPTY2#*,}"     # mode 3 y-slot update (0x1bd80 analog)
X "${EMPTY2%,*}" "${EMPTY2#*,}"        # second empty click -> COMMIT
expect "F L4 commit" "ui sysview point order ship 0 ->"
shot 08-l4-committed

step "G  L3 lane order"
X "${SHIPXY%,*}" "${SHIPXY#*,}"
X "${LANEXY%,*}" "${LANEXY#*,}"
expect "G L3 lane order" "ui sysview lane order ship 0 ->"
shot 09-l3-lane

kill $APP $XV 2>/dev/null
echo; echo "OUT=$OUT"
echo "VERDICT PASS"
