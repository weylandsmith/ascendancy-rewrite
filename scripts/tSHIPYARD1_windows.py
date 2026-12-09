#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tSHIPYARD-1 W1: enumerate every windows.txt record whose PARENT is
SHIPDESSCREEN (the vendor ship-design window, windows.txt:867 TYPE 8 STATE "1 8").

windows.txt is a record-per-blank-line KEY VALUE dump (CRLF). Record 0 is the
header. Keys of interest: TYPE, NAME, PARENT, STATE, MOUSEFOCUS, X0/Y0/X1/Y1,
SHAPEFILE, SHAPEFRAME, SOUNDCHANNEL, SENDMESSAGE, SENDPARAM1/2, HELPINDEX,
WINITEMS.

Prints, per child record: TYPE NAME rect SHAPEFILE SHAPEFRAME SENDMESSAGE/params
HELPINDEX, plus the full key dump for any record carrying a SHAPEFILE so the
shape-family census has the raw line.

Also prints the TYPE-100 frame records for STATE 8 (the frame-shape family) and
a census of TYPE values across the whole file so the child TYPEs can be read as
window-class ids.

Usage: python3 scripts/tSHIPYARD1_windows.py [windows.txt]
"""
import collections
import os
import sys

DEFAULT = "/home/hrethric/projects/ascendancy/extracted/ascend00/windows.txt"
PATH = sys.argv[1] if len(sys.argv) > 1 else DEFAULT


def records(path):
    """Yield (index, {KEY: value}) for each blank-line-separated record."""
    cur = {}
    idx = 0
    with open(path, "r", errors="replace") as fh:
        for line in fh:
            line = line.rstrip("\r\n")
            if not line.strip():
                if cur:
                    yield idx, cur
                    idx += 1
                    cur = {}
                continue
            parts = line.split(None, 1)
            if len(parts) == 2:
                cur[parts[0]] = parts[1].strip()
            elif len(parts) == 1:
                cur.setdefault("_BARE", []).append(parts[0])
    if cur:
        yield idx, cur


def main():
    recs = list(records(PATH))
    print(f"file={os.path.relpath(PATH, os.getcwd())} records={len(recs)}")

    type_hist = collections.Counter(r.get("TYPE", "?") for _, r in recs)
    print("TYPE histogram (TYPE -> record count):")
    for t, n in sorted(type_hist.items(), key=lambda kv: (-kv[1], kv[0])):
        print(f"  TYPE {t:>4} : {n}")

    # --- STATE-8 frame records (TYPE 100 = frame-shape record family) --------
    print("\nSTATE-8 related TYPE-100 frame records:")
    for i, r in recs:
        if r.get("TYPE") == "100":
            sn = r.get("STATENUMBER", "")
            if sn == "8":
                print(f"  rec#{i}: {r}")

    # --- the SHIPDESSCREEN window itself ------------------------------------
    print("\nSHIPDESSCREEN window record:")
    for i, r in recs:
        if r.get("NAME") == "SHIPDESSCREEN":
            print(f"  rec#{i}:")
            for k, v in r.items():
                print(f"    {k:<14} {v}")

    # --- children -----------------------------------------------------------
    print("\nCHILDREN (PARENT == SHIPDESSCREEN), in file order:")
    kids = [(i, r) for i, r in recs if r.get("PARENT") == "SHIPDESSCREEN"]
    print(f"  count={len(kids)}")
    for i, r in kids:
        rect = "{},{},{},{}".format(r.get("X0", "?"), r.get("Y0", "?"),
                                    r.get("X1", "?"), r.get("Y1", "?"))
        print("  rec#{:<5} TYPE {:<4} {:<18} rect {:>15}  STATE '{}' "
              "MF{} SM{} p=({},{}) SF{} SC{} HI {}".format(
                  i, r.get("TYPE", "?"), r.get("NAME", "?"), rect,
                  r.get("STATE", ""), r.get("MOUSEFOCUS", "?"),
                  r.get("SENDMESSAGE", "?"), r.get("SENDPARAM1", "?"),
                  r.get("SENDPARAM2", "?"), r.get("SHAPEFRAME", "-"),
                  r.get("SOUNDCHANNEL", "-"), r.get("HELPINDEX", "-")))
    print("\nCHILDREN carrying SHAPEFILE (raw dump):")
    for i, r in kids:
        if "SHAPEFILE" in r or "_BARE" in r or len(r) > 14:
            print(f"  rec#{i}:")
            for k, v in r.items():
                print(f"    {k:<14} {v}")

    # --- grandchildren (PARENT == a child name) -----------------------------
    kidnames = {r.get("NAME") for _, r in kids if r.get("NAME")}
    print("\nGRANDCHILDREN (PARENT is one of the child names):")
    gc = [(i, r) for i, r in recs if r.get("PARENT") in kidnames]
    print(f"  count={len(gc)}")
    for i, r in gc:
        rect = "{},{},{},{}".format(r.get("X0", "?"), r.get("Y0", "?"),
                                    r.get("X1", "?"), r.get("Y1", "?"))
        print("  rec#{:<5} TYPE {:<4} {:<18} PARENT {:<16} rect {:>15} "
              "SF{} SM{} p=({},{}) HI {}".format(
                  i, r.get("TYPE", "?"), r.get("NAME", "?"),
                  r.get("PARENT"), rect, r.get("SHAPEFRAME", "-"),
                  r.get("SENDMESSAGE", "?"), r.get("SENDPARAM1", "?"),
                  r.get("SENDPARAM2", "?"), r.get("HELPINDEX", "-")))

    # --- every record mentioning SHIPDES / SHIP in name or shapefile --------
    print("\nALL records referencing SHIPDES* anywhere (name/shapefile):")
    for i, r in recs:
        blob = " ".join(str(v) for v in r.values())
        if "SHIPDES" in blob.upper():
            print(f"  rec#{i}: TYPE={r.get('TYPE')} NAME={r.get('NAME')} "
                  f"PARENT={r.get('PARENT')} SHAPEFILE={r.get('SHAPEFILE','-')} "
                  f"STATE={r.get('STATE', r.get('STATENUMBER','-'))}")


if __name__ == "__main__":
    main()
