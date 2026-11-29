#!/usr/bin/env bash
# tHUMANBUILD-1 mutation campaign: each mutant must be CAUGHT (>=1 pin fail).
# Anchors verified unique against campaign.cpp as shipped this iteration
# (md5 d5769af4c9821b4943e5361b924063a1).
# RUN IN BACKGROUND (tFIRSTCONTACT trap: a foreground tool-timeout mid-sweep
# leaves the mutant on disk and the EXIT trap does not fire on kill).
set -u
cd "$(dirname "$0")/.."
SRC=rewrite/src/game/campaign.cpp
BAK=$(mktemp)
cp "$SRC" "$BAK"
restore() { cp "$BAK" "$SRC"; md5a=$(md5sum "$SRC" | cut -d' ' -f1); echo "restored md5 $md5a"; }
trap restore EXIT

mutate() { # mutate <old> <new>
  python3 - "$SRC" "$1" "$2" <<'PY'
import sys
p, old, new = sys.argv[1], sys.argv[2], sys.argv[3]
s = open(p).read()
assert s.count(old) == 1, f"anchor count {s.count(old)}"
open(p, 'w').write(s.replace(old, new))
PY
}

verdict() { # verdict <name>
  local name=$1
  cd rewrite/build && cmake --build . -j4 > /tmp/mut_build_thb1.log 2>&1
  if [ $? -ne 0 ]; then echo "$name BUILD-FAIL (see /tmp/mut_build_thb1.log)"; cd ../..; return; fi
  out=$(./run_tests 2>&1 | tail -1)
  cd ../..
  case "$out" in
    *"0 failed") echo "$name NOT-CAUGHT  ($out)" ;;
    *) echo "$name CAUGHT  ($out)" ;;
  esac
}

echo "== M1: human-skip inverted (human falls into the AI scorer, AI skips)"
mutate '        if (!aiPick) continue;
        int pick = -1;' '        if (aiPick) continue;
        int pick = -1;'
verdict M1
cp "$BAK" "$SRC"

echo "== M2: human arms a Factory every idle turn (the old stand-in shape)"
mutate '        if (!aiPick) continue;
        int pick = -1;' '        if (!aiPick) { ps.pendingItem = 0; ps.buildAcc = 0; continue; }
        int pick = -1;'
verdict M2
cp "$BAK" "$SRC"

echo "== M3: aiPick identity flipped (human=AI selector, AI=manual)"
mutate 'const bool aiPick = (o != kPlayer);' 'const bool aiPick = (o == kPlayer);'
verdict M3
cp "$BAK" "$SRC"

echo "== M4: orderProject one-pending gate 0x388e2 removed"
mutate '    if (ps.pendingItem >= 0) return false;                          // 0x388e2' \
       '    if (false) return false;  // MUTANT 0x388e2'
verdict M4
cp "$BAK" "$SRC"

echo "== M5: orderProject free-pop gate 0x38922 removed"
mutate '    if (freePop < pi->upop) return false;                           // 0x38922' \
       '    if (false) return false;  // MUTANT 0x38922'
verdict M5
cp "$BAK" "$SRC"

echo "== M6: human completion re-queues (the S-T342 zero-transition law)"
mutate '                ps.pendingItem = -1;
                ps.buildAcc = 0;' '                ps.pendingItem = 0;  // MUTANT requeue
                ps.buildAcc = 0;'
verdict M6
