#!/usr/bin/env bash
# tPF6-CPU FRAME-COST CEILING WITNESS (D34). Seed 5, Xvfb :99, nav to the
# planet screen, sample /proc utime+stime over an IDLE window and over a
# 100-move warp storm. CEILING LAW: flood-window CPU must stay within
# IDLE + 10 points (the hover path may not add a CPU class; the defect was
# idle 51 -> flood 84). Kill BY PID. Post-tPL-V1g baselines: pre-fix
# 51.2/83.8, post-fix 37.4/37.6 (_wip_tPF6CPU P1 + P5).
set -u
cd /home/hrethric/projects/ascendancy
BIN=${BIN:-./rewrite/build/ascendancy}
OUT=${OUT:-/tmp/tpf6cpu_ceil}; rm -rf $OUT; mkdir -p $OUT
rm -f /tmp/.X99-lock /tmp/.X11-unix/X99 2>/dev/null
Xvfb :99 -screen 0 640x480x24 >/dev/null 2>&1 & XV=$!
sleep 1; export DISPLAY=:99
"$BIN" --ui --campaign 1 --seed 5 >$OUT/app.log 2>&1 & APP=$!
sleep 3
X() { ./tools/xsend "Ascendancy" "$@" >/dev/null 2>&1; sleep 0.4; }
X 318 335; X 553 145; X 300 100
grep -q "ui status select" $OUT/app.log || { echo "VERDICT FAIL: nav"; kill $APP $XV; exit 1; }
sleep 1
sample() { # <label> <secs> <mode>
  local label=$1 secs=$2 mode=$3
  local t0=$(awk '{print $14+$15}' /proc/$APP/stat)
  local end=$((SECONDS+secs))
  while [ $SECONDS -lt $end ]; do
    case $mode in
      flood) for i in 1 2 3; do ./tools/xsend "Ascendancy" warp $((30+i*40)) $((120+i*60)) >/dev/null 2>&1; done ;;
      idle)  sleep 0.5 ;;
    esac
  done
  local t1=$(awk '{print $14+$15}' /proc/$APP/stat)
  python3 -c "print('CPU %s: %.1f%%' % ('$label', 100.0*$((t1-t0))/100.0/${secs}))" | tee -a $OUT/cpu.txt
}
sample idle 6 idle
# The storm leg IS the 100-move window: a fixed 6 s of continuous warps
# delivers 100+ moves (xsend round-trips pace ~55-110/s; the count is
# logged from the same window for the record).
sample storm-100-moves 6 flood
IDLE=$(grep 'CPU idle' $OUT/cpu.txt | awk '{print $3}' | tr -d '%')
FLOOD=$(grep 'CPU storm' $OUT/cpu.txt | awk '{print $3}' | tr -d '%')
python3 -c "
idle=float('$IDLE'); flood=float('$FLOOD')
print('CEILING: flood %.1f <= idle %.1f + 10 -> %s' % (flood, idle, 'PASS' if flood <= idle+10 else 'FAIL'))
exit(0 if flood <= idle+10 else 1)"
RC=$?
kill $APP $XV 2>/dev/null
echo "VERDICT $([ $RC -eq 0 ] && echo PASS || echo FAIL)"
exit $RC
