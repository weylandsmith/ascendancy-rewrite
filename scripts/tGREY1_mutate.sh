#!/usr/bin/env bash
# tGREY-1 MUTATION SWEEP (D37 item 3). Run in BACKGROUND (P6 trap: a
# foreground tool-timeout mid-sweep leaves the mutant on disk and the EXIT
# trap does not fire on kill). Law docs/re/_wip_tGREY1.md P1/P2.
# M1 re-add the per-cell full-diamond fill; M2 interior back to constant 150;
# M3 drop the disc decode (interior would read an all-zero layer).
set -u
cd "$(dirname "$0")/.."   # repo root (anchored, no bare cd in functions)
SRC=rewrite/src/ui/ui.cpp
BAK=$(mktemp -d)
cp "$SRC" "$BAK/ui.cpp.orig"
ORIG_MD5=$(md5sum "$SRC" | cut -d' ' -f1)
restore() {
    cp "$BAK/ui.cpp.orig" "$SRC"
    cmp -s "$BAK/ui.cpp.orig" "$SRC" || { echo "RESTORE FAILED"; exit 9; }
}
trap restore EXIT
fail=0
run_case() { # $1 name, $2 expect-fail (1)
    local name="$1"
    ( cd rewrite/build && make run_tests -j8 >/dev/null 2>&1 )
    local out
    out=$(cd rewrite/build && ./run_tests 2>&1 | tail -1)
    if echo "$out" | grep -q "0 failed"; then
        echo "$name: SURVIVED (suite green) -- BAD"; fail=1
    else
        echo "$name: CAUGHT ($out)"
    fi
    restore
    local now; now=$(md5sum "$SRC" | cut -d' ' -f1)
    [ "$now" = "$ORIG_MD5" ] || { echo "$name: RESTORE MD5 MISMATCH"; exit 9; }
}

# M1: re-add the per-cell fill inside pass 3's loop header (statement anchor:
# right after the tileCenter line in the overlay loop).
~/tools/revenv/bin/python - <<'EOF'
import re
p="rewrite/src/ui/ui.cpp"; s=open(p).read()
anchor="""                            const bool inset =
                                tileOverlayInset(camp, planetStar, cell);"""
assert s.count(anchor)==1
s=s.replace(anchor,"""                            SDL_SetRenderDrawColor(ren, 16, 69, 77, 255);
                            for (int dy2 = -17; dy2 <= 17; ++dy2) {
                                const int half2 = 34 - 2 * (dy2 < 0 ? -dy2 : dy2);
                                SDL_RenderDrawLine(ren, c.x - half2, c.y + dy2,
                                                   c.x + half2, c.y + dy2);
                            }
"""+anchor)
open(p,"w").write(s)
EOF
run_case M1-refill

# M2: interior back to the constant 150.
~/tools/revenv/bin/python - <<'EOF'
p="rewrite/src/ui/ui.cpp"; s=open(p).read()
assert s.count(": dsrc;")==1
s=s.replace(": dsrc;",": 150;")
open(p,"w").write(s)
EOF
run_case M2-constant150

# M3: drop the disc decode.
~/tools/revenv/bin/python - <<'EOF'
p="rewrite/src/ui/ui.cpp"; s=open(p).read()
assert s.count("planalLibs[trow].decode(psize, discPix);")==1
s=s.replace("planalLibs[trow].decode(psize, discPix);","(void)discPix;")
open(p,"w").write(s)
EOF
run_case M3-nodecode

# Post-restore rebuild so no mutant binary persists (tESC-1 trap).
( cd rewrite/build && make run_tests ascendancy -j8 >/dev/null 2>&1 )
out=$(cd rewrite/build && ./run_tests 2>&1 | tail -1)
echo "AFTER-RESTORE: $out"
echo "MD5 $(md5sum "$SRC" | cut -d' ' -f1) (orig $ORIG_MD5)"
exit $fail
