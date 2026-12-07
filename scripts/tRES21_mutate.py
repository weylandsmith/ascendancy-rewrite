#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tRES2-1 mutation campaign.

Mutates the three port fixes for the missing research notices, one at a time,
and requires each mutant to FAIL at least one suite test. Restores the file
and verifies the md5 afterwards.

M1 = the ORIGINAL DEFECT: the ruins-discovery grant posts an invisible
     placeholder line (topic -1, star -1) instead of the topic-22 event22
     notice -> the UI drain (star>=0 || topic>=0) drops it, no modal.
M2 = the first-ship call removed from the completion tail (the other half of
     the original defect: event21 never existed in the port).
M3 = the FUN_0x46cf0 all-four gate weakened to "any one row".
M4 = the latch removed (event21 re-posts on every completion).
M5 = the EVENTWIN button/goto law reverted to the pre-fix port behaviour
     ("Go to Research" for topic 0 only, planet goto for everything else).
"""
import hashlib, subprocess, sys, shutil

CPP = "rewrite/src/game/campaign.cpp"
LAY = "rewrite/src/ui/layout.h"
GOOD = {p: hashlib.md5(open(p, "rb").read()).hexdigest() for p in (CPP, LAY)}
BACKUP = {p: f"/tmp/tres21_{p.split('/')[-1]}.bak" for p in (CPP, LAY)}
for p in (CPP, LAY):
    shutil.copy(p, BACKUP[p])

GRANT_POST = """        events_.push_back({turn_,
            std::string("player Science Report: Excavation and analysis of") +
                " ruins on " + (pname.empty() ? "a world" : pname) +
                " has led to the discovery of " + tree_->all()[pick].name + "!",
            digStar, 22});"""
GRANT_PLACEHOLDER = """        events_.push_back({turn_,
            "granted free tech " + tree_->all()[pick].name});"""

CALL = """                maybePostFirstShipNotice(int(o));"""

GATE = """    for (int row : kFirstShipRows)
        if (row >= int(ownedTech[owner].size()) || !ownedTech[owner][row])
            return;  // 0x46d34 return 0 (not all four owned)"""
GATE_WEAK = """    {
        bool any = false;
        for (int row : kFirstShipRows)
            if (row < int(ownedTech[owner].size()) && ownedTech[owner][row])
                any = true;
        if (!any) return;
    }"""

LATCH = "    firstShipNoticeDone_ = true;  // 0x46cdf: set ONLY after the notice fires"

LAW = """inline int noticeGoto(int topic) {
    if (topic == 0 || topic == 22) return 20;  // 0x14 = kScreenResearch
    if (topic == 21) return 0;                 // edi stays 0: NO goto armed
    return 17;                                 // 0x11 = kScreenPlanet
}
inline std::vector<std::pair<Rect, std::string>> noticeButtons(int topic) {
    const Rect go{70, 320, 180, 345}, ok{275, 320, 385, 345};
    if (topic == 0 || topic == 22) return {{go, "Go to Research"}, {ok, "OK"}};
    if (topic == 21) return {{ok, "OK"}};  // event21: one button, no goto
    return {{go, "Go to Planet"}, {ok, "OK"}};
}"""
LAW_OLD = """inline int noticeGoto(int topic) {
    if (topic == 0) return 20;
    return 17;
}
inline std::vector<std::pair<Rect, std::string>> noticeButtons(int topic) {
    const Rect go{70, 320, 180, 345}, ok{275, 320, 385, 345};
    if (topic == 0) return {{go, "Go to Research"}, {ok, "OK"}};
    return {{go, "Go to Planet"}, {ok, "OK"}};
}"""

MUTANTS = [
    ("M1 grant notice invisible again (THE DEFECT)", CPP, GRANT_POST, GRANT_PLACEHOLDER),
    ("M2 first-ship call removed (THE DEFECT)",       CPP, CALL, ""),
    ("M3 all-four gate weakened to any-one",          CPP, GATE, GATE_WEAK),
    ("M4 once-ever latch removed",                    CPP, LATCH, ""),
    ("M5 button/goto law reverted to pre-fix",        LAY, LAW, LAW_OLD),
]


def run_suite():
    b = subprocess.run(["make", "-j", "6", "run_tests"],
                       cwd="rewrite/build", capture_output=True, text=True)
    if b.returncode != 0:
        return "BUILD FAILED (counts as caught)"
    r = subprocess.run(["./run_tests"], cwd="rewrite/build",
                       capture_output=True, text=True)
    return r.stdout.strip().splitlines()[-1]


def restore():
    for p in (CPP, LAY):
        shutil.copy(BACKUP[p], p)


caught = 0
for name, path, old, new in MUTANTS:
    src = open(path).read()
    if src.count(old) != 1:
        print(f"{name}: ANCHOR NOT UNIQUE ({src.count(old)}) — skipping")
        continue
    open(path, "w").write(src.replace(old, new, 1))
    out = run_suite()
    ok = ("0 failed" not in out) or ("BUILD FAILED" in out)
    caught += ok
    print(f"{'CAUGHT ' if ok else 'SURVIVED'}  {name}: {out}")
    restore()

print(f"\n{caught}/{len(MUTANTS)} mutants caught")
bad = [p for p in (CPP, LAY)
       if hashlib.md5(open(p, "rb").read()).hexdigest() != GOOD[p]]
print("RESTORE " + ("OK (md5 verified)" if not bad else f"FAILED {bad}"))
sys.exit(0 if caught == len(MUTANTS) and not bad else 1)
