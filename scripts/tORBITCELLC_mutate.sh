#!/usr/bin/env bash
# tORBIT-CELL-C mutation battery (docs/re/_wip_tORBITCELLC.md C3/C5).
# Each mutant restores a reading the 667-save census REFUTES (AI records are
# class 1 in 9811/9811, class 0 in 0); the pin file
# rewrite/tests/test_hullclass_torbitcellc.cpp must fail. md5-verified restore.
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/rewrite/src/game/campaign.cpp"
HDR="$ROOT/rewrite/src/game/campaign.h"
BUILD="$ROOT/rewrite/build"
LOG=/tmp/torbitcellc_mut.log
md5() { md5sum "$SRC" "$HDR" | cut -d' ' -f1 | tr '\n' ' '; }
BASE=$(md5)
restore() { cp /tmp/torbitcellc_src.bak "$SRC"; cp /tmp/torbitcellc_hdr.bak "$HDR"; }
trap restore EXIT
cp "$SRC" /tmp/torbitcellc_src.bak
cp "$HDR" /tmp/torbitcellc_hdr.bak

run_case () {
  local name="$1"
  make -C "$BUILD" run_tests -j8 > /dev/null 2>&1 || { echo "$name: BUILD FAILED"; return 1; }
  "$BUILD/run_tests" > "$LOG" 2>&1
  local n
  n=$(grep -c "FAIL " "$LOG")
  if [ "$n" -gt 0 ]; then
    echo "$name: CAUGHT ($n failing check(s))"
    grep "FAIL " "$LOG" | head -3
    return 0
  fi
  echo "$name: SURVIVED  <-- pin gap"
  return 1
}

rc=0

# M1 — the AI launch site back to the struct default (the pre-fix aggregate
# init): every AI record would carry class 3 = Enormous art.
python3 - "$SRC" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
old="""                    ShipInTransit sh;
                    sh.owner = o;
                    sh.from = static_cast<int>(s);
                    sh.target = nb;
                    sh.birthTurn = turn_;
                    if (o != kPlayer) {
                        sh.hullClass = ShipInTransit::kVendorAiHullClass;
                        sh.designName = kHullClassNames[sh.hullClass];
                    }
                    fleet_.push_back(std::move(sh));"""
new="""                    fleet_.push_back(
                        {o, static_cast<int>(s), nb, turn_});"""
assert s.count(old)==1, "M1 anchor count %d" % s.count(old)
open(p,'w').write(s.replace(old,new))
print("M1 applied")
PY
run_case "M1 launch site drops the AI class" || rc=1
restore

# M2 — the measured constant moved to the human default 3 (the census says
# 9811/9811 AI records are class 1, none is class 3).
python3 - "$HDR" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
old="static constexpr int kVendorAiHullClass = 1;"
new="static constexpr int kVendorAiHullClass = 3;"
assert s.count(old)==1
open(p,'w').write(s.replace(old,new))
print("M2 applied")
PY
run_case "M2 AI class constant -> 3 (the human default)" || rc=1
restore

# M3 — the build-completion tail loses its AI leg (an AI-owned completion
# would inherit the human default 3). Anchor includes the orbitCell comment so
# it matches ONLY the completion tail (the launch site carries the same 4-line
# assignment block, so the bare block is NOT unique).
python3 - "$SRC" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
old="""                    if (o != kPlayer) {
                        sh.hullClass = ShipInTransit::kVendorAiHullClass;
                        sh.designName = kHullClassNames[sh.hullClass];
                    }
                    // tPLN2-3: the vendor hangs the ship record on the BUILD"""
new="""                    // tPLN2-3: the vendor hangs the ship record on the BUILD"""
assert s.count(old)==1, "M3 anchor count %d" % s.count(old)
open(p,'w').write(s.replace(old,new))
print("M3 applied")
PY
run_case "M3 completion tail drops the AI class" || rc=1
restore

# M4 — the class-name copy dropped (0x49534's rec+0x34 copy is what makes the
# AI rows read "Medium"; the fleet/design readout would print Enormous).
python3 - "$SRC" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
old="                        sh.designName = kHullClassNames[sh.hullClass];"
assert s.count(old)==2, "M4 anchor count %d" % s.count(old)
open(p,'w').write(s.replace(old,""))
print("M4 applied")
PY
run_case "M4 drops the class-NAME copy (rec+0x34)" || rc=1
restore

final=$(md5)
if [ "$final" != "$BASE" ]; then echo "RESTORE FAILED: $final != $BASE"; exit 2; fi
echo "restore verified ($BASE)"
echo "MUTATION SUMMARY: rc=$rc (0 = every mutant caught)"
exit $rc
