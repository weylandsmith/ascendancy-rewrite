#!/usr/bin/env bash
# tGROW-1 wrapper: launch r1_adcapture (fresh campaign), wait for campaign
# entry, then run the drain-aware continuation driver to --target-turn, then
# the census. One bounded chain; logs under work/r1/.
#   usage: tGROW1_run.sh [BOOT] [TARGET_TURN]
set -u
cd "$(dirname "$0")/.."
BOOT="${1:-2400}"
TARGET="${2:-55}"
LOGDIR=work/r1
echo "[$(date +%H:%M:%S)] launching capture BOOT=$BOOT" | tee -a $LOGDIR/tGROW1_run.log
BOOT="$BOOT" DISPNO=93 bash scripts/r1_adcapture.sh > "$LOGDIR/tGROW1_capture2.out" 2>&1 &
CAP=$!
# discover the run dir
sleep 5
RUN=$(ls -dt work/r1/r1ad-* | head -1)
echo "[$(date +%H:%M:%S)] run=$RUN" | tee -a $LOGDIR/tGROW1_run.log
# wait for campaign entry (grid-hash law writes this line)
for i in $(seq 1 90); do
  grep -q "campaign phase done" "$RUN/click.log" 2>/dev/null && break
  kill -0 $CAP 2>/dev/null || { echo "capture died pre-entry" | tee -a $LOGDIR/tGROW1_run.log; exit 1; }
  sleep 5
done
grep -q "campaign phase done" "$RUN/click.log" || { echo "no entry in 450s" | tee -a $LOGDIR/tGROW1_run.log; exit 1; }
echo "[$(date +%H:%M:%S)] entered; driving to turn $TARGET" | tee -a $LOGDIR/tGROW1_run.log
"$HOME/tools/revenv/bin/python" scripts/tGROW1_drive.py "$RUN" --target-turn "$TARGET" --display :93 --max-min 35 >> "$LOGDIR/tGROW1_drive2.out" 2>&1
DRV=$?
echo "[$(date +%H:%M:%S)] driver exit $DRV; census:" | tee -a $LOGDIR/tGROW1_run.log
python3 scripts/tGROW1_census.py "$RUN" > "$LOGDIR/tGROW1_census_final.txt" 2>&1
echo "census exit $?" | tee -a $LOGDIR/tGROW1_run.log
echo "RUN=$RUN DRV=$DRV" | tee -a $LOGDIR/tGROW1_run.log
