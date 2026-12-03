#!/usr/bin/env bash
# tSYSSCR-9k mutation cycle: the hull-class art-recidx law must be
# load-bearing. M1 sysShipArtRec -> constant 3 (kills the domain pins);
# M2 ui.cpp draw arg -> kSysShipArtRecIdx constant (kills the wiring pin);
# M3 sysview.cpp row-list drops sh.hullClass (kills the wiring pin).
# Each mutant must FAIL the suite; restore is COPY-BACK + md5-VERIFY
# (tPF-6 law), rebuild before declaring.
set -u
cd "$(dirname "$0")/.."
SVH=rewrite/src/ui/sysview.h
UI=rewrite/src/ui/ui.cpp
SV=rewrite/src/ui/sysview.cpp
LOG=/tmp/t9k_mut.log; : > "$LOG"
md5h=$(md5sum $SVH | cut -d' ' -f1); md5u=$(md5sum $UI | cut -d' ' -f1)
md5s=$(md5sum $SV | cut -d' ' -f1)
cp $SVH /tmp/t9k_svh.orig; cp $UI /tmp/t9k_ui.orig; cp $SV /tmp/t9k_sv.orig
restore() { cp /tmp/t9k_svh.orig $SVH; cp /tmp/t9k_ui.orig $UI
  cp /tmp/t9k_sv.orig $SV
  [ "$(md5sum $SVH | cut -d' ' -f1)" = "$md5h" ] && \
  [ "$(md5sum $UI | cut -d' ' -f1)" = "$md5u" ] && \
  [ "$(md5sum $SV | cut -d' ' -f1)" = "$md5s" ] && echo "RESTORE-OK" >> $LOG; }
trap restore EXIT
run() { (cd rewrite/build && cmake --build . --target run_tests -j8 >/dev/null 2>&1 && ./run_tests 2>/dev/null | tail -1) >> $LOG; }
catch() { grep -q " 0 failed" <<< "$1" && echo "NOT-CATCHED" || echo CAUGHT; }

# M1: domain law -> constant 3.
python3 - <<'PY'
p='rewrite/src/ui/sysview.h'; s=open(p).read()
s=s.replace("    return (hullClass >= 0 && hullClass <= 3) ? hullClass : -1;",
            "    return 3;  // MUT1")
open(p,'w').write(s)
PY
run; echo "M1 artrec-constant3: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

# M2: draw arg -> the constant (old code shape).
python3 - <<'PY'
p='rewrite/src/ui/ui.cpp'; s=open(p).read()
assert "const int arec = sysShipArtRec(sr.shipHull);" in s
s=s.replace("const int arec = sysShipArtRec(sr.shipHull);",
            "const int arec = kSysShipArtRecIdx;  // MUT2")
open(p,'w').write(s)
PY
run; echo "M2 draw-arg-constant: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

# M3: row-list drops the hull datum (always witness default).
python3 - <<'PY'
p='rewrite/src/ui/sysview.cpp'; s=open(p).read()
assert "sh.birthTurn,\n                                 sh.hullClass});" in s
s=s.replace("sh.birthTurn,\n                                 sh.hullClass});",
            "sh.birthTurn,\n                                 3});  // MUT3")
open(p,'w').write(s)
PY
run; echo "M3 rowlist-drop-hullclass: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

cat "$LOG"
