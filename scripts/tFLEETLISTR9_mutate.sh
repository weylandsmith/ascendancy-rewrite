#!/usr/bin/env bash
# tFLEETLIST-R9 mutation test: the fleet row-band top is 47 (0x331b0 +
# t253 pixel field), NOT the text-ink top 52. Each mutant must be KILLED by
# test_fleetbandtop_tfleetlistr9 (or the retargeted t407 geometry pin).
set -u
cd "$(dirname "$0")/.."
HDR=rewrite/src/ui/fleetlist.h
BAK=$(mktemp)
cp "$HDR" "$BAK"
trap 'cp "$BAK" "$HDR"' EXIT
pass=0; fail=0
mutate() { # $1 desc  $2 sed-expr
  cp "$BAK" "$HDR"
  sed -i "$2" "$HDR"
  if ! grep -q "$3" "$HDR"; then echo "MUTATION-SETUP-FAILED: $1"; fail=$((fail+1)); return; fi
  if ! make -C rewrite/build -j"$(nproc)" run_tests >/dev/null 2>&1; then
    echo "KILLED(build-break) $1"; pass=$((pass+1)); return; fi
  if ./rewrite/build/run_tests 2>&1 | grep -q "0 failed"; then
    echo "SURVIVED $1"; fail=$((fail+1))
  else
    echo "KILLED $1"; pass=$((pass+1))
  fi
}
# M1: band top back to the text-ink top 52 (the bug this iteration fixes).
mutate "band top 47->52" "s/kFleetRowBandTop = 47/kFleetRowBandTop = 52/" "kFleetRowBandTop = 52"
# M2: band top 46 (the window rect top without the vendor's inc at 0x331ad).
mutate "band top 47->46" "s/kFleetRowBandTop = 47/kFleetRowBandTop = 46/" "kFleetRowBandTop = 46"
# M3: text-ink top drift (paint origin must stay 52).
mutate "text top 52->47" "s/kFleetRowsTop = 52;/kFleetRowsTop = 47;/" "kFleetRowsTop = 47;"
cp "$BAK" "$HDR"
make -C rewrite/build -j"$(nproc)" run_tests >/dev/null 2>&1
./rewrite/build/run_tests 2>&1 | tail -1
echo "mutants killed: $pass / $((pass+fail))"
