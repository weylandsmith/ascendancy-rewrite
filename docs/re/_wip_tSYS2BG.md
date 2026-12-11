# tSYS2-BG — D43 item 6: DECORATIVE BACKGROUND ART (rotates with yaw, ignores zoom)

## Assignment
User D43-6: "There should be some decorative background art rendered behind
the system - galaxies, stars, nebulae. This background art should rotate
behind the system when the system is rotated, but is not affected by zooming."
Port currently draws NO background in the state-16 system view.

## F1 (MEASURED, work/r331_disasm.txt) — THE STATE-16 FRAME PAINTER AND ITS
## LAYER ORDER. fn 0x1d85d (eax=win) IS THE state-16 BatModeWnd frame painter
(eax=ebp=win; 0x1d865 test edx -> memcpy win+4 -> 0xa0e0 surface rect).
ORDER OF LAYERS (exact call order, work/r331_disasm.txt 10156..10214):
  1. 0x1d883 call 0x5e940(win+4, BYTE [win+0x4f2e])      = clear/fill layer
  2. 0x1d893 call 0x1a4f8(list win+0x2d3e, win)          = display list A
  3. 0x1d89a call 0x1e698(win)                           = ***THE BACKGROUND
     STAR-FIELD PASS*** (see F2) — drawn BEFORE the two object lists
  4. 0x1d8a7 call 0x1a4f8(list win+0x253a, win)          = display list B
  5. 0x1d8b5 call 0x1a924(win+0x3542, win) iff [win+0x5046]!=0   (toggle layer)
  6. 0x1d8ec call 0x1a954(win+0x3542, win, WORD[win+0xbc]) only when
     [win+0xaf]==0 AND BYTE[win+0xb7] in {2,3}
  7. 0x1d91b call 0x1a9cc(win+0x3542, win) iff [win+0x5046]!=0
  8. 0x1d92f call 0x1a4f8(list win+0x1d36, win, ebx=3, ecx=0) = THE OBJECT
     LIST (the tSYS2-LANES dropline/sun/planet/ship list, F9/F10 law)
  9. 0x1d93f call 0x53dd8(win+4, ebx, ds:0x7458e)
=> BACKGROUND ART IS LAYER 3: behind lists B and the object list, in front of
   list A. THE PORT MUST DRAW IT AFTER ITS CLEAR/FRAME AND BEFORE LANES.
THE GRID IS A DIFFERENT PASS AND IS SUPPRESSED WHILE ROTATING (0x1d8f1):
  `cmp DWORD [ebp+0x503a],0 / je skip / test BYTE [ebp+0x4f2f],0x1 / jne skip /
   call 0x1df1c` — 0x1df1c draws the ground GRID (chords of a circle radius
  wnd+0x4f2a/2 at y=plane, cell size from fild/wrappers, major line every 5
  cells colour 97, minor lines colour 104 ONLY while wnd+0x4f2a < 960.0
  (ds:0x83202=960.0), via the same line renderer 0x5bf71; grid lines are
  x = i*cell chords z = +-sqrt((R/2)^2 - i^2) on the y=plane plane,
  R = wnd+0x4f2a computed by fn 0x1cda0 from wnd+0x4f26=0x23=35 and
  wnd+0x4f16). [win+0x503a] = the TOGGRID toggle (init 0xffffffff @0x1ad76,
  toggled 0x1b62c). NOT the D43-6 subject, but the "grid hidden while the
  rotate button is held" law is measured here for the first time.

## F2 (MEASURED 2026-12-06, work/r331_disasm.txt fn 0x1e698) — THE BACKGROUND
## IS A PER-STAR SPRITE PASS: EVERY GALAXY STAR DRAWN AS A SIZE-CLASS SPRITE
## THROUGH THE CAMERA ROTATION, AND THE PASS NEVER READS THE ZOOM SCALAR.
fn 0x1e698 (eax = BatModeWnd; frame-painter call site 0x1d89a) 0x1e698..0x1e9d9:
- LOOP COUNT: `mov eax,ds:0x16143; sar eax,16; cmp ebp,eax; jge exit` (0x1e7e8)
  = T, THE GALAXY STAR COUNT (score.md S: T = u32[0x16143]>>16 = 50 census).
- ITEM SOURCE: esi = 0x13bc5 + 8 + idx*0x60 (0x1e6fc `mov esi,0x13bc5` +
  prologue `add esi,0x8` + loop tail `add esi,0x60`), i.e. THE STAR RECORD
  TRIPLE AT STAR-BLOCK +8/+0xc/+0x10 (the same stride-0x60 star block
  aicode.md/combat.md use: 0x13bc5+96*idx; lane records point p+8 = the
  star's xyz). Reads [esi], [esi+4], [esi+8] as THREE FLOATS = star world xyz.
- CURRENT-SYSTEM ORIGIN: `mov eax,ds:0x43504` then subtracts [eax+8],
  [eax+0xc], [eax+0x10] (0x1e842..0x1e86e) — the current star's own triple
  (0x43504 = the current-system record, the same base the lane producer
  0x1d60c uses). SO THE FIELD IS RELATIVE TO THE CURRENT STAR.
- TRANSFORM: 0x53018 (cull test, nonzero -> next star), 0x530b4 (camera-rel,
  out ptr = win+4), depth gate `fldz; fcomp z; jae next` = DRAW ONLY IF
  camera-space z > 0, then 0x53374 pinhole with args
  (out, out2, sar16[win+0x4f20], sar16[win+0x4f22], [win+0x4e6e]) — THE SAME
  projection the object pass uses (0x1c544/0x1c55f) with the SAME camera
  orientation pair 0x4f20/0x4f22 (the yaw/elevation camera matrix the rotate
  pump updates via 0x1ca00 -> 0x206a0) and the SAME scale operand 0x4e6e.
- ***ZOOM INDEPENDENCE IS MEASURED, NOT INFERRED: grepping the whole body
  0x1e698..0x1e9d9 for the zoom scalar wnd+0x4f16 gives ZERO hits (objects
  scale with zoom because the PLANE constant wnd+0x4f16*0.125 + wnd+0x1d22
  enters their item updater at 0x1c780; the background pass never touches the
  plane). THE USER'S D43-6 DATUM "rotates with the system, unaffected by
  zoom" IS THE CODED LAW: rotation enters via 0x4f20/0x4f22, zoom does not
  enter at all.***
- SIZE CLASS (0x1e959..0x1e9c8): d = sqrt(dx^2+dy^2+dz^2) of the star's
  camera-space triple; v = round(d - 440.0) (ds:0x8321d = -440.0);
    v >  0     (d > 660 is the ELSE at 0x1e9c6 -> class 0; v>0 -> 1)  class 1
    v <= -220  (d <= 220)                                             class 2
    otherwise  (220 < d <= 440)                                       class 3
    d > 660 (fall-through 0x1e9c6)                                    class 0
  Sprite index = 4*WORD[0x13bc5 + idx*0x60] + class (0x1e97b `mov bx,WORD
  [ebx+0x13bc5]`, 0x1e786 `shl edx,2; add edx,eax`) — A FOUR-VARIANT SIZE
  LADDER PER STAR, NEAREST = CLASS 2, FARTHEST = CLASS 0.
- DRAW (0x1e79e..0x1e7ab): call 0x5caac(surface-rect win+0, [win+0xab] = the
  window's SHAPE/FRAME TABLE, index = 4*starWord+class, y = sar16 screen y,
  x = sar16 screen x) — 0x5caac is the clipped shape blit (clip rect
  win+0xc/+0x10, surface = [win+0], size [win+4]/[win+8]).
- THE PASS IS BEHIND THE OBJECTS: frame painter 0x1d85d order (F1) =
  fill 0x5e940 -> list win+0x2d3e -> ***0x1e698*** -> list win+0x253a ->
  toggle layers 0x1a924/0x1a954/0x1a9cc -> OBJECT list win+0x1d36 -> 0x53dd8.
## F3 (MEASURED) — THE GRID PASS 0x1df1c IS GATED OFF WHILE ROTATING
0x1d8f1: `cmp DWORD [ebp+0x503a],0 / je skip / test BYTE [ebp+0x4f2f],0x1 /
jne skip / call 0x1df1c`. [wnd+0x503a] = the TOGGRID toggle (init 0xffffffff
0x1ad76, toggled 0x1b62c); [wnd+0x4f2f] bit0 = rotate-active (tSYS2-ROTATE
F2). So the vendor HIDES THE GRID WHILE THE ROTATE BUTTON IS HELD (the grid
is the only thing that visually moves the frame; the star field keeps moving).
Grid geometry (0x1df1c, for the record): radius R = wnd+0x4f2a (fn 0x1cda0:
R = 2*(fild[0x4f26=35]*k1*k2 ... ) derived from wnd+0x4f16), chords at
x = i*cell, z = +-sqrt((R/2)^2 - x^2) on the plane y = wnd+0x4f16*0.125
(ds:0x83206) + wnd+0x1d22, MAJOR line every 5 cells colour 97, MINOR lines
colour 104 only while wnd+0x4f2a < 960.0 (ds:0x83202), drawn via the same
line renderer 0x5bf71.

## F4 (MEASURED 2026-12-06, 0x1e959..0x1e7ab) — THE BACKGROUND SPRITE IS
## 4 * STAR-ART-INDEX + DISTANCE-CLASS, BLIT FROM THE WINDOW'S OWN SHAPE
## TABLE; THE SIZE LADDER IS A FOUR-BAND DISTANCE TEST ON THE CAMERA-SPACE
## RANGE, THRESHOLDS 220/440/660 (ds:0x8321d = -440.0).
d = sqrt(dx^2+dy^2+dz^2) of the star's CURRENT-STAR-RELATIVE triple (0x1e959
..0x1e985: three squares, sqrt via 0x76da0), then v = (int16)round(d - 440.0)
(0x1e98a fadd ds:0x8321d = -440.0, 0x1e990 0x76e08, 0x1e995 fistp; the
sar16-of-highword trick at 0x1e9ab/0x1e9b2 sign-extends to int16). CLASS:
  v >  220  (d > 660)          -> class 0   (FARTHEST)
  0 <  v <= 220 (440 < d<=660) -> class 1
  -220 < v <= 0 (220 < d<=440) -> class 2
  v <= -220 (d <= 220)         -> class 3   (NEAREST)
(0x1e9b5 mov eax,3 / 0x1e9ba cmp edx,0xdc / 0x1e74a..0x1e762 the inner test).
SPRITE INDEX = 4 * WORD[0x13bc5 + idx*0x60] + class (0x1e97b `mov bx,WORD
[ebx+0x13bc5]` bx = the star block's FIRST WORD = the star's art/type index;
0x1e786 movsx edx,bx; shl 2; add eax(class)). DRAW 0x1e796..0x1e7ab:
push index, push [win+0xab] (THE WINDOW SHAPE/FRAME TABLE — the same table
the SHAPEFRAME chrome records come from), push win, push y, push x, call
0x5caac = the clipped shape blit (clip rect = win rect +0xc/+0x10, surface
[win+0]; 0x5caac clips per-record and adds the window origin).
CULL: 0x53018 rejects an all-zero triple (returns -1 iff dx,dy,dz all
exactly 0.0 — i.e. THE CURRENT STAR ITSELF IS CULLED, which is why the sun
never appears in the background field); then the camera-space DEPTH GATE
0x1e900 `fldz; fcomp [z]; jae next` = DRAW ONLY IF z > 0 (behind the camera
is skipped). SO: the field is the OTHER STARS OF THE GALAXY seen from the
current system, each drawn as a per-type sprite in one of four size classes
by its distance, rotated by the camera matrix, never scaled by zoom.

## F5 (MEASURED) — WHY THE FIELD ROTATES BUT NEVER ZOOMS: THE PASS NEVER
## READS THE ZOOM SCALARS. GREP-PROOF OVER THE WHOLE FUNCTION BODY.
grep of the whole fn 0x1e698..0x1e9d9 body (disasm lines 11135..11300) for
  wnd+0x4f16 (camera-to-plane distance = THE ZOOM SCALAR, tSYS2-ROTATE F3)
  -> ZERO hits.
  wnd+0x4f1a (zoom clamp bound; the object SPRITE-SIZE scalar at 0x1c5a3
  `fld [ecx+0x4f1a]; fmul ds:0x83052(0.125); ... fdiv [item+0x2f]`) -> ZERO.
What it DOES read: [win+0x4f20]>>16 and [win+0x4f22]>>16 (the yaw/pitch
camera angles the rotate pump 0x1b513 -> fn 0x1ca00 -> 0x206a0 writes) and
[win+0x4e6e] as the projection scale operand.
[win+0x4e6e] IS NOT THE ZOOM: the zoom handler 0x1ce68 WRITES ONLY
wnd+0x4f16 (clamped between [wnd+0x4e6e] and [wnd+0x4f1a], 0x1ced2..0x1cef6)
and re-derives the matrices at 0x4e7a/0x4ede via 0x52ff4; 0x4e6e is READ
ONLY in the whole image (0x1cc39 copy, 0x1cedd clamp, and the 0x53374 call
args) — it is the ZOOM-OUT CLAMP CONSTANT that doubles as the projection
scale. So the background's projected positions depend on the camera ANGLES
ONLY, and its sprite SIZE is the 4-way distance class (F4), which is a
function of world distance, not of the camera. THE OBJECT PASS SCALES WITH
ZOOM ONLY THROUGH THE PLANE CONSTANT 0x4f16*0.125 + 0x1d22 (0x1c780) and the
sprite-size term 0x4f1a*0.125/z (0x1c5a3). => "ROTATES WITH THE SYSTEM,
UNAFFECTED BY ZOOM" IS THE CODED LAW, MEASURED, not an approximation.
## F6 (MEASURED) — THE SPRITE SOURCE IS THE WINDOW'S OWN SHAPE TABLE =
## 16BATTLE.SHP, INDEXED 4 * STAR-TYPE + DISTANCE-CLASS.
0x1e797 `mov ebx,[eax+0xab]` = the window's SHAPE/FRAME TABLE pointer
(the same field the tSYS2-FRAME chrome records come from), pushed to the
clipped shape blit 0x5caac with index 0x1e796 = 4*WORD[0x13bc5+idx*0x60] +
class. windows.txt:1140..1142 `TYPE 100 / STATENUMBER 16 / SHAPEFILE
DATA\16BATTLE.SHP` is the state-16 shape-file binding for this window
family, so THE DECORATIVE BACKGROUND ART IS FOUR RECORDS PER STAR TYPE IN
16BATTLE.SHP (the same library the upper-rail chrome rec 10 came from,
tSYS2-FRAME F4). THE FILE HAS 10 RECORDS (magic '1.10', u32 count 20 = u32
pairs, offsets 168,553,831,1117,1323,1662,2057,2497,3463,5036 of 41772 B)
=> AT MOST 2 STAR-TYPE GROUPS OF 4 CLASSES FIT THE LIBRARY, SO THE VENDOR
USES A SMALL TYPE INDEX (star-block WORD +0 = the star's art/type index),
NOT THE FULL 12-TYPE STAR STATS TABLE. WHICH RECORD IS WHICH CLASS IS
CAPTURE-GATED (named seam BG-1): the t338 witness frame needs its background
dots measured against the 10 records to bind class -> record.

## F6 (MEASURED 2026-12-06, scripts/tSYS2bg_probe1.py + probe2.py on 5 banked
## saves) — THE BACKGROUND IS THE GALAXY'S OTHER STARS DRAWN AS DOTS, INDEXED
## 4 * STAR-TYPE + DISTANCE-CLASS; THE INDEX LAW AND THE CLASS LADDER ARE BOTH
## EXERCISED IN REAL SAVES.
probe1 (49.sav, H=0x88): THE STAR BLOCK THE PASS ITERATES IS THE STATIC
DATA-SEG BLOCK 0x13bc5 + 0x242000 + H + 96k — VERIFIED: block+8/+0xc/+0x10
equals the name-grid triple at name-0x14 (r1_star_table.py law) for 50/50
stars, and the 96-byte chain links 49/50 consecutive records. T =
u32[0x16143]>>16 = 50 = the star count. WORD[block+0] (the sprite index base
the pass reads at 0x1e97b) IS THE STAR TYPE: census over 5 saves x 50 stars
{0:55, 1:15, 2:10, 4:10, 5:40, 6:30, 7:25, 8:5, 9:15, 11:25, 12:20} — range
0..12, i.e. the 13 star types (tSYS2-SUN F1: Icarus = "Red Dwarf type 12" —
type 12 is in the census). Types 3 and 10 absent from this map only.
probe2 CLASS HISTOGRAM (every star as viewpoint, 250 viewpoints, thresholds
220/440/660 measured at 0x1e9b5/0x1e9ba): class0 2730, class1 4970, class2
3810, class3 740 — ALL FOUR CLASSES EXERCISED (not an inert ladder). Star
pair distances 20.0..879.4 strategic units. ZERO-VECTOR CULL: exactly 1 star
culled per viewpoint (the viewpoint star itself) in 250/250 — the sun never
appears in its own background field (0x53018 all-zero test).
## F7 (MEASURED) — THE SPRITE LIBRARY IS cos_star.shp: 55 RECORDS WHOSE FIRST
## 52 ARE EXACTLY 13 TYPES x 4 CLASSES OF DOTS.
extracted/ascend01/data/cos_star.shp (magic '1.10', N=55, tablesize 448,
3265 B) record dims (docs/re/shp.md §1 container law, parsed):
  rec 0..15  4x4  (types 0..3  x classes 0..3)
  rec16..39  2x2  (types 4..9  x classes 0..3)
  rec40..51  27 B spans, dims read 0x0 (types 10..12 x classes 0..3 — the
             1-px/empty class; header variant per shp.md §3)
  rec52 6x3, rec53/54 16x16 = the three extras (not addressable by
  4*type+class with type<=12).
INDEX SPACE 4*type+class with the MEASURED type range 0..12 = 0..51 = EXACTLY
the 52 dot records (4*12+3 = 51). windows.txt:208 `STAR_SHAPES
DATA\COS_STAR.SHP` is the vendor's own name for this library. So the
"decorative background art" the user asks for is the OTHER STARS OF THE
GALAXY rendered as 1/2/4-px type-coloured dots, sized by star type and
brightened/darkened by the four distance classes — NOT a nebula bitmap.
SEAM BG-1 (capture-gated, named not hidden): WHICH of the four records per
type is which class (the 27-byte/0x0-dim header variant blocks a pixel-level
read of types 10..12) — the CLASS LAW (thresholds, monotone in distance) is
measured; the class->record permutation inside a type group is not.

## F8 (MEASURED 2026-12-06, 0x53374 callee read + 0x4e6e writer census) —
## THE BACKGROUND'S PROJECTION IS THE SAME PINHOLE AS THE OBJECTS', AND THE
## ZOOM SCALAR NEVER ENTERS IT: THE FOCAL IS READ-ONLY IMAGE-WIDE.
fn 0x53374 (eax = camera-space triple, args p1..p5 pushed in order
out1, out2, sar16[win+0x4f22], sar16[win+0x4f20], [win+0x4e6e]) decodes as
  out1 = round(cam.x * f / cam.z) + sar16([win+0x4f20])
  out2 = round(cam.y * f / cam.z) + sar16([win+0x4f22])
(f = [win+0x4e6e]; 0x76e08 = round-to-int; results stored as WORDs at 0x533b4
/0x533c4, then the two screen-offset args added at 0x533cb/0x533d2). So
0x4f20/0x4f22 are the SCREEN CENTRE (fixed-point, >>16) and 0x4e6e is the
PINHOLE FOCAL.
ZOOM-INDEPENDENCE PROOF, STRUCTURAL: writer census over the whole image for
[win+0x4e6e] = 12 references, ALL READS (0x1cc39 copy to 0x4ee6, 0x1cedd the
zoom clamp bound, and the 0x53374 call-arg pushes) — NO WRITER. The zoom
handler 0x1ce68 writes ONLY [win+0x4f16] (clamped between [win+0x4e6e] and
[win+0x4f1a], 0x1ced2..0x1cef6) and then recomputes via 0x52ff4(win+0x4e7a,
[win+0x4f16]) — 0x4e7a is at matrix_base+0x34, OUTSIDE the 0x530b4 read
window (the camera-rel transform 0x530b4 reads edx+0x00..0x20 only, base
win+0x4e46 -> last byte read 0x4e6a). => THE BACKGROUND PASS READS ONLY THE
ROTATION MATRIX (win+0x4e46..0x4e66) AND THE CONSTANT FOCAL; ZOOM WRITES
NEITHER. The object pass gets its zoom response from 0x4f16 through the
PLANE CONSTANT (0x1c780 plane = 0x4f16*0.125 + 0x1d22) and the sprite-size
term (0x1c5a3 fld [ecx+0x4f1a] * 0.125 / item+0x2f), NOT through 0x53374.
THE USER'S D43-6 DATUM IS THUS THE CODED LAW, PROVEN STRUCTURALLY: rotate
(yaw/pitch -> the matrix) YES, zoom NO.
## F9 (MEASURED, scripts/tSYS2bg_probe3.py on the t338 live capture) —
## NEGATIVE: THE t338 WITNESS FRAME SHOWS NO SEPARABLE BACKGROUND DOTS.
Isolated blobs <=4x4 <=16 px inside BatModeWnd (7,7..465,472) excluding the
grid/bevel/pal144/pal114/black families: 43 blobs, colour histogram dominated
by (40,20,32) x32 (dark maroon = sun-glow/text antialiasing), only 3 blobs
inside the disc rim rows 248..453, row range 82..363. The cos_star dots are
1..4 px and the capture's palette is the 6-bit bit-replicated one, so a dark
dot is indistinguishable from glow antialiasing at this resolution. READ: the
capture neither confirms nor refutes the dots; THE LAW RESTS ON THE CODE
(F1..F8) WHICH IS UNAMBIGUOUS. CAPTURE-GATED (named, not hidden): the DOT
COLOURS (cos_star.shp record pixels — the .shp pixel codec is OQ-005
UNRESOLVED per docs/re/shp.md §3) and the class->record permutation inside a
type group (seam BG-1 above).

## F10 (MEASURED 2026-12-06, instruction-exact re-read of the blit sequence
## 0x1e74a..0x1e7ab) — CLASS LADDER CONFIRMED STEP BY STEP; THE SPRITE TABLE
## ARGUMENT IS [window+0xab], NOT A FILE CONSTANT. CORRECTION TO F6.
Class ladder, instruction-exact (the class lands in EAX on the jump into
0x1e762): 0x1e9b5 `mov eax,3`; 0x1e9ba `cmp edx,0xdc(220)`; v<=220 -> 0x1e74a,
else 0x1e9c6 `xor eax,eax` = CLASS 0. At 0x1e74a: `test edx,edx` -> v>0:
0x1e74e `mov eax,1` = CLASS 1; else `cmp edx,-220(0xffffff24)`: v<=-220 keeps
EAX=3 = CLASS 3, else 0x1e75d `mov eax,2` = CLASS 2. With v =
round(|rel| - 440.0) (0x1e98a fadd ds:0x8321d=-440.0, 0x1e990 round,
0x1e995 fistp, 0x1e9ab sar 16 sign-extend). EXACTLY as F4 stated.
BLIT ARGS (0x5caac, cdecl, reads esi=[ebp+8] as the window/rect struct):
push order 0x1e785 y(sar16), 0x1e796 index, 0x1e79d table, 0x1e7a5 window —
so (window, table, index, y, x) with index = 4*WORD[starblock+0] + class
(0x1e786 movsx edx,bx / 0x1e78a shl 2 / 0x1e78d add edx,eax; bx = the star
word loaded 0x1e97b, eax = the class from the ladder above). THE TABLE ARG IS
`mov ebx,[eax+0xab]` AT 0x1e797 WHERE eax = THE BLIT-SURFACE OBJECT — a
window/surface shape-table POINTER FIELD, NOT a hardcoded file.
CORRECTION TO F6'S LAST PARAGRAPH: the library is NOT identified by the code
at 0x1e797 (the field is a runtime pointer). THE LIBRARY IDENTITY IS AN
INFERENCE, STATED AS SUCH: the index space 4*type+class with the MEASURED
type range 0..12 (probe2: {0..12}) needs >= 52 records; 16battle.shp has 20
(too few); cos_star.shp has EXACTLY the matching shape — recs 0..15 4x4
(types 0..3 x 4 classes), recs 16..39 2x2 (types 4..9 x 4 classes), recs
40..51 dims-zero (types 10..12 x 4 classes, the shp.md §3 header variant the
port already skips honestly), plus 3 extras (6x3, 16x16 x2) outside the
index space; and windows.txt:208 names it `STAR_SHAPES DATA\COS_STAR.SHP`.
The port ALREADY applies this index law for the new-game cosmos (title.cpp
608..630 `rec = 4*ktype + s.cls` + the 40..51 dims-zero skip, cited t200
planets-ui §6) — the system view uses the SAME law, so the port reuses the
same library. SEAM BG-1 (named): the [window+0xab] pointer provenance
(which loader fills it for state 16) is not traced; the index law and the
record-shape arithmetic are measured.

## F11 (MEASURED 2026-12-06, 0x530b4/0x53374/0x53324 callee reads) — THE ONE
## STRUCTURAL DIFFERENCE BETWEEN THE BACKGROUND PASS AND THE OBJECT PASS:
## THE BG SKIPS THE CAMERA TRANSLATION. THAT IS THE WHOLE "NO ZOOM" LAW.
- 0x530b4 (bg pass, called at 0x1e8f1 with edx = matrix base win+0x4e46):
  reads edx+0x00..0x20 = NINE floats = a PURE 3x3 ROTATION (row-major dot
  product, no translation column touched). Input = star triple MINUS current
  star triple (0x1e842..0x1e86e) — NO camera position enters.
- The OBJECT pass (0x1c3c5) calls 0x53324 (camera-RELATIVE: subtracts the
  camera) THEN 0x53374. The camera distance is wnd+0x4f16 — THE ZOOM SCALAR.
  The bg pass calls NEITHER 0x53324 NOR reads 0x4f16.
- 0x53374 (both passes): out1 = round(x*f/z) + sar16(win+0x4f20),
  out2 = round(y*f/z) + sar16(win+0x4f22), f = [win+0x4e6e] (0x53385..0x533d2;
  0x76e08 = round-to-int; results stored WORDs then + the two offset args).
  0x4f20/0x4f22 = screen centre fixed-point; f has NO writer in the image
  (12 refs, all reads) — it is a construction constant; THE ZOOM HANDLER
  0x1ce68 WRITES ONLY 0x4f16 (clamped by 0x4e6e/0x4f1a) — zoom moves the
  CAMERA, never the focal, and the bg pass never sees the camera.
- FOCAL CROSS-CHECK vs the port's fitted system-view camera (tSYSSCR-2 F9):
  the port's x-law is x = cx + zs*B*s0*X/denom with B*s0 = 15831.7*0.04843 =
  766.7 px — THE PINHOLE FOCAL IN PX. THE BG LAW IN PORT COORDS IS THE SAME
  PINHOLE WITH THE STANDOFF REMOVED (denom = Y' - C + (h - z')*tan30, NO DC,
  and zs EXCLUDED per the measured law), cull denom<=0 (the vendor culls
  camera-space z<=0 at 0x1e900), clip to BatModeWnd (0x5caac clips to the
  window rect).
## F12 (MEASURED) — NO VISIBILITY GATE: the bg loop iterates ALL T stars
(0x1e7e8 count = T, no lane/mask test anywhere in 0x1e698..0x1e9d9 — the
only tests are the all-zero cull 0x53018 and z>0). THE VENDOR SHOWS EVERY
STAR OF THE GALAXY IN THE BACKGROUND, KNOWN OR NOT. PORTED VERBATIM.
## PORT DESIGN (tSYS2BG, this iteration)
systemBackground(camp, star, fc) in ui/sysview.{h,cpp}:
  rel = (star - cur) strategic units -> cells / kBgUnitsPerCell = 165.2
    (F15: lane stub |T| ~2148u <-> 13.0 cells; the SAME G2 seam the lane
    port named — one scale, one seam);
  yaw-rotate the horizontal (the port's established layout-rotation
  convention, same as systemOrbits/systemLaneDrops);
  denom = Y' - C + (h - z')*tan30 (fieldProject's gauge WITH DC REMOVED, F11);
  x = cx + B*s0*X'/denom ; y = H + (B/h)*(h - z')/denom ; zs NEVER used (the
  measured no-zoom law); keep iff denom > 0 (vendor z>0 cull) and inside
  BatModeWnd (the 0x5caac window clip);
  class = the vendor ladder on |rel| IN STRATEGIC UNITS (thresholds
  220/440/660 measured on strategic-unit distances; the port's mapSize-1024
  coords ARE strategic units — mapgen scale 1.0);
  sprite = 4*type + class; types 10..12 = dims-zero records -> draw NOTHING
  (the t200 law the port already ships in title.cpp); types 0..3 -> 4x4,
  4..9 -> 2x2 (cos_star.shp record dims, MEASURED this iteration);
  colour: cos_star pixels are OQ-005 unresolved -> blitShape(cos_star) when
  the lib decodes (title.cpp precedent), fallback neutralTint(type) dimmed by
  class (pipDim256 precedent, documented port default);
  DRAW ORDER: before the lane droplines (frame painter 0x1d85d order F1:
  fill -> list A -> BG -> list B -> object list).

## F13 (MEASURED 2026-12-06) — THE GAUGE ALGEBRA OF THE NO-ZOOM LAW, AND WHY
## THE SCALE SEAM CANCELS. 0x530b4 IS A PURE 3x3 ROTATION (edx+0x00..0x20,
## nine floats, NO translation column) APPLIED TO (star - current star);
## 0x53374 THEN DOES `out = round(coord * f / z) + centre` (f = [win+0x4e6e],
## centre = sar16 [win+0x4f20]/[win+0x4f22]). The OBJECT pass inserts
## 0x53324 (SUBTRACT THE CAMERA POSITION) between them; THE BACKGROUND PASS
## DOES NOT (0x1e8f1 calls 0x530b4 DIRECTLY on the star-minus-current-star
## triple). So the vendor's background is a perspective view FROM THE CURRENT
## STAR with the same rotation and focal, MINUS the camera standoff, MINUS
## zoom. Consequences the port implements verbatim:
  (a) THE PROJECTION IS SCALE-INVARIANT (a ratio X/Z), so the strategic-unit
      -> cell scale seam (G2) CANCELS for POSITIONS; the class thresholds
      220/440/660 are applied to |rel| in STRATEGIC UNITS, which the port has
      natively (mapgen scale 1.0 at mapSize 1024 -> the port's star coords
      ARE strategic units; probe2 measured the vendor's |rel| range
      20.0..879.4 against the 440-unit outer shell = the port's own shell
      table kOuterR 440, mapgen.cpp:129).
  (b) REDUCING THE PORT'S FITTED GAUGE (h = cos30/s0 = 18.705 cells,
      C = h*tan30 = 10.800, focal_x = B*s0 = 766.7 px, focal_y = B/h = 846.4
      px, horizon row H) BY DROPPING THE STANDOFF DC AND THE ZOOM zs GIVES
      den_bg = Y' - z'*tan30 (the -C and +h*tan30 CANCEL exactly), x =
      cx + focal_x * X'/den_bg, y = H + focal_y * (h - z')/den_bg, cull
      den_bg <= 0 (the vendor's camera-space z<=0 cull at 0x1e900). THE YAW
      ROTATES (X',Y'); z' IS UNCHANGED (yaw is about the vertical) — the
      port's established rotation convention (systemOrbits/systemLaneDrops).
  (c) SEAM BG-2 (named, not hidden): the vendor focal [win+0x4e6e] has NO
      WRITER in the image (12 refs, all reads: 0x1cc39 copy, 0x1cedd clamp
      bound, the 0x53374 arg pushes) — a construction-time constant the save
      scan could not locate (probe4: the +0x503a/+0x5046/+0x4f26=35 window
      signature has ZERO hits in the 20 state-16 saves of
      work/r1/dbg-t338-20261107-224027/save — the window struct is not
      dumped at that base). THE PORT USES ITS OWN FITTED FOCAL so the field
      shares the object field's frame; the ANGULAR SCALE of the background is
      therefore a documented port choice while the LAW (rotation yes / zoom
      no / class ladder / index law / culls / draw order) is measured.

## F14 (MEASURED 2026-12-06, CORRECTION TO F13(b), instruction-literal) —
## BOTH BACKGROUND AXES ARE PURE RATIOS; THE GAUGE CANCELS ENTIRELY.
F13(b) expanded the PORT gauge with DC->0 and got y = H + f_y*(h - z')/den;
that form smuggles the camera HEIGHT h into the numerator. The disassembly
does not: 0x530b4 rotates (star - current) by the camera 3x3 and 0x53374
divides BOTH screen coords by the rotated depth with the camera-position
subtract 0x53324 ABSENT (F13). So with the port's fitted 30-deg gauge
(sin th = 0.5, cos th = 0.8660, yaw = fc.yaw about the vertical, camera
looking DOWN at the plane):
  p = (star - current) in strategic units (ANY common scale cancels);
  X' = dx*cos(yaw) - dy*sin(yaw);  Y' = dx*sin(yaw) + dy*cos(yaw); z' = dz;
  depth  = Y'*cos th - z'*sin th;   height = Y'*sin th + z'*cos th;
  x = cx + focal_x * X'/depth ;  y = H + focal_y * height/depth ;
  CULL depth <= 0 (the 0x1e900 z>0 gate). focal_x = B*s0 = 766.7 px,
  focal_y = B/h = 846.4 px (the port's fitted pinhole, seam BG-2 unchanged).
Consequences: (1) the G2 unit-scale seam CANCELS for BOTH axes (ratios) -
no kBgUnitsPerCell needed; (2) the camera sits IN the galactic plane (at the
current star), so the plane is seen EDGE-ON: stars exactly at z=0 project to
row H + focal_y*tan30 = 483.6 (BELOW BatModeWnd bottom 472); only stars
sufficiently BELOW the plane (z' < -Y'/tan30-ish) land inside the window's
upper field, and depth<=0 culls the rest. SEAM BG-3 (named): this half-field
consequence is the literal law under the port's axis map (x,y = plane, z =
height, the systemLaneDrops convention); the vendor axis map for the star
triple is the open G2 seam, so WHICH half shows is seam-dependent; probe3
(t338 capture dot census) was INCONCLUSIVE (the blobs it found were text
artifacts). (3) yaw rotates the field (X',Y' enter both axes); zoom never
appears - the D43-6 datum falls out of the algebra.

## F15 (MEASURED 2026-12-06, CORRECTION TO F14 SIGN + GAUGE ANCHOR, caught by
## the port's own test bgstars_law_tsys2bg failing) — THE BACKGROUND VERTICAL
## AXIS SIGN AND THE PORT'S GAUGE ANCHORS. F14's y = H + f*(Y'sin+z cos)/depth
## put IN-PLANE stars (z=0) at row H + f*tan30 ~ 507 — BELOW the window — and
## pushed stars ABOVE the galactic plane off-screen UP: inverted. Screen y is
## DOWN-POSITIVE and the camera UP vector is (0, sin th, cos th), so the
## numerator is r.(-up): y = Hc - f_y*(Y' sin30 + z cos30)/(Y' cos30 - z sin30).
## ANCHORS from the port's OWN fitted plane gauge (tSYSSCR-2 F9: horizon row
## H=-4.50, disc-centre row H + B/DC = 321.7, D = DC - h*tan30 = 38.28,
## h = cos30/s0 = 17.88): solving the literal pinhole through those two rows
## gives f_y = 665.0 px, Hc = 379.4 (principal row where the 30-deg-below-
## horizontal view axis hits). f_x = B*s0 = 766.7 px (window +-229 px ->
## half-FOV ~17 deg horizontal, ~19 deg vertical — symmetric). CONSEQUENCE
## (now geometrically right): the view axis points 30 deg BELOW the galactic
## plane (the camera looks down at the disc), so the visible background band
## is stars depressed -10..-50 deg — stars slightly BELOW the current star's
## plane level, projected AROUND AND BEHIND THE DISC (disc centre sits ON the
## view axis at row 321.7); in-plane stars sit at the horizon row H=-4.5
## (off-window above — a camera AT plane height sees all in-plane directions
## at its horizon). The vendor's own Hc/f_y are window fields [win+0x4e6e]
## (no writer, seam BG-2) — port gauge = seam BG-3, the measured LAWS
## (rotation yes / zoom no / scale-invariant ratios / class ladder / index
## law / culls / layer order / no visibility gate) are unaffected.

## F16 (SHIPPED GAUGE, this iteration) — THE PORT'S FINAL BACKGROUND GAUGE
SUPERSEDED 2026-12-11 by tSYS2FOCAL-1 (docs/re/_wip_tSYS2FOCAL1.md F1-F9): the
vendor focal is MEASURED (726.2952271 = float32(229/tan(17.5deg)) in all 7 TSV
blobs + 639/786 saves), the camera tilt is atan(1/3) = 18.4349 deg (the window's
own camera vector), and the principal point is the rect centre (236,239). B*s0
= 766.73 is f/cos(tilt), NOT the focal. Read F16 as history; the shipped gauge
is the measured triple.
(supersedes the F15 intermediate solve): SINGLE focal f = B*s0 = 766.7 px
(the vendor passes ONE scale operand [win+0x4e6e] to 0x53374 for BOTH axes —
F2 — so the port uses ONE focal too), principal row Hc = H + f*tan30 = 438.2
which puts the HORIZON (plane-parallel ray, elevation 0) exactly on the
object gauge's horizon row H = -4.5. Projection (systemBackground,
sysview.cpp): X' = yaw-rotated horizontal, depth = Y'cos30 - z sin30 (cull
<=0 = 0x1e900), up = Y'sin30 + z cos30, x = cx + f*X'/depth, y = Hc - f*up/
depth (screen y down-positive). VISIBLE BAND = elevations -32.5..-0.65 deg
(window rows 7..472): stars DEPRESSED below the current star's plane level,
projected around/behind the disc; in-plane stars sit at the horizon row.
TEST bgstars_law_tsys2bg PINS: non-empty field for some viewpoint, viewpoint
never in its own field, window clip, rec = 4*type+class ladder, zs-invariance
(the D43-6 no-zoom datum), yaw moves the field, determinism. 790/790 green.
