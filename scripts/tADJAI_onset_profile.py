#!/usr/bin/env python3
"""tADJ-AI-ONSET profile: WHERE in the corpus do AI build-completions occur?
Per lineage dir (saves mtime-sorted): turn span, adjacent-save turn deltas,
AI planet item-set change events (any item add/remove), arm-item (26/27/28)
adds. Tells us whether adjacent-save comparison can see onsets at all or
needs a turn-gap pairing."""
import os, struct, sys, zipfile, time, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_sav_scan import build_anchors, find_base
import r1_income_law as IL
from tADJAI_corpus_census import (PAY, D, DS_TURN, CAP_PER_DIR, glob_files, candidates)

ARM = {26, 27, 28, 29, 30}

def light(mem, base):
    turn = struct.unpack_from("<I", mem, base + DS_TURN)[0]
    if not (0 < turn <= 20000):
        return None
    out = {}
    for rec in IL.find_records(mem):
        rb = rec if isinstance(rec, int) else rec[0]
        owner = mem[rb + 0x57]
        if owner == 0xFF:
            continue
        cnt = struct.unpack_from("<H", mem, rb + 0x1a)[0]
        arrp = struct.unpack_from("<I", mem, rb + 0x10)[0] + 0x88
        if not (0 < cnt <= 200 and 0 < arrp < len(mem) - cnt * 4):
            continue
        items = frozenset(i for i in (mem[arrp + i * 4 + 1] for i in range(cnt)) if i != 0xFF)
        out[rb] = (owner, items)
    return (turn, out)

def main():
    t0 = time.time()
    budget = float(os.environ.get("CENSUS_BUDGET_S", "1500"))
    pay = open(PAY, "rb").read()
    anch = build_anchors(pay)
    rows = []
    tot_adds = tot_arm_adds = tot_trans = 0
    for run, savedir in candidates():
        if time.time() - t0 > budget:
            print("BUDGET-STOP", file=sys.stderr)
            break
        snaps, prev_h, run_base = [], None, None
        for sp in glob_files(savedir):
            try:
                mem = zipfile.ZipFile(sp).read("Memory")
            except Exception:
                continue
            h = hash(mem)
            if h == prev_h:
                continue
            if run_base is None:
                v, _ = find_base(mem, anch)
                if not v or v.most_common(1)[0][1] < 5:
                    continue
                run_base = v.most_common(1)[0][0]
            s = light(mem, run_base + D)
            if s is None:
                v, _ = find_base(mem, anch)
                if not v or v.most_common(1)[0][1] < 5:
                    continue
                run_base = v.most_common(1)[0][0]
                s = light(mem, run_base + D)
                if s is None:
                    continue
            prev_h = h
            snaps.append(s)
            if len(snaps) >= CAP_PER_DIR:
                break
        if len(snaps) < 2:
            continue
        turns = [s[0] for s in snaps]
        adds = arm_adds = trans = 0
        for i in range(1, len(snaps)):
            prev_s, cur_s = snaps[i - 1], snaps[i]
            if prev_s[0] != cur_s[0]:
                trans += 1
            for rb, (o, it) in cur_s[1].items():
                if rb in prev_s[1]:
                    pit = prev_s[1][rb][1]
                    na = it - pit
                    if na:
                        adds += len(na)
                        arm_adds += len(na & ARM)
        rows.append((arm_adds, adds, trans, turns[0], turns[-1], len(snaps), os.path.basename(run)))
        tot_adds += adds
        tot_arm_adds += arm_adds
        tot_trans += trans
    rows.sort(reverse=True)
    print(f"dirs={len(rows)} turn-transitions={tot_trans} item-adds={tot_adds} ARM-adds(26-30)={tot_arm_adds}")
    print("top dirs by ARM adds (arm_adds, any_adds, turn_trans, t_first, t_last, nsaves, dir):")
    for r in rows[:25]:
        print("  ", r)
    nz = sum(1 for r in rows if r[0] > 0)
    print(f"dirs with >=1 arm-add: {nz}/{len(rows)}")
    return 0

if __name__ == "__main__":
    sys.exit(main())
