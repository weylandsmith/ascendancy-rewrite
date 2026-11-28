#!/usr/bin/env bash
# tPF6-CPU mutation campaign (rules: snapshot+md5 preflight, restore
# COPY-BACK then md5-verify, anchors count==1, one mutant per run, NEVER
# git checkout mid-cycle).
set -u
cd "$(dirname "$0")/.."
VT=rewrite/src/ui/vendortext.cpp
UI=rewrite/src/ui/ui.cpp
D=/tmp/tpf6cpu_mut
mkdir -p $D
cp "$VT" "$D/vendortext.cpp.snap"; cp "$UI" "$D/ui.cpp.snap"
for f in vendortext ui; do
  a=$(md5sum $D/$f.cpp.snap | cut -d' ' -f1); b=$(md5sum rewrite/src/ui/$f.cpp | cut -d' ' -f1)
  [ "$a" = "$b" ] || { echo "PREFLIGHT FAIL $f"; exit 2; }
done
restore() {
  cp "$D/vendortext.cpp.snap" "$VT"; cp "$D/ui.cpp.snap" "$UI"
  for f in vendortext ui; do
    a=$(md5sum rewrite/src/ui/$f.cpp | cut -d' ' -f1); b=$(md5sum $D/$f.cpp.snap | cut -d' ' -f1)
    [ "$a" = "$b" ] || { echo "RESTORE VERIFY FAIL $f"; exit 2; }
  done
}
run_mutant() { # <name> <file> <old> <new>
  local name=$1 file=$2 old=$3 new=$4
  python3 - "$file" "$old" "$new" <<'EOF'
import sys
p, old, new = sys.argv[1], sys.argv[2], sys.argv[3]
s = open(p).read()
n = s.count(old)
assert n == 1, f"anchor count {n} != 1 in {p}"
open(p, "w").write(s.replace(old, new))
EOF
  if [ $? -ne 0 ]; then echo "$name ANCHOR FAIL"; restore; return 1; fi
  ( cd rewrite/build && cmake --build . --target run_tests -j8 > $D/build.log 2>&1 )
  if [ $? -ne 0 ]; then echo "$name BUILD FAIL (counts as caught: law text removed)"; restore; return 0; fi
  OUT=$( cd rewrite/build && ./run_tests 2>&1 | grep -c "FAIL " )
  if [ "$OUT" -ge 1 ]; then echo "$name CAUGHT (failing checks: $OUT)"; else echo "$name SURVIVED"; fi
  restore
}

# M1: drop the circular path's cache STORE (per-frame texture churn returns
# on the planet screen's blit family; destroy restored in its place).
run_mutant M1_no_store "$VT" \
'    blitCacheStore(ren, &lib, rec, 0, clipR, scale,
                   tex);  // tPF6-CPU: cache instead of destroy' \
'    SDL_DestroyTexture(tex);'

# M2: paint gate neutered (flood repaint-per-pass returns).
run_mutant M2_gate_neutered "$UI" \
'    if (!paintNow) continue;' \
'    if (false) continue;'

# M3: drain leg removed (one-event-per-pass returns).
run_mutant M3_no_drain "$UI" \
'      have = SDL_PollEvent(&ev) != 0;' \
'      have = false;'

# M4: the loop-exit release dropped (eject-recreated renderer with stale
# textures; the file-wide pin leg must catch it even though the runtime
# backstop exists — the pin guards the RULE, not just the outcome).
run_mutant M4_no_release_at_exit "$UI" \
'  releaseBlitCache();  // tPF6-CPU: cached shape textures before their' \
'  // releaseBlitCache dropped'

# M5: key skew — circular lookup keyed without scale while the store keeps
# scale (cache silently never hits on that path; per-frame cost returns).
run_mutant M5_key_skew "$VT" \
'blitCacheGet(ren, &lib, rec, 0, clipR, scale)' \
'blitCacheGet(ren, &lib, rec, 0, clipR, 0)'

echo MUT-DONE
