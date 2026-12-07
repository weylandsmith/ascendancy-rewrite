#!/usr/bin/env python3
"""tGUARD-CENSUS — data-optional test guard pairing check (tPUSH, 2026-11-29).

A public clone ships code + docs and NO vendor data. Any TEST body that reads
data paths/loader symbols without REQUIRE_DATA() FAILS there instead of SKIPing
(the crash/fail class banked in the publish-sanitized-repo skill: "every NEW
data-reading test re-introduces the crash class").

Two modes:
  census  (default)  print unguarded data-reading test files; exit 1 if any.
  apply              insert REQUIRE_DATA() as the first statement of every TEST
                     body in each unguarded file (over-skip is safe and honest).

Pairing law (skill): guard EVERY test in a file that references the data root,
a loader symbol, or a file-local helper that does — per-test precision invites
the miss that segfaults the release.

Exit codes: 0 clean, 1 unguarded files remain (census) / 2 usage.
"""
import glob
import os
import re
import re as _re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TESTS = os.path.join(ROOT, "rewrite", "tests")

# Data-reading signature: the data root, extracted corpus paths, vendor media
# extensions, and the loader symbols that consume them.
DATA_SIG = re.compile(
    r"kRepo|extracted/|data_available"
    r"|\.shp|\.cob|\.fnt|\.raw|\.gif|\.voc|\.pal|\.txt\""
    r"|ShapeLib|loadShape|loadLib|loadFont|loadPal|loadCampaign|loadCampaignFromSave"
    r"|loadTree|researchTree\(|loadShapeLib"
)

# TEST(name) { ... } — the macro expands to `static void name()` and the body
# brace follows on the same line or the next non-blank line.
TEST_DEF = re.compile(r"^TEST\((\w+)\)\s*\{?", re.M)


def test_spans(src):
    """Yield (name, body_open_index) for every TEST definition."""
    for m in TEST_DEF.finditer(src):
        i = src.find("{", m.end() - 1)
        if i < 0:
            continue
        # matching close brace
        depth = 0
        j = i
        while j < len(src):
            c = src[j]
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        yield m.group(1), i, j


# tPUSH5 (2026-12-07): a guard that runs AFTER the call which aborts is no
# guard at all. MEASURED on the public-clone data-less suite: test_bgstars_
# tsys2bg placed REQUIRE_DATA() after makeCampaignForDemolish(), which loads
# the vendor tables and std::abort()s -> exit 134, suite truncated, and the
# existing "first line of the body" census reported the file as guarded.
# LOADER_SIG names the symbols that read vendor data (and abort or return an
# unusable object) when the corpus is absent. Deliberately narrow: CHECK()s
# and plain locals before the guard are harmless, a loader is not.
LOADER_SIG = re.compile(
    r"\bmakeCampaign\w*\s*\(|\btables\s*\(\s*\)|\bload[A-Z]\w*\s*\("
    r"|\bDipFile\b|\.load\s*\(|\.loadFromFile\s*\("
)


# tPUSH5 SECOND HOLE (MEASURED same iteration): DATA_SIG alone never matched
# test_bgstars_tsys2bg.cpp AT ALL — that file reads vendor data only through
# makeCampaignForDemolish(), never naming kRepo/extracted/a media extension —
# so `if not DATA_SIG.search(src): continue` classified it as a non-data file
# and it was invisible to BOTH checks (bgstars_cull_law_tsys2bg has NO guard
# and aborted the data-less suite). A file is data-reading if EITHER
# signature hits.
DATA_READING = re.compile(DATA_SIG.pattern + "|" + LOADER_SIG.pattern)


def misordered_guards():
    """TEST bodies that DO guard, but not before their first data-loading
    call. Complements unguarded_files(): that one asks 'is there a guard',
    this one asks 'is it early enough'."""
    out = []
    for f in sorted(glob.glob(os.path.join(TESTS, "*.cpp"))):
        src = open(f, encoding="utf-8", errors="replace").read()
        if not DATA_READING.search(src):
            continue
        for name, open_i, close_i in test_spans(src):
            body = src[open_i + 1:close_i]
            req = body.find("REQUIRE_DATA")
            if req < 0:
                continue  # unguarded_files() already reports it
            loader = LOADER_SIG.search(body[:req])
            if loader:
                line = src[: open_i + 1 + req].count("\n") + 1
                out.append((f, name, line, loader.group(0)))
    return out


def unguarded_files():
    """Data-reading files containing TEST bodies whose first line lacks
    REQUIRE_DATA (partial guards count — the skill's law is EVERY test in a
    data-reading file guards)."""
    out = []
    for f in sorted(glob.glob(os.path.join(TESTS, "*.cpp"))):
        src = open(f, encoding="utf-8", errors="replace").read()
        spans = list(test_spans(src))
        if not spans:
            continue  # probes/helpers without TEST bodies
        if not DATA_READING.search(src):   # tPUSH5: loader-only files count
            continue
        bad = 0
        for _n, open_i, _c in spans:
            head = src[open_i + 1:open_i + 400]
            first_nl = head.find("\n")
            if "REQUIRE_DATA" not in head[: first_nl if first_nl > 0 else 400]:
                bad += 1
        if bad:
            out.append((f, bad))
    return out


def apply_guards():
    touched = 0
    inserted = 0
    for f, _ in unguarded_files():
        src = open(f, encoding="utf-8", errors="replace").read()
        spans = sorted(test_spans(src), key=lambda t: -t[1])  # back-to-front
        new = src
        for _name, open_i, _close in spans:
            # skip if the body's first line already guards
            head = new[open_i + 1:open_i + 400]
            first_nl = head.find("\n")
            if "REQUIRE_DATA" in head[: first_nl if first_nl > 0 else 400]:
                continue
            new = new[: open_i + 1] + "\n    REQUIRE_DATA();" + new[open_i + 1:]
            inserted += 1
        if new != src:
            open(f, "w", encoding="utf-8").write(new)
            touched += 1
    print(f"apply: {touched} files touched, {inserted} guards inserted")
    return inserted


def main():
    mode = sys.argv[1] if len(sys.argv) > 1 else "census"
    if mode == "apply":
        apply_guards()
        mode = "census"  # re-verify after applying
    mis = misordered_guards()
    for f, name, line, sym in mis:
        print(f"MISORDERED GUARD  {os.path.relpath(f, ROOT)}::{name} "
              f"(line {line}): REQUIRE_DATA() runs AFTER {sym}")
    bad = unguarded_files()
    for f, n in bad:
        print(f"UNGUARDED {n:3d} tests  {os.path.relpath(f, ROOT)}")
    if mis or bad:
        print(f"GUARD CENSUS FAIL: {len(bad)} data-reading file(s) without "
              f"REQUIRE_DATA, {len(mis)} guard(s) placed after a data-loading "
              f"call (tPUSH5 class — the guard never runs)")
        return 1
    print("GUARD CENSUS OK: every data-reading test file guards with REQUIRE_DATA")
    return 0


if __name__ == "__main__":
    sys.exit(main())
