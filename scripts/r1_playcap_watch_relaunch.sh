#!/usr/bin/env bash
# tRIGREVIVE-2 (2026-12-19): relaunch ONLY the playcap watcher on a live dosbox
# sitting. r1_playcap_vnc.sh start deliberately does NOT relaunch the watcher
# when dosbox is already alive, so a watcher killed while the game runs needs
# this. Same launch shape as r1_playcap_vnc.sh:238 (setsid, --no-exit,
# watch.out append, pid recorded). Never pattern-kills anything.
set -eu
ROOT=/home/hrethric/projects/ascendancy
OUT="$ROOT/work/r1/playcap"
RUNDIR="$ROOT/work/r1/vnc"
setsid bash -c "cd '$ROOT' && python3 scripts/r1_playcap_watch.py '$OUT' --no-exit >>'$OUT/watch.out' 2>&1" < /dev/null > /dev/null 2>&1 &
sleep 1
echo $! > "$RUNDIR/watch.pid"
echo "watcher relaunched, wrapper pid $(cat "$RUNDIR/watch.pid")"
