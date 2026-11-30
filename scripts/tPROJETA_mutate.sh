#!/usr/bin/env bash
# tPROJ-ETA mutation round: prove the pins catch regressions of the cited law.
# Traps honoured: restore by COPY-BACK + md5 verify; never edit mutated files
# mid-sweep; rebuild after restore before anything else reads the binaries.
set -u
cd /home/hrethric/projects/ascendancy/rewrite
SRC=src/ui/projbox.cpp
STL=src/ui/statuslist.cpp
UI=src/ui/ui.cpp
BK=$(mktemp -d)
md5() { md5sum "$1" | cut -d' ' -f1; }
cp "$SRC" "$STL" "$UI" "$BK/"
M5_SRC="$(md5 "$SRC")"; M5_STL="$(md5 "$STL")"; M5_UI="$(md5 "$UI")"
restore() { cp "$BK/$(basename $SRC)" "$SRC"; cp "$BK/$(basename $STL)" "$STL"; cp "$BK/$(basename $UI)" "$UI"; }
fails() { cmake --build build -j8 >/dev/null 2>&1 || { echo "BUILD_FAIL"; return 0; }
  ./build/run_tests 2>&1 | grep -c 'FAIL\|FAILED' ; }
run_mut() {
  local name="$1"
  local out; out=$(fails)
  if [ "$out" = "BUILD_FAIL" ]; then echo "$name: BUILD_FAIL (counts as caught only if intended)"; CAUGHT=$((CAUGHT+1));
  elif [ "$out" != "0" ]; then echo "$name: CAUGHT ($out fail lines)"; CAUGHT=$((CAUGHT+1));
  else echo "$name: SURVIVED"; SURV=$((SURV+1)); fi
  restore
}
CAUGHT=0; SURV=0

# M1: drop the >=1 clamp in projectBoxDays (back to the wrong 0 clamp)
python3 - "$SRC" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
s2=s.replace("return d < 1 ? 1 : d;\n}","return d < 0 ? 0 : d;\n}",1)
assert s2!=s, "M1 not applied"
open(p,"w").write(s2)
EOF
run_mut M1_no_clamp_projboxDays

# M2: drop the clamp in statusDays (t402 pin must catch)
python3 - "$STL" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
s2=s.replace("return d < 1 ? 1 : d;","return d < 0 ? 0 : d;",1)
assert s2!=s, "M2 not applied"
open(p,"w").write(s2)
EOF
run_mut M2_no_clamp_statusDays

# M3: delete the FLAGS&0x20 gate (source pin must catch)
python3 - "$SRC" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
s2=s.replace("if ((it->flags & 0x20) != 0) return lines;","",1)
assert s2!=s, "M3 not applied"
open(p,"w").write(s2)
EOF
run_mut M3_drop_flag0x20_gate

# M4: plural always (getter(28) leg broken)
python3 - "$SRC" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
s2=s.replace('(days == 1 ? "" : "s")','("s")',1)
assert s2!=s, "M4 not applied"
open(p,"w").write(s2)
EOF
run_mut M4_plural_always

# M5: paint site stops drawing the second line
python3 - "$UI" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
s2=s.replace("if (boxLines.size() > 1) {","if (false && boxLines.size() > 1) {",1)
assert s2!=s, "M5 not applied"
open(p,"w").write(s2)
EOF
run_mut M5_no_second_line

echo "CAUGHT=$CAUGHT SURVIVED=$SURV"
# final restore + verify + rebuild
restore
[ "$(md5 "$SRC")" = "$M5_SRC" ] && [ "$(md5 "$STL")" = "$M5_STL" ] && [ "$(md5 "$UI")" = "$M5_UI" ] && echo RESTORE_MD5_OK || echo RESTORE_MD5_MISMATCH
cmake --build build -j8 >/dev/null 2>&1 && ./build/run_tests 2>&1 | tail -1
rm -rf "$BK"
