#!/usr/bin/env bash
# tSYSSCR7c mutation cycle: the header sun-disc paint must be load-bearing.
# M1 drop the blit call; M2 scale 0.2 -> 1.0; M3 record -> constant 0;
# M4 anchor constants (sysview.cpp) shifted. Each mutant must FAIL the suite;
# restore is COPY-BACK + md5-VERIFY (tPF-6 law), rebuild before the witness.
set -u
cd "$(dirname "$0")/.."
UI=rewrite/src/ui/ui.cpp
SV=rewrite/src/ui/sysview.cpp
LOG=/tmp/tSYSSCR7c_mut.log; : > "$LOG"
md5u=$(md5sum $UI | cut -d' ' -f1); md5s=$(md5sum $SV | cut -d' ' -f1)
cp $UI /tmp/t7c_ui.orig; cp $SV /tmp/t7c_sv.orig
restore() { cp /tmp/t7c_ui.orig $UI; cp /tmp/t7c_sv.orig $SV
  [ "$(md5sum $UI | cut -d' ' -f1)" = "$md5u" ] && \
  [ "$(md5sum $SV | cut -d' ' -f1)" = "$md5s" ] && echo "RESTORE-OK" >> $LOG; }
trap restore EXIT
run() { (cd rewrite/build && cmake --build . --target run_tests -j8 >/dev/null 2>&1 && ./run_tests 2>/dev/null | tail -1) >> $LOG; }
catch() { grep -q " 0 failed" <<< "$1" && echo "NOT-CATCHED" || echo CAUGHT; }

# M1: drop the blit (comment the statement).
python3 - <<'PY'
p='rewrite/src/ui/ui.cpp'; s=open(p).read()
s=s.replace("blitShapeScaleF(ren, kLibs[sunLib], sunRec, an.x,\n                                        an.y, kSysSunScale);",
            "// MUT1 blit dropped")
open(p,'w').write(s)
PY
run; echo "M1 drop-blit: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

# M2: scale 1.0.
python3 - <<'PY'
p='rewrite/src/ui/sysview.cpp'; s=open(p).read()
s=s.replace("kSysSunScale = 0.2","kSysSunScale = 1.0") if False else s
open(p,'w').write(s)
p='rewrite/src/ui/ui.cpp'; s=open(p).read()
s=s.replace("an.y, kSysSunScale);","an.y, 1.0);")
open(p,'w').write(s)
PY
run; echo "M2 scale-1.0: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

# M3: record constant 0 (wrong record).
python3 - <<'PY'
p='rewrite/src/ui/ui.cpp'; s=open(p).read()
s=s.replace("blitShapeScaleF(ren, kLibs[sunLib], sunRec,","blitShapeScaleF(ren, kLibs[sunLib], 0,")
open(p,'w').write(s)
PY
run; echo "M3 record-0: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

# M4: anchor shifted (rect origin 474 -> 464).
python3 - <<'PY'
p='rewrite/src/ui/sysview.cpp'; s=open(p).read()
s=s.replace("kSysSunRectX0 = 474","kSysSunRectX0 = 464")
open(p,'w').write(s)
PY
run; echo "M4 anchor-shift: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

run; echo "AFTER-RESTORE: $(tail -1 $LOG)" >> $LOG
cat $LOG
