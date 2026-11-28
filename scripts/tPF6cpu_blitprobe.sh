#!/usr/bin/env bash
# tPF6-CPU P2/P3 PROBE HARNESS (nav + idle/flood windows on :99). The
# env-gated counters (ASCEND_BLITCOUNT in blitShapeCircular,
# ASCEND_FRAMECOUNT after SDL_RenderPresent) were TEMP instruments and are
# REMOVED from the shipped source (_wip_tPF6CPU P2/P3 record the numbers
# they produced); with no instrument this script still reproduces the
# nav+flood harness for CPU sampling via /proc.
set -u
cd /home/hrethric/projects/ascendancy
OUT=/tmp/tpf6cpu_blit; rm -rf $OUT; mkdir -p $OUT
rm -f /tmp/.X99-lock /tmp/.X11-unix/X99 2>/dev/null
Xvfb :99 -screen 0 640x480x24 >/dev/null 2>&1 & XV=$!
sleep 1; export DISPLAY=:99
ASCEND_FRAMECOUNT=1 ./rewrite/build/ascendancy --ui --campaign 1 --seed 5 >$OUT/app.log 2>&1 & APP=$!
sleep 3
X() { ./tools/xsend "Ascendancy" "$@" >/dev/null 2>&1; sleep 0.4; }
X 318 335; X 553 145; X 300 100
grep -q "ui status select" $OUT/app.log || { echo "NAV FAIL"; kill $APP $XV; exit 1; }
sleep 1
tail -1 $OUT/app.log > $OUT/b0
sleep 5
tail -1 $OUT/app.log > $OUT/b1
# flood leg: 5 s of warp storms
end=$((SECONDS+5))
while [ $SECONDS -lt $end ]; do
  ./tools/xsend "Ascendancy" warp 40 130 >/dev/null 2>&1
  ./tools/xsend "Ascendancy" warp 140 300 >/dev/null 2>&1
  ./tools/xsend "Ascendancy" warp 60 460 >/dev/null 2>&1
done
tail -1 $OUT/app.log > $OUT/b2
kill $APP $XV 2>/dev/null
echo "== blit counters (cumulative, ms window since start) =="
cat $OUT/b0 $OUT/b1 $OUT/b2
