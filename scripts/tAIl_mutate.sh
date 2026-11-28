#!/usr/bin/env bash
# tAI-LAUNCH mutation campaign: each mutation must be CAUGHT (>=1 pin fail).
# Anchors verified unique against campaign.cpp as shipped this iteration.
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
  cd rewrite/build && cmake --build . -j4 > /tmp/mut_build_tai.log 2>&1
  if [ $? -ne 0 ]; then echo "$name BUILD-FAIL (see /tmp/mut_build_tai.log)"; cd ../..; return; fi
  out=$(./run_tests 2>&1 | tail -1)
  cd ../..
  case "$out" in
    *"0 failed") echo "$name NOT-CAUGHT  ($out)" ;;
    *) echo "$name CAUGHT  ($out)" ;;
  esac
}

echo "== M1: gate A removed (channel re-queues a second Shipyard)"
mutate '            if (yardAbsent) {' '            if (true) {'
verdict M1
cp "$BAK" "$SRC"

echo "== M2: IND bound flipped (IND>=4 requirement dropped)"
mutate '                bool gateB = ind0 >= 4;' '                bool gateB = true;'
verdict M2
cp "$BAK" "$SRC"

echo "== M3: vacancy bound flipped (roomy low-IND worlds still queue)"
mutate '                    gateB = vac < 5;' '                    gateB = true;'
verdict M3
cp "$BAK" "$SRC"

echo "== M4: turn gate dropped (yard before turn 171)"
mutate '                const bool gateC = turn_ > 0xaa || cfg_.govByte == 2;' '                const bool gateC = true;'
verdict M4
cp "$BAK" "$SRC"

echo "== M5: research gate dropped (gate D always true)"
mutate '                const bool gateD = !tree_->all().empty() && ownedTech[o][0];' '                const bool gateD = !tree_->all().empty();'
verdict M5
cp "$BAK" "$SRC"

echo "== M6: channel effect removed (never queues)"
mutate '                    ps.pendingItem = yardId;
                    ps.buildAcc = 0;
                    continue;  // 0x3f162: channel return consumes the turn' '                    // (M6) channel effect removed'
verdict M6
cp "$BAK" "$SRC"

echo "== M7: gate D row moved (tests row 1 instead of measured row 0)"
mutate '                const bool gateD = !tree_->all().empty() && ownedTech[o][0];' '                const bool gateD = !tree_->all().empty() && ownedTech[o][1];'
verdict M7
cp "$BAK" "$SRC"
