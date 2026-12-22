#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
#
# tSETUP-SCRIPT witness (docs/re/_wip_tSETUPSCRIPT.md): proves scripts/setup_data.sh
# produces a data tree the REAL binary boots from with ZERO switches, and that
# it never touches the user's source folder. Legs:
#   A  scratch source (vendor .cob copies + a decoy file), checksummed before
#   B  setup_data.sh SRC TARGET -> exit 0, SETUP_DATA_OK, counts 54/328/89
#   C  the source folder is byte-unchanged afterwards (manifest compare)
#   D  the produced tree holds extracted/ ONLY (no .cob copied, no game/)
#   E  a ZERO-ARG launch of the real binary from TARGET reaches the title
#      screen and the launch line names TARGET/data (the D47 launch-dir rule)
#   F  re-run is idempotent: same exit, same counts, byte-identical tree
#   G  refusals: source without archives / nested source+target / non-interactive
#      with no source named (must fail fast, never hang on a prompt)
#   H  archives found under a game/ subdir of the source (DOS install tree)
# The extracted-only destination layout itself is already proven sufficient by
# scripts/tDATACOB1_witness.sh; this witness's NEW proof is the SCRIPT making it.
set -u
ROOT=/home/hrethric/projects/ascendancy
SETUP="$ROOT/scripts/setup_data.sh"
BIN="$ROOT/rewrite/build/ascendancy"
L=/tmp/tsetupscript
X=:89
fail() { echo "FAIL: $1"; [ -n "${2:-}" ] && tail -30 "$2"; exit 1; }
[ -x "$SETUP" ] || fail "scripts/setup_data.sh missing or not executable"
[ -x "$BIN" ] || fail "rewrite/build/ascendancy not built (cmake --build rewrite/build)"

rm -rf "$L" && mkdir -p "$L/src" || fail "scratch setup"
# ---- A: scratch source, checksummed ---------------------------------------
cp "$ROOT/game/ascend00.cob" "$ROOT/game/ascend01.cob" "$ROOT/game/ascend02.cob" "$L/src/" || fail "copy vendor archives"
echo "user's own file, must survive untouched" > "$L/src/README-user.txt"
( cd "$L/src" && find . -type f -exec md5sum {} + | sort ) > "$L/src.before.md5" \
  || fail "source manifest before"

# ---- B: the import ---------------------------------------------------------
"$SETUP" "$L/src" -d "$L/launch" > "$L/run1.log" 2>&1 \
  || fail "setup_data.sh exited non-zero" "$L/run1.log"
grep -q "SETUP_DATA_OK target=$L/launch" "$L/run1.log" || fail "no SETUP_DATA_OK line" "$L/run1.log"
grep -q "source=$L/src" "$L/run1.log" || fail "the report does not name the source dir" "$L/run1.log"
for pair in ascend00:54 ascend01:328 ascend02:89; do
  a=${pair%%:*}; want=${pair##*:}
  n=$(find "$L/launch/data/extracted/$a" -type f | wc -l)
  [ "$n" = "$want" ] || fail "produced tree $a has $n files, expected $want"
done
echo "LEG B OK: import produced $L/launch/data/extracted with counts 54/328/89"

# ---- C: source untouched ---------------------------------------------------
( cd "$L/src" && find . -type f -exec md5sum {} + | sort ) > "$L/src.after.md5" \
  || fail "source manifest after"
diff -u "$L/src.before.md5" "$L/src.after.md5" > "$L/src.diff" \
  || fail "the script modified the user's source folder" "$L/src.diff"
echo "LEG C OK: source folder byte-unchanged ($(wc -l < "$L/src.before.md5") files incl. the decoy)"

# ---- D: extracted-only destination ----------------------------------------
find "$L/launch" -name '*.cob' | grep -q . && fail "a .cob was copied into the produced tree"
[ -e "$L/launch/data/game" ] && fail "produced tree holds a game/ subtree"
[ -d "$L/launch/data/extracted/ascend02/data" ] || fail "ascend02/data subtree missing (nested members must extract too)"
[ -f "$L/launch/data/extracted/ascend02/data/intro65a.flc" ] || fail "ascend02 last entry intro65a.flc missing (the N-vs-N+1 regression file)"
( cd "$L/launch" && find data -type f -exec md5sum {} + | sort ) > "$L/tree1.md5" || fail "tree manifest"
echo "LEG D OK: produced tree is extracted-only (no containers), nested members present"

# ---- E: zero-arg launch from the produced dir reaches the title ------------
rm -f /tmp/.X89-lock /tmp/.X11-unix/X89
Xvfb $X -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
cd "$L/launch"
DISPLAY=$X SDL_AUDIODRIVER=dummy timeout 60 "$BIN" > "$L/boot.log" 2>&1 &
APP=$!
sleep 10
kill -TERM $APP 2>/dev/null; wait $APP 2>/dev/null
grep -q "launch: data $L/launch/data" "$L/boot.log" || fail "the zero-arg launch did not pick the produced dir" "$L/boot.log"
grep -q "archives none" "$L/boot.log" || fail "launch line does not report archives none" "$L/boot.log"
grep -q "data load FAILED" "$L/boot.log" && fail "the produced tree failed the data load" "$L/boot.log"
grep -q "ui title" "$L/boot.log" || fail "title screen never reached from the produced dir" "$L/boot.log"
grep -q "ui window 640x480" "$L/boot.log" || fail "no window on the produced-dir launch" "$L/boot.log"
echo "LEG E OK: zero-arg launch from the produced dir -> launch line names it, title screen reached"

# ---- F: idempotent re-run --------------------------------------------------
"$SETUP" "$L/src" -d "$L/launch" > "$L/run2.log" 2>&1 \
  || fail "re-run exited non-zero (must refresh in place)" "$L/run2.log"
grep -q "SETUP_DATA_OK" "$L/run2.log" || fail "re-run printed no SETUP_DATA_OK" "$L/run2.log"
( cd "$L/launch" && find data -type f -exec md5sum {} + | sort ) > "$L/tree2.md5" || fail "tree manifest 2"
diff -q "$L/tree1.md5" "$L/tree2.md5" > /dev/null || fail "re-run changed the produced tree" "$L/tree2.md5"
ls -a "$L/launch/data" | grep -q 'tmp\|old' && fail "re-run left staging/backup junk in $L/launch/data"
echo "LEG F OK: re-run idempotent (byte-identical tree, no staging leftovers)"

# ---- G: refusals -----------------------------------------------------------
mkdir -p "$L/nocobs"
"$SETUP" "$L/nocobs" -d "$L/refuse1" > "$L/refuse1.log" 2>&1 && fail "a source with no archives was accepted" "$L/refuse1.log"
grep -q "ascend00.cob not found" "$L/refuse1.log" || fail "the no-archive refusal does not name ascend00.cob" "$L/refuse1.log"
[ -e "$L/refuse1/data" ] && fail "a refused run still wrote a data dir"
# nested source/target: the guard that protects the user's originals
"$SETUP" "$L/src" -d "$L/src" > "$L/refuse2.log" 2>&1 && fail "target == source was accepted" "$L/refuse2.log"
grep -qi "refusing" "$L/refuse2.log" || fail "nested target/source refusal is not explicit" "$L/refuse2.log"
"$SETUP" "$L/src" -d "$L/src/launchdata" > "$L/refuse3.log" 2>&1 && fail "target inside source was accepted" "$L/refuse3.log"
grep -qi "refusing" "$L/refuse3.log" || fail "target-inside-source refusal is not explicit" "$L/refuse3.log"
# non-interactive with no source and no env: fail fast, no hang on the prompt
ASCENDANCY_DATA= timeout 10 "$SETUP" < /dev/null > "$L/refuse4.log" 2>&1 && fail "no-source non-interactive run was accepted" "$L/refuse4.log"
grep -qi "no source folder" "$L/refuse4.log" || fail "the no-source refusal does not say what to do" "$L/refuse4.log"
echo "LEG G OK: refuses no-archive source, nested source/target, and fails fast non-interactively"

# ---- H: DOS install tree shape (archives under a game/ subdir) -------------
mkdir -p "$L/dos/game" && mv "$L/src/ascend00.cob" "$L/src/ascend01.cob" "$L/src/ascend02.cob" "$L/dos/game/" || fail "reshape scratch source"
( cd "$L/dos" && find . -type f -exec md5sum {} + | sort ) > "$L/dos.before.md5"
"$SETUP" "$L/dos" -d "$L/launch2" > "$L/run3.log" 2>&1 \
  || fail "setup_data.sh rejected a game/ subdir source" "$L/run3.log"
grep -q "source=$L/dos/game" "$L/run3.log" || fail "the report does not name the subdir the archives came from" "$L/run3.log"
n=$(find "$L/launch2/data/extracted/ascend01" -type f | wc -l); [ "$n" = 328 ] || fail "game/ subdir import produced $n ascend01 files, expected 328"
( cd "$L/dos" && find . -type f -exec md5sum {} + | sort ) > "$L/dos.after.md5"
diff -q "$L/dos.before.md5" "$L/dos.after.md5" > /dev/null || fail "the subdir run modified the source"
echo "LEG H OK: a DOS install tree (archives under game/) is found, extracted, and left untouched"

echo "TSETUPSCRIPT WITNESS PASS"
