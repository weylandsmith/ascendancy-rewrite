#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tRES2-2 mutation campaign.

Mutates the tRES2-2 fixes one at a time and requires each mutant to FAIL at
least one suite test. Restores both files and verifies md5 afterwards.

M1 = THE ORIGINAL DEFECT (unsigned word): the projected word read-back goes
     back to uint16 (y=-555 -> +64980) -> the signed-word pin must fail.
M2 = the invented visibility gate re-creeps: resPrereqEdge drops edges whose
     prereq endpoint is off-screen -> the scrolled-line-survives pin fails.
M3 = endpoint offset flipped (+27 on the current node): the segment runs the
     wrong way off the circle -> endpoint pin fails.
M4 = the 0x5bf71 clamp legs dropped (lo/max-0 and hi/min-W-1,H-1 clamps at
     0x5bf94..0x5bfe7) -> the clip-law pin fails. (An earlier M4 that added
     `hi_y<0 || lo_y>479` to the reject SURVIVED as a TRUE EQUIVALENT mutant
     — after the clamps that clause can never fire; see the note below.)
M5 = resPrereqEdge gate weakened to cur.legal only (prereq scope gate dropped)
     -> gate pin fails.
"""
import hashlib, subprocess, sys, shutil

RV = "rewrite/src/ui/researchview.cpp"
HDR = "rewrite/src/ui/researchview.h"
GOOD = {p: hashlib.md5(open(p, "rb").read()).hexdigest() for p in (RV, HDR)}
BACKUP = {p: f"/tmp/tres22_{p.split('/')[-1]}.bak" for p in (RV, HDR)}
for p in (RV, HDR):
    shutil.copy(p, BACKUP[p])

UNSIGNED_GOOD = "static int resVendorWord(long v) { return int(std::int16_t(v & 0xffff)); }"
UNSIGNED_BAD = "static int resVendorWord(long v) { return int(std::uint16_t(v & 0xffff)); }"

GATE_GOOD = "    e.draw = cur.legal && pre.legal;  // 0x48566 && 0x48298"
GATE_M2 = ("    e.draw = cur.legal && pre.legal && pre.visible &&\n"
           "             pre.y >= 46 && pre.y <= 472;  // INVENTED visibility gate")
GATE_M5 = "    e.draw = cur.legal;  // 0x48566 only (M5: prereq gate dropped)"

OFF_GOOD = "    e.y1 = pre.y + 27;  // 0x48334"
OFF_BAD = "    e.y1 = pre.y - 27;  // M3: offset flipped"

CLIP_GOOD = """    c.lo_x = rx0 > 0 ? rx0 : 0;                       // 0x5bf94
    c.lo_y = ry0 > 0 ? ry0 : 0;                       // 0x5bfa7
    c.hi_x = rx1 < surfW - 1 ? rx1 : surfW - 1;       // 0x5bfba
    c.hi_y = ry1 < surfH - 1 ? ry1 : surfH - 1;       // 0x5bfca
    c.degenerate = c.hi_x < c.lo_x || c.hi_y < c.lo_y;  // 0x5bfd9/0x5bfe9"""
# NOTE ON MUTANT DESIGN: an earlier M4 added `|| c.hi_y < 0 || c.lo_y > 479` to
# the reject and SURVIVED — it is a TRUE EQUIVALENT mutant: after the clamps
# lo_y >= 0 and hi_y <= surfH-1, so `hi_y < 0` implies hi_y < lo_y and
# `lo_y > surfH-1` implies lo_y > hi_y; the added clause can never fire. M4 is
# therefore the CLAMP-REMOVAL mutant (0x5bf94..0x5bfe7 clamp legs dropped),
# which is observably different for a rect wider/taller than the surface.
CLIP_BAD = """    c.lo_x = rx0;   // M4: 0x5bf94 max-with-0 clamp dropped
    c.lo_y = ry0;   // M4: 0x5bfa7 max-with-0 clamp dropped
    c.hi_x = rx1;   // M4: 0x5bfba min-with-W-1 clamp dropped
    c.hi_y = ry1;   // M4: 0x5bfca min-with-H-1 clamp dropped
    c.degenerate = c.hi_x < c.lo_x || c.hi_y < c.lo_y;  // 0x5bfd9/0x5bfe9"""

MUTANTS = [
    ("M1 unsigned word read-back (THE DEFECT)", RV, UNSIGNED_GOOD, UNSIGNED_BAD),
    ("M2 visibility gate re-creep", HDR, GATE_GOOD, GATE_M2),
    ("M3 endpoint offset flipped", HDR, OFF_GOOD, OFF_BAD),
    ("M4 clip clamp legs dropped", HDR, CLIP_GOOD, CLIP_BAD),
    ("M5 prereq scope gate dropped", HDR, GATE_GOOD, GATE_M5),
]

def apply(path, old, new):
    s = open(path).read()
    if s.count(old) != 1:
        raise SystemExit(f"anchor not unique in {path}: {s.count(old)} occurrences")
    open(path, "w").write(s.replace(old, new))

results = []
for name, path, old, new in MUTANTS:
    apply(path, old, new)
    b = subprocess.run(["cmake", "--build", "rewrite/build", "-j8"],
                       capture_output=True, text=True, cwd=".")
    if b.returncode != 0:
        results.append((name, "BUILD-FAIL (counts as caught)"))
    else:
        t = subprocess.run(["./rewrite/build/run_tests"], capture_output=True,
                           text=True, cwd=".")
        fails = [l.strip() for l in t.stdout.splitlines() if "FAIL" in l]
        n = [l for l in t.stdout.splitlines() if "tests," in l]
        results.append((name, f"{'CAUGHT' if fails else 'SURVIVED'} :: {n[-1] if n else '?'} :: {fails[:2]}"))
    # restore
    shutil.copy(BACKUP[path], path)

# Rebuild the restored tree so the campaign never leaves a mutant binary
# behind (a stale mutant binary makes a post-campaign suite run lie).
subprocess.run(["cmake", "--build", "rewrite/build", "-j8"],
               capture_output=True, text=True, cwd=".")

ok = True
for name, r in results:
    print(f"{name}: {r}")
    if "CAUGHT" not in r and "BUILD-FAIL" not in r:
        ok = False

for p in (RV, HDR):
    got = hashlib.md5(open(p, "rb").read()).hexdigest()
    if got != GOOD[p]:
        print(f"RESTORE FAILED for {p} ({got} != {GOOD[p]})")
        ok = False
print("ALL CAUGHT + RESTORED" if ok else "CAMPAIGN FAILED")
sys.exit(0 if ok else 1)
