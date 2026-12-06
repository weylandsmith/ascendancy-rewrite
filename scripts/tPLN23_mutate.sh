#!/usr/bin/env bash
# tPLN2-3 mutation campaign: each mutant must FAIL >=1 pin in
# test_orbitalship_tpln23 (or the suite). Serial, md5-verified restore.
set -u
cd /home/hrethric/projects/ascendancy/rewrite
UI=src/ui/ui.cpp
PV=src/ui/planetview.cpp
CP=src/game/campaign.cpp
SNAP=$(mktemp -d)
cp $UI $PV $CP "$SNAP/"
md5sum $UI $PV $CP > "$SNAP/md5"
restore() { cp "$SNAP/$(basename $UI)" $UI; cp "$SNAP/$(basename $PV)" $PV; cp "$SNAP/$(basename $CP)" $CP; }

run_mut() {
  local name="$1"
  if cmake --build build -j8 > "$SNAP/build_$name.log" 2>&1; then
    ./build/run_tests > "$SNAP/test_$name.log" 2>&1
    local rc=$?
    if [ $rc -ne 0 ]; then
      echo "MUT $name: CAUGHT (suite rc=$rc, $(grep -c FAIL "$SNAP/test_$name.log") FAIL lines)"
    else
      echo "MUT $name: SURVIVED ***"
    fi
  else
    echo "MUT $name: BUILD-FAIL (counts as caught only if semantic)"
    tail -3 "$SNAP/build_$name.log"
  fi
  restore
}

# M1: ship branch removed — orbitalShipForCell never resolves (revert to
# planitem icon, the D43 defect itself).
python3 - <<'EOF'
import re
p='src/ui/planetview.cpp'; s=open(p).read()
s=s.replace("if (orbs[i].orbitStar == star && orbs[i].orbitCell == cell)",
            "if (false && orbs[i].orbitStar == star && orbs[i].orbitCell == cell)")
open(p,'w').write(s)
EOF
run_mut M1_ship_branch_dead

# M2: orbitCell stamp dropped at build completion.
python3 - <<'EOF'
p='src/game/campaign.cpp'; s=open(p).read()
s=s.replace("sh.orbitCell = ps.itemCells.empty()\n                                       ? -1\n                                       : ps.itemCells.back();",
            "sh.orbitCell = -1;")
open(p,'w').write(s)
EOF
run_mut M2_orbitcell_unstamped

# M3: ghost gate drops the EMPTY-cell gate (ghost paints over occupied).
python3 - <<'EOF'
p='src/ui/planetview.cpp'; s=open(p).read()
s=s.replace("if (orbitalSlotItem(camp, star, slot) >= 0) return false;  // EMPTY gate",
            "(void)orbitalSlotItem(camp, star, slot);  // EMPTY gate removed")
open(p,'w').write(s)
EOF
run_mut M3_ghost_no_empty_gate

# M4: ghost gate drops the pending gate.
python3 - <<'EOF'
p='src/ui/planetview.cpp'; s=open(p).read()
s=s.replace("if (pendingItem < 0) return false;\n    if (star < 0 || star >= int(camp.galaxy().stars.size())) return false;\n    if (slot < 0 || slot >= kOrbitalSlots) return false;",
            "if (star < 0 || star >= int(camp.galaxy().stars.size())) return false;\n    if (slot < 0 || slot >= kOrbitalSlots) return false;\n    pendingItem = pendingItem < 0 ? 22 : pendingItem;")
open(p,'w').write(s)
EOF
run_mut M4_ghost_no_pending_gate

# M5: hull-class record selection replaced by fixed record 0.
python3 - <<'EOF'
p='src/ui/ui.cpp'; s=open(p).read()
s=s.replace("const auto& sr = smshipLibs[shipSpec].record(rec);",
            "const auto& sr = smshipLibs[shipSpec].record(0); (void)rec;")
open(p,'w').write(s)
EOF
run_mut M5_hull_record_fixed0

# M6: ship art drawn at FULL scale (0x3c632 half-scale law ignored).
python3 - <<'EOF'
p='src/ui/ui.cpp'; s=open(p).read()
s=s.replace("""                            blitShapeScaleF(
                                ren, smshipLibs[shipSpec], rec,
                                o.x + (kOrbitalPitch - int(sr.width * 0.5)) / 2,
                                o.y + (kOrbitalPitch - int(sr.height * 0.5)) / 2,
                                0.5);""",
"""                            blitShape(ren, smshipLibs[shipSpec], rec,
                                      o.x + (kOrbitalPitch - int(sr.width)) / 2,
                                      o.y + (kOrbitalPitch - int(sr.height)) / 2);""")
open(p,'w').write(s)
EOF
run_mut M6_ship_full_scale

# M7: ghost wiring dead-guarded in ui.cpp (grep-pin liveness check).
python3 - <<'EOF'
p='src/ui/ui.cpp'; s=open(p).read()
s=s.replace("} else if (item < 0 && planetPick >= 0 &&\n                                   orbitalGhostVisible(camp, planetStar, k,",
            "} else if (item < 0 && false && planetPick >= 0 &&\n                                   orbitalGhostVisible(camp, planetStar, k,")
open(p,'w').write(s)
EOF
run_mut M7_ghost_wiring_dead

# M8: foreign-planet guard removed from the ghost gate.
python3 - <<'EOF'
p='src/ui/planetview.cpp'; s=open(p).read()
s=s.replace("if (camp.starOwner(star) != ascend::game::kPlayer && pendingItem != 5)\n        return false;  // 0x3ac02 foreign-planet guard (tPLN2-2 T5 twin)",
            "(void)0;  // foreign guard removed")
open(p,'w').write(s)
EOF
run_mut M8_ghost_foreign_guard_gone

# Restore + verify
restore
md5sum -c "$SNAP/md5" && cmake --build build -j8 > "$SNAP/build_restore.log" 2>&1 && ./build/run_tests > "$SNAP/test_restore.log" 2>&1 && tail -1 "$SNAP/test_restore.log"
