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
        if not DATA_SIG.search(src):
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
    bad = unguarded_files()
    for f, n in bad:
        print(f"UNGUARDED {n:3d} tests  {os.path.relpath(f, ROOT)}")
    if bad:
        print(f"GUARD CENSUS FAIL: {len(bad)} data-reading file(s) without REQUIRE_DATA")
        return 1
    print("GUARD CENSUS OK: every data-reading test file guards with REQUIRE_DATA")
    return 0


if __name__ == "__main__":
    sys.exit(main())
