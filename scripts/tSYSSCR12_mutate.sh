#!/usr/bin/env bash
# tSYSSCR-12 mutation cycle: the S6 SEEN-badge law must be load-bearing.
# M1 researchview.cpp frame chain owned->3 (the PRE-fix law) — kills the
#    frame-law pins (owned steady-state must be 1);
# M2 ui.cpp frame arg owned->seen swap-back (pass owned twice) — kills the
#    wiring pin;
# M3 ui.cpp msg-2 EDGE guard removed (level-triggered clear) — kills the
#    resWasOpen-guard wiring pin;
# M4 completion writer dropped — kills seen_writers BOTH-bytes pin + count;
# M5 clear-all body inverted — kills the clear pin (SEEN survives clear).
# Each mutant must FAIL the suite; restore is COPY-BACK + md5-VERIFY
# (tPF-6 law), rebuild before declaring.
set -u
cd "$(dirname "$0")/.."
RV=rewrite/src/ui/researchview.cpp
UI=rewrite/src/ui/ui.cpp
CP=rewrite/src/game/campaign.cpp
CH=rewrite/src/game/campaign.h
LOG=/tmp/t12_mut.log; : > "$LOG"
md5r=$(md5sum $RV | cut -d' ' -f1); md5u=$(md5sum $UI | cut -d' ' -f1); md5c=$(md5sum $CP | cut -d' ' -f1); md5h=$(md5sum $CH | cut -d' ' -f1)
cp $RV /tmp/t12_rv.orig; cp $UI /tmp/t12_ui.orig; cp $CP /tmp/t12_cp.orig; cp $CH /tmp/t12_ch.orig
restore() { cp /tmp/t12_rv.orig $RV; cp /tmp/t12_ui.orig $UI; cp /tmp/t12_cp.orig $CP; cp /tmp/t12_ch.orig $CH
  [ "$(md5sum $RV | cut -d' ' -f1)" = "$md5r" ] && \
  [ "$(md5sum $UI | cut -d' ' -f1)" = "$md5u" ] && \
  [ "$(md5sum $CP | cut -d' ' -f1)" = "$md5c" ] && \
  [ "$(md5sum $CH | cut -d' ' -f1)" = "$md5h" ] && echo "RESTORE-OK" >> $LOG; }
trap restore EXIT
run() { (cd rewrite/build && cmake --build . --target run_tests -j8 >/dev/null 2>&1 && ./run_tests 2>/dev/null | tail -1) >> $LOG; }
catch() { grep -q " 0 failed" <<< "$1" && echo "NOT-CATCHED" || echo CAUGHT; }

# M1: frame chain back to the PRE-fix owned->3 law.
python3 - <<'PY'
p='rewrite/src/ui/researchview.cpp'; s=open(p).read()
old="    if (seen) esi = 3;"
assert old in s, "M1 target missing"
s=s.replace(old, "    if (owned) esi = 3;  // MUT1 pre-fix law")
open(p,'w').write(s)
PY
run; echo "M1 frame-owned-to-3: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

# M2: ui frame arg passes owned in the seen slot.
python3 - <<'PY'
p='rewrite/src/ui/ui.cpp'; s=open(p).read()
old="""                            nd.state == TechNodeState::Owned,
                            nd.seen, nd.row == resSel);"""
assert old in s, "M2 target missing"
s=s.replace(old, """                            nd.state == TechNodeState::Owned,
                            nd.state == TechNodeState::Owned,  // MUT2
                            nd.row == resSel);""")
open(p,'w').write(s)
PY
run; echo "M2 ui-frame-arg-owned-as-seen: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

# M3: level-triggered clear (drop the resWasOpen edge guard).
python3 - <<'PY'
p='rewrite/src/ui/ui.cpp'; s=open(p).read()
old="""                if (resWasOpen) {
                    camp.clearSeenTechFor(ag::kPlayer);
                    resWasOpen = false;
                }"""
assert old in s, "M3 target missing"
s=s.replace(old, """                camp.clearSeenTechFor(ag::kPlayer);  // MUT3 level-triggered
                resWasOpen = false;""")
open(p,'w').write(s)
PY
run; echo "M3 clear-edge-guard-dropped: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

# M4: completion writer dropped (SEEN never set at completion).
python3 - <<'PY'
p='rewrite/src/game/campaign.cpp'; s=open(p).read()
old="""            seenTech[o][queuedTech[o]] = true;  // tSYSSCR-12 S6: completion
                            // sets BOTH bytes (0x46c4d + 0x46c5d)"""
assert old in s, "M4 target missing"
s=s.replace(old, "            // MUT4 completion SEEN writer dropped")
open(p,'w').write(s)
PY
run; echo "M4 completion-seen-writer-dropped: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

# M5: the msg-2 clear-all body inverted (set instead of clear).
python3 - <<'PY'
p='rewrite/src/game/campaign.h'; s=open(p).read()
old="""        for (size_t i = 0; i < seenTech[owner].size(); ++i)
            seenTech[owner][i] = false;"""
assert old in s, "M5 target missing"
s=s.replace(old, """        for (size_t i = 0; i < seenTech[owner].size(); ++i)
            seenTech[owner][i] = true;  // MUT5 invert""")
open(p,'w').write(s)
PY
run; echo "M5 clear-body-inverted: $(catch "$(tail -1 $LOG)")" >> $LOG; restore

cat "$LOG"
