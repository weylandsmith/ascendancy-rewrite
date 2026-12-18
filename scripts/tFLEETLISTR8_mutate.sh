#!/usr/bin/env bash
# tFLEETLISTR8_mutate.sh — prove the gutter/repeat pins bite (docs/re/
# _wip_tFLEETLISTR8.md F1..F10). Each mutant is one targeted edit to
# rewrite/src/ui/fleetlist.{h,cpp}; the suite MUST fail.
# SAFETY: restore is from cp copies taken at start — NEVER `git checkout --`,
# which would discard the UNCOMMITTED feature edits (it did, 2026-12-18).
set -u
cd "$(dirname "$0")/.." || exit 2
H=rewrite/src/ui/fleetlist.h
C=rewrite/src/ui/fleetlist.cpp
cp "$H" /tmp/tf8_h.bak; cp "$C" /tmp/tf8_c.bak
md5_h=$(md5sum "$H" | cut -d' ' -f1)
md5_c=$(md5sum "$C" | cut -d' ' -f1)
restore() { cp /tmp/tf8_h.bak "$H"; cp /tmp/tf8_c.bak "$C"; }
trap restore EXIT

build_and_run() {
  ( cd rewrite/build && make -j"$(nproc)" run_tests >/dev/null 2>&1 ) || { echo "BUILD-FAIL"; return 1; }
  ./rewrite/build/run_tests >/tmp/tf8mut.out 2>&1
  local rc=$?
  if [ $rc -eq 0 ]; then echo "SURVIVED"; return 0; fi
  echo "killed ($(grep -c 'FAIL' /tmp/tf8mut.out) FAIL lines)"; return 1
}

mutate() { # file old new
  python3 - "$@" <<'PY'
import sys
p,old,new=sys.argv[1],sys.argv[2],sys.argv[3]
s=open(p).read()
assert s.count(old)==1, f"anchor not unique in {p}: {s.count(old)}"
open(p,'w').write(s.replace(old,new))
PY
}

fails=0
run() { # name file old new
  echo "== $1"; mutate "$2" "$3" "$4" || { echo "ANCHOR-MISS"; fails=$((fails+1)); restore; return; }
  build_and_run || fails=$((fails+1)); restore
}

run "M1 gutter boundary 604 -> 606 (the old pixel-read glyph edge)" \
    "$H" "kFleetGutterX0 = 604;" "kFleetGutterX0 = 606;"
run "M2 gutter split off-by-one (y <= mid goes UP instead of DOWN)" \
    "$C" "h.kind = p.y < kFleetGutterMidY" "h.kind = p.y <= kFleetGutterMidY"
run "M3 ramp without the -1 (floor(2p/3) instead of max(floor(2p/3)-1,0))" \
    "$H" "const int n = p * 2 / 3 - 1;" "const int n = p * 2 / 3;"
run "M4 the REFUTED R7 reading: the right press arms double the period" \
    "$H" "    r.periodTicks = kFleetRepeatStartTicks;" \
         "    r.periodTicks = kFleetRepeatStartTicks * (button == 2 ? 2 : 1);"
run "M5 period 0 treated as stopped (the vendor fires every pass)" \
    "$H" "    if (!r.armed) return false;" \
         "    if (!r.armed) return false;
    if (r.periodTicks == 0) { r.armed = false; return false; }"
run "M6 any release cancels (drops the per-button mask of fn_0x5669c)" \
    "$H" "if (r.armed && (button == 0 || button == r.button)) {" "if (r.armed) {"
run "M7 re-arm adds the OLD period instead of the rewritten one (0x5663b)" \
    "$H" "    r.periodTicks = fleetNextRepeatTicks(r.periodTicks);
    r.dueMs += fleetRepeatPeriodMs(r.periodTicks);" \
         "    r.dueMs += fleetRepeatPeriodMs(r.periodTicks);
    r.periodTicks = fleetNextRepeatTicks(r.periodTicks);"

restore
[ "$(md5sum "$H" | cut -d' ' -f1)" = "$md5_h" ] && [ "$(md5sum "$C" | cut -d' ' -f1)" = "$md5_c" ] \
  && echo "RESTORE OK (md5 verified)" || { echo "RESTORE MISMATCH"; exit 2; }
echo "MUTANTS KILLED: $fails/7"
[ "$fails" -eq 7 ]
