#!/usr/bin/env bash
# tAI-DIPFIX-R2 mutation campaign: each mutation must be CAUGHT (>=1 pin fail).
# The §23.4 error class: (M1) cadence 10->1, (M2) round-bias sign flip,
# (M3) gov-term removal, (M4) contact-seed->no-seed, (M5) contact-gate removal.
# Anchors verified unique against diplomacy.cpp / campaign.cpp as shipped.
# RUN IN BACKGROUND (tFIRSTCONTACT trap: a foreground tool-timeout mid-sweep
# leaves the mutant on disk and the EXIT trap does not fire on kill).
set -u
cd "$(dirname "$0")/.."
DIP=rewrite/src/game/diplomacy.cpp
CAMP=rewrite/src/game/campaign.cpp
BAKD=$(mktemp); BAKC=$(mktemp)
cp "$DIP" "$BAKD"; cp "$CAMP" "$BAKC"
restore() { cp "$BAKD" "$DIP"; cp "$BAKC" "$CAMP"
  echo "restored md5 dip=$(md5sum "$DIP" | cut -d' ' -f1) camp=$(md5sum "$CAMP" | cut -d' ' -f1)"; }
trap restore EXIT

mutate() { # mutate <file> <old> <new>
  python3 - "$1" "$2" "$3" <<'PY'
import sys
p, old, new = sys.argv[1], sys.argv[2], sys.argv[3]
s = open(p).read()
assert s.count(old) == 1, f"anchor count {s.count(old)}"
open(p, 'w').write(s.replace(old, new))
PY
}

verdict() { # verdict <name>
  local name=$1
  cd rewrite/build && cmake --build . -j4 > /tmp/mut_build_taidf.log 2>&1
  if [ $? -ne 0 ]; then echo "$name BUILD-FAIL (see /tmp/mut_build_taidf.log)"; cd ../..; return; fi
  out=$(./run_tests 2>&1 | tail -1)
  cd ../..
  case "$out" in
    *", 0 failed") echo "$name NOT-CAUGHT  ($out)" ;;
    *) echo "$name CAUGHT  ($out)" ;;
  esac
}

echo "== M1: cadence 10 -> 1 (drift every turn, §23.4 error (a))"
mutate "$DIP" '    if (turn % 10 != 0) return 0;' '    if (false) return 0;'
verdict M1
cp "$BAKD" "$DIP"

echo "== M2: round-bias sign flip (bias<0 ? +0.5 : -0.5)"
mutate "$DIP" '    d += (d < 0.0) ? -0.5 : +0.5;' '    d += (d < 0.0) ? +0.5 : -0.5;'
verdict M2
cp "$BAKD" "$DIP"

echo "== M3: gov term removed (constant +1, §23.4 error (d))"
mutate "$DIP" '    d += (govByte == 2) ? -2.0 : (govByte == 0) ? 2.0 : 1.0;' '    d += 1.0; (void)govByte;'
verdict M3
cp "$BAKD" "$DIP"

echo "== M4: contact seed removed (cell never seeded, §23.4 error (e))"
mutate "$CAMP" '    dipState_[ai - 1].attitude = aiDip_[ai - 1].values.startAttitude;' '    (void)ai;'
verdict M4
cp "$BAKC" "$CAMP"

echo "== M5: contact gate removed (chooser evaluates state-0 cells)"
mutate "$DIP" '    if (!contacted) return DipAction::None;' '    if (false) return DipAction::None;'
verdict M5
cp "$BAKD" "$DIP"

echo "== restore verify"
md5sum "$DIP" "$CAMP"
