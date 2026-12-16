#!/usr/bin/env python3
"""t631-RUINART mutation harness: prove rewrite/tests/test_ruinart_t631.cpp
actually KILLS the vendor law it pins. Each mutant is applied to a source file,
the suite is rebuilt and run; the mutant MUST fail. Files are restored and
md5-verified either way.  Usage: python3 scripts/t631RUINART_mutate.sh [M1 M4]
"""
import hashlib
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "rewrite/src/ui/planetview.cpp"
UISRC = ROOT / "rewrite/src/ui/ui.cpp"
BUILD = ROOT / "rewrite/build"

UI_ANCHOR = """                            const int rec =
                                ascend::ui::surfaceArtRecord(occ, cls);"""

MUTANTS = {
    # The ruins leg deleted: exactly the pre-fix port behaviour (an empty ruins
    # cell paints NOTHING) — the user's t631 note #3.
    "M1_no_ruins_leg": (SRC, "    if (cellClass & 8) return kRuinsRecord;",
                        "    // MUTANT M1: ruins leg deleted"),
    # 0x3c903 returns BEFORE the ruins test, so byte1 must WIN. Inverting the
    # order makes a built Xeno Dig paint the ruins sprite over itself.
    "M2_ruins_wins_over_item": (SRC, "    if (occupiedItem >= 0) return occupiedItem;",
                                "    if (occupiedItem >= 0 && !(cellClass & 8)) return occupiedItem;"),
    # Wrong class bit (0x3bee4 is `and al,0x8`).
    "M3_wrong_bit": (SRC, "    if (cellClass & 8) return kRuinsRecord;",
                     "    if (cellClass & 4) return kRuinsRecord;"),
    # The empty non-ruins arm must be NO ART (0x3beeb je 0x3c148).
    "M4_paint_everything": (SRC, "    return -1;  // empty non-ruins cell",
                            "    return 0;  // MUTANT: paint record 0 everywhere"),
    # The per-cell loop must iterate ASCENDING (vendor loop 0x3bb85 increments
    # its cell index); a descending loop paints the same set in the wrong z-order.
    "M6_descending_cell_loop": (UISRC,
        "for (int cell = 0; cell < psv.surfaceCells; ++cell) {\n                            const int occ =",
        "for (int cell = psv.surfaceCells - 1; cell >= 0; --cell) {\n                            const int occ ="),
    # ui.cpp must route the loop through the helper, not the ACTIVE item list
    # (the pre-fix shape) — kills the source-liveness pin.
    "M5_ui_loop_ignores_ruins": (UISRC, UI_ANCHOR,
                                 "                            const int rec = occ;"),
}


def md5(p: Path) -> str:
    return hashlib.md5(p.read_bytes()).hexdigest()


def run(cmd):
    return subprocess.run(cmd, shell=True, cwd=ROOT, capture_output=True, text=True)


def main(want):
    survivors = []
    for name, (path, old, new) in MUTANTS.items():
        if want and name not in want:
            continue
        before = md5(path)
        s = path.read_text()
        if s.count(old) != 1:
            print(f"{name} ANCHOR-FAIL count={s.count(old)}")
            survivors.append(name)
            continue
        path.write_text(s.replace(old, new))
        b = run(f"cmake --build {BUILD} -j8")
        killed, note = False, ""
        if b.returncode != 0:
            killed, note = True, "build-fail"
        else:
            t = run(f"{BUILD}/run_tests")
            last = (t.stdout or "").strip().splitlines()[-1] if t.stdout else ""
            if "0 failed" not in last:
                killed, note = True, last
            else:
                note = last
        # restore
        s2 = path.read_text()
        path.write_text(s2.replace(new, old))
        ok = md5(path) == before
        print(f"{name} {'KILLED' if killed else 'SURVIVED'} ({note})"
              + ("" if ok else "  *** RESTORE FAILED ***"))
        if not killed:
            survivors.append(name)
        if not ok:
            survivors.append(name + ":restore")
    print("--- restored suite ---")
    run(f"cmake --build {BUILD} -j8")
    t = run(f"{BUILD}/run_tests")
    print((t.stdout or "").strip().splitlines()[-1])
    print("SURVIVORS:", survivors or "none")
    return 1 if survivors else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
