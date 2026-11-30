# _wip_tSELGREY.md — tSEL-GREY (D38 item 1): grey-on-select tile rendering
Task: "When a project is selected on a tile, it should turn grey, the latest
build is missing that" (docs/DECISIONS.md D38 item 1). Law must be RE-DERIVED
from vendor paint, not the description.

## F0 Preconditions (this iteration)
- playcap byte-exact baseline 10,512,108,087 B / mtime 2026-11-26 00:30:25
  => NO new sitting; scripts/r1_t85g_sitting.py correctly NOT run.
- REFUTED-ROUTES.md: grep -i "grey|gray|hilight|highlight|0x3bb19|tile paint"
  => only one unrelated intro65a hit. tSEL-GREY route is NOT refuted.
- Tree clean at session start (1316f094).

## F1 THE RAMP INDEX AND THE EDGE COLOUR ARE A PAIRED SELECTOR (asm)
work/t198_planwin.asm 0x3bbd6..0x3bc52 read in full. The block computes TWO
things together per cell:

  gate:   0x3bbc3 mov 0x18b(%ebp),%al ; and $0x1 ; je 0x3be53   (skip both)
  default: esi=0xd(ramp) edi=0xc(edge)
  cmp WORD[esp+0x374] (slot class):
    ==0 -> ramp 7 (movl $7,[esp+0x364]), edge edi=0   (0x3bbf5/0x3bc00)
    ==2 -> ramp 8, edge 0x75=117 red
    ==3 -> ramp 9, edge 0x92=146 green
    ==4 -> ramp 10, edge 0xff=255 blue
  0x3bd2a: edi := [esp+0x364] (THE RAMP), test, je 0x3be53  (ramp 0 => no fill)
  0x3bd3f: edx := [0x48c33] ; ramp<<8  -> fill MAP lookup (tPF-3d law
           screen := MAP[old], blocks at [0x48c33]+idx*0x100)
  0x3be39 -> fill run.

Consequence: the tPL-V1 law "edge colour = class" is only HALF the selector —
the SAME compares also pick the fill ramp. Ramp 0 exists (class 0 sets it) and
suppresses the fill entirely; class 0's OTHER branch value is ramp 7.
[verified: asm bytes above]

## F2 The +0x18b bit0 gate is an INTERACTIVE TOGGLE (to be confirmed F3)
tPF-3d banked: bit0 set at construction (ctor 0x3a7cf); sole interactive
writer `xor [eax+0x18b],0x1` at 0x3ae66; set/clear helper pair via 0x3ca85.
Hypothesis (a) from STATE.md (ramp becomes live once armed) predicts 0x3ae66
fires on the select/arm path. NEXT: read context of 0x3ae66 + 0x3ca85.

## F3 THREE overrides exist in the paint body, not two (asm 0x3bbd6..0x3c148)
Read 0x3bbd6..0x3be53 + 0x3be53..0x3c148 in full (work/t198_planwin.asm lines
1265-1493). Per cell the body can apply:

 (1) RAMP FILL + EDGE COLOUR — one selector, two outputs (see F1). Gate
     +0x18b bit0. NOTE the class-0 arm sets ramp 7 AND edge 0; the DEFAULT arm
     is ramp 13 (esi=0xd) with edge 12 (edi=0xc) — so tPL-V1's "default 12
     white" was the EDGE half only. [verified asm]
 (2) 0x3be53 SELECT-CELL OVERRIDE: reads widget WORD [+0xac] and BYTE [+0xab]:
       if WORD[+0xac] == [esp+0x330](cell idx) AND BYTE[+0xab]==0xff AND
          BYTE[esp+0x37c]==cl(=0xff)   -> draw the 4 diamond edges via
          0x5bf71 with palette CONSTANT 0x96 = 150 (push $0x96 at 0x3bea5)
       else fall through.
     0x3bed1: if BYTE[esp+0x37c] != 0xff -> 0x3c148 (skip normal path); and the
     class byte's bit3 (rock, 0x8) is tested at 0x3bee4 on the way.
 (3) 0x3bf01..0x3c0cf: builds text via 0x3c8b0 + 0x1fc34, gated on
     [DAT_0043508 + 0x52] == cell idx, with a second read of DAT+0x50 scaled
     *0x22 (0x3bf67) — a per-cell readout/label path, not a fill.

## F4 (a) vs (b) DECIDED: it is (b) — a distinct override, and the (a)
## hypothesis is REFUTED by the per-cell prologue (asm 0x3c274..0x3c335)
Per-cell prologue (executed BEFORE the +0x18b gate at 0x3bbc3):
  0x3c2aa/0x3c2c5  [esp+0x37c] := BYTE[rec+1]   (the cell's CLASS byte)
                     [esp+0x374] := BYTE[rec+0]  (WORD-zero-extended)
  0x3c2d3          edx := DAT_0043508 (the PLANET/command object — the same
                     record whose triple income-law.md S13.5 names +0xab
                     pending item / +0xac chosen slot / +0xae cargo slot)
  0x3c2da          call 0x3830c          <- the documented ITEM LEGALITY fn
  0x3c2f1          if WORD[widget+0xac] != cellIdx -> jmp 0x3bbc3  (normal path)
  0x3c2ff          if BYTE[widget+0xab] != 0xff   -> jmp 0x3bbc3  (an order is
                     ALREADY armed on this cell -> normal path)
  0x3c30f          if [esp+0x37c] != 0xff         -> jmp 0x3bbc3
  0x3c318          if legality != -1              -> jmp 0x3bbc3
  0x3c32d          call 0x61770(0x4850c, 4, &poly)   then FALL THROUGH into
                     the override at 0x3be53.
So the RAMP SELECTOR at 0x3bbd6 is gated ONLY by +0x18b bit0 and never by the
selection state: hypothesis (a) ("the grey ramp becomes live once a project is
armed") is FALSE. The grey is the separate override. [verified asm]

## F5 THE GREY OVERRIDE ITSELF (0x3be53..0x3becf) — shape and colour
Same triple re-tested at 0x3be5c..0x3be79 (widget WORD[+0xac] == cellIdx,
BYTE[+0xab] == 0xff, [esp+0x37c] == cl). At 0x3bea5 it pushes the CONSTANT
$0x96 (=150) as the colour and calls 0x5bf71 four times (esi=0..3) over the
cell's precomputed diamond-edge table at [esp+0x260+i*0x18] (x,y pairs).
=> The selected cell gets its DIAMOND OUTLINE repainted in palette index 150.
   It is an OUTLINE override, not a fill override. The tile FILL stays the
   cited uniform 0x96=150 from t421/tPL-V1 — so vendor "grey on select" is
   grey-on-grey-adjacent: the outline that is normally class-coloured
   (black/red/green/blue/white, F1) becomes pal 150.
[verified asm 0x3be53..0x3becf]

## F6 The gate has an ILLEGALITY arm (0x3bed1) — read carefully
  0x3bed1: if BYTE[esp+0x37c] != 0xff -> jmp 0x3bef1 (skip override entirely)
  0x3bee4: and $0x8, class  /  je 0x3c148            (rock-flagged class)
  i.e. the override region is ENTERED when the cell class byte is 0xff
  (no terrain) or when class&8 (rock). F4's prologue reaches 0x3be53 only on
  the legality==-1 arm; the 0x3bed1 fall-through is the second way in.
  OPEN (F7): which combination the UI actually shows while a BUILD pick is
  pending, and whether widget+0xab/+0xac are the BUILD-popup's own fields
  rather than the planet object's. The widget base here is %ebp (a widget
  object), and 0x3c2d3 loads DAT_0043508 into edx purely as the 0x3830c arg —
  so WORD[widget+0xac] and BYTE[widget+0xab] are the WIDGET's copies.

## F7 widget +0xab/+0xac semantics MEASURED FROM THE PAINT BODY (0x3ba6d..0x3bace)
```
3ba6d mov $0xffff,[esp+0x36c]                       ; HILITE var := none
3ba72 mov 0xab(%ebp),%ah                            ; ah = pending ITEM byte
3ba7f cmp $0xff,%ah / je 0x3bace                    ; no item -> HILITE stays 0xffff
3ba84 movl $0xfffe,[esp+0x36c]                      ; item pending, no valid target
3ba91 mov 0xac(%ebp),%bx / cmp $0xffff / jge 0x3bace; chosen cell must be real
3baa0 mov 0x43508,%eax / mov 0x10(%eax),%ecx        ; ecx = planet cell array
3baa8 cmpb $0xff,0x1(%ecx,%ebx,4) / jne 0x3bace     ; ITS CLASS BYTE must be 0xff
3bab1 mov 0xab(%ebp),%dl / call 0x3830c             ; legality(item=+0xab, cell=+0xac)
3babe test %eax / je 0x3bace                        ; must be LEGAL
3bac7 mov 0xac(%ebp),[esp+0x36c]                    ; HILITE := the chosen cell
```
=> [esp+0x36c] is a FOUR-STATE per-paint HILITE variable: 0xffff = no item
pending / 0xfffe = item pending but the target is not paintable / <0xffff =
the chosen cell, legal. Cell records are stride 4: BYTE[+0] (-> [esp+0x374])
and BYTE[+1] CLASS (-> [esp+0x37c]); cell array = [planet+0x10]. [verified asm]

## F8 The selected-cell override requires NO pending item (0x3c29c..0x3c335)
Prologue per cell: [esp+0x37c]:=class, [esp+0x374]:=BYTE[rec+0], then
`call 0x3830c` with edx := **$0xff** (set at 0x3c2c7 AFTER the record load —
the ITEM arg is the literal "no item", so this is cell-buildability, not
item legality). Four guards, each `jne 0x3bbc3` (normal paint path):
widget+0xac != cellIdx / widget+0xab != 0xff / class != 0xff / result != -1.
Passing all four -> 0x61770 clip-rect then jmp 0x3be53 = the pal-0x96
full-diamond EDGE override. NOTE the ramp/edge selector at 0x3bbd6 is NOT
gated by selection at all (F4), so the override is ADDITIVE. [verified asm]

## F9 THE GREY IS A TRANSLATION-TABLE SWAP, not a colour constant (0x3bf2f..0x3c0cf)
Inside the DAT_0043508+0x52 == cellIdx gate (0x3bf46), per cell:
```
3bf5b call 0x61770(0x4850c, 4, [esp+0x260])      ; clip to THIS cell's diamond
3bf67 mov DAT+0x50,%si ; imul $0x22              ; hover-x * 34
3bf78 call 0x394d8(edi=idx, edx=hoverx*34)       ; -> pixel/index
3bfa2 mov $0xf2,%al                             ; DEFAULT pen = pal 242
3bfa4 cmp %ebx,%edx / 3bfa8 mov $0x96,%al       ; cellIdx==widget+0xac -> pal 150
3bfac mov $0x100,%ebx ; lea 0x100(%esp),%eax ; call 0x76e30(al)   ; BUILD a
                                                   ; 256-entry table from the pen
3bfc7 call 0x5cf77([esp+0x100])                  ; INSTALL it as surface table
3bff7 call 0x5cf96(0x4850c, idx, y, x, [esp+0x338])
3c01c movsl x5                                 ; snapshot the 20B vertex table
3c033 cmp widget+0xac, cellIdx / jne 0x3c090
  SELECTED: 3c03e eax := [0x48c33] + 0x1500 ; 3c049 call 0x5cf77(eax)
            -> re-INSTALL translation BLOCK index 21, then 0x5cf96 blit
  OTHER:    3c0c2 call 0x5caac(...)             -> plain blit, current table
```
LAW [verified asm]: the SELECTED cell's overlay is painted through translation
BLOCK 21 of the [0x48c33]+idx*0x100 family (the same family tPF-3d measured for
ramps 0/7/8/9/10/13), while every other cell keeps the ambient table. So
"grey on select" = a per-cell COLOUR-TRANSLATION override, and the two pen
constants 0x96/0xf2 feed the table BUILD (0x76e30), not a direct fill.
This supersedes F5's "edge override" reading for the grey question: the
0x3be53 pal-0x96 line call is the diamond EDGE, this block is the FILL.
OPEN: what block 21 actually maps to. If it is a grey ramp, the law is
confirmed numerically. NEXT: measure [0x48c33]+21*0x100 from banked saves and
compare against the banked grey ramps 7..13.

## F9b CORRECTION to F9 (jump targets re-read; 0x3bf46 -> 0x3c0cf not 0x3c148)
The DAT+0x52 gate at 0x3bf46 falls THROUGH (cell == DAT_0043508+0x52) into
0x3bf4c..0x3c08b and `jne`s to 0x3c0cf otherwise. Re-scoped reading:
```
FALL-THROUGH arm (cell == DAT+0x52):
  3bf5b 0x61770(0x4850c,4,[esp+0x260])        ; clip to this cell's diamond
  3bf67 x := DAT+0x50 * 0x22 ; 3bf78 0x394d8(idx, x) -> [esp+0x360]
  3bfa2 al := 0xf2  (pal 242)
  3bfa4 if idx == widget WORD[+0xac]: 3bfa8 al := 0x96 (pal 150)   <-- SELECTION
  3bfac ebx := 0x100 ; eax := esp+0x100 ; 3bfba call 0x76e30(al)    ; BUILD
  3bfc7 call 0x5cf77(esp+0x100)                                    ; INSTALL
  3bff7 call 0x5cf96(0x4850c, idx, y, x, [esp+0x338])
  3c01c movsl x5 -> [esp+0x2d4]                                    ; vertex snapshot
  3c033 if idx == widget WORD[+0xac]:
           3c03e eax := [0x48c33] + 0x1500 ; 3c049 call 0x5cf77(eax) ; INSTALL #2
           3c083 call 0x5cf96(... [esp+0x2e4] ...)
        else 3c0c2 call 0x5caac(0x4850c, idx, y, x, [esp+0x2e4])    ; no install
  3c08b jmp 0x3c1b3
OTHER arm (0x3c0cf): edx := DAT+0x50 ; if idx == widget+0xac -> install
  [0x48c33]+0x1500 via 0x5cf77 + 0x5cf96 ; else plain 0x5cf96.
```
=> TWO selection-gated sites, both in the same shape: the SELECTED cell gets
`0x5cf77([0x48c33] + 0x1500)` (install table block at byte offset 0x1500 ==
index 21) immediately before its blit; every other cell gets the plain blit.
Plus a selection-gated PEN byte (0x96 vs 0xf2) fed to table-builder 0x76e30.
0x5cf77 = "install/set surface translation table" (callee of both the build
result and the +0x1500 block); 0x5cf96 = blit-with-current-table; 0x5caac =
blit variant WITHOUT install. [verified asm; callee roles inferred from the
call/return shape and the tPF-3d map law]

## F10 Prediction to test
If block 21 is the grey law, TABLE21 should be a many-to-one map collapsing
toward grey/near-neutral entries, and should be BYTE-STABLE across banked
saves the way ramps {0,1,7,8,9,10,13} are (tPF-3d F16, 60/60). Measuring with
scripts/tPF3d_ramp_runtime.py extended to idx 21 (+ control idx 22,20 and the
0x96/0xf2 rows).

## F11 MECHANISM CLOSED — the grey is a STICKY GLOBAL TRANSLATION-TABLE SWAP
Callee body (work/t91_code_disasm.txt:87992, bytes self-verified against
work/ascend_restored.bin @0x5cf77 == 558bec53565706fc1e078b7508bf08830000
b940000000f3a5075f5e5bc9c3):
```
0x5cf77(arg1):  esi := arg1 ; edi := 0x8308 ; ecx := 0x40
                rep movs DWORD PTR es:[edi], DWORD PTR ds:[esi]   ; 256 BYTES
```
So 0x5cf77 is NOT a draw call and NOT a palette update (t427's "palette
update" label is WRONG — corrected here): it copies a 256-byte translation
table into the STATIC buffer ds:0x8308, which is exactly where the blitters
read their map — 14 sites `mov al, BYTE PTR [eax+0x8308]` inside 0x5d1c1..
0x5e5b9 (the 0x5cf96 / 0x5caac family). [verified asm]

=> LAW: `screen := ACTIVE_MAP[old]` with ACTIVE_MAP = ds:0x8308, and the
   planet tile painter SWAPS that map per cell:
     every cell:  0x5cf77(build(0x76e30, pen 0xf2 or 0x96))
     SELECTED cell additionally: 0x5cf77([ds:0x48c33] + 0x1500)  (= table 21)
   The swap is GLOBAL and STICKY (a static buffer, no save/restore) — so the
   selected cell's blit runs through table 21 and nothing re-installs it
   before that cell's 0x5cf96. [verified asm + F9b]

## F12 TABLE 21 MEASURED FROM BANKED SAVES (scripts/tSELGREY_block21.py)
40 saves (bank-play-20261111-t377 + bank-t1086-preplay), every save
self-verifies (dims 639/479/640/480 + 'DATA'), [ds:0x48c33] == 0xfcdc7c in
all of them, and blocks 20/21/22 + the seven tPF-3d ramp slots each hash to
ONE variant across 40/40 saves. [verified measurement]

  idx 21 (SELECT): 87 distinct outputs, grey_frac 0.258, row[0x96]=150,
                   row[0xf2]=193
  idx 20 (ctrl):    4 distinct, grey_frac 0.996   <- a near-flat grey block
  idx 22 (ctrl):   20 distinct, grey_frac 1.000   <- a pure grey RAMP
  idx 0: 39 / 0.016   idx 1: 252 / 0.148 (identity-ish)
  idx 7: 103 / 0.305  idx 8: 92 / 0.059  idx 9: 80 / 0.031
  idx 10: 83 / 0.102  idx 13: 112 / 0.203
(grey_frac = fraction of the 256 mapped outputs whose game.pal entry has
channel spread max-min <= 8; printed by the script, not retyped.)

## F13 0x76e30 IS A BYTE-FILL, NOT A MAP BUILDER (bytes 0x76e30..0x76e47)
`push eax; push ecx; mov dh,dl; shl edx,8; mov dl,dh; shl edx,8; mov dl,dh;
 mov ecx,ebx; call 0x7a0c0; pop ecx; pop eax; ret` — replicates the pen byte
across a 32-bit word and memsets ebx bytes at eax. So the callsite
0x3bfac..0x3bfc7 (pen al -> 0x76e30(esp+0x100, count 0x100) -> 0x5cf77(esp+0x100))
installs a FLAT table: every source index maps to the pen palette entry.
[verified bytes]

## F14 THE FULL SELECTED-CELL LAW, RECONCILED (0x3bf2f..0x3c118)
Gate: cellIdx == BYTE[DAT_0043508+0x52] (the single cell the UI is currently
pointing at; DAT+0x50 is its companion coordinate, scaled *0x22 = the 34-px
tile pitch at 0x3bf6e). For that ONE cell:
  pen := 0xf2 (pal 242);  if cellIdx == widget WORD[+0xac] then pen := 0x96
  install flat-table(pen)  -> BLIT #1 0x5cf96
  if cellIdx == widget WORD[+0xac]:
        install TABLE21 = [ds:0x48c33]+0x1500  -> BLIT #2 0x5cf96   (0x3c03e)
  else  plain blit 0x5caac                                          (0x3c0c2)
The other arm (cellIdx != DAT+0x52) at 0x3c0cf does the SAME table-21 install
whenever cellIdx == widget+0xac, else a plain blit. So BOTH arms agree:
  **SELECTED cell => its blit runs through translation TABLE 21.**
[verified asm]

## F15 WHAT TABLE 21 DOES (measured, 40/40 saves stable, F12)
  21[150] = 150  (pal (4,17,19) unchanged)
  21[242] = 193  ((3,8,12) -> (4,14,17): BRIGHTER)
  87 distinct outputs; 256/256 entries differ from block 20; 255/256 differ
  from block 22. Neighbour blocks are degenerate: idx20 has 4 outputs
  {14,15,79,87} (all near-grey, grey_frac .996), idx22 has 20 outputs and is
  grey_frac 1.000 (a pure grey ramp).
=> TABLE 21 is NOT a grey collapse. It is a BRIGHTEN/highlight map on the
teal planet family. The "grey" the user reports is therefore NOT table 21
alone; the visible change on select is (pen 0xf2 -> 0x96) PLUS the table-21
brighten, on a base plate that is itself dark teal.
UNRESOLVED (honest): whether the user's "grey" == this vendor highlight, or a
DIFFERENT vendor affordance the paint body does not contain (e.g. the BUILD
popup's own widget). The paint body 0x3b900..0x3c700 contains NO grey-ramp
fill gated by selection: the ramp selector 0x3bbd6 is gated only by +0x18b
bit0 (F4), and the only selection-gated colour constants in the whole body
are 0x96/0xf2 (F14) — the grey ramps 7..13 are class-gated, not select-gated.

## F16 INSTALL-SITE CENSUS (bounds F11's "sticky" claim)
`call 0x5cf77/0x5caac/0x5cf96/0x76e30` inside work/t198_planwin.asm — 24 sites.
Inside the TILE LOOP (0x3bb19..0x3c335) only four matter:
  0x3bfc7 0x5cf77(flat flat-table(pen))   [only on the DAT+0x52 arm]
  0x3bffc 0x5cf96 blit #1
  0x3c049 / 0x3c0e7 0x5cf77(TABLE21)  + 0x3c083 / 0x3c110 0x5cf96 blit
  0x3c0c2 0x5caac plain blit (non-pointing, not-selected)
=> REFINEMENT of F11: within one cell the order is install-then-blit (so the
   selected cell's blit definitely uses TABLE21 — the law stands), but because
   ds:0x8308 is a STATIC global with no save/restore, the ambient table LEAKS
   to subsequent cells that take the plain-blit arm (they inherit whatever the
   pointing cell left behind). Six further 0x5cf77 sites live OUTSIDE the tile
   loop (0x3c6bd, 0x3c761, 0x3cc6b, ...) in the gauge/planlist painters, so the
   ambient at loop entry is not a fixed value either. [verified census]

## CONCLUSION (tSEL-GREY) — HONEST NEGATIVE
The assignment's premise ("the vendor greys the selected tile; find that
branch") is REFUTED by the derivation in F4/F14/F15: the tile paint body has
exactly ONE selection-gated colour channel and it BRIGHTENS (pen 0xf2 -> 0x96
plus TABLE21, whose 242 -> 193 mapping is a lightening on the teal family).
The grey ramps are CLASS-gated. No rewrite code was shipped this iteration,
because implementing "grey" would ADD non-vendor behaviour, which strict-close
and the user's standing law ("derive from RE, not description") forbid.
RULING ROW ADDED the same iteration per the BLOCKED.md page law: q8
"ADJ D38-1 selected tile" (vendor-brighten / grey-as-asked / both / defer),
sheet regenerated 19,188 B and SERVED LIVE (q0..q8 verified in the served
bytes, port 8613, no restart).
