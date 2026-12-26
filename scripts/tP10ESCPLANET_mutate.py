#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-ESCPLANET mutation harness.

Proves the planet-escape pins in rewrite/tests/test_planetescape_tp10.cpp KILL
the mutants they claim to pin. Each mutant is applied to rewrite/src/ui/ui.cpp,
run_tests is rebuilt and run, then the pristine source is restored (md5
verified).

  M1  restore the inert leg (the shipped defect this task fixes)
  M2  pop on EVERY planet Escape, ignoring the list/popup legs (the original
      tP10-PLANET-ESCAPE defect class -- precedence)
  M3  drop the depth guard (pop unconditionally, mirroring no 0x5702f guard)
  M4  over-pop: unwind the whole stack instead of one level (0x57020 pops one)
"""
import hashlib
import re
import subprocess
import sys

ROOT = "/home/hrethric/projects/ascendancy"
SRC = f"{ROOT}/rewrite/src/ui/ui.cpp"

POP_BLOCK = (
    "            if (stack.escape()) {\n"
    "                const int from = screen;\n"
    "                screen = stack.top();\n"
)
LIST_ARM = "} else if (screen == kScreenPlanet && projectOpen) {"


def m1(s):
    end = s.index("\n            }\n", s.index(POP_BLOCK)) + len("\n            }\n")
    return s[:s.index(POP_BLOCK)] + (
        '            std::printf("ui escape inert on planet screen\\n");\n'
        "            std::fflush(stdout);\n"
    ) + s[end:]


def m2(s):
    # pop fires before the list/popup legs get a chance
    return s.replace(
        LIST_ARM,
        "} else if (screen == kScreenPlanet) {\n"
        "            if (stack.escape()) { const int from = screen;\n"
        "                screen = stack.top(); }\n"
        "        } " + LIST_ARM[2:],
        1)


def m3(s):
    return s.replace("if (stack.escape()) {",
                     "if (true) { stack.escape();", 1)


def m4(s):
    return s.replace(POP_BLOCK, POP_BLOCK.replace(
        "screen = stack.top();", "while (stack.escape()) {}\n                screen = stack.top();"), 1)


def sh(cmd):
    return subprocess.run(cmd, shell=True, cwd=ROOT, capture_output=True, text=True)


def main():
    pristine = open(SRC).read()
    md5 = hashlib.md5(pristine.encode()).hexdigest()
    mutants = [("M1 inert leg restored", m1), ("M2 pop ignores list/popup", m2),
               ("M3 depth guard dropped", m3), ("M4 over-pop whole stack", m4)]
    ok = True
    for name, fn in mutants:
        mutated = fn(pristine)
        if mutated == pristine:
            print(f"{name}: MUTATION DID NOT APPLY")
            ok = False
            continue
        open(SRC, "w").write(mutated)
        b = sh(f"cmake --build rewrite/build -j$(nproc) --target run_tests")
        if b.returncode != 0:
            print(f"{name}: BUILD FAIL (counted as killed)")
        else:
            r = sh("cd rewrite/build && ./run_tests")
            fails = len(re.findall(r"\bFAILED\b", r.stdout))
            if fails:
                print(f"{name}: KILLED ({fails} failing tests)")
            else:
                print(f"{name}: SURVIVED")
                ok = False
        open(SRC, "w").write(pristine)
    now = hashlib.md5(open(SRC, "rb").read()).hexdigest()
    print("restore md5 OK" if now == md5 else f"RESTORE FAILED {now} != {md5}")
    if now == md5:
        sh("cmake --build rewrite/build -j$(nproc) --target run_tests >/dev/null 2>&1")
    print("VERDICT ALL KILLED" if ok else "VERDICT SURVIVORS")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
