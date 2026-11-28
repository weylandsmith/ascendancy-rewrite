#!/usr/bin/env bash
# tFIRSTCONTACT mutation campaign: each mutation must be CAUGHT (>=1 pin fail).
# Anchors verified against campaign.cpp as shipped this iteration.
set -u
cd "$(dirname "$0")/.."
SRC=rewrite/src/game/campaign.cpp
BAK=$(mktemp)
cp "$SRC" "$BAK"
restore() { cp "$BAK" "$SRC"; }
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
  cd rewrite/build && cmake --build . -j4 > /tmp/mut_build.log 2>&1
  if [ $? -ne 0 ]; then echo "$name BUILD-FAIL (see /tmp/mut_build.log)"; cd ../..; return; fi
  out=$(./run_tests 2>&1 | tail -1)
  cd ../..
  case "$out" in
    *"0 failed") echo "$name NOT-CAUGHT  ($out)" ;;
    *) echo "$name CAUGHT  ($out)" ;;
  esac
}

echo "== M1: star latch gate removed (every qualifying arrival notifies)"
mutate '        if (noticeStar_[s]) continue;                      // 0x45e9b gate' '        // (M1) star-latch gate removed'
verdict M1
cp "$BAK" "$SRC"

echo "== M2: relation-state gate removed (re-contacts known empires)"
mutate '                if (contacted_[kPlayer * Nowner_ + e]) continue;  // state != 0' '                // (M2) state gate removed'
verdict M2
cp "$BAK" "$SRC"

echo "== M3: leg-B relation gate removed (known arrival -> event08 again)"
mutate '        if (!contacted_[kPlayer * Nowner_ + a]) {' '        if (true) {'
verdict M3
cp "$BAK" "$SRC"

echo "== M4: WAR branch removed (event09 never fires)"
mutate '        } else if (war_[a * Nowner_ + kPlayer] || war_[kPlayer * Nowner_ + a]) {' '        } else if (false) {'
verdict M4
cp "$BAK" "$SRC"

echo "== M5: KnowRaces pre-contacts everyone at scenario init"
mutate '    noticeStar_.assign(galaxy_.stars.size(), 0);' '    noticeStar_.assign(galaxy_.stars.size(), 0);
    if (abilityOf(0) == SpeciesAbility::KnowRaces)
        for (int e = 1; e < Nowner_; ++e) contacted_[e] = 1;'
verdict M5
cp "$BAK" "$SRC"

echo "== M6: presence proxy removed (notice without any seen empire)"
mutate '                if (!seen) continue;' '                // (M6) presence gate removed'
verdict M6
cp "$BAK" "$SRC"

echo "== restore check"
cd rewrite/build && cmake --build . -j4 > /dev/null 2>&1 && ./run_tests 2>&1 | tail -1; cd ../..
md5sum "$SRC" "$BAK" | awk '{print $1}' | uniq -c