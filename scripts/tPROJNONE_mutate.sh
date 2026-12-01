#!/usr/bin/env bash
# tPROJNONE mutation round (D38 item 3): prove the pins catch regressions of
# the two-line no-project law (docs/re/_wip_tPROJNONE.md F0-F9):
#   idle+pop==used -> {"No Project","(No Free Population)"} 0x3d143/0x3d152
#   line-2 anchors 25 (0x3d162 ebx=0x19) / 80 (0x3d133 ebx=0x50)
#   armed arm draws the armed NAME as line 1 (0x3d0c1 stash runs armed too)
#   paint site draws line 2 at the CITED anchor (not pb.y1-14)
# Traps honoured (mutation-campaign skill): snapshot pre-campaign, restore by
# COPY-BACK + md5 verify + touch (8b mtime), verdict via suite summary count
# (1b), never edit files mid-sweep.
set -u
cd /home/hrethric/projects/ascendancy/rewrite
SRC=src/ui/projbox.cpp
UI=src/ui/ui.cpp
BK=$(mktemp -d)
md5() { md5sum "$1" | cut -d' ' -f1; }
cp "$SRC" "$UI" "$BK/"
H_SRC="$(md5 "$SRC")"; H_UI="$(md5 "$UI")"
restore() { cp "$BK/$(basename $SRC)" "$SRC"; cp "$BK/$(basename $UI)" "$UI"; touch "$SRC" "$UI"; }
fails() { cmake --build build -j8 >/dev/null 2>&1 || { echo "BUILD_FAIL"; return 0; }
  ./build/run_tests 2>&1 | tail -1 ; }
run_mut() {
  local name="$1"
  local out; out=$(fails)
  if [ "$out" = "BUILD_FAIL" ]; then echo "$name: BUILD_FAIL (intended-break only)"; CAUGHT=$((CAUGHT+1));
  elif echo "$out" | grep -Eq '[1-9][0-9]* failed'; then echo "$name: CAUGHT ($out)"; CAUGHT=$((CAUGHT+1));
  else echo "$name: SURVIVED"; SURV=$((SURV+1)); fi
  restore
}
CAUGHT=0; SURV=0

# M1: idle no-pop pair degraded to the single line (the pre-tPROJNONE shape)
python3 - "$SRC" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
s2=s.replace('return {"No Project", "(No Free Population)"};','return {"No Project"};',1)
assert s2!=s, "M1 not applied"
open(p,"w").write(s2)
EOF
run_mut M1_drop_nofreepop_pair

# M2: predicate inverted (draws the line when free pop EXISTS)
python3 - "$SRC" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
old='''    return static_cast<int>(camp.planetAt(star).pop) ==
           camp.usedPopFor(star);'''
s2=s.replace(old,'''    return static_cast<int>(camp.planetAt(star).pop) !=
           camp.usedPopFor(star);''',1)
assert s2!=s, "M2 not applied"
open(p,"w").write(s2)
EOF
run_mut M2_invert_pop_predicate

# M3: idle line-2 anchor 25 -> 80 (the cited ebx=0x19 leg flattened)
python3 - "$SRC" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
s2=s.replace("return projectBoxNoFreePop(camp, star) ? 25 : -1;",
             "return projectBoxNoFreePop(camp, star) ? 80 : -1;",1)
assert s2!=s, "M3 not applied"
open(p,"w").write(s2)
EOF
run_mut M3_idle_anchor_25_to_80

# M4: paint site back to the labelled guess pb.y1-14 (wiring pin must catch)
python3 - "$UI" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
s2=s.replace("pb.y0 + (y2 > 0 ? y2 : 80), ln2, false,\n                                 kText);",
             "pb.y1 - 14, ln2, false, kText);",1)
assert s2!=s, "M4 not applied"
open(p,"w").write(s2)
EOF
run_mut M4_paint_anchor_guess

# M5: armed arm regressed to "Pick a Location" only (pre-F9 shape)
python3 - "$SRC" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
s2=s.replace('return {ai->name, "Pick a Location"};','return {"Pick a Location"};',1)
assert s2!=s, "M5 not applied"
open(p,"w").write(s2)
EOF
run_mut M5_armed_drops_name_line

# M6: ordered arm line-2 anchor 80 -> 25 (the ebx=0x50 leg flattened)
python3 - "$SRC" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
old='''    if (!it || (it->flags & 0x20) != 0) return -1;  // stale-buffer arm
    return 80;'''
s2=s.replace(old,'''    if (!it || (it->flags & 0x20) != 0) return -1;  // stale-buffer arm
    return 25;''',1)
assert s2!=s, "M6 not applied"
open(p,"w").write(s2)
EOF
run_mut M6_ordered_anchor_80_to_25

echo "CAUGHT=$CAUGHT SURVIVED=$SURV"
restore
[ "$(md5 "$SRC")" = "$H_SRC" ] && [ "$(md5 "$UI")" = "$H_UI" ] && echo RESTORE_MD5_OK || echo RESTORE_MD5_MISMATCH
cmake --build build -j8 >/dev/null 2>&1 && ./build/run_tests 2>&1 | tail -1
rm -rf "$BK"
