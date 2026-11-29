#!/usr/bin/env bash
# tEVENTS-1 mutation sweep (skill mutation-campaign). Verdict = suite summary
# line "N tests, X skipped, Y failed": Y>0 CAUGHT; rc!=0 without summary =
# CAUGHT(crash) (rule 13). Restore = cp pristine + md5 verify + utime touch
# (rules 8b/11). Mutants apply to WORKING paths only (rule 8c).
set -u
ROOT=/home/hrethric/projects/ascendancy
SRC=$ROOT/rewrite/src/game/campaign.cpp
SNAP=/tmp/tEVENTS_mut
mkdir -p "$SNAP"
md5_orig=$(md5sum "$SRC" | cut -d' ' -f1)
cp "$SRC" "$SNAP/campaign.cpp.orig"
echo "SNAPSHOT md5=$md5_orig"
LOG=$SNAP/sweep.log
: > "$LOG"

verdict() {  # $1=build_ok $2=rc $3=summary_line
  if [ "$1" != 0 ]; then echo "CAUGHT(build-fail)"; return; fi
  if [ -z "$3" ]; then echo "CAUGHT(crash?)"; return; fi
  local y; y=$(echo "$3" | sed -E 's/.*[0-9]+ tests, [0-9]+ skipped, ([0-9]+) failed.*/\1/')
  if [ "$y" -gt 0 ]; then echo "CAUGHT($y)"; else echo "SURVIVED"; fi
}

run_mutant() {  # name, old, new
  local name="$1" old="$2" new="$3"
  python3 - "$SRC" "$old" "$new" "$name" << 'PYEOF'
import sys
path, old, new, name = sys.argv[1:5]
t = open(path).read()
c = t.count(old)
if c != 1:
    print(f"ANCHOR-FAIL {name} count={c}"); sys.exit(2)
open(path, "w").write(t.replace(old, new))
print(f"applied {name}")
PYEOF
  if [ $? -ne 0 ]; then
    echo "$name ANCHOR-FAIL" | tee -a "$LOG"
    cp "$SNAP/campaign.cpp.orig" "$SRC"; touch "$SRC"
    return
  fi
  (cd "$ROOT/rewrite/build" && make -j8 > "$SNAP/build_$name.log" 2>&1); b=$?
  local summ="" rc=0
  if [ $b -eq 0 ]; then
    out=$( (cd "$ROOT/rewrite/build" && ./run_tests 2>&1) ); rc=$?
    summ=$(echo "$out" | grep -E "[0-9]+ tests, [0-9]+ skipped, [0-9]+ failed" | tail -1)
  fi
  v=$(verdict "$b" "$rc" "$summ")
  echo "$name $v | $summ" | tee -a "$LOG"
  cp "$SNAP/campaign.cpp.orig" "$SRC"
  os=$(md5sum "$SRC" | cut -d' ' -f1)
  if [ "$os" != "$md5_orig" ]; then echo "RESTORE-MD5-MISMATCH $name — ABORT" | tee -a "$LOG"; exit 1; fi
  touch "$SRC"
}

run_mutant M1_edge_level  'ps.freePopEdge =
                    static_cast<int>(ps.pop) == usedPopFor(static_cast<int>(s))' 'ps.freePopEdge =
                    static_cast<int>(ps.pop) >= usedPopFor(static_cast<int>(s))'
run_mutant M2_edge_invert 'ps.freePopEdge =
                    static_cast<int>(ps.pop) == usedPopFor(static_cast<int>(s))' 'ps.freePopEdge =
                    static_cast<int>(ps.pop) != usedPopFor(static_cast<int>(s))'
run_mutant M3_owner_gate  'if (o == kPlayer && !suppress) {' 'if (!suppress) {'
run_mutant M4_latch_noop  'completionNotice = true;  // 0x39131' 'completionNotice = false;  // 0x39131 MUT'
run_mutant M5_consume_noop '            if (!ps.freePopEdge) return;
            ps.freePopEdge = 0;' '            if (!ps.freePopEdge) return;'
run_mutant M6_star_lost   '" is complete on " + pname + ".", static_cast<int>(s)});' '" is complete on " + pname + ".", -1});'
run_mutant M7_text_drift  '" is complete on " + pname' '" complete on " + pname'
run_mutant M8_suppress_all 'const bool suppress = completionNotice ||' 'const bool suppress = true ||'

echo "=== AFTER-RESTORE ===" | tee -a "$LOG"
(cd "$ROOT/rewrite/build" && make -j8 > /dev/null 2>&1) && (cd "$ROOT/rewrite/build" && ./run_tests 2>&1 | tail -1) | tee -a "$LOG"
fin=$(md5sum "$SRC" | cut -d' ' -f1)
echo "FINAL md5=$fin (expect $md5_orig)" | tee -a "$LOG"
