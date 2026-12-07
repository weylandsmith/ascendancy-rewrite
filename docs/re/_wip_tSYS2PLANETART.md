# tSYS2-PLANET-ART — D44 item 1: system-view FIELD planet art (working log)

Assignment: docs/STATE.md NEXT tSYS2-PLANET-ART. Premise under test (from
_wip_tSYSSCR8 F0): loop B of fn 0x2c150..0x2ceb0 (blit 0x2cdcc, scale 0x5555)
might be the FIELD painter. ANSWER: NO — see F0 below. The field painter is
fn 0x1a4f8 (the display-list renderer tSYS2LANES F8/F10 already names), and it
has a SCALED SHAPE-BLIT ARM AT 0x1a6d8..0x1a707 that the port never had.

## F0 — THE 0x2c150 FN IS NOT THE FIELD PAINTER (static, this session)
Ghidra has no function at 0x2c150/0x2cdcc (work/functions_full.tsv has no entry
covering it; get_function_by_address 0x2c150/0x2c156/0x2cdcc = "No function").
xref census over work/ascend_restored.bin (scripts/tSYS2PLANET_xref.py,
scripts/tSYS2PLANET_xref2.py): ZERO E8 rel32 calls to 0x2c150/0x2c156/0x2c385
and ZERO absolute u32 pointers to those three addresses in either RAW or
P0-relative (P0=0x1bf450) encoding. The only pointers into
[0x2c150,0x2ceb0) are mid-function (0x2c1d8/0x2c304/0x2c424/0x2c57c/0x2c605/
0x2c6b8/0x2c700/0x2c718/0x2c73f/0x2c7bb/0x2c824/0x2caf4/0x2cc24/0x2cea4) and
the two hits at file 0x6874/0x6900 sit in the OBJECT-HEADER region (below the
code object start 0x14bb0) surrounded by non-pointer u32 noise — relocation
noise, not a dispatch table. => t5's witness-level refutation of 0x2cdcc
(REFUTED-ROUTES tSYSSCR-5 (d)) stands and the "loop B = the field" hypothesis
in the NEXT ACTION is REFUTED STATICALLY: fn 0x2c150..0x2ceb0 has no entry
point in the restored image, so it is a data region the earlier capstone pass
disassembled as code (its "three loops" reading is not reachable code).
DO NOT re-arm 0x2cdcc.

## F1 — THE NEXT ACTION'S PREMISE IS REFUTED STATICALLY (this session)
scripts/tSYS2PLANET_xref.py + tSYS2PLANET_xref2.py over work/ascend_restored.bin:
ZERO E8 rel32 calls and ZERO absolute u32 pointers (RAW encoding AND P0-
relative P0=0x1bf450 encoding) target 0x2c150 / 0x2c156 / 0x2c385. Ghidra holds
NO function there (get_function_by_address: "No function found" x3;
work/functions_full.tsv gaps 0x2bee0+0x173=0x2c053 -> next fn 0x2cf04). The
only xrefs to 0x2c385 are four INTERNAL jumps (0x2c151/0x2c225/0x2c2fd/0x2c315).
=> the region tSYSSCR-3 named "fn 0x2c150..0x2ceb0" has NO ENTRY POINT in the
restored image; its "three scaled-blit loops" (incl. the 0x2cdcc 1/3-scale
planets.shp blit) are a dark-zone disassembly of code nothing enters. This
AGREES with the t5 witness (REFUTED-ROUTES tSYSSCR-5(d): control leg fired,
0x2cdcc zero). THE FIELD PAINTER IS NOT THERE. Do not re-arm it.

## F2 — THE FIELD PAINTER IS THE DISPLAY-LIST RENDERER fn 0x1a4f8 (MEASURED)
The system-view field list is [obj+0x1d36] stride 0x35, rendered per frame by
fn 0x1a4f8 called at 0x1d92f (tSYS2LANES F9/F10, already banked). Renderer arms
read THIS SESSION off work/ascend_restored.bin (disasm 0x1a4f8..0x1a870):
  0x1a525..0x1a572 EVERY item draws its stalk line (colour 0x72 pal114 /
      0x90 pal144 by [item+0x1f]) — already ported (tSYS2-SUN/LANES).
  0x1a575 if [item+0x33]&8 -> jmp 0x1a70a (skip shape arm).
  0x1a5a3 WORD[item+5] == 0xffff -> SKIP THE SHAPE BLIT (jmp 0x1a70a).
  0x1a5b3 cmp BYTE[item],8; JNZ 0x1a6d8  -> kind 8 = the three leader lines
      0x6a/0x6a/0x6d (0x1a63b/0x1a674/0x1a6ad); EVERY OTHER KIND FALLS INTO THE
      SHAPE BLIT. (tSYS2LANES F8 read this branch backwards: it said "kind 8 ->
      0x1a6d8 text path"; the disasm says kind==8 falls through to the leader
      lines and 0x1a6d8 is the NON-kind-8 shape arm. CORRECTED HERE.)
  0x1a6d8..0x1a707 THE FIELD SHAPE BLIT (arg order matches the shp.md S29
      FUN_0005d5a1 law exactly): push 0 (flags), SX=SY=DWORD[item+0xf] (16.16
      scale, BOTH pushed from the same dword 0x1a6dc/0x1a6dd), 0 (off),
      0x48c44 (the GIF87a surface descriptor, tSYSSCR-5 F0e), y=WORD[item+0x27]
      >>16, x=WORD[item+0x25]>>16, rec=DWORD[item+7], record table =
      0x1fc34(mgr 0x9f10c, DX=WORD[item+5]) at 0x1a6f6/0x1a6fb, surface=ebp.
      => FIELD BODIES ARE PER-RECORD SCALED .SHP SPRITES, NOT DISCS.
  0x1a70a..0x1a796 THE DISC ARM, KIND-1 ONLY AND GATED: scale_float =
      (double)(int)[item+0xf] * [0x3a9] (0x1a70f..0x1a721 — converts the 16.16
      scale to float), then `cmp BYTE[item],1; jnz 0x1a799`, then
      CALL 0x39a00([item+1]) and the disc draws ONLY when it returns -1
      (0x1a732 cmp eax,-1 / jnz 0x1a799). Disc = 0x5efb8 at
      x = [item+0x17]*scale + ([item+0x27]>>16)  (0x1a737..0x1a749),
      colour = 0x13 + 4*T18[owner] (0x1a756..0x1a778: owner=BYTE[[item+1]+0x57]
      -> race row 0x12e18+494*owner -> *4+0x13), radius scaled by the SAME
      float. So THE FLAT OWNER-COLOUR DISC IS NOT THE PLANET ART — it is a
      conditional overlay the vendor draws only when 0x39a00 says so.
  0x1a799..0x1a843 selected item ([item]==[wnd+0xb3]) -> white box 0x2fe04 with
      extents [item+0x13/0x15] (x, from the two projected points +0x25/+0x27)
      and [item+0x17/0x19] (y), each * scale_float (0x1a7a9..0x1a826). tSYS2-A's
      measured 25x24 box on a 38-px planets.shp record is bbox_half 19 * scale
      0.5 -> 12.5 -> 2*12+1 = 25: INDEPENDENT CORROBORATION that item+0x13..0x19
      ARE THE RECORD BBOX HALF-EXTENTS AND THAT scale ~= 0x8000 (0.5) in the
      captured states.

## F3 — 0x39a00 IS THE ACTIVE-BUILD GATE, NOT A VISIBILITY TEST (decompiled)
FUN_00039a00(planet): walks the planet's build-slot array (base [planet+0x10],
start index [planet+0x18], bound [planet+0x1a]); slot char [slot+1] != -1 AND
WORD[slot+2]&1 (active) AND (char == 0x17 (SHIP) with the builder's
[+0x54]>>16 owner == BYTE[planet+0x57], OR char in {0x1a,0x1b}) -> returns -1;
otherwise 0. combat.md already catalogs 0x39a00 as the per-planet ACTIVE-BUILD
gate (0x42cea leg-selection gate). => the field disc is the BUILD-IN-PROGRESS
marker on a planet, drawn in the owner's ink. The port drawing a disc for EVERY
planet is the defect from the other side: it draws the marker and omits the art.

## F4 — THE KIND-1 PRODUCER: RECORD = 5*terrain+size, BOUNDS-CHECKED < 55
fn 0x1d4fa..0x1d4f5 (the system-view list producer, tSYS2LANES F11 fn):
  0x1d4c2 add esi,0x35 (next item slot)
  0x1d4c5 eax = [[0x43504] + edx*4 + 0x46]   (game-state pointer table +0x46)
  0x1d4c9 mov BYTE[esi],1                    KIND 1 = PLANET
  0x1d4cc mov [esi+1], eax                   parent = the planet record
  0x1d4cf imul cx, WORD[eax+0x16], 5          5 * terrain
  0x1d4d4 add  cx,  WORD[eax+0x14]            + size      (t427 F1 law, 4th site)
  0x1d4db cmp eax,0x37 / jl 0x1d454           BOUNDS: record < 55 = the
                                               planets.shp record count (t427)
  0x1d4e4 else the Watcom assertion text 0x706/0x5be (a bad record is a BUG in
                                               the vendor's own eyes)
  0x1d454 -> 0x1ce1c(edi=wnd, esi=item, ecx=idx, ebx=idx) which at 0x1ce4d reads
        DX = WORD[wnd + 2*idx + 0x19c6]      THE PER-WINDOW SHAPE SLOT TABLE
     -> 0x1a270(wnd, item, DX) which writes:
        0x1a281 FLOAT[item+0xb] = 1.0
        0x1a28d/0x1a292 record = 0x1fc34(mgr 0x9f10c, DX=slot)
        0x1a2cc 0x5e14d(record, &bbox4) -> item+0x13/0x15/0x17/0x19 = the four
           bbox half-extent words (0x1a2f8/0x1a300/0x1a308/0x1a310); a bbox
           component outside (-1000000, 1000000) raises 0x76e30 (0x1a2d7..0x1a2f0)
        0x1a318 WORD[item+5] = slot ; 0x1a321 DWORD[item+7] = record index
=> THE FIELD PLANET ART LAW: slot = WORD[sysview_wnd + 0x19c6 + 2*planetIdx],
   record = 5*planet[+0x16] + planet[+0x14] (planets.shp, 55 records), drawn at
   the projected point with the per-frame scale, bbox-derived box/disc extents.
   Slot 0xffff = NO ART (renderer skips). The 0x1d41a..0x1d434 STAR item is
   built the SAME way one loop earlier (kind 0, parent = [0x43504], record from
   the same slot table) — the sun gets art by the same law.

## F5 — THE PER-FRAME SCALE LAW (fn 0x1bfa4 updater, 0x1c5a3..0x1c77d)
  0x1c5a3 fld [obj+0x4f1a] (the zoom scalar the port already models, sysview.h
        "zoom scalars 0x4f16/0x4f1a")
  0x1c5ae fmul [0x83052] = 16384.0f
  0x1c5b4 [esp+0x148] = 131072.0f  (the clamp ceiling)
  0x1c5c2 if z >= [obj+0x4e72] -> [esp+0x148] = 16384.0 * zoom / z   (0x1c5d7)
  0x1c5e8 if that < [0x4a2] (a float-pool constant whose IMAGE bytes are a
        relocation slot, value NOT readable offline — see caveat) -> 32768.0
  0x1c743 if > 131072.0 -> 131072.0
  0x1c767 fmul FLOAT[item+0xb] (=1.0 from 0x1a281) ; 0x1c76f FISTP -> int
  0x1c77d MOV DWORD[item+0xf] = that int
=> scale16 = clamp(round(16384.0 * zoom / z), 32768.0..131072.0) i.e. IN 16.16
   FIXED POINT THE SHAPE SCALE IS CLAMPED TO [0.5, 2.0]. 0x1c349 writes the
   constant 0x10000 (1.0) for the branch it handles (the kind-4 ship item arm).
CAVEAT (honest): the numeric zoom/z pair is NOT yet witnessed live, so the
K=16384 constant is cited from instructions but the RESULTING pixel scale for
the port's camera is unverified; the tSYS2-A 25x24-box corroboration says the
captured states sit near the 0.5 floor. The [0x4a2] floor constant's runtime
value is unreadable in the restored image (float-pool slot, image bytes are
relocation noise: 0x3a9/0x49e/0x4a2/0x4e0 all read as denormals) — the 32768.0
immediate at 0x1c5f7 is the operative floor and IS cited.

## F6 — THE SLOT TABLE IS batfx.txt ENTRY 0 = data\planets.shp (MEASURED)
fn 0x1ad37..0x1aef6 is the sysview window's shape-slot TABLE LOADER:
  0x1ad96 PUSH/OPEN "batfx.txt" (string-pool idx 0x3bd -> 0x82f6d, via 0x206c0)
  0x1ade9 [obj+0x1a8e] = count (bounds-checked < 100 at 0x1adef, assert 0x3d9)
  0x1ae13 loop EDI = 0..count-1: 0x7739d(pooled name, ...) resolves the NAME to
        a shape-manager slot, then 0x1ae47 fn 0x1fe20(mgr 0x9f10c, name) and
        0x1ae4c MOV WORD[ESI + 0x19c6], AX  (ESI = obj + 2*EDI)
  => WORD[wnd+0x19c6 + 2*i] IS "the shape slot holding batfx.txt line i".
  extracted/ascend00/batfx.txt: line 3 = "data\planets.shp" (index 0 after the
  "// here are the names" header + count 81).  So the F4 slot lookup resolves
  to planets.shp EXACTLY as the 55-record bound predicted.  The loader also
  fills [obj+0x1a92/0x1a94] (u16 pair) and [obj+0x1bce]/[+0x1bcc] per entry.
  batfx.txt count = 81 shape files; the sysview window loads them all.

## F7 — planets.shp IS A 5-SIZE LADDER: record = 5*TYPE + SIZE (MEASURED)
Decoded all 55 records of extracted/ascend01/data/planets.shp (header law
verified: tsz == 8*(count+1), stream = rec+0x08/0x18, bbox at stream-0x10):
  content sizes by record: 24/24, 38/38, 52/52, 71/71, 95/95 px repeating with
  period 5 (rec 0..4 = 24,38,52,71,95; rec 5..9 = same; ... rec 50..54 =
  25x24, 39x38, 52x52, 71x70, 95x95).  11 TYPE groups x 5 SIZE steps.
  The t427 selector `5*[planet+0x16] + [planet+0x14]` is therefore EXACTLY
  `5*type + size` over an 11x5 art grid, and the <55 bounds check at 0x1d4db
  is the grid bound.  [verified, all 55 bboxes printed]
  NOTE rec20/rec50 are 25x24 — the SAME size as the measured field selection
  box (tSYS2A F3: 25x24 hollow).  That is COINCIDENCE OF SIZE ONLY: the box is
  hollow (fill 94/600) while rec20/50 are solid discs, so the box is NOT one of
  these records drawn 1:1.

## F8 — PIXEL FIT NEGATIVE: the field sphere is NOT the raw planet record
scripts/tSYS2PLANET_fieldfit.py + two follow-up fits on witness
work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png (Crell II blob,
chroma bbox (280,205)-(301,225) measured THIS session, 175 chroma px):
  (a) exact-RGB fit over all 55 records x scale 0.20..2.04: BEST 3.7%
      (rec11 @0.52) = NOISE, no record reproduces the on-screen colours.
  (b) SILHOUETTE IoU is NOT a discriminator here: every record is the same
      disc outline at 5 sizes, so all size-matched candidates score ~0.48 IoU
      / 0.92 coverage regardless of type.  Shape cannot identify the record.
  (c) PALETTE-INDEX fit: all 175 blob px ARE exact 6-bit game.pal colours
      (100% hit rate on the (v<<2)|(v>>4) replication law), but their INDICES
      (36..63 ramp, 97..109, 150..213, 241..254) match no record's stored
      indices (>90% miss).  => the vendor SHADES/REMAPS planet sprites at blit
      time; the raw record indices are not what reaches the screen.
  CAVEAT ON THE NEGATIVE (read before re-running this fit): the chroma mask
  (max-min>25, max>60) kept only 175 px, while a 24-px disc at scale ~0.5 has
  ~360 opaque px — the dark ocean/shadow half of the sphere falls BELOW the
  chroma threshold, so (c) compared a PARTIAL set against full-record indices.
  AND 0x48c44, the blit's 6th arg, is the GIF87a SURFACE DESCRIPTOR
  (tSYSSCR-5 F0e) — reading it as data yields code bytes (00 50 89 f2 8d 84
  24 cc ...), so the blit takes NO palette/shading argument. The index mismatch
  is therefore more likely (i) the system view running a palette other than
  game.pal, or (ii) the wrong record/scale pair, than a blit-time remap.
  fn 0x5bf71 (called from renderer 0x1a4f8 at 0x1a56d/0x1a66c/0x1a6a5/0x1a6ce,
  one per kind arm) is the remaining un-read helper — read it before reopening
  the index question.
  CONCLUSION (honest negative): the record INDEX for a given planet is NOT
  confirmed from pixels this iteration. The SELECTION law IS confirmed
  statically (F4 record law + F6 slot table + F7 11x5 grid).
  WHAT IS STILL SOLID: the record SELECTION law (F4+F7), the slot law (F6),
  the scale law (F5), and the placement law (tA1 F2).  Unresolved: WHICH
  (type,size) the witness body actually is — a fit question, not a selection-
  law question.

## F9 — CORRECTION TO F4: THE SLOT TABLE IS INDEXED BY FILE INDEX, NOT PLANET
Reading the helper itself (0x1ce1c..0x1ce65, full, this session):
  0x1ce1f EDI=EAX(wnd)  0x1ce21 EBP=EDX(item)  0x1ce23 ESI=EBX
  0x1ce27 EDX = BX                       ; HIGH half of the EBX pair
  0x1ce2a CMP EDX, [EDI+0x1a8e] / JL      ; bound = THE batfx.txt NAME COUNT
                                          (0x1ade9 stores it there; the assert
                                          text is 0x62b/0x83081)
  0x1ce47 DX = SI ; 0x1ce4a BX = CX       ; DX = LOW half of the EBX pair
  0x1ce4d DX = WORD[EDI + 2*DX + 0x19c6]  ; slot table, INDEXED BY THE FILE
                                          INDEX (bound-checked against the
                                          batfx name count, NOT a planet count)
  0x1ce5d call 0x1a270(wnd, item, slot)
And the caller at 0x1d4b3..0x1d460: EBX is a PACKED PAIR — LOW half = the
batfx FILE INDEX (0x1d4b3 [esp+0x1c2], bounded by [0x43504]+0x5a at 0x1d48e),
HIGH half = the item loop counter (0x1d439/0x1d44a [wnd+0x1d32] counter).
=> THE FIELD PLANET ART LAW, CORRECTED AND COMPLETE:
     slotfile = batfx.txt entry index (entry 0 = "data\planets.shp", F6)
     slot     = WORD[sysview_wnd + 0x19c6 + 2*slotfile]
     record   = 5*WORD[planet+0x16](TYPE) + WORD[planet+0x14](SIZE)  (F4/F7)
   i.e. EVERY planet in the loop shares ONE slot (the planets.shp slot) and
   differs only by RECORD. F4's "2*planetIdx" phrasing was wrong; the index is
   the FILE index. The law's substance (planets.shp, 5*type+size) is unchanged.
