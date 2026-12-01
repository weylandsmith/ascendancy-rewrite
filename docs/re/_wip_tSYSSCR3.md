1|# tSYSSCR-3 — SCALED-DRAW SEAMS: S2b header sun-disc + S3 list-row spheres (working log)
2|
3|Sources: capture work/r1/dbg-t338-20261107-224027/10_state16_screen.png;
4|planets-ui.md S21 (table-21 law), _wip_t427 F3-F6 (slot law, ramp flags),
5|tSYSSCR1 F15/F16 (measured boxes, failed native fits).
6|
7|## F0 — STATIC MAP OF THE STATE-16 RIGHT-RAIL PAINTERS (capstone, this session)
8|- CLASS-NAME BUFFER: fn 0x2266c preloads static buffer 0x48368 with 13 strings
9|  stride 20 from static.txt getters 178..190 (mov ebx,0xb2 loop to ecx=0x48368+
10|  0x104 = 13*20; 0x22674/0x226ac). READER census (disp32 scan whole code):
11|  ONLY 0x27fd8-region and 0x28e17 (+writer 0x22674, +0x166da) — the two
12|  readers are the state-16 header pair (below).
13|- HEADER PAINT BLOCK 0x27f93..0x2800f (inside the fn that also owns the
14|  0x28bd8 selection path): two FUN_0002fb38 draws with the 5-dword descriptor
15|  copied from static 0x4850c: (1) eax=0x7d3a2 str, edi=0x7d3aa desc, coords
16|  x=[ebp+0x10]-0x82, y=[ebp+0x14]-0x1b; (2) ecx=0x48368 + starType*60 (lea
17|  eax,[edx*4]; add eax,edx; shl 2) -> CLASS NAME string, edi=0x7d382 desc,
18|  coords x=[ebp+0x10]-0x82, y=[ebp+0x14]-0xc. => NAME then CLASS drawn at the
19|  SAME x, y offset 0x1b vs 0xc (dy=15) — MATCHES measured name y10 / class
20|  y19 x515 (the -0x82/-0x1b are window-relative). [verified disasm]
21|- RACE-FLAG EMBLEM PAINTER fn 0x28262..0x283e3: loops races (stride 0x1ee from
22|  0x12e16), for each owning race blits slot [0x6fd86] via FUN_0x1fc34 +
23|  FUN_0x5caac at x=[ebp+0x10]-0x82 ... with the 0x5cf77 TABLE 21 install
24|  (0x2833c: `add eax,0x1600` over [0x48c33] = block 22? NO: 0x1600/0x100=22 —
25|  CHECK: tSELGREY table-21 used +0x1500; THIS site uses +0x1600) when
26|  [esp+0x14]==1 flag set. Slot [0x6fd86] == raceflag slot family (0x6fd84 =
27|  raceflag per t427 F3 [0x6fd84]=32 measured; 0x6fd86 sibling). This is the
28|  header EMBLEM (S2) painter, NOT the sun.
29|- SUNS.SHP SLOT [0x69ce]: ONE writer 0x51974 (status-ctor init), ZERO direct
30|  disp32 readers in the whole code image (t427 F2 said [0x8957e] 2 reads; the
31|  0x69ce value is consumed via computed/widget addressing, not disp32).
32|- Slot globals census (disp32, code region): 0x6fd84 raceflag (3 refs),
33|  0x6fd86 (refs 0x283af emblem, 0x515f8, 0x522dc), 0x6fd8a (14f88, 4ec8b,
34|  512e2, 51317), 0x6fd8c (3262f), 0x6fd8e (341b5, 3dbbc, 559ea), 0x6fd90
35|  (3cca7, 50a12), 0x6fd92 (3cd3b, 50acf), 0x6fd98 (515d5). NO disp32 read of
36|  0x69ce/0x8957e outside 0x50500/0x5191x/0x5195x => the state-16 header sun is
37|  NOT drawn from the suns.shp slot via a direct global read.
38|
39|## F1 — STATUS-ROW ART BLIT CALLS ARE UNSCALED (0x504d0 painter, capstone this
40|session) — the t427-B "2x scale law OPEN" question is CLOSED as NO-SCALE:
41|- 0x504fd `mov dx,[0x8957e]` -> FUN_0001fc34(cache 0x9f10c, suns slot) ->
42|  0x50525 `push 0x4b; push 0x4b; push [esi+0] (STAR TYPE); push slot; push
43|  surface; call 0x5caac` = blit suns.shp[type] at (75,75) with NO scale arg.
44|  esi = 0x13bc5 + 0x60*starIdx (the COSMOS star record, t427 F2 law).
45|- 0x50544 slot [0x69d0] (planets.shp) -> 0x50565 selector = 5*[ebp+0x16] +
46|  [ebp+0x14] (5*terrainRow + sizeClass, t427 F1 CONFIRMED at the byte level)
47|  pushed with x=0xc8 (200), y=0x4b (75), call 0x5caac — again NO scale arg.
48|  => blitter 0x5caac takes (surface, record, x, y, flags) and draws at RECORD
49|  SIZE. The measured 130x126 status-row sun IS the record's own content bbox
50|  (tA1: k1 bbox 130x127) — there is NO 2x path. SCALE LAW = IDENTITY for
51|  0x5caac. [verified disasm 0x504d0..0x50592]
52|- CONSEQUENCE FOR S2b/S3: a 14x14 HEADER sun and a ~52px LIST sphere CANNOT be
53|  0x5caac blits of suns.shp/planets.shp records (records are 150x150-frame /
54|  100x100-frame; content bboxes 130x126 / ~86). Either a DIFFERENT lib, a
55|  DIFFERENT (scaling) blitter, or procedural drawing. 0x5d5a1 is the other
56|  blitter family member (callers incl. 0x2837d emblem, 0x509fd/0x50aca
57|  status-row pop-pip strips with pushes 0x4000/0x8000 = 1.0 FIXED-POINT SCALE
58|  ARGS!): 0x509fd call pushes scale 0x4000 (=1.0 in 14.2 or 16.16 fixed) and
59|  0x50aca pushes 0x8000 (=2.0) for the [0x6fd92] strip — THE SCALED BLITTER IS
60|  FUN_0005d5a1 AND ITS SCALE ARGUMENT IS FIXED-POINT 0x4000=1.0. [verified
61|  disasm 0x509bb..0x50a02 (0x4000/0x4000), 0x50a88..0x50aca (0x8000/0x8000 +
62|  float path fild[0xc0]; fld 3fe80000 (=0.45); call 0x78a90 (double mul);
63|  0x76e08; fistp -> clamp 0..20 = the gauge-dot count law)]
64|
65|## F2 — BLITTER ARGUMENT LAW + SCALED-BLITTER CENSUS (scripts/tSYSSCR3_blitcensus.py)
66|- FUN_0005caac args (push order reversed): (surface-desc, slot-rec-ptr, record,
67|  x, y) — verified against the status-row pair 0x50525/0x50565: sun blit pushes
68|  (0x4b,0x4b,type,slot[0x8957e],surface) = x=y=75 = t427 MEASURED sun centre
69|  (75,75); planet blit pushes (0x4b, 0xc8, 5*terr+size, slot[0x69d0], surface)
70|  = x=200 y=75 = t427 MEASURED planet centre (200,75). NO scale argument —
71|  0x5caac draws at RECORD SIZE. t427-B "2x scale law" RESOLVED: identity.
72|- FUN_0005d5a1 IS THE SCALED BLITTER: pushes carry 16.16 FIXED-POINT scales —
73|  census values: 0x10000=1.0 (0x2837d state-16 emblem), 0x8000=0.5 (0x2c883,
74|  0x3508f, 0x367d8, 0x37471, 0x48dbc, 0x50aca/50b8a/0x50c1f, 0x52872), 0x5555
75|  =0.3333 (0x2cb72, 0x2cdcc, 0x2ce9c), 0x4000=0.25 (0x509fd pop-pips). All
76|  sites pass surface 0x48c44 (the window surface desc) and slot via FUN_0001fc34.
77|- STATE-16 PAINT FN = 0x26b8f..0x28e6e (contains the header text pair at
78|  0x27f93/0x27fd1, the emblem fn 0x28262, the selection fn 0x28bd8, the map
79|  click 0x28e70). ITS ONLY shape blits: 0x26f10 (0x5caac, slot TABLE
80|  [0x6fd52 + 2*[0x89325]], rec 0, pos (0,0x150)) + 0x2837d/0x283cd (emblem
81|  slot [0x6fd86], scale 1.0). THE HEADER SUN DISC IS NOT A SHAPE BLIT IN THIS
82|  FN — the header block draws ONLY the two text lines (name via desc 0x4850c
83|  copy at y=[ebp+0x14]-0x1b, class via class-name buffer 0x48368+type*60 at
84|  y-0xc; both x=[ebp+0x10]-0x82) [verified disasm 0x27f93..0x28013].
## F3 - FUN_0005d5a1 IS THE VENDOR SCALED-BLIT (Ghidra decompile, cited):
signature (surface, rec-slot-ptr, rec, x, y, off?, offX, SX, SY, flags) with
SX/SY = 16.16 FIXED-POINT SCALE: entry guard `if (param_8==0x10000 AND
param_9==0x10000 AND param_7==0)` FALLS THROUGH to the plain blit FUN_0005caac
(flags AND 1 -> 0x5cf96 tonal variant) - i.e. scale 1.0 == the unscaled path.
Otherwise builds a 4-corner affine step setup (FUN_000604e9 with the SX/SY
factors) and runs a fixed-point step blit skipping -1 (transparent) source
bytes. Census of scale immediates: 0x4000=0.25 (0x509fd pop-pips),
0x5555=0.3333 (0x2cb72/0x2cdcc/0x2ce9c), 0x8000=0.5 (0x2c883,0x3508f,0x367d8,
0x37471,0x48dbc,0x50aca/0x50b8a/0x50c1f,0x52872), 0x10000=1.0 (0x2837d state-16
emblem). Scales can also be COMPUTED floats: 0x50a1f..0x50aca computes
scale = fistp(count * 0.45 double) then pushes it as the SX/SY pair for the
pop-pip strip - count-proportional scaling exists. [verified decompile
0x5d5a1 entry guard + 0x50a1f..0x50aca disasm]

## F4 - STATE-16 WINDOW PAINT FN = 0x26b8f..0x28e6e (message dispatch 0x27dcc
on msg dx; paint path 0x27e80). ITS COMPLETE shape-draw set [verified disasm]:
(a) 0x26f10 0x5caac slot TABLE [0x6fd52 + 2*[0x89325]] rec 0 at (0,0x150) =
the console backdrop; (b) 0x28262..0x283e3 RACEFLAG EMBLEM painter: per owning
race (mask [ebp+0xd8] AND race bits, race stride 0x1ee from 0x12e16) blits slot
[0x6fd86] rec=byte[race*0x1ee+2] via 0x5d5a1 scale 0x10000 (1.0) at
x=[ebp+0x10]-0x82 (+2/race), y=[ebp+0x14]-0xc; TABLE-22 variant (0x5cf77
[0x48c33]+0x1600) when the slot==1 flag; (c) 0x53dd8 mode edx=3 (raceflag
ramp-draw, t427 F3/F4 law) at 0x27f14 gated state!=3; (d) the NAME text
(star rec +0x1c) + CLASS text (buffer 0x48368 + type*60) via FUN_0002fb38 at
0x27f93/0x27fd1 (coords x-0x82, y-0x1b / y-0xc). NO sun-disc shape blit in the
window paint fn => the header sun disc is drawn by a CHILD WIDGET of the
state-16 window (child list [widget+0x67], count [widget+0x6b], per-child
vtable+4 paint calls at 0x26ec1..0x26ee1) - the S2b call-site seam moves INTO
the child-widget tree.


## F5 — S2b NEGATIVE CENSUS (scripts/tSYSSCR3_sunfit.py, tSYSSCR3_fit_v2.py,
tSYSSCR3_allfit.py; decoder = the port's golden walkRows law shp.cpp:41-95,
C==1 means skip img[i++] COUNT bytes — my first pass used the ta1c skip-1
shortcut and drifted, corrected in v2; frame dims = rec+0 u16 pair per t427 F6,
bbox quad = content offset L,T):
- Header disc target = 14x14 at x482..495 y15..28, palette-indexed (conv law
  (v<<2)|(v>>4)); radial profile core 243/127 -> rings 85/228/230 -> 231/232
  -> 233/118/83 -> rim 117/82/115/65 on bg 200/196: a CLEAN RADIAL GRADIENT.
- ALL-LIBRARY FIT (every .shp record bbox 10..60, scales 0.10..1.00 step 0.02
  + the four blitter immediates, centre sweep, exact-index AND ramp-map
  scoring = per-source-index majority = the translation-table model): BEST
  ramp-map 64.2% restree k61 (research-tree icon, semantically impossible),
  suns.shp BEST k10 49.7% ramp-map / k12 37/158 EXACT-max 17.7%. NO record at
  ANY scale reproduces the disc (acceptance bar: t402-precedent exact fit).
  CONCLUSION [measured, exhaustive over the shp corpus]: the header sun disc is
  NOT an shp record at any scale. Combined with F4 (the state-16 window paint
  fn 0x26b8f..0x28e6e contains NO sun-disc blit — only backdrop, raceflag
  emblem, name/class text), the header disc is drawn by something else: the
  radial-gradient profile matches the FIELD sun glow (tSYSSCR2 F1 orange glow
  family 255,40,56/190,44,16/223,85,32 = the SAME palette indices 230..233/82..
  85 as the header disc) — STRONG LEAD: the header disc is the field sun's
  glow-disc routine (FUN_00053374 pinhole path draws the sun in the field;
  the header likely re-runs a small-radius glow, NOT an shp blit). S2b stays
  OPEN as "procedural glow law unnamed", NOT "record+scale unnamed" — the
  record-at-scale hypothesis is now REFUTED by census.

## F6 — S3 LIST-SPHERE NEGATIVE (scripts/tSYSSCR3_spherefit.py, fit_v2,
tSYSSCR3_allfit.py + inline centroid/pen-0 sweeps): the measured row-0 sphere
is 38x38 at x525..562 y166..203 (t338; warm mottle idx families 32/33/34,
141-143, 183-186, 74/75, 198, 246/248 on pen-0 background = a TERRAIN planet,
NOT a gas giant). Fits against ALL 55 planets.shp records at every scale in
{0.30..1.0} with pen-0-opaque AND pen-0-transparent models, centre sweep,
exact + ramp-map scoring: BEST exact 23.2% (k11 @0.9), best ramp-map 46.6%
(k54/k14 @0.6) — NO record reproduces the sphere. ALL-LIBRARY sweep (every
.shp bbox 30..100, scales incl. the blitter immediates): best ramp-map 43.4%
(planets k11 @1.0 exact 446/1080 = 41.3% — the 38-bbox class-1 records ARE the
right FAMILY, k11 exact 41% shows the shape class matches, but NO record is
the pixel match). CONCLUSION [measured]: the list-row sphere is NOT an shp
record at any scale from this corpus — same verdict class as S2b. The row
painter at 0x2cdcc DOES blit slot-table [0x6fd44+2*type] selector
5*[planet+0x16]+[planet+0x14] (= planets.shp 5*terrain+size law, t427 F1
CONFIRMED a second time at a NEW call site, scale 0x5555 = 1/3 FIXED-POINT) —
so the vendor DOES draw list art from planets.shp via the scaled blitter; the
t338 capture's sphere must therefore be a record whose CORPUS COPY differs
(ascend01.cob truncation? k11-family records are 100x100 frames = 1/3-scale
draws: 100*0.38=38 EXACTLY — the 1/3 scale law fits the GEOMETRY) or the draw
runs through a translation table that my majority-ramp model cannot express.
SEAM S3 STAYS OPEN with the cited call site: blit at 0x2cdcc (window fn in
0x2c150..0x2ceb0 region), slot [esp+0x360] (slot table 0x6fd44 indexed by
state), scale pair 0x5555/0x5555 pushed at 0x2cd73/0x2cd78, selector
5*[edx+0x16]+[ebx+0x14] at 0x2cd9c..0x2cda8 [verified disasm].
## F7 — WHAT LANDED THIS ITERATION (no port change; measurement + census):
1. SCALED-BLIT LAW CITED: FUN_0005d5a1 = affine step blitter, 16.16 fixed
   scale pair (0x10000 identity passthrough to 0x5caac/0x5cf96; 0x8000=0.5,
   0x5555=1/3, 0x4000=0.25 census). t427-B CLOSED: the status-row sun/planet
   blits at 0x50535/0x5058d are UNSCALED (no scale args; (75,75)/(200,75)
   centres; selector laws re-confirmed at byte level).
2. STATE-16 WINDOW PAINT FN fully mapped 0x26b8f..0x28e6e: backdrop blit
   0x26f10 (slot table [0x6fd52+2*[0x89325]]), raceflag emblem 0x28262 (slot
   [0x6fd86] via 0x5d5a1 scale 1.0 + table-22 variant), name/class text pair
   0x27f93/0x27fd1 (class names buffer 0x48368 = static.txt 178..190 preload
   fn 0x2266c; STRIDE 20 = 13*20 to 0x4846C), selection/hit-test 0x28bd8
   (radius^2 vs [widget+0xb7] threshold 0x28/0x14), list builder 0x28fc0 (star
   ptrs +0 type0, planets +1, ships +2 kind bytes).
3. S2b: header disc = radial gradient families 243/127/79 core -> 230/228/84/
   85 -> 231/232/119 -> 233/118/83 rim on bg 200/196 — SAME ramp family as the
   FIELD sun (tSYSSCR2 F1 orange glow = idx 230..233/82..85). Record-at-scale
   REFUTED by exhaustive corpus census (best 64.2% ramp-map = restree k61,
   semantically impossible; suns.shp best k10 49.7%). LEAD for next session:
   the header disc is the field-sun GLOW routine re-invoked at small radius
   (the same index ramp, NOT a sprite) — find it in FUN_00053374's glow path
   or the 0x53554/0x53584 pair called from 0x2840f/0x28419 (sun-lift call).
4. Decoder correction: the ta1c skip-1 shortcut in ad-hoc scripts MANGLES
   planets.shp rows (C==1 = skip img[i++] COUNT bytes, shp.cpp:52-57 golden
   law; frame dims = rec+0 u16 pair +1, bbox quad = content offset). Any
   future fit MUST use walk_rows from scripts/tSYSSCR3_fit_v2.py.
