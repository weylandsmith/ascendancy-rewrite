#!/usr/bin/env bash
# tFLEETROW-2-CLIP mutation battery (docs/re/_wip_tFLEETROW2.md F3).
# Each mutant breaks one half of the clip law; the pin file
# rewrite/tests/test_fleetrowclip_tfleetrow2clip.cpp must fail.
# md5-verified restore.
#
#  M1 fleetRowArtClip widened to the whole window (the pre-fix behaviour:
#     no effective clip) -> the PIXEL test must see class-3 ink at x<8
#     (composed origin x=-4 paints over the chrome column).
#  M2 clip height half-open (y1 = y0+105) -> the band no longer tiles at the
#     measured pitch (P1) and row-bottom ink is trimmed.
#  M3 clip x0 = 0 (frame edge instead of interior) -> P1 constant + P3 (a).
#  M4 draw site drops SDL_RenderSetClipRect (the exact tFLEETROW-2 defect)
#     -> source pin P4.
#  M5 draw site CLAMPS the origin instead of clipping (the fix F2 forbids)
#     -> source pin P4 origin check.
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
HDR="$ROOT/rewrite/src/ui/fleetlist.h"
UI="$ROOT/rewrite/src/ui/ui.cpp"
BUILD="$ROOT/rewrite/build"
LOG=/tmp/tfleetrow2clip_mut.log
md5() { md5sum "$HDR" "$UI" | cut -d' ' -f1 | tr '\n' ' '; }
BASE=$(md5)
restore() { cp /tmp/tfr2clip_hdr.bak "$HDR"; cp /tmp/tfr2clip_ui.bak "$UI"; }
trap restore EXIT
cp "$HDR" /tmp/tfr2clip_hdr.bak
cp "$UI"  /tmp/tfr2clip_ui.bak

run_case () {
  local name="$1"
  make -C "$BUILD" run_tests -j8 > /dev/null 2>&1 || { echo "$name: BUILD FAILED"; return 1; }
  "$BUILD/run_tests" > "$LOG" 2>&1
  local n
  n=$(grep -c "FAIL " "$LOG")
  if [ "$n" -gt 0 ]; then
    echo "$name: CAUGHT ($n failing check(s))"
    grep "FAIL " "$LOG" | head -3
    return 0
  fi
  echo "$name: SURVIVED"
  return 1
}

fails=0

# M1: widen the clip to the whole window (equivalent to no clip).
python3 - "$HDR" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
old="""    return Rect{kFleetArtClipX0, kFleetArtClipY0 + dy, kFleetArtClipX1,
                kFleetArtClipY1 + dy};"""
new="""    return Rect{0, 0, 639, 479};"""
assert old in s, "M1 anchor missing"
open(p,"w").write(s.replace(old,new,1))
PY
run_case "M1 clip widened to full window" || fails=$((fails+1)); restore

# M2: half-open height (105 instead of inclusive 106).
python3 - "$HDR" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
old="kFleetArtClipY1 + dy};"
new="kFleetArtClipY1 + dy - 1};"
assert old in s, "M2 anchor missing"
open(p,"w").write(s.replace(old,new,1))
PY
run_case "M2 half-open band height" || fails=$((fails+1)); restore

# M3: clip x0 at the frame edge instead of the interior.
python3 - "$HDR" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
old="inline constexpr int kFleetArtClipX0 = 8;"
new="inline constexpr int kFleetArtClipX0 = 0;"
assert old in s, "M3 anchor missing"
open(p,"w").write(s.replace(old,new,1))
PY
run_case "M3 clip x0 at frame edge" || fails=$((fails+1)); restore

# M4: draw site drops the clip set (the original defect).
python3 - "$UI" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
old="                    SDL_RenderSetClipRect(ren, &sdlClip);\n"
assert old in s, "M4 anchor missing"
open(p,"w").write(s.replace(old,"",1))
PY
run_case "M4 draw site drops the clip" || fails=$((fails+1)); restore

# M5: clamp the origin instead of clipping (forbidden fix shape).
python3 - "$UI" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
old="""                        blitShape(ren, smshipLib, rowRec,
                                  kFleetArtAnchorX + rowRecInfo.left,
                                  y + kFleetArtAnchorDy + rowRecInfo.top);"""
new="""                        blitShape(ren, smshipLib, rowRec,
                                  kFleetArtClipX0,
                                  y + kFleetArtAnchorDy + rowRecInfo.top);"""
assert old in s, "M5 anchor missing"
open(p,"w").write(s.replace(old,new,1))
PY
run_case "M5 clamped origin instead of clip" || fails=$((fails+1)); restore

AFTER=$(md5)
if [ "$BASE" != "$AFTER" ]; then echo "RESTORE FAILED md5 mismatch"; exit 2; fi
echo "restore md5 verified"
if [ "$fails" -gt 0 ]; then echo "MUTATION BATTERY: $fails SURVIVED"; exit 1; fi
echo "MUTATION BATTERY: 5/5 CAUGHT"
