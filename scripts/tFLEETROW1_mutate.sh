#!/usr/bin/env bash
# tFLEETROW-1 mutation battery (docs/re/_wip_tFLEETROW1.md F1-F3).
# Each mutant restores a reading this iteration REFUTED or a law it MEASURED;
# the pin file rewrite/tests/test_fleetrowart_tfleetrow1.cpp must fail.
# md5-verified restore.
#
#  M1 fleetRowArtRecord -> constant 1 (the pre-tFLEETROW-1 fixed
#     kFleetArtRecord: every row draws the class-1 hull; refuted by fn 0x50d12
#     0x50d3b/0x50d43 + tORBIT-CELL-C C3 human classes 1/2/3 = 5643/627/5445)
#  M2 clamp dropped on the high side (class 4+ indexes past the 4-record lib)
#  M3 draw site back to the folded class-1 origin (kFleetArtX/kFleetArtDy,
#     dropping the per-record signed L/T -> classes 0/2/3 land at the class-1
#     corner; refuted by the per-lib L/T census, scripts/tFLEETROW1_dims.py)
#  M4 anchor x back to the raw immediate 0x41 (drops dest_struct[+4]=8,
#     5caac.c:58) -> the class-1 witness 27 no longer composes
#  M5 anchor dy back to the raw immediate 0x32 (drops dest_struct[+8]=47)
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
HDR="$ROOT/rewrite/src/ui/fleetlist.h"
UI="$ROOT/rewrite/src/ui/ui.cpp"
BUILD="$ROOT/rewrite/build"
LOG=/tmp/tfleetrow1_mut.log
md5() { md5sum "$HDR" "$UI" | cut -d' ' -f1 | tr '\n' ' '; }
BASE=$(md5)
restore() { cp /tmp/tfleetrow1_hdr.bak "$HDR"; cp /tmp/tfleetrow1_ui.bak "$UI"; }
trap restore EXIT
cp "$HDR" /tmp/tfleetrow1_hdr.bak
cp "$UI"  /tmp/tfleetrow1_ui.bak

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

restore
sed -i 's|    return hullClass < 0 ? 0 : (hullClass > 3 ? 3 : hullClass);|    return 1;  // MUTANT M1|' "$HDR"
grep -q "MUTANT M1" "$HDR" || { echo "M1 PATCH FAILED"; exit 1; }
run_case "M1 constant record 1 (the pre-fix kFleetArtRecord)" || rc=1

restore
sed -i 's|    return hullClass < 0 ? 0 : (hullClass > 3 ? 3 : hullClass);|    return hullClass < 0 ? 0 : hullClass;  // MUTANT M2|' "$HDR"
grep -q "MUTANT M2" "$HDR" || { echo "M2 PATCH FAILED"; exit 1; }
run_case "M2 high-side clamp dropped" || rc=1

restore
python3 - "$UI" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
a="""                                  kFleetArtAnchorX + rowRecInfo.left,
                                  y + kFleetArtAnchorDy + rowRecInfo.top);"""
b="""                                  kFleetArtX, y + kFleetArtDy);  // MUTANT M3"""
assert a in s, "M3 anchor pair not found"
open(p,'w').write(s.replace(a,b,1))
PY
grep -q "MUTANT M3" "$UI" || { echo "M3 PATCH FAILED"; exit 1; }
run_case "M3 folded class-1 origin (no per-record L/T)" || rc=1

restore
sed -i 's|inline constexpr int kFleetArtAnchorX = 73;|inline constexpr int kFleetArtAnchorX = 65;  // MUTANT M4|' "$HDR"
grep -q "MUTANT M4" "$HDR" || { echo "M4 PATCH FAILED"; exit 1; }
run_case "M4 anchor x = raw 0x41 (struct[+4] dropped)" || rc=1

restore
sed -i 's|inline constexpr int kFleetArtAnchorDy = 45;|inline constexpr int kFleetArtAnchorDy = 0;  // MUTANT M5|' "$HDR"
grep -q "MUTANT M5" "$HDR" || { echo "M5 PATCH FAILED"; exit 1; }
run_case "M5 anchor dy = raw 0x32 (struct[+8] dropped)" || rc=1

restore
sleep 1
NEW=$(md5)
if [ "$NEW" != "$BASE" ]; then echo "RESTORE MISMATCH: $BASE -> $NEW"; exit 1; fi
make -C "$BUILD" run_tests -j8 > /dev/null 2>&1 || { echo "RESTORE BUILD FAILED"; exit 1; }
"$BUILD/run_tests" > "$LOG" 2>&1
tail -1 "$LOG"
echo "md5 restore verified: $NEW"
exit $rc
