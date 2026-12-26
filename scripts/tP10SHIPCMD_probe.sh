#!/usr/bin/env bash
# tP10-SHIPCMD F1 probe build+run. The tests/probe_*.cpp files are ad-hoc
# instruments (NOT CMake targets — precedent: probe_tsysscr21b.cpp is only
# ever referenced from docs), so this compiles one against the built static
# libs with run_tests' exact flags (rewrite/build/CMakeFiles/run_tests.dir/
# flags.make) and runs it against a save.
#   usage: scripts/tP10SHIPCMD_probe.sh [save] [dataRoot]
set -eu
cd /home/hrethric/projects/ascendancy/rewrite
SAVE=${1:-/tmp/tp10sc/saves/03.sav}
DATA=${2:-/home/hrethric/projects/ascendancy}
g++ -O1 -std=c++17 -w \
  -DASCENDANCY_SOURCE_DIR="\"$DATA\"" \
  -I/usr/include/SDL2 -I/usr/include/opus -Isrc \
  tests/probe_tp10shipcmd.cpp \
  build/libascend_ui.a build/libascend_core.a \
  -lSDL2 -lSDL2_mixer -lGL -lpthread -lz \
  -o /tmp/probe_tp10shipcmd 2>&1 | head -30
/tmp/probe_tp10shipcmd "$SAVE" "$DATA" "${@:3}"
