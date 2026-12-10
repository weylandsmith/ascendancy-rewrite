## F3 — THE DETAIL-LIST ROW PAINTER = fn 0x15428, FULLY DECODED (this
## session; recursive-descent scripts/tSHIPYARD2_disasm.py RANGE 0x15218..
## 0x15a00 start 0x15428; work/ascend_restored.bin):

THE FOUR-ARM PAINTER TABLE (the F2b decode above): the BATCTRL msg-handler
0x16741 arms each install a row painter via 0x33458 AND set the row PITCH
`mov word [list+0x8c9],0x54` (84 px) at 0x16790/0x16900/0x16ac0/0x16c1d:
  arm@0x1678a -> painter 0x14bc0 (own-ships/object rows, the tSYSSCR-8 law)
  arm@0x168fa -> painter 0x15218 (needs [win+0xac] selected record)
  arm@0x16aba -> painter 0x15428  <<< THE BUILD-SLOT DETAIL LIST (same arm
              whose loop 0x16b2b inserts occupied flag&4 slots)
  arm@0x16c17 -> painter 0x14bc0 (object list over [0x43504])
ROW PITCH = 84 CONFIRMED FROM THE INSTALLER (0x16ac0), closing the F13
"pitch 84 DEFAULT from a one-row witness" seam by CODE, not witness.

fn 0x15428 args (paint-loop 0x33058 convention, 0x33283..0x33293): eax = rect
struct {surface, x0=win.x0+1, y0=win.y0+1, x1=win.x1-1(-scrollbar), y1=row
bottom}, edx = row entry ptr, ebx = row MODE word [list+0xcb+8i], ecx = -1
(the 0x33058 loop passes ecx=-1 unconditionally and writes the selected row at
0x3326a; distinct from the 0x32950 gizlist loop's ecx=(di!=sel)-1 law).
1. SELECT BAR (0x1545e): IF ecx==-1 AND mode==0 THEN 0x5e940 SOLID 0x96 FILL
   of the row rect. GREY ROWS (mode 1) NEVER GET THE BAR.
2. ITEM ART (0x1543d..0x154d3): lib = cache slot WORD ds:0x6fd80 = LOADER
   SLOT 30 = data\planitem.shp (banked census 60/60 saves 0x6fd80=30=
   planitem.shp, tPF4 F: "the DEFAULT row/shape lib"); RECORD INDEX =
   BYTE[entry+1] = THE PLANITEM ITEM ID ITSELF (0x15484 mov bl,[esi+1] ->
   bl arg of the 0x2fed0 rect-centre helper; 0x154b4/0x154cd re-push
   BYTE[esi+1] as the record arg of the blits). CENTRED in the row rect by
   0x2fed0 (cx=((R-L)-W)/2, cy=((B-T)-H)/2, sar-1 — the same helper as the
   header body art). NORMAL leg 0x5caac PLAIN blit (0x154d3); GREY leg
   0x5cf96 TINTED blit (0x154ba) with tint ds:0x48c33 + 0x700 pushed via
   0x5cf77 (the same tint-table family the ship-row enemy/own tints use,
   tSYS2DETAIL F4) — THE GREY ROW IS A TINTED SPRITE, NOT A DIM PALETTE.
3. NAME TEXT (0x154d8..0x155b5): name ptr = RUNTIME PLANITEM TABLE
   0x73e40 + item*0x28 + 10 (lea [esi*4]+esi, shl 3 = *40 — the OQ-014
   stride-0x28 NAME@+10 record, SAME table the include gate 0x16b73 reads
   FLAGS at +6); 0x76c79(name, 0x5b, &out) — 0x5b=91 = THE TEXT BOX WIDTH
   (VEGA witness "Orbital Missile Base" ink x481..572 = EXACTLY 91 px);
   ink law: NORMAL = 0x13 + 4*T18[race] (0x15519 al=byte[0x12e18+494*race],
   shl 2, +0x13 — the SAME name-ink law as the header name, tSYSSCR-9M/10);
   GREY (mode==1, 0x15559 leg) SAME INK 0x13 + 4*T18[race] — SEE F5: the
   0x21a20 call there is the GLOBAL STRING TABLE (index 0 = "(depleted)"),
   NOT a dim mapper; the grey leg draws "(depleted)" in the same green ink.
   Both legs draw via 0x2fb38 with the row rect copied to the 0x7d382 text
   struct (5 movsd). [F3's first draft called 0x21a20 the dim mapper; that
   was WRONG and F5 supersedes it — kept here as the correction trail.]
WITNESS FIT (VEGA after-frame, the only row witness, parent-doc F11): row
rect = list interior x475..631 (BatListWnd x0+1..x1-1), row0 y142..225 (pitch
84): art 68x52 measured x518..586 y158..210 -> centre (552,184) = rect centre
(553,183)+sar-1 rounding CONSISTENT; text band y145..151 x481..572 = rect
x0+6, top+3 CONSISTENT; row is NORMAL mode (slot word 0x101 high byte 1) =
plain sprite + green 0x13+4*T18[0]=pal19 ink — the witness text IS exact-
pal19 green. CONSISTENT ON EVERY MEASURED AXIS.

## F4 — 0x39b6c IS A FOUR-SPECIAL PARAMETER TABLE, NOT AN AVAILABILITY TEST
## (F1 above, refined): the CALLER tests the SECOND out-param (0x16bd0 tests
## [esp+0x368] = OUT_b, NOT OUT_a — ebx/ecx/edi = outs a/b/c per 0x16bbc/
## 0x16bb5/pushed arg): item 28 -> (45,7,1), 29 -> (45,7,3), 30 -> (90,8,3),
## 17 -> (200,0,2), others UNWRITTEN (stale stack, but unreachable — the
## include gate 0x16b7c admits only flag-4 items). GREY LAW (reachable set):
## row mode 1 (grey) iff OUT_b != 0 AND slot-word high byte == 0. Tractor
## Beam (17, b=0) is NEVER GREY; the two missile bases + LR Whopper grey while
## the slot's progress-seed high byte is 0 (0 = not yet building; tPLN26
## 0x38b54 seeds WORD[cell+2] |= progress<<8 at build start). Vega witness
## slot word 0x101 (seed 1) -> normal, matches the witness render. SEMANTIC
## of (a,b,c): (range, warhead, kind) fits the item set (45/45/90 ranges,
## warheads 7/7/8, kinds missile/missile/big-missile vs tractor 200/0/2) but
## is INFERRED, not measured — the CALLER only consumes b as the grey gate.
