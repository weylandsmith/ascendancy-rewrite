#!/usr/bin/env bash
# t631-RSSCROLL PROFILE — where does the research screen's paint pass spend
# its ~210 ms? Opens the port on the research screen with a move button held
# (so the pump runs every pass), then samples the process with gdb backtraces
# (no perf on this host). Output: a histogram of the innermost frames.
# Scratch Xvfb, kill BY PID, never touches game/.
set -u
cd "$(dirname "$0")/.."
BIN=./rewrite/build/ascendancy
OUT=${OUT:-/tmp/t631rss_prof}
DISP=${DISP:-:96}
rm -rf "$OUT"; mkdir -p "$OUT"
rm -f "/tmp/.X${DISP#:}-lock" "/tmp/.X11-unix/X${DISP#:}"
Xvfb $DISP -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
DISPLAY=$DISP SDL_AUDIODRIVER=dummy "$BIN" --ui --seed 5 --species 19 >"$OUT/app.log" 2>&1 &
APP=$!
sleep 4
X() { DISPLAY=$DISP ./tools/xsend "Ascendancy" "$@"; sleep 0.15; }
X 318 335            # RESUME -> campaign map
sleep 1
X 553 223            # RESEARCH rail -> state 20
sleep 1
X clickdn 578 465    # hold RESMOVEDOWN: pump runs every paint pass
sleep 0.5
for i in $(seq 1 40); do
  timeout 25 gdb -p $APP -batch -ex "bt 14" 2>/dev/null |
    grep -E "^#[0-9]" | head -3 >> "$OUT/bt.txt"
  echo "--- sample $i" >> "$OUT/bt.txt"
done
X clickup 578 465
kill $APP 2>/dev/null; kill $XV 2>/dev/null
wait 2>/dev/null
echo "== frame #0 histogram (innermost frame of each sample) =="
grep -E "^#0 " "$OUT/bt.txt" | sed 's/^#0 *[0-9xa-f]* *//' | sort | uniq -c | sort -rn | head -20
echo "== frame #1 histogram =="
grep -E "^#1 " "$OUT/bt.txt" | sed 's/^#1 *[0-9xa-f]* *//' | sort | uniq -c | sort -rn | head -20
echo "== pump rate over the sampled window =="
grep -c "ui research center" "$OUT/app.log"
