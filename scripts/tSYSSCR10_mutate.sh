#!/usr/bin/env bash
# tSYSSCR-10 mutation cycle: the header owner-emblem law must be
# load-bearing. M1 sysHeaderEmblemRec -> constant 19 (kills the rec pins:
# -1/2/11 cases); M2 ui.cpp emblem draw dropped (kills the wiring pin);
# M3 sysHeaderNameInk -> always 0x13 (kills the ink pin).
# Each mutant must FAIL the suite; restore is COPY-BACK + md5-VERIFY
# (tPF-6 law), rebuild before declaring.
set -u
cd "$(dirname "$0")/.."
SVH=rewrite/src/ui/sysview.h
UI=rewrite/src/ui/ui.cpp
LOG=/tmp/t10_mut.log; : > "$LOG"
md5h=$(md5sum $SVH | cut -d' ' -f1); md5u=$(md5sum $UI | cut -d' ' -f1)
cp $SVH /tmp/t10_svh.orig; cp $UI /tmp/t10_ui.orig
restore() { cp /tmp/t10_svh.orig $SVH; cp /tmp/t10_ui.orig $UI
  [ "$(md5sum $SVH | cut -d' ' -f1)" = "$md5h" ] && \
  [ "$(md5sum $UI | cut -d' ' -f1)" = "$md5u" ] && echo "RESTORE-OK" >> $LOG; }
trap restore EXIT
run() { (cd rewrite/build && cmake --build . --target run_tests -j8 >/dev/null 2>&1 && ./run_tests 2>/dev/null | tail -1) >> $LOG; }
catch() { grep -q " 0 failed" <<< "$1" && echo "NOT-CATCHED" || echo CAUGHT; }

# M1: emblem rec law -> constant 19 (the witness rec).
python3 - <<'PY'
p='rewrite/src/ui/sysview.h'; s=open(p).read()
old="""    if (owner < 0) return -1;
    const int r = sysShipT17(owner);
    return (r >= 0 && r < 21) ? r : -1;"""
assert old in s
s=s.replace(old, "    (void)owner; return 19;  // MUT1")
open(p,'w').write(s)
PY
run; echo "M1 emblemrec-const19: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

# M2: drop the emblem draw (wiring pin).
python3 - <<'PY'
p='rewrite/src/ui/ui.cpp'; s=open(p).read()
old="""                    if (erec >= 0 && erec < int(raceflagLib.count())) {
                        blitShape(ren, raceflagLib, erec, kSysHeaderEmblemX,
                                  kSysHeaderEmblemY);"""
assert old in s
s=s.replace(old, """                    if (erec >= 0 && erec < int(raceflagLib.count())) {
                        // MUT2: emblem draw dropped""")
open(p,'w').write(s)
PY
run; echo "M2 emblem-draw-dropped: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

# M3: name ink law -> always green (kills the unowned-white pin).
python3 - <<'PY'
p='rewrite/src/ui/sysview.h'; s=open(p).read()
old="    return owner < 0 ? 0xf3 : 0x13;  // 0xf3 white / 0x13 pal19 green"
assert old in s
s=s.replace(old, "    (void)owner; return 0x13;  // MUT3")
open(p,'w').write(s)
PY
run; echo "M3 ink-always-green: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

cat $LOG
# final restored build + suite
(cd rewrite/build && cmake --build . --target run_tests -j8 >/dev/null 2>&1 && ./run_tests 2>/dev/null | tail -1)
