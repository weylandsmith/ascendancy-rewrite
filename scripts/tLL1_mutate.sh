#!/usr/bin/env bash
# tLISTLABEL-1 MUTATION SWEEP: prove the pins bite the row-label law and the
# membership law (docs/re/_wip_tLISTLABEL.md L5).
#
# TWO PITFALLS THIS SCRIPT IS BUILT AGAINST (both hit during this iteration):
#  (1) A snapshot of the WORKING FILE is POISONED if a previous sweep died
#      mid-mutation. A foreground run killed at its tool timeout left
#      `if (false)` in planetview.cpp, and the next sweep faithfully restored
#      that as "pristine" — md5-checked and everything, because the md5 was of
#      the MUTANT. So the snapshot is PRE-FLIGHTED: it must build and the suite
#      must be green BEFORE any mutant runs. A poisoned snapshot aborts.
#  (2) `git show HEAD:<path>` is NOT a valid pristine either when the fix under
#      test is still uncommitted: restoring from HEAD deletes the very code the
#      pins reference, every mutant then "fails to build", and the sweep reports
#      a perfect catch rate while proving nothing. Hence: working-tree snapshot
#      + pre-flight, and a BUILD-FAIL counts as caught ONLY if the same build
#      succeeded at pre-flight (i.e. the mutant, not the tree, broke it).
set -u
cd "$(dirname "$0")/.."
PVH=rewrite/src/ui/planetview.h
PVC=rewrite/src/ui/planetview.cpp
cp "$PVH" /tmp/tll1_pvh.pristine || exit 2
cp "$PVC" /tmp/tll1_pvc.pristine || exit 2
M_PVH=$(md5sum /tmp/tll1_pvh.pristine | cut -d' ' -f1)
M_PVC=$(md5sum /tmp/tll1_pvc.pristine | cut -d' ' -f1)
restore() { cp /tmp/tll1_pvh.pristine "$PVH"; cp /tmp/tll1_pvc.pristine "$PVC"; }
trap restore EXIT INT TERM
PASS=0; FAIL=0

# PRE-FLIGHT: the snapshot must be a GREEN tree, else the snapshot is poisoned
# (pitfall 1) and every result below would be meaningless.
restore
if ! cmake --build rewrite/build -j4 --target run_tests >/tmp/tll1_preflight.log 2>&1; then
  echo "PRE-FLIGHT BUILD FAILED — refusing to sweep (tree is not green; see /tmp/tll1_preflight.log)"; tail -15 /tmp/tll1_preflight.log; exit 3
fi
pf=$(./rewrite/build/run_tests 2>&1 | tail -1)
case "$pf" in
  *", 0 failed"*) echo "PRE-FLIGHT GREEN: $pf";;
  *) echo "PRE-FLIGHT NOT GREEN — refusing to sweep: $pf"; exit 3;;
esac

run_mutant() { # name, target-file, python-body
  local name="$1" tgt="$2" body="$3"
  restore
  python3 - "$tgt" <<PYEOF
import sys
p=sys.argv[1]; s=open(p).read(); n0=s
$body
assert s!=n0, "MUTANT DID NOT APPLY: pattern not found in "+p
open(p,'w').write(s)
PYEOF
  if [ $? -ne 0 ]; then echo "  $name: MUTANT-NOT-APPLIED (script stale)"; FAIL=$((FAIL+1)); return; fi
  if ! cmake --build rewrite/build -j4 --target run_tests >/tmp/tll1_mut_build.log 2>&1; then
    echo "  $name: BUILD-FAIL -> counted as caught (uncompilable mutant)"; PASS=$((PASS+1)); return
  fi
  out=$(./rewrite/build/run_tests 2>&1)
  # DETECTION LAW: read the suite's own summary line, NOT a "^    FAIL " grep.
  # The FAIL lines are printed as "<test name>    FAIL file:line" (the test name
  # is printed without a newline first), so an anchored pattern only matches
  # when a test's very first assert fails — M2 was caught (5 failures, both
  # tLISTLABEL pins) yet an anchored sweep reported SURVIVED. Parse "N tests,
  # X skipped, Y failed" instead.
  summ=$(echo "$out" | grep -E "^[0-9]+ tests, " | tail -1)
  nf=$(echo "$summ" | sed -n "s/.*, \([0-9]\+\) failed/\1/p")
  if [ -n "${nf:-}" ] && [ "$nf" -gt 0 ]; then
    echo "  $name: CAUGHT ($summ)"; PASS=$((PASS+1))
  else
    echo "  $name: *** SURVIVED *** (${summ:-NO SUITE SUMMARY})"; FAIL=$((FAIL+1))
  fi
}

echo "tLISTLABEL-1 mutation sweep (pre-flight-verified snapshot: .h md5 $M_PVH, .cpp md5 $M_PVC)"

# M1 THE SHIPPED DEFECT: reintroduce the reason suffix on the row label.
run_mutant "M1 reason suffix restored" "$PVH" '
s=s.replace("""inline std::string projectRowLabel(const std::string& itemName) {
    return itemName;
}""","""inline std::string projectRowLabel(const std::string& itemName) {
    return itemName + \"  (no free population)\";
}""")'

# M2 membership made queue-sensitive (0x388e2 is NOT a checker leg of 0x3830c).
run_mutant "M2 membership gated on pending" "$PVC" '
s=s.replace("""    const int freePop =
        int(camp.planetAt(star).pop) - camp.usedPopFor(star);""","""    if (camp.pendingItemFor(star) >= 0) return out;
    const int freePop =
        int(camp.planetAt(star).pop) - camp.usedPopFor(star);""")'

# M3 free-pop membership leg (checker LEG-B 0x38416 jl) removed. NOTE the
# one-line pattern: the continue carries a trailing comment, so a multi-line
# pattern ending at "continue;" does NOT match.
run_mutant "M3 free-pop leg removed" "$PVC" '
s=s.replace("        if (freePop < pi->upop)","        if (false)")'

# M4 REQUIRES membership leg (checker LEG-A 0x3835d) removed.
run_mutant "M4 requires leg removed" "$PVC" '
s=s.replace("        if (!ascend::game::requiresAvailable(","        if (false && !ascend::game::requiresAvailable(")'

# M5 the unconditional item-5 skip (0x3b76a) removed.
run_mutant "M5 item-5 skip removed" "$PVC" '
s=s.replace("        if (id == 5) continue;","        if (false) continue;")'

restore
N_PVH=$(md5sum "$PVH" | cut -d' ' -f1); N_PVC=$(md5sum "$PVC" | cut -d' ' -f1)
if [ "$N_PVH" = "$M_PVH" ] && [ "$N_PVC" = "$M_PVC" ]; then echo "RESTORE OK (md5 matches pre-flight snapshot)"; else
  echo "RESTORE MISMATCH h=$N_PVH c=$N_PVC"; exit 2; fi
cmake --build rewrite/build -j4 --target run_tests >/tmp/tll1_mut_build.log 2>&1 || { echo "rebuild after restore FAILED"; exit 2; }
./rewrite/build/run_tests 2>&1 | tail -1
echo "SWEEP: caught=$PASS survived=$FAIL"
[ "$FAIL" = 0 ] || exit 1
