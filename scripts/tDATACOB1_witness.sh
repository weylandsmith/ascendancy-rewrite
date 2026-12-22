#!/usr/bin/env bash
# tDATA-COB-OPTIONAL witness (docs/re/_wip_tDATACOB1.md F3): the .cob archives
# are OPTIONAL at launch. Builds a scratch data dir holding ONLY the extracted
# trees (no ascend00/01/02.cob anywhere, no game/ dir), launches the REAL
# binary with ZERO args under Xvfb, and requires:
#   (a) the D47 launch line picks that dir and reports archives "none";
#   (b) the named skip warning for all three containers (visible, not silent);
#   (c) the title screen is reached — no "data load FAILED", exit 0;
#   (d) the SAME dir with one container present reports that container and the
#       .bin cross-check runs (ascend02.cob holds all 7 .bin tables).
# Control leg (e): a dir with a container but NO extracted/ascend00 is still
# refused, and the refusal names extracted/ascend00 (not the archive).
set -u
ROOT=/home/hrethric/projects/ascendancy
BIN="$ROOT/rewrite/build/ascendancy"
X=:89
L=/tmp/tdatacob1
fail() { echo "FAIL: $1"; [ -n "${2:-}" ] && tail -30 "$2"; exit 1; }

rm -rf "$L" && mkdir -p "$L/launch/data/extracted"
# The extracted trees are the ONLY content: copy them, never the containers.
for a in ascend00 ascend01 ascend02; do
  cp -a "$ROOT/extracted/$a" "$L/launch/data/extracted/$a" || fail "copy $a"
done
[ -e "$L/launch/data/ascend00.cob" ] && fail "scratch dir unexpectedly holds a container"
[ -e "$L/launch/data/game" ] && fail "scratch dir unexpectedly holds game/"

# ---- (a)-(c) extracted-only launch, zero args, title screen ---------------
rm -f /tmp/.X89-lock /tmp/.X11-unix/X89
Xvfb $X -screen 0 640x480x24 >/dev/null 2>&1 &
XV=$!
sleep 1
LOG=/tmp/tdatacob1_nocob.log
cd "$L/launch"
DISPLAY=$X SDL_AUDIODRIVER=dummy timeout 60 "$BIN" >"$LOG" 2>&1 &
APP=$!
sleep 10
kill -TERM $APP 2>/dev/null; wait $APP 2>/dev/null
grep -q "launch: data $L/launch/data" "$LOG" || fail "extracted-only dir was not accepted as the data root" "$LOG"
grep -q "archives none" "$LOG" || fail "launch line does not report the missing containers" "$LOG"
grep -q "archives: SKIPPED 3 of 3" "$LOG" || fail "no named skip warning for the 3 containers" "$LOG"
for a in ascend00 ascend01 ascend02; do
  grep -q "skipped $a.cob: not found under $L/launch/data" "$LOG" || fail "skip warning does not name $a.cob" "$LOG"
done
grep -q "data load FAILED" "$LOG" && fail "the missing containers still abort the boot" "$LOG"
grep -q "ui title" "$LOG" || fail "title screen never reached with extracted-only data" "$LOG"
grep -q "ui window 640x480" "$LOG" || fail "no window on the extracted-only path" "$LOG"
echo "LEG a-d OK: extracted-only data dir boots to the title, skip warning names all 3 containers"

# ---- (d) the same dir WITH the cross-check container present --------------
# ascend02.cob alone: it holds all 7 .bin tables (scripts/cob.py list,
# 2026-12-21), so this leg proves the cross-check still RUNS when a container
# is there — the queue row's "keep the archive .bin parse when present".
cp -a "$ROOT/game/ascend02.cob" "$L/launch/data/ascend02.cob" || fail "copy ascend02.cob"
LOG2=/tmp/tdatacob1_onecob.log
cd "$L/launch"
DISPLAY=$X SDL_AUDIODRIVER=dummy timeout 60 "$BIN" >"$LOG2" 2>&1 &
APP=$!
sleep 10
kill -TERM $APP 2>/dev/null; wait $APP 2>/dev/null
grep -q "archives $L/launch/data " "$LOG2" || fail "launch line does not name the container dir" "$LOG2"
grep -q "archives: SKIPPED 2 of 3" "$LOG2" || fail "2-of-3 skip warning missing" "$LOG2"
grep -q "archives: 1 " "$LOG2" || fail "the present container was not loaded (expect exactly 1 archive)" "$LOG2"
grep -q "(.bin tables parsed: 7)" "$LOG2" || fail "the .bin cross-check did not run on the one present container" "$LOG2"
grep -q "data load FAILED" "$LOG2" && fail "a partial container set aborts the boot" "$LOG2"
echo "LEG d OK: ascend02.cob alone -> loaded, .bin cross-check 7/7, the other two named as skipped"

# ---- (e) control: a container with no extracted/ tree is STILL refused ----
# (--data override, because on this dev tree the compiled-in repo root is
# always a usable candidate and would otherwise win the search.)
LOG3=/tmp/tdatacob1_norefuse.log
rm -rf "$L/nodata" && mkdir -p "$L/nodata"
cp -a "$ROOT/game/ascend00.cob" "$L/nodata/ascend00.cob"
cd "$L/nodata_launch" 2>/dev/null || { mkdir -p "$L/nodata_launch"; cd "$L/nodata_launch"; }
timeout 30 "$BIN" --data "$L/nodata" >"$LOG3" 2>&1
rc=$?
[ "$rc" -ne 0 ] || fail "a container-only data dir was accepted (must be refused)" "$LOG3"
grep -q "no game data found" "$LOG3" || fail "container-only dir did not produce the no-data refusal" "$LOG3"
grep -q "Expected a directory holding extracted/ascend00" "$LOG3" || fail "refusal does not name extracted/ascend00" "$LOG3"
grep -q "and the ascend00.cob archives" "$LOG3" && fail "refusal still blames the archives (old text)" "$LOG3"
echo "LEG e OK: container-only dir refused, and the message names extracted/ascend00 only"

kill $XV 2>/dev/null
rm -rf "$L"
echo "WITNESS OK: the .cob archives are optional (extracted-only boots to title); the cross-check still runs when a container is present; a dir with no extracted/ tree is still refused by name"
