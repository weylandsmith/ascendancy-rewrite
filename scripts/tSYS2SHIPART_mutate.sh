#!/usr/bin/env bash
# tSYS2-SHIPART mutation proof: each mutation reintroduces one refuted leg of
# the ship-art index law; every mutation MUST be caught by the suite.
# md5-verified restore after each mutation.
set -uo pipefail
cd "$(dirname "$0")/.."
UI=rewrite/src/ui/ui.cpp
PV=rewrite/src/ui/planetview.cpp
BEFORE=$(md5sum $UI $PV)
fail=0

restore() {
  git checkout -- $UI $PV 2>/dev/null
  # git checkout restores the COMMITTED version, but our fix is uncommitted:
  # restore from the md5-captured copies instead.
  cp /tmp/tshipart_ui.keep $UI; cp /tmp/tshipart_pv.keep $PV
}

cp $UI /tmp/tshipart_ui.keep; cp $PV /tmp/tshipart_pv.keep

run() {
  local name="$1"
  cmake --build rewrite/build -j2 >/tmp/mut_build.log 2>&1 || { echo "MUT[$name]: BUILD FAILED (counts as caught)"; return; }
  local out; out=$(./rewrite/build/run_tests 2>&1)
  local n; n=$(printf '%s\n' "$out" | grep -oE '[0-9]+ failed' | tail -1)
  if printf '%s\n' "$out" | grep -qE '^[0-9]+ tests, [0-9]+ skipped, 0 failed$'; then
    echo "MUT[$name]: SURVIVED  <-- BAD  ($n)"; fail=1
  else
    echo "MUT[$name]: caught  (${n:-build/test error})"
    printf '%s\n' "$out" | grep -m4 'FAIL ' | sed 's/^/      /'
  fi
  restore
}

# M1: orbital arm back to the SPECNUM key (the reported defect).
python3 - <<'PY'
import re
p="rewrite/src/ui/ui.cpp"; s=open(p).read()
s=s.replace("const int shipOwner =\n                            shipIdx >= 0 ? orbs[size_t(shipIdx)].owner : -1;",
            "const int shipOwner =\n                            shipIdx >= 0 && size_t(orbs[size_t(shipIdx)].owner) < camp.speciesRoster().size()\n                                ? camp.speciesRoster()[orbs[size_t(shipIdx)].owner] : -1;")
open(p,"w").write(s)
PY
run "M1 orbital arm re-keyed to SPECNUM (the D44-8 defect)"

# M2: the lib LOAD back to the baked constant permutation (no roster).
python3 - <<'PY'
p="rewrite/src/ui/ui.cpp"; s=open(p).read()
old="""            const int specFile =
                i < int(roster.size()) && roster[size_t(i)] >= 0 &&
                        roster[size_t(i)] < 21
                    ? roster[size_t(i)]
                    : kShipShapeFile[i];"""
assert old in s, "M2 anchor missing"
s=s.replace(old, "            const int specFile = kShipShapeFile[i];")
open(p,"w").write(s)
PY
run "M2 lib load back to the baked constant table"

# M3: shipShapeFileNum ignores the campaign roster (constant fallback only).
python3 - <<'PY'
p="rewrite/src/ui/planetview.cpp"; s=open(p).read()
old="            return roster[size_t(owner)];  // the measured law"
assert old in s, "M3 anchor missing"
s=s.replace(old, "            return kShipShapeFile[0];  // MUTANT")
open(p,"w").write(s)
PY
run "M3 shipShapeFileNum ignores the roster"

echo "--- restore verify ---"
after=$(md5sum $UI $PV)
if [ "$BEFORE" == "$after" ]; then echo "RESTORE OK (md5 match)"; else echo "RESTORE MISMATCH"; echo "$BEFORE"; echo "$after"; fail=1; fi
cmake --build rewrite/build -j2 >/tmp/mut_build2.log 2>&1 && ./rewrite/build/run_tests 2>&1 | tail -2
exit $fail
