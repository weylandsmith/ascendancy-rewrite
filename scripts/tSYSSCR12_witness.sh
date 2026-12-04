#!/usr/bin/env bash
# tSYSSCR-12 S6 NEW-BADGE WITNESS (research.md S18 F2/F3, _wip_tSYSSCR12).
# Law: ring frame 3 (resring k3 warm red-brown mean (171,104,99)) keys on
# the SEEN byte; steady-state owned = k1 dim (63,99,145); the SEEN bytes are
# CLEARED for the local race when the research window HIDES (msg 2 arm
# 0x47721) — the port edge = research->away screen transition.
# Legs:
#  1. boot --dbg-seen-tech 0 (completion-pair hook: row 0 KNOWN+SEEN),
#     open research -> log "ui research badges 0" + "ui research badgepos
#     0 X Y"; pixels at (X,Y)+-15 are WARM-family (k3), not blue k1.
#  2. Escape (away = msg-2 edge) -> re-open -> log "ui research badges"
#     EMPTY (the clear fired); pixels at the SAME coords are now k1-family
#     (blue dominant), k3-family gone.
#  3. zero k3-family pixels anywhere in the field crop on the re-open shot
#     except none expected (steady-state owned rows draw k1).
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/tsysscr12_shots}
DISP=${DISP:-:96}
PY=${PY:-$HOME/tools/revenv/bin/python}
rm -rf "$OUT"; mkdir -p "$OUT"
rm -f /tmp/.X96-lock /tmp/.X11-unix/X96
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --campaign 1 --seed 5 \
    --dbg-seen-tech 0 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 3
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 1; }
W() { DISPLAY=$DISP ./tools/xsend "Ascendancy" warp "$1" "$2"; sleep 1; }
shot() { sleep 0.4; DISPLAY=$DISP import -window root -crop 640x480+0+0 +repage "$OUT/$1.png" 2>>"$OUT/app.log"; }

X 318 335            # RESUME -> campaign map
sleep 1
X 553 223            # rail Research -> state 20
sleep 1
W 300 440            # park cursor off any disk (bottom field gap)
shot badge_open
K() { DISPLAY=$DISP ./tools/xsend "Ascendancy" key "$1"; sleep 0.6; }
K Escape             # away -> msg-2 EDGE -> SEEN cleared for the local race
sleep 0.5
X 553 223            # re-open research
sleep 1
W 300 440
shot badge_reopen
kill $APP 2>/dev/null; kill $XV 2>/dev/null

echo "--- badge log lines:"
grep -n "ui research badge" "$OUT/app.log" | head -6
pass=1
grep -q "^ui research badges 0$" "$OUT/app.log" \
  && echo "PASS  open: badge set = {0} (dbg completion-pair hook)" \
  || { echo "FAIL  no initial badge line"; pass=0; }
# the CLEAR line is the empty-list log AFTER the first one
CLEARED=$(grep -n "^ui research badges$" "$OUT/app.log" | head -1 | cut -d: -f1)
BADGED=$(grep -n "^ui research badges 0$" "$OUT/app.log" | head -1 | cut -d: -f1)
[ -n "$CLEARED" ] && [ -n "$BADGED" ] && [ "$CLEARED" -gt "$BADGED" ] \
  && echo "PASS  msg-2 hide edge CLEARED the badge set (empty list logged after)" \
  || { echo "FAIL  clear line missing or misordered (cleared=$CLEARED badged=$BADGED)"; pass=0; }
POS=$(grep -m1 "ui research badgepos" "$OUT/app.log" | awk '{print $5" "$6}')
[ -n "$POS" ] && echo "badgepos: $POS" || { echo "FAIL  no badgepos line"; pass=0; }
"$PY" scripts/tSYSSCR12_badge_census.py "$OUT" $POS || pass=0
[ $pass = 1 ] && echo VERDICT PASS || echo VERDICT FAIL
