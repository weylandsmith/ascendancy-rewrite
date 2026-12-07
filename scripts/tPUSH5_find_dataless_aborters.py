#!/usr/bin/env python3
"""tPUSH5 — find EVERY data-less aborter in one pass.

run_tests takes a substring filter (t295), so each test can be run in its own
process. A test that aborts/segfaults kills the whole suite run, so a single
`./run_tests` on a data-less tree reports only the FIRST offender. Running one
process per test name turns "first crash" into a complete census.

Exit codes: 124 timeout, 134 SIGABRT, 139 SIGSEGV, 1 = ordinary CHECK failure.

Usage: tPUSH5_find_dataless_aborters.py <build-dir> <names-file>
"""
import concurrent.futures
import os
import subprocess
import sys

build = os.path.abspath(sys.argv[1])
names_file = sys.argv[2]
BIN = os.path.join(build, "run_tests")
assert os.path.exists(BIN), f"no run_tests at {BIN}"
# cwd MATTERS: several pins grep source files by relative path
# ("src/ui/ui.cpp", falling back to "../src/..." and "rewrite/src/...").
# gate.sh runs run_tests from the REPO ROOT, so this census must too —
# running from build/ produced a FALSE POSITIVE
# (scroll_clamp_wired_painter_tRS_SC "failed" only because it could not open
# its source file). Default to build/../, overridable as argv[3].
cwd = os.path.abspath(sys.argv[3]) if len(sys.argv) > 3 else os.path.dirname(build)
names = [n.strip() for n in open(names_file) if n.strip()]


def run(name):
    try:
        p = subprocess.run([BIN, name], capture_output=True,
                           text=True, timeout=180, cwd=cwd)
    except subprocess.TimeoutExpired:
        return name, 124, "timeout"
    if p.returncode == 0:
        return None
    out = (p.stdout or "") + (p.stderr or "")
    # A run that only SKIPped is a pass on a data-less tree.
    if p.returncode == 0 or "skipped (no vendor data)" in out:
        return None
    return name, p.returncode, out.strip().splitlines()[-1][:160] if out.strip() else ""


bad = []
with concurrent.futures.ThreadPoolExecutor(max_workers=8) as ex:
    for r in ex.map(run, names):
        if r:
            bad.append(r)

print(f"ran {len(names)} tests individually; {len(bad)} non-skip non-pass")
for name, rc, tail in sorted(bad):
    print(f"  rc={rc:4d}  {name}  | {tail}")
sys.exit(0 if not bad else 1)
