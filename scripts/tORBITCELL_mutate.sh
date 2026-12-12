#!/usr/bin/env bash
# tORBITCELL mutation battery (docs/re/_wip_tORBITCELL.md F1..F4).
# Each mutant restores a REFUTED reading of the cell<->ship binding; the pin
# file test_orbitcell_torbitcell.cpp must fail. md5-verified restore.
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$ROOT/rewrite/src/game/campaign.cpp"
SRC2="$ROOT/rewrite/src/ui/planetview.cpp"
BUILD="$ROOT/rewrite/build"
LOG=/tmp/torbitcell_mut.log
md5() { md5sum "$SRC" "$SRC2" | cut -d' ' -f1 | tr '\n' ' '; }
BASE=$(md5)
restore() { cp /tmp/torbitcell_src.bak "$SRC"; cp /tmp/torbitcell_src2.bak "$SRC2"; }
trap restore EXIT
cp "$SRC" /tmp/torbitcell_src.bak
cp "$SRC2" /tmp/torbitcell_src2.bak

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

# M1 — shipLeaveOrbit back to the FIRST item-23 match (the pre-fix code):
# frees a different ship's cell when a planet hosts more than one orbiter.
python3 - "$SRC" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
new="""        for (size_t i = 0; i < ps.items.size() && i < ps.itemCells.size(); ++i)
            if (ps.items[i] == itemId("Ship") && ps.itemCells[i] == sh.orbitCell) {
                ps.items.erase(ps.items.begin() + i);
                ps.itemCells.erase(ps.itemCells.begin() + i);
                break;
            }"""
old="""        for (size_t i = 0; i < ps.items.size(); ++i)
            if (ps.items[i] == itemId("Ship")) { ps.items.erase(ps.items.begin() + i);
                if (i < ps.itemCells.size()) ps.itemCells.erase(ps.itemCells.begin() + i);
                break; }"""
assert new in s, "M1 anchor missing"
open(p,"w").write(s.replace(new, old))
PY
run_case "M1 shipLeaveOrbit first-item-23-match (pre-fix)" || rc=1
restore

# M2 — abandonCell back to the FIRST orbiter at the star (the pre-fix code):
# kills the wrong ship when the planet hosts more than one orbiter.
python3 - "$SRC" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
new="""            if (orbiters_[i].orbitStar == star &&
                orbiters_[i].orbitCell == cell) {"""
old="""            if (orbiters_[i].orbitStar == star) {"""
assert new in s, "M2 anchor missing"
open(p,"w").write(s.replace(new, old))
PY
run_case "M2 abandonCell first-orbiter-at-star (pre-fix)" || rc=1
restore

# M3 — orbitalShipForCell ignores the cell (star-only match): the cell->ship
# resolution 0x396cc performs is replaced by "any orbiter of this star".
python3 - "$ROOT/rewrite/src/ui/planetview.cpp" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
new="        if (orbs[i].orbitStar == star && orbs[i].orbitCell == cell)"
old="        if (orbs[i].orbitStar == star)"
assert new in s, "M3 anchor missing"
open(p,"w").write(s.replace(new, old))
PY
run_case "M3 orbitalShipForCell ignores orbitCell" || rc=1
restore

# Sanity: the restored tree must be byte-identical and green again.
if [ "$(md5)" != "$BASE" ]; then echo "RESTORE MISMATCH"; exit 2; fi
make -C "$BUILD" run_tests -j8 > /dev/null 2>&1 || { echo "RESTORE BUILD FAILED"; exit 2; }
"$BUILD/run_tests" > "$LOG" 2>&1
echo "restored: md5 match; $(tail -2 "$LOG" | head -1)"
exit $rc
