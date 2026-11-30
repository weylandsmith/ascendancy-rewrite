#!/usr/bin/env bash
# tPOPUPLAYOUT-1 mutation sweep: 6 mutants, one per law leg. A mutant is
# CAUGHT when run_tests exits nonzero OR prints a FAIL line naming a
# tpoplayout test (harness law: count a nonzero exit with no FAIL line as
# CAUGHT). Restore = copy back + md5 verify (tPF-6 incident law). Never
# edit the mutated files mid-sweep.
set -u
cd "$(dirname "$0")/.."
LAYOUT_CPP=rewrite/src/ui/layout.cpp
LAYOUT_H=rewrite/src/ui/layout.h
UI=rewrite/src/ui/ui.cpp
BK=$(mktemp -d)
md5sum "$LAYOUT_CPP" "$LAYOUT_H" "$UI" > "$BK/orig.md5"
cp "$LAYOUT_CPP" "$LAYOUT_H" "$UI" "$BK/"
restore() { cp "$BK/$(basename $LAYOUT_CPP)" "$LAYOUT_CPP"; cp "$BK/$(basename $LAYOUT_H)" "$LAYOUT_H"; cp "$BK/$(basename $UI)" "$UI"; md5sum -c "$BK/orig.md5" >/dev/null && echo "restore md5-ok"; }
trap restore EXIT

fails=0
run_mutant() { # name
  ( cd rewrite && cmake --build build -j8 >/dev/null 2>&1 )
  OUT=$(cd rewrite/build && ./run_tests 2>&1); RC=$?
  N=$(echo "$OUT" | grep -c "FAIL")
  if [ "$RC" != "0" ] || [ "$N" != "0" ]; then echo "M$1 CAUGHT (rc=$RC fails=$N)"; else echo "M$1 SURVIVED"; fails=1; fi
  restore
}

# M1: DSL transform loses '@' -> newline
python3 - "$LAYOUT_CPP" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
old="out += (ch == '@') ? '\\n' : (ch == '_') ? ' ' : ch;"
assert s.count(old)==1, "M1 anchor"
open(p,'w').write(s.replace(old,"out += (ch == '_') ? ' ' : ch;"))
EOF
run_mutant 1

# M2: explicit '\n' break leg removed (hard newlines stop breaking)
python3 - "$LAYOUT_CPP" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
old="        if (nl == std::string::npos) break;\n        i = nl + 1;"
assert s.count(old)==1, "M2 anchor"
open(p,'w').write(s.replace(old,"        break;"))
EOF
run_mutant 2

# M3: overflow break removed (no word wrap; everything on one line)
python3 - "$LAYOUT_CPP" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
old="""                if (cur.empty() || widthOf(cand) <= boxW)
                    cur = cand;
                else {
                    lines.push_back(cur);
                    cur = word;
                }"""
assert s.count(old)==1, "M3 anchor"
open(p,'w').write(s.replace(old,"                cur = cand;"))
EOF
run_mutant 3

# M4: justification law left-aligns instead of centring
python3 - "$LAYOUT_H" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
old="    return boxX0 + (boxW - lineWidth) / 2;"
assert s.count(old)==1, "M4 anchor"
open(p,'w').write(s.replace(old,"    return boxX0;"))
EOF
run_mutant 4

# M5: pitch constant drifts back to the port's 14
python3 - "$LAYOUT_H" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
old="inline constexpr int kPopupLinePitch = 12;"
assert s.count(old)==1, "M5 anchor"
open(p,'w').write(s.replace(old,"inline constexpr int kPopupLinePitch = 14;"))
EOF
run_mutant 5

# M6: EVENTWIN modal reverts to the fixed-x left draw (the shipped defect)
python3 - "$UI" <<'EOF'
import sys
p=sys.argv[1]; s=open(p).read()
old="""                    txt.draw(ren,
                             ascend::ui::popupCentreX(bx0, bxW,
                                                      txt.width(s, false)),
                             ly, s, false, kText);"""
assert s.count(old)==1, "M6 anchor"
open(p,'w').write(s.replace(old,"                    txt.draw(ren, 70, ly, s, false, kText);"))
EOF
run_mutant 6

( cd rewrite && cmake --build build -j8 >/dev/null 2>&1 )   # subshell: the
# EXIT trap's restore() uses rewrite/-relative anchors — a bare `cd rewrite`
# here made the final restore miss its paths (witnessed 2026-11-29: verdict
# printed fine, then 6x "No such file or directory" from the trap).
echo "fails=$fails"
[ "$fails" = "0" ] && echo "SWEEP PASS 6/6" || echo "SWEEP FAIL"
