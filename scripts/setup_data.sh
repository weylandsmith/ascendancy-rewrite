#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
#
# setup_data.sh — one-command importer for the original game data (tSETUP-SCRIPT).
#
# Asks for the folder that holds your copy of MS-DOS Ascendancy, unpacks the
# three .cob resource archives from it into the launch layout the game reads,
# verifies the file counts, and prints the bare launch command. The archives
# themselves are NOT copied: everything playable reads the extracted trees
# (tDATA-COB-OPTIONAL, docs/re/_wip_tDATACOB1.md F1 — the containers are read
# once at boot for the .bin cross-check and by nothing else afterwards), and
# vendor data never enters this repository.
#
# Usage:
#   scripts/setup_data.sh [SOURCE_DIR] [-d TARGET_DIR] [--print-target] [-q]
#
#   SOURCE_DIR   folder holding ascend00.cob ascend01.cob ascend02.cob, either
#                directly or under a game/ subdir (a DOS install tree works as
#               -is). Omit to be asked; omit non-interactively and $ASCENDANCY_DATA
#                is used if set. Read-ONLY — this script never writes into it.
#   -d TARGET    the launch folder to produce (default: the current directory).
#                Data lands in TARGET/data/extracted/ascend00/ (etc), the D47
#                launch layout: a zero-switch launch from TARGET finds it.
#   --print-target  only print the target dir (for scripts); no extraction.
#   -q           quiet: progress lines only, no banner or launch blurb.
#
# Extraction is scripts/cob.py (the same importer README §Supply your own data
# documents and gate stage 3b asserts); this script adds source discovery, the
# count check, and the never-touch-the-source guard. Idempotent: a re-run
# refreshes TARGET/data/extracted/ from the archives in place.
set -u

ROOT=$(cd "$(dirname "$0")/.." && pwd)
COB="$ROOT/scripts/cob.py"
PY=$(command -v python3 || command -v /usr/bin/python3 || true)
TARGET="$PWD"
SOURCE=""
PRINT_TARGET=0
QUIET=0
SOURCE_SUBDIRS=("game" ".")   # DOS install tree, or the archives sitting loose

say() { [ "$QUIET" = 1 ] || printf '%s\n' "$*"; }
die() { printf 'setup_data: %s\n' "$*" >&2; exit 1; }

[ -n "$PY" ] || die "no python3 found (scripts/cob.py needs it)"
[ -f "$COB" ] || die "missing $COB — run this script from inside the repo"

# ---- arguments -------------------------------------------------------------
POSITIONAL=()
while [ $# -gt 0 ]; do
  case "$1" in
    -d|--target) [ $# -ge 2 ] || die "$1 needs a directory"; TARGET=$2; shift 2;;
    --print-target) PRINT_TARGET=1; shift;;
    -q|--quiet) QUIET=1; shift;;
    -h|--help) sed -n '2,30p' "$0" | sed 's/^# \{0,1\}//'; exit 0;;
    -*) die "unknown option $1 (see --help)";;
    *) POSITIONAL+=("$1"); shift;;
  esac
done
[ ${#POSITIONAL[@]} -le 1 ] || die "more than one source dir given (${POSITIONAL[*]})"
[ ${#POSITIONAL[@]} -eq 1 ] && SOURCE=${POSITIONAL[0]}

abspath() { # resolve a dir to an absolute path without requiring it to exist's parents
  local d=$1
  [ -d "$d" ] || return 1
  (cd "$d" && pwd)
}

# ---- target ---------------------------------------------------------------
case "$TARGET" in /*) ;; *) TARGET="$PWD/$TARGET";; esac
if [ "$PRINT_TARGET" = 1 ]; then printf '%s\n' "$TARGET"; exit 0; fi
if [ ! -d "$TARGET" ]; then
  mkdir -p "$TARGET" || die "cannot create target dir $TARGET"
fi
TARGET=$(abspath "$TARGET") || die "target $TARGET is not a directory"

# ---- source ---------------------------------------------------------------
if [ -z "$SOURCE" ] && [ -n "${ASCENDANCY_DATA:-}" ]; then SOURCE=$ASCENDANCY_DATA; fi
if [ -z "$SOURCE" ]; then
  if [ ! -t 0 ]; then
    die "no source folder: pass it as an argument, set ASCENDANCY_DATA, or run interactively (searched: $PWD, \$ASCENDANCY_DATA)"
  fi
  printf 'Where is your Ascendancy data? (the folder holding ascend00.cob, ascend01.cob, ascend02.cob)\n'
  printf '  [%s] > ' "$PWD"
  read -r SOURCE || die "no input"
  # Tolerate a shell-quoted path (drag-and-drop into a terminal quotes it).
  case "$SOURCE" in \"*\") SOURCE=${SOURCE#\"}; SOURCE=${SOURCE%\"};; \'*\") SOURCE=${SOURCE#\'}; SOURCE=${SOURCE%\'};; esac
  [ -n "$SOURCE" ] || SOURCE=$PWD
fi
SOURCE=$(abspath "$SOURCE") || die "source folder '$SOURCE' does not exist (it must hold ascend00.cob, ascend01.cob, ascend02.cob — optionally under a game/ subdir)"

# ---- never write into the source ------------------------------------------
# The target holds derived data, the source holds the user's only copy. Overlapping
# the two would let a refresh delete or clobber original files, so any overlap
# (target == source, or one inside the other) is a hard refusal.
case "$SOURCE/" in
  "$TARGET/"*) die "target $TARGET contains the source $SOURCE — refusing to write next to or over the original files";;
esac
case "$TARGET/" in
  "$SOURCE/"*) die "target $TARGET is inside the source $SOURCE — refusing to write into the original folder";;
esac

# ---- locate the three archives --------------------------------------------
SRC_DIR=""
for a in ascend00 ascend01 ascend02; do
  found=""
  for sub in "${SOURCE_SUBDIRS[@]}"; do
    [ -f "$SOURCE/$sub/$a.cob" ] && { found="$SOURCE/$sub"; break; }
  done
  [ -n "$found" ] || die "ascend$a.cob not found in $SOURCE (looked in $SOURCE and $SOURCE/game) — point the script at the folder holding the three .cob archives"
  if [ -z "$SRC_DIR" ]; then SRC_DIR=$(cd "$found" && pwd)
  else [ "$(cd "$found" && pwd)" = "$SRC_DIR" ] || die "the three archives must sit in one folder ($a.cob is in $found, ascend00.cob is in $SRC_DIR)"; fi
done
ARCHIVES=("$SRC_DIR/ascend00.cob" "$SRC_DIR/ascend01.cob" "$SRC_DIR/ascend02.cob")

# ---- extract into a staging dir, then move into place ---------------------
# Staging means a re-run cannot leave a half-written extracted/ tree behind if
# an archive is truncated or the disk fills: the old tree stays until the new
# one is complete and verified.
OUT="$TARGET/data/extracted"
STAGE="$TARGET/data/.extracted.tmp.$$"
trap 'rm -rf "$STAGE"' EXIT
rm -rf "$STAGE" && mkdir -p "$STAGE" || die "cannot create staging dir $STAGE"

say "source : $SRC_DIR"
say "target : $TARGET/data"
i=0
for a in ascend00 ascend01 ascend02; do
  mkdir -p "$STAGE/$a" || die "cannot create $STAGE/$a"
  # cob.py prints "extracted N files to DIR"; -q keeps it out of the user's way.
  out=$("$PY" "$COB" extract "${ARCHIVES[$i]}" "$STAGE/$a" 2>&1) \
    || die "unpacking ${ARCHIVES[$i]} failed: $out"
  say "  $a.cob -> $out"
  i=$((i+1))
done

# ---- verify counts (README §Supply your own data: 54 / 328 / 89) ----------
verify() { # $1 = tree root, $2 = label
  local bad=0 a n want
  for pair in ascend00:54 ascend01:328 ascend02:89; do
    a=${pair%%:*}; want=${pair##*:}
    n=$(find "$1/$a" -type f 2>/dev/null | wc -l | tr -d ' ')
    if [ "$n" != "$want" ]; then
      printf 'setup_data: %s: %s has %s files, expected %s\n' "$2" "$a" "$n" "$want" >&2
      bad=1
    fi
  done
  return $bad
}
verify "$STAGE" "unpacked tree" || die "the unpacked counts do not match the archive manifest (54/328/89 files, README §Supply your own data) — the source archives may be from a different release; nothing was written to $TARGET"

# Publish: swap the new tree in. A previous tree is replaced, so a re-run
# refreshes rather than merges (a stale file from an older extraction must not
# survive next to a fresh one).
mkdir -p "$TARGET/data" || die "cannot create $TARGET/data"
if [ -d "$OUT" ]; then
  OLD="$TARGET/data/.extracted.old.$$"
  mv "$OUT" "$OLD" && rm -rf "$OUT" && mv "$STAGE" "$OUT" && rm -rf "$OLD" \
    || die "failed to swap the new tree into $OUT (the previous tree is at $OLD)"
else
  mv "$STAGE" "$OUT" || die "failed to move the unpacked tree into $OUT"
fi
verify "$OUT" "installed tree" || die "internal error: the installed tree fails the count check"
trap - EXIT

# ---- report ---------------------------------------------------------------
BIN="$ROOT/rewrite/build/ascendancy"
say ""
say "installed: $OUT/ascend00 (54 files), ascend01 (328), ascend02 (89)"
say "the .cob archives were NOT copied — the game reads only the extracted"
say "trees, so your originals stay where they are."
if [ "$QUIET" = 0 ]; then
  if [ -x "$BIN" ]; then
    say ""
    say "play it:"
    say "    cd $TARGET && $BIN"
    say "  (or copy the ascendancy binary into $TARGET and run ./ascendancy —"
    say "   a zero-switch launch also looks for data/ next to the executable)"
  else
    say ""
    say "play it once the game is built (cmake -S rewrite -B rewrite/build && cmake --build rewrite/build):"
    say "    cd $TARGET && $ROOT/rewrite/build/ascendancy"
  fi
fi
printf 'SETUP_DATA_OK target=%s source=%s counts=54/328/89\n' "$TARGET" "$SRC_DIR"
