# F21 (MEASURED 2026-12-08 tSYS2LANES-3) — THE LANE SPRITE GATE IS OPEN:
# NOTHING IN THE SYSTEM-VIEW PRODUCER/UPDATER SETS THE TWO BITS THAT SKIP IT.
# CONSEQUENCE: F19'S PIXEL NEGATIVE IS AN ANOMALY, NOT A DESIGN.
Companion to _wip_tSYS2LANES-F20.md (the builder/slot law). Same address space
(work/ascend_restored.bin, imagebase 0).

## 1. The renderer's sprite gate is THREE tests, in order (0x1a575..0x1a6d8)
    0x1a575 mov al,[esi+0x33]; and al,8; jnz 0x1a70a     ; bit3 -> NO sprite
    0x1a585 mov al,[esi+0x33]; and al,4; jz  0x1a5a1     ; bit2 clear -> continue
    0x1a597 call 0x18590 ; jmp 0x1a70a                   ; bit2 set -> OTHER path
    0x1a5a3 mov dx,[esi+5]; cmp dx,0xffff; jz 0x1a70a     ; slot 0xffff -> NO sprite
    0x1a5b3 cmp byte [esi],8; jnz 0x1a6d8                ; kind!=8 -> THE BLIT
    0x1a6d8..0x1a6fb blit: push [esi+0xf] (scale) twice, push 0x48c44,
      push WORD[esi+0x27]>>16, push WORD[esi+0x25]>>16, push [esi+7] (record),
      eax=0x9f10c, call 0x1fc34 (slot -> shape-cache record).
So a kind-3 lane item is skipped ONLY IF item+0x33 bit3 is set, or bit2 is set,
or its shape-library slot is 0xffff.

## 2. MEASURED: the code that BUILDS/UPDATES system-view items never sets bit2
## or bit3. SCOPE HONESTLY STATED: the scan covers the producer + updater range
## 0x1a000..0x1e000; a full-image scan finds 23 further `or BYTE [reg+0x33],N`
## sites at 0x178c7..0x19f1f (values 0x4/0x8/0x10/0x12) which by t429's banked
## attribution belong to the 1734-byte batmode.cpp battle-control window member
## handlers — a DIFFERENT window class at the same +0x33 offset. Whether that
## family ever touches a SYSTEM-VIEW item is NOT measured (note 0x1a597, the
## renderer's own bit2 branch, calls 0x18590 which sits in that same family, so
## the two layouts may share code) — do not treat "bit2/bit3 never set" as a
## whole-image law, only as a law of the system-view producer/updater.
Writes to `[reg+0x33]` inside 0x1a000..0x1e000 (work/r331_disasm.txt, regex over
every `or/and/mov BYTE PTR [reg+0x33]`; full-image count 38 sites):
    0x1d3b8  mov  BYTE [edx+eax*1+0x33],0x0   producer: clears ALL of +0x33 for
                                              every item slot each pass (item
                                              array base [edi+0x1d2a], stride
                                              0x35, count [edi+0x1d2e])
    0x1d662  or   BYTE [esi+0x33],0x1         producer: sets BIT 0 only (lane+0
                                              == current system -> use the
                                              lane's +8 triple; F14)
    0x1d52f  and  BYTE [esi+0x33],0xfe        producer: clears bit 0
    0x1d7b5/0x1d7bd  mov dl,[ecx+esi*1+0x33] / mov [ecx+esi*1+0x33],dl  copy
    reads only elsewhere: 0x1c37a, 0x1c607, 0x1c7a4 (all `mov al,[esi+0x33]`).
Plus the producer's function tail clears bit2: 0x1d39c tail
`byte[item+0x33] &= 0xfb` (decompiled: `&= 0xfb`).
=> item+0x33 for a system-view lane item is 0x0 or 0x1. bit2 = 0, bit3 = 0, and
   by F20 the slot = TABLE[2] = lanes.shp (never 0xffff). NOTHING IN THIS
   SUBSYSTEM CAN SKIP THE LANE SPRITE BLIT.
(The `or BYTE [eax+0x33],0x8` sites at 0x17966/0x17ef8/0x18a17 are the
batmode/battle-control window object per t429, a DIFFERENT structure at the same
offset — out of this range and out of this subsystem.)

## 3. SCALE IS NOT THE EXCUSE EITHER (the scale law is shared, not kind-specific)
Only two writers of item+0xf (the blit scale) exist in 0x1a000..0x1e000:
    0x1c349  mov DWORD [esi+0xf],0x10000          ; 1.0 in 16.16 (the arm that
                                                   skips the distance scale)
    0x1c743..0x1c77d  clamp [esp+0x148] to <= float[0x8305e] else 32768.0
                      (0x1c5f7 arm: else-branch constant 0x46800000 = 32768.0,
                      guard vs float[0x4a2] at 0x1c5e1/0x1c5f1), then
                      0x1c767 fmul [esi+0xb] (the 1.0f 0x1a270 stores),
                      0x1c76a call 0x76e08 (round), 0x1c76f fistp qword,
                      0x1c77d mov [esi+0xf],eax
The kind-3 updater arm is 0x1c607 (F14: reads item+0x33 bit0, picks the lane's
+8/+0x14 cached triple, jumps to the shared projection 0x1c3c5). The projection
block runs forward through 0x1c5e1/0x1c743 to the scale write at 0x1c77d, so
kind 3 takes the DISTANCE-DERIVED scale, the same law tSYS2PLANETART F5 banked
for planets. There is no lane-specific scale suppression.

## 4. WHAT THIS DOES TO THE D44 ITEM-5 CONCLUSION
F19's pixel measurement STANDS as a measurement (no record of lanes/suns/
nebulae/planets.shp matches the 27 fg palette indices of the 28x29 disc at the
solved streak top, lanes.shp rec2 best 21.6% at scale 0.250). What F20+F21
remove is F19's INTERPRETATION ("the lane item is spriteless by design, so the
clickable area is the hit rect alone"). The vendor builds every lane item with a
lanes.shp sprite and nothing in the subsystem suppresses it, so one of these must
be true and each is a named, cheap next probe:
  (P1) THE RECORD. F19 tested lanes.shp recs 1-3 (the three 118x119 records).
       The selector is lane+0x23 & 3 (F20), so rec0 — the 58x58 canvas F18
       measured but F19 did NOT test — is a live possibility. If the lanes in
       the t338 save have lane+0x23 & 3 == 0, the drawn sprite is rec0.
  (P2) THE SCALE. F19 assumed scale 0.25 ("size-matched"). The real scale is
       clamp(dist)*1.0 in 16.16 fixed point (section 3) — a DISTANCE-DEPENDENT
       value, so the drawn sprite need not be 28x29 at all. A witness that only
       tries 0.25 can miss the true match. Re-run the palette-index witness over
       a SCALE SWEEP and over rec0, and derive the expected scale from the stub
       distance (F15: |T| 2022.8..2371.9) instead of guessing it.
  (P3) THE POSITION. The blit is anchored at WORD[item+0x25]>>16 / WORD[item+
       0x27]>>16 = the PROJECTED STUB POINT (F14's dropline source point), NOT
       the far end of the drawn line. If F19 probed the streak's top end and the
       stub projects to the streak's BOTTOM end (the camera-plane foot), it
       probed the wrong end of its own measured line.
DO NOT re-run footprint matching (F19/witness4: useless on a near-black
background). Palette-index provenance remains the right test.

## 5. READ (B) RESULT: msg 0x326 IS A VIRTUAL DISPATCH — NO STATIC HANDLER.
Full detail in _wip_tSYS2LANES-F20.md section 7. Summary with citations:
the kind-3 click leg 0x1bad3..0x1bb1a sends msg 0x326 with ecx=4 and push
[item+1] (the lane record) via dispatcher 0x56ca4, which resolves the target as
[0x7a35c + edx*12 + 4] (edx = the caller's [[win+0xab]+0x41], NOT ecx) and calls
**vtable slot 2** ([target+0xa7] + 8). The target table is RUNTIME-POPULATED, so no handler address exists in the
image: 0x3aaf9..0x3ab1f loads EDI=0x7a35c and loops 5 times (esi += 4 over 0x14)
calling 0x56ce4 with eax=table, edx=template-dword from 0x66e8,
ebx=([ebp-6]>>16), ecx=[ebp-0x14] — a REGISTRATION loop, not a table copy (the
5 template dwords at 0x66e8 read 0x47d60207/0x00070007/0x20680207/0x07a41007/
0x02ba1801, which are packed call arguments, not pointers). 0x56ce4 walks up to
0x400 table entries (`cmp si,[edi+0x3000]` bound, entry = [edi+i*12+4], skips
nulls, calls [entry+0x20] with ebx=10 = a name-compare helper at 0x7892a) and
writes the found index back. So the msg->target binding is built at runtime by
name. There is also NO static msg-id -> handler table: the 4-byte literal 0x326
occurs at exactly 7 sites (0x15aee, 0x1972b, 0x1b128, 0x1b9c8, 0x1ba72, 0x1baf0,
0x2874f) with ZERO dense 4-byte-stride runs = no jump table.
The dispatch contract IS portable: clear click-mode [win+0xb7]=0, send the lane
record with msg 0x326 arity 4, then rebuild items (0x1d39c) and repaint (0x1d7dc).
The EFFECT of 0x326 needs a live-RAM read of the target vtable — a capture, not
a disassembly. Do NOT guess a behaviour (no "lane click selects the lane" claim).
NOTE the sibling planet leg 0x1ba71 sends THE SAME msg 0x326 with arity 2, so
0x326 is a generic map-object message discriminated by arity, not a lane message.

## 6. F22 (MEASURED 2026-12-08 tSYS2-LANES-4, scripts/tSYS2LANES4_rec0.py) —
## F18's rec0 MEASUREMENT IS WRONG; rec0 IS A 118x118 DECODABLE SPRITE AND
## F19 NEVER TESTED IT BECAUSE ITS OWN LOADER DROPPED IT.
F18 banked: "rec0 is the k==0 header class (u32 dims 58x58 at rec+0, walk
completes at 5013 of 10276 B = the known k0 partial-walk class, NOT exact-span)"
and F19 reported "lanes.shp 3 decodable recs". MEASURED NOW:
 - The shipped decoder rewrite/src/formats/shp.cpp:161-183 states the k==0 law:
   RLE stream at rec+0x08 and the bbox quad at stream-0x10 == rec-0x08, i.e.
   THE FINAL DIRECTORY SLOT doubles as rec0's metadata (tsz = 8*(count+1) leaves
   slot count spare). lanes.shp tsz=40 = 8*5 for count=4, so the spare slot at
   file 0x30 holds rec0's quad: bytes c5ffffff c5ffffff = L=-59, T=-59.
 - Under THAT law rec0 walks 10276/10276 BYTES EXACT (EXACT-SPAN, the same
   exactness recs 1..3 show) with content 118x118 (L-59 T-59 R58 B58),
   10949 opaque px, 52 distinct palette indices.
 - F18's 58x58/partial-walk reading was the REFUTED raw-u32-pair law (tA1:
   "the old u32-pair law matched 31 ... every one of those is the R,B corner or
   canvas half of the SAME quad") — rec0's raw pair (58,58) is the R,B corner.
 - witness5's loader (scripts/tSYS2LANES2_witness5.py load_recs) requires
   p == e to keep a record, so its k==0 branch (dims from the raw u32 pair,
   header 8) silently DROPPED rec0: that is why F19 says "3 decodable recs".
   F19's negative is therefore an ARTIFACT OF THE LOADER, not a measurement of
   rec0. H1 of section 4 is confirmed as a real untested hole.
 - rec0 PALETTE FAMILY (top indices): 204x2019, 194x1054, 105x1048, 203x671,
   175x622, 36x547, 206x456, 195x413, 96x364, 193x274, 37x265, 157x261 —
   the BLUE family (F18's rec0 family reading holds; no pure red 218).
   The t338 disc window's top fg indices (F19) are 204x53, 105x38, 203x24,
   194x24, 144x18, 36x14, 206x10, 96x7, 97x6, 193x5 — the SAME family and the
   same top-9 indices, with 144 the pal-144 DROPLINE colour bleeding in at the
   window's bottom edge (F19's own note: the disc's bottom edge is the first
   visible pal-144 dropline row).

## 7. F23 (MEASURED 2026-12-08 tSYS2-LANES-4, scripts/tSYS2LANES4_witness6.py
## + witness7.py on the t338 capture) — P1 CONFIRMED: THE VISIBLE LANES SELECT
## REC0, WHICH F19 NEVER TESTED; AND P3 CONFIRMED: probe5's "streak top" IS 15
## PX TOO LOW, THE DISC SITS ON THE DROPLINE'S REAL TOP END.
P1 — THE LIVE SELECTOR (56.sav from the t338 sitting, lane pool 0x16147+DS,
count u16@0x177d3+DS, stride 39, lane+0x23 = the record selector per F20 sec 4):
  58 lanes; lane+0x23 AND 3 histogram {0: 50, 1: 8} — i.e. 50 of 58 lanes select
  REC0 and 8 select REC1; NONE selects 2 or 3. The three Icarus lanes admitted
  by the viewer mask (lane+0x20 & mask, mask 0x01) are lane0->Vega
  (lane+0x20 0x03), lane22->Pulveran (0x01), lane33->Willy (0x01) and ALL THREE
  have lane+0x23 == 0x00 -> REC 0. So the lanes the user sees in this capture
  draw lanes.shp RECORD 0, the one record F19's loader dropped (F22). F19
  tested recs 1-3 only; rec1/rec3 are the brown family (21 of the disc's 27 fg
  indices missing from them) and rec2 is not selected by any lane in the save.
  THE TESTED SET WAS THE WRONG SET.
P1b — all four records decode EXACTLY under the shipped header law: rec0
  118x118 10276/10276 B, rec1 118x119 11151/11151, rec2 118x119 9149/9149,
  rec3 118x119 9951/9951. rec0 = 52 distinct indices / 10949 opaque px.
TEST 1 (index-set coverage, scale- and position-independent, the hard test):
  disc window x126..153 y144..172 (witness2's bbox) has 27 fg indices;
  rec0 COVERS ALL 27 EXCEPT pal144 (18 px) — and pal144 IS the dropline colour
  (F5/F15: the above-plane lane line colour) which the disc sits ON, not in.
  rec2 also covers all-but-144 (rec0's blue family + the 796-px pal218 overlay,
  F18). rec1 and rec3 miss 21 indices. In the padded window (x120..160
  y138..178, 39 fg indices) rec0 again covers ALL but pal144.
  => rec0 is both the record the visible lanes SELECT and (with rec2) the only
  one that can SUPPLY the disc's palette. F19's "lanes.shp: 3 decodable recs,
  COVERING: NONE (best rec2 26/27)" is SUPERSEDED.
P3 — THE POSITION. witness7 prints the window as ASCII with pal0 as the ONLY
  background: the blob is a SOLID DISC 30x30 px at x125..154 y125..154 (672
  non-bg px of 900 = 75%, a FILLED disc — my first "29.7% coverage, must be
  dithered" reading was an artifact of witness2's luminance-threshold
  background class swallowing the disc's dark shading plus the dropline rows).
  The pal144 dropline column runs y 155..265 in columns 141..145 (x141 155-177,
  x142 178-202, x143 203-227, x144 228-252, x145 253-265 — a near-vertical line
  drifting +x as it descends). So the dropline's REAL top end is (141,155) and
  the disc's bottom row is y=154: THE DISC IS CONTIGUOUS WITH THE DROPLINE TOP.
  probe5's solved streak top (141,170) is 15 px LOW — probe5 fitted only the
  streak pixels it had classified, so its "top" landed INSIDE the line, and
  witness5/witness6 then searched for the sprite around a point 15 px below the
  sprite's actual position (witness6's anchor box was ty+-20 around (141,170)
  = y 150..190, which clips the disc's top half y125..149). THAT is why
  witness6's exact-index sweep maxed at 3.9%.
  Disc centre = (139.5, 139.5); the anchor to test is the disc centre / the
  dropline's true top end, not probe5's fit.

## 8. F24 (MEASURED 2026-12-08 tSYS2-LANES-4, scripts/tSYS2LANES4_witness8.py)
## — CLOSED AT MEASUREMENT: THE LANE SPRITE IS lanes.shp REC0 AT scale16
## ~16100/65536 ANCHORED AT THE DISC CENTRE = THE DROPLINE'S TOP END. 664/664
## PAINTED PIXELS EXACT, ON BOTH VISIBLE STREAKS.
THE DECISIVE RUN (witness8, then a fine scale sweep 16100..16112/65536 in the
session kernel). Nearest-neighbour sampling, phase 0, bbox top-left jittered
+-6 px, scale swept 0.18..0.34 then refined:
    rec0: EXACT index agreement 100.0% (664/664 painted px) at scale16
          16100..16112 (0.24567..0.24585), phase 0.0, bbox top-left (125,125),
          rendered 29x29, ANCHOR (139.5, 139.5)
    rec2: 55.0% (the rec0 blue family + the 796-px pal218 red overlay — it
          shares rec0's base, which is why it scores 55%)
    rec1: 2.7%   rec3: 0.8%
  The match is UNIQUE: exactly 4 scale16 values (16100, 16104, 16108, 16112 —
  the band where round(118*sc) stays 29) reach 1.0, ONLY phase 0.0, ONLY the
  placement (125,125). Zero mismatched pixels.
SECOND STREAK (independent witness, same run): the right streak's disc is the
  non-bg/non-144 blob at x383..412 y189..218 (672 px, same 30x30 extent, same
  672-px fill as the left disc); rec0 at the SAME scale16 band, same phase,
  bbox top-left (383,189) also scores 1.0 (664/664), anchor (397.5, 203.5).
  Two independent placements at one scale/record/phase is the confirmation,
  not a fit.
WHY F19 MISSED IT (all three of F21's predictions were right):
  (P1) the record: the live save's lanes all select REC 0 (section 7) and
       F19's loader silently dropped rec0. rec1/rec3 (which F19 did test) score
       2.7% / 0.8%.
  (P3) the position: F19 probed around probe5's solved streak top (141,170).
       The disc is at y125..154 and the pal144 dropline's first pixel is
       (141,155) — probe5's point is 15 px INSIDE the line, so F19's search
       window never covered the sprite.
  (P2) the scale: the F11 law 16384*zoom/z gives 0.25 at zoom==z; the MEASURED
       value here is scale16 16100..16112 = 0.2457, i.e. zoom/z = 0.9829 for
       this capture — the law is right and the value is distance-dependent, as
       F21 predicted (F19's fixed 0.25 renders 30x30 where the vendor drew
       29x29, which alone costs the exact-index match).
GEOMETRY CONFIRMED: the blit anchor (139.5,139.5) is the disc CENTRE (bbox
  125..153 at 29 px -> centre 139.5), and the rec0 bbox is centre-anchored
  (L-59 T-59 R58 B58), so the sprite is CENTRED ON THE PROJECTED STUB POINT —
  F20's "the sprite sits at the top end of the dropline" is CONFIRMED, and the
  dropline's first drawn pixel (141,155) is 15 px BELOW the anchor, consistent
  with the stub being the line's top endpoint (F14/F15).
WHAT THIS CLOSES: D44 item 5's ART HALF. The vendor draws, at each visible
  lane's projected stub point, lanes.shp record (lane+0x23 & 3) at the item
  scale, centre-anchored; the hit target is that sprite's bbox (hit-rect law
  0x1a3b8/0x1a44c). The port draws the dropline and nothing at its end.
NOT CLAIMED (honest limits): (a) scale16 is measured as a BAND (16100..16112)
  because round(118*s) is constant across it — the exact zoom/z ratio of this
  capture is not separable from it; (b) WHICH semantic rides lane+0x23 bit0
  (rec0 blue vs rec1 brown/red) stays seam G4 open (F18) — the port must not
  invent a bit0 source, so the port renders rec0 for lane+0x23==0 and keeps the
  selector wired to whatever the port's lane flags hold; (c) the msg 0x326
  EFFECT is still unread (F20 sec 7 — needs live RAM).

## 9. F25 (MEASURED 2026-12-08 tSYS2-LANES-4, PORT WITNESS
## scripts/tSYS2LANES4_port_witness.sh + /tmp/tlanes4/sysview.png) — THE PORTED
## MARKER LANDS WHERE THE VENDOR LAW PUTS IT: 29 px rec-0 disc centred on the
## stub, dropline emerging below it, zero pal218.
Live run of the built port (seed 5, RESUME -> star click "Amoroso" -> system
view state 16, Xvfb + import). Screenshot is a true palettised frame (99.7% of
pixels exactly on game.pal at (v<<2)|(v>>4)), so index provenance works on the
PORT the same way it works on the vendor capture:
  rec-0-family pixels on screen 8157; pal144 (dropline) 493; pal218 (the rec2/
  rec3 red overlay) ZERO — the port draws record 0, as the live save selects.
  Four droplines carry a marker cluster above their top end:
    x=128 top y=151 -> cluster x112..140 y119..145 = 29x27 px, 560 px
    x=328 top y=142 -> cluster x315..344 y110..133 = 30x24 px, 519 px
    (x=129 and x=327 are the same two lines' second columns)
  The measured vendor marker is 29x29 (rec0 at scale 0.2457). The port's
  clusters measure 29 wide and 27/24 tall because the probe window stops at the
  dropline's first pixel — the disc's bottom rows are the dark shading indices
  outside the family list, so the visible family run stops a few rows early.
  GEOMETRY CHECK: vendor disc bottom row y154 with the line's first pixel at
  y155 (abutting, 1 px); port disc bottom ~y150 with the line's first pixel at
  y151 (abutting, 1 px). Same relationship.
  BEFORE this change the region above a dropline's top end held ONLY
  background — that absence is D44 item 5 ("there's nothing at the end of the
  lines for me to click on"), and it is now closed for the ART half.
