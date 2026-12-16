# t631-SHIPLISTALIGN — WIP (orbital build-list Ship-row alignment)

Task (STATE.md NEXT ACTION, user-reported t631 note): in the vendor PLANLIST
(planet build list) the Ship row's art sits at the row's LEFT art column with
the label to the right of the art, like every other row; the rewrite indents
the Ship art and floats its label mid-row. Witness
work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png
(left half = vendor, right half = rewrite; mtime 2026-12-14 01:28).

## F1 WITNESS CALIBRATION (VERIFIED, scripts/t631SHIPLISTALIGN_measure2.py)
The vendor half's PLANLIST frame LIGHT tan line (116,102,88) spans img
x155..667, y154..537 == windows.txt PLANLIST guest rect 120,120..520,420
(400x300 guest px) -> scale (667-155)/400 = 1.2800 img px per guest px.
Rewrite half frame verticals img x969 (y138..546) and x1492 (y142..537) for
the same logical rect kProjectListRect{120,120,520,420}
(rewrite/src/ui/planetview.h:185) -> scale 522/400 = 1.3050.
Row pitch: teal hover band img rows 248..339 = 92 img px = 71.9 guest px
(the port's kProjectRowPitch = 72 agrees).

## F2 MEASURED GEOMETRY, guest px relative to each panel's LEFT edge
(scripts/t631SHIPLISTALIGN_measure12.py vendor / measure10.py both halves;
teal band excluded from ink; runs merged at 2 px; LABEL = the near-white run)

VENDOR (scale 1.28)                 | REWRITE (scale 1.305)
row0 Shipyard    art  12.5..79.7 w67.2 |  art 12.3..78.2  w65.9  label 86.6
                 label 96.9             |
row1 Ship        art  -0.8..25.8 w26.6 |  art 34.5..61.3  w26.8  label 86.6
                 label 56.2             |
row2 Orb Shield  art  14.8..75.0 w60.2 |  art 12.3..78.2  w65.9  label 86.6
   (rewrite: Docks)  label 94.5         |
row3 Orb Missile art  11.7..78.9 w67.2 |  art 18.4..75.1  w56.7  label 86.6
   (rewrite: Cloaker) label 95.3        |

READ OF THE DEFECT (measured, not inferred):
 - The two halves AGREE on the structure rows to within ~2 px of art extent
   (12.5/14.8/11.7 vs 12.3/12.3/18.4) — the structure arm is right.
 - The Ship ROW art WIDTH agrees (26.6 vendor vs 26.8 rewrite) — the 0.5
   scale is right; only its POSITION is wrong: the port draws it 35 px too
   far RIGHT (34.5 vs -0.8) and its label 30 px too far right (86.6 vs 56.2).
 - The vendor's Ship sprite starts at panel-relative x = -0.8, i.e. AT/just
   outside the panel's inner left edge, while structure art starts ~+12.
   The vendor's Ship LABEL (56.2) is LEFT of the structure labels (94..97).
 - The rewrite puts EVERY label at the same x (86.6) because ui.cpp computes
   nameX from the record width; the vendor does not (96.9/94.5/95.3/56.2).

## F3 VENDOR ROW-ART ANCHOR LAW (VERIFIED from the shape records + F2)
planitem.shp record bbox quads (scripts/t631SHIPLISTALIGN_bbox.py, the
port's own record law rewrite/src/formats/shp.cpp:176-178 — L=rd32s(b_off),
width = rd32s(b_off+8) - L + 1): rec1 L=-34 T=-4 R=33 B=33 -> plane 68x38;
rec2 L=-34 T=-9 R=33 -> 68x43; rec3 L=-34 T=-1 R=33 -> 68x35. So EVERY
planitem record has L=-34 and R=+33.
blitShapeScaleF's law (rewrite/src/ui/ui_internal.h:66 + vendortext.cpp:226
-230, research.md S9(a)/(c)): dest.x = anchor.x + round(scale*rec.left).
With the port's structure-arm anchor lr.x0+12 and scale 1: dest.x =
anchor-34 == panel_left+12 -> anchor = panel_left+46, and the drawn plane
spans panel_left+12 .. panel_left+79 — EXACTLY the measured vendor structure
extent 12.5..79.7 (F2). So the vendor's row art anchor is panel_left+46 and
the structure arm needs NO change.

## F4 THE SHIP ARM IS THE ONLY PER-ITEM BRANCH IN THE VENDOR PAINTER
Region 0x3cf00..0x3d22b (restored image, obj0; roles: TRIGGER = the PLBUILD
widget's paint path, PREDICATE 0x3d045 `cmp byte [esp+0x68],0xff`, RESOLVER
the art+label emit):
 - 0x3c84c (item branch) / 0x3c8b0 (orbital branch) BOTH write the shape
   selector pair (libSel@[esi], recIdx@[ecx]); only item 23 swaps libSel to
   WORD[2*owner + 0x6fd60] and forces recIdx 0 (0x3c88e..0x3c8a6).
 - 0x3d087 `mov edi,0x10000` then 0x3d08c `cmp bl,0x17` / 0x3d091
   `mov edi,0x8000` — the ONLY per-item variation in the whole painter is
   the Ship's 16.16 scale 0.5. Nothing else in the painter branches per item,
   so the vendor has NO separate label column for the Ship row: the label x
   comes out of the same record+scale arithmetic as every other row.
 - smship00.shp rec0 bbox L=-39 T=-20 R=41 B=30 -> plane 81x51; smship19
   rec0 L=-27 T=-17 R=32 B=9 -> plane 60x27 (the witness race is 19 per the
   banked corpus; tPF-4 logged 'ship row file 19 scale 0.5').
   AT SCALE 0.5 with anchor panel_left+46: smship19 rec0 dest.x =
   46 + 0.5*(-27) = 32.5, width 0.5*60 = 30 -> spans 32.5..62.5.
   MEASURED rewrite Ship art 34.5..61.3 — the PORT reproduces exactly this.
   MEASURED vendor Ship art -0.8..25.8 — 33 px LEFT of it.
   => THE PORT'S SHIP ART MATCHES THE OBVIOUS READING OF 0x3d08c AND STILL
      DOES NOT MATCH THE VENDOR. The vendor's ship row therefore uses a
      DIFFERENT ANCHOR or a different record/scale than the strip painter's
      0.5-of-smship-rec0 reading. NOT PINNED — named residue R1 below.

## F5 WHAT IS AND IS NOT ESTABLISHED
ESTABLISHED (measurement, F2): the defect's magnitude and direction — Ship
row art 35 px too far right, label 30 px too far right; widths already right;
structure rows already right.
ESTABLISHED (disasm, F4): the vendor has no per-item label column; the only
per-item branch is the item-23 lib/rec swap and the 0.5 scale.
NOT ESTABLISHED: the vendor's Ship-row anchor. The 0x3cf00 region is the
PLBUILD STRIP painter (the "Ship / N days until completion" panel), NOT the
4-row list. The list's per-row painter is a virtual at [widget+0x8fa]
(called 0x32a9c by the TYPE-10 list painter 0x32950; the setter is 0x33456
`mov eax,eax / mov [eax+0x8fa],edx / ret`, which has NO direct E8 caller —
it is reached through a function-pointer table not yet located).
R1 (residue): locate the +0x8fa installer to read the list's real per-row
art/label emit. scripts/t631SHIPLISTALIGN_find_rowpainter.py scans the image
for the 0x33456 dword to find that table.

## F6 THE PLANLIST ROW CALLBACK IS INSTALLED IN THE FILL HANDLER (VERIFIED)
FUN_00033458 (0x33456 `mov eax,eax` / 0x33458 `mov [eax+0x8fa],edx` / ret) is
the SOLE writer of widget+0x8fa — the per-row callback the generic TYPE-10
list painter 0x32950 invokes per row at 0x32a9c (`mov eax,esp` then
`call dword [esi+0x8fa]`, tFLEETROW-BITE law). 20 call sites exist
(scripts/t631SHIPLISTALIGN_rowcb.py). THE PLANLIST'S OWN SITE IS 0x3b743 —
inside fn 0x3aa0a, the msg-51 fill handler documented in planets-ui.md S15
(surrounded by the fill loop: `cmp byte [ebp-0xc],5 / je` skip-item-5 at
0x3b76a/0x3b76e and the checker call 0x3830c at 0x3b786, exactly the S15
fill law). The install block:
    3b71c  mov edx, 0x25d4c          ; the row callback
    3b724  mov dword [eax+0xab], 0
    3b731  mov word [eax+0x8c9], 0x4b   ; ROW PITCH = 75
    3b73c  mov byte [eax+0xc6], 0xf2
    3b743  call 0x33458              ; [eax+0x8fa] = 0x25d4c
(the fleet precedent 0x51d86 writes 0x50d10 with pitch 0x6a=106 — same
shape, so the reading is the same law.)

## F7 VENDOR PLANLIST ROW PITCH IS 75, NOT 72 (MEASURED, port differs)
`mov word [eax+0x8c9],0x4b` @0x3b731 = pitch 75. The panel is 300 guest px
tall (windows.txt PLANLIST 120,120..520,420) and 4 x 75 = 300 EXACTLY, so
four rows tile the panel edge-to-edge. The PORT uses kProjectRowPitch = 72
(rewrite/src/ui/planetview.h:192) which leaves 12 px of the 300 unused.
The witness's teal hover band measures 92 img px = 71.9 guest px, i.e. the
BAND is ~72 tall; whether the vendor's band is pitch-minus-3 or the pitch is
72 and the 0x4b is a different field is NOT settled — the tFLEETROW-BITE
precedent (0x51d72 writes 0x6a=106 == the measured fleet pitch 106) says
+0x8c9 IS the pitch, so 75 is the better reading. NAMED RESIDUE R2.

## F8 THE CALLBACK BODY IS NOT YET READ (honest negative, R1)
Linear disassembly at 0x25d4c/0x25d52 (capstone, restored image) opens with
a struct-validation prologue (`cmp dword [esp+0x1a0],0x1d72` etc. reporting
via the 0x2a428 error reporter) and then table loads through 0x20b44 with
strides 0x60/0x7b/0x162/0x1ee — game-data table strides, NOT row drawing.
Across 0x25d52..0x26400 there is NO call to the shape blitters (0x5caac /
0x5cf96 / 0x5d5a1) nor the text fn 0x2fb38. So either 0x25d4c is a
data-refresh callback and the PLANLIST row painter comes from the widget
CLASS default (class descriptor 0x5c70 is a packed descriptor, not a plain
vtable — 0x5c70+0x8fa reads 0x70100700, not a code pointer), or the painter
is reached through a dispatch not yet decoded. THE ART/LABEL X LAW IS
THEREFORE STILL UNMEASURED. Do not "fix" the Ship arm from a guess.

## F9 DECISION THIS ITERATION
No code change. The defect is MEASURED and BOUNDED (F2: Ship-row art 35 px
too far right, label 30 px too far right; art WIDTH and the three structure
rows already agree with the vendor within ~2 px), the candidate law from the
strip painter is REFUTED as the source (F4), and the vendor's row painter is
NARROWED from "unknown" to "0x25d4c installed at 0x3b743, or the class
default behind descriptor 0x5c70" (F6/F8). Strict-close applies: no row
closes this iteration. NEXT: read 0x25d4c from its real entry (walk in from
the generic loop's call convention eax=esp/dl=row/ecx=selected rather than a
linear sweep), or dump the PLANLIST widget instance's +0x8fa from a save to
see which address is live; either settles which code draws the row.

## F10 THE F8 NEGATIVE WAS A RESTORED-IMAGE FIXUP ARTIFACT: THE REAL ROW PAINTER IS 0x3a8fc (VERIFIED, t631-SHIPLISTALIGN-B 2026-12-16)

F8's honest negative ("0x25d4c is a data refresh, not a painter") was an
artifact of the RESTORED IMAGE, not of the vendor. Measured live
(scripts/t631SHIPLISTALIGN_a3c_scan.py + a3d_widgets.py, saves 41/46/60,
all unanimous):

    payload 0x3b718 file: ff 8b 45 e8 ba 4c 5d 02 00   (mov edx,0x25d4c)
    payload 0x3b718 live: ff 8b 45 e8 ba 4c 9d 1f 00   (mov edx,0x1f9d4c)

    live imm 0x1f9d4c  ->  d = rv - P0 = 0x1f9d4c - 0x1bf450 = 0x3a8fc
    (P0 = B - 0x88, B = 0x1bf4d8 anchor base, pointer law docs/re/r1-savestate.md)

THE GENERAL LAW THIS ESTABLISHES (worth more than this one row):
  `scripts/r1_restore_sites.py` replaces ONLY **aligned** differing u32s
  ("payload with every IMAGE-CLASS differing ALIGNED u32 replaced by
  d = rv - P0"). A code immediate at an UNALIGNED offset is therefore NOT
  restored, and a linear disassembly of the restored image reads the
  UNRELOCATED value. 0x3b71d is 1 mod 4. The fixup_sites.tsv line at the
  ENCLOSING aligned site 0x3b71c (file_u32 0x25d4cba -> live 0x1f9d4cba,
  decoded 0x1f81586a, class heap/other) is this same unaligned fixup seen
  misaligned, which is why the census classified it as noise and the
  restore skipped it. Cross-check that proves the method: the FLEET
  installer's immediate at 0x51d7c IS 4-aligned, IS classified
  image-payload, IS restored (file 0x50d10 == live 0x210160 = P0+0x50d10),
  and the fleet painter 0x50d10 is what F6 said it is. So the restore is
  right on aligned sites and blind on unaligned ones.
  PITFALL FOR EVERY FUTURE READ: before trusting an immediate read out of
  work/ascend_restored.bin, check its offset mod 4; if unaligned, read the
  LIVE dword out of a save at B+offset and decode d = live - P0.

## F11 THE REAL PLANLIST ROW PAINTER 0x3a8fc (VERIFIED disasm, 122 bytes,
## fn 0x3a8fc size 122 per work/functions_full.tsv) — and it is the SHIP
## DEFECT'S LAW

Call convention matches the generic TYPE-10 list painter 0x32950's call site
0x32a9c `mov eax,esp / call [esi+0x8fa]` exactly (tFLEETROW-BITE law):
  eax = esp = the ROW RECT STRUCT {+0 surface, +4 x0, +8 y0, +0xc x1, +0x10 y1}
  edx = the row record pointer,  ecx = 0 / nonzero (selected)
Roles tagged per D46:
  PREDICATE 0x3a90b `test ecx,ecx` -> colour 0x96 (selected) else 0xf2,
    painted over the row rect by 0x3a916 call 0x5e940(eax=rect, eax=colour).
  PREDICATE 0x3a924 `cmp al,0xff / je 0x3a9c0` — an item byte of 0xff skips
    the ART entirely and falls through to the label.
  RESOLVER 0x3a94b `call 0x3c84c`  THE ITEM->SHAPE RESOLVER (dl = the row's
    item byte from [edi]); this is the same 0x3c84c the PLBUILD strip painter
    used (F4) — so the strip and the list resolve the shape identically.
  THE SCALE PREDICATE 0x3a954..0x3a95e:
        mov ebp,0x10000            ; 16.16 scale 1.0
        cmp dl,0x17                ; item 23 == Ship
        jne 0x3a963
        mov ebp,0x8000             ; Ship -> 16.16 scale 0.5
  SHAPE LOOKUP 0x3a97d `call 0x1fc34` with eax=0x9f10c (the same shape-lib
    base 0x50d10's fleet painter passes at 0x50d47) and the selector WORD
    from the resolver's pair; result eax = the shape record pointer.
  0x3a986 `mov eax,esi(rect) / mov edx,shape / call 0x2fed0`  <- THE ANCHOR
    LAW, still to be read (next step).
  ART BLIT 0x3a9b8 `call 0x5d5a1` (a shape blitter) with the arg block at
    esp: {+0 = result of 0x2fed0, +4 = 0, +8 = 0, +0xc = 0,
    +0x10 = shape selector dword, +0x14 = scale ebp, +0x18 = scale ebp,
    +0x1c = 0, +0x20 = 0, +0x24 = rect pointer}. BOTH scale slots carry the
    SAME ebp, so the Ship's 0.5 is UNIFORM x and y.
  LABEL 0x3a9d0..0x3a9fb: edx = item byte, name string = [0x73e40 +
    (item*5)*8 + 0xa] (stride 0x28 item table), rect is COPIED
    (5x movsd es:[edi=0x7d3aa], [esi]) into the scratch rect at 0x7d3aa,
    then 0x3a9e7 `mov edx,0x50` and `call 0x2fb38` (the text fn) with
    push 0xff / push -1 / push 1. So the label's x is NOT an independent
    column: it is the ROW RECT plus a constant x-offset 0x50 = 80, passed
    through the same text routine the strip uses.
  0x3a92c `mov edx,0x1e84; mov eax,0x7a35c; call 0x56d1c` = the window-
    registry lookup for pool string 0x1e84 (adjacent to 0x1e90 'PLANLIST' in
    the 0x84a40 string pool) — the PLANLIST's OWN record, used by 0x3c84c.

CONSEQUENCE FOR THE PORT (measured F2 vs this law): the vendor has ONE art
anchor law for every row type, computed from the row rect by 0x2fed0, and
ONE label offset (0x50) for every row type. The port instead hardcodes
`blitShapeScaleF(lr.x0+12, ..., 0.5)` and `nameX = lr.x0+12+width*0.5+14`
(ui.cpp ~:4970), which is why its Ship row lands 35 px right and its labels
all sit at one x. The fix must come from 0x2fed0's anchor arithmetic, which
is the next probe. NOT YET PINNED: 0x2fed0's arithmetic — no code change and
no row closes until it is measured.

## F11 THE +0x14bb0 CLASS: 71 UNALIGNED CODE IMMEDIATES ARE UNRELOCATED IN
## work/ascend_restored.bin (VERIFIED census, scripts/t631SHIPLISTALIGN_b2_delta.py)

Census over payload 0x1000..0x62000 comparing the restored image against the
LIVE save (46.sav, B=0x1bf4d8, P0=0x1bf450, unanimous anchor vote), keeping
only sites whose file value AND live-decoded value both land in the code
range:
  - 348 sites decode with delta 0 — all at offsets with off%4 == 0 (tautology:
    the restore wrote them as live-P0, so they agree by construction).
  - 71 sites decode with delta +0x14bb0 — ALL 71 at offsets with off%4 != 0
    (mod4 histogram: 28 at 2, 27 at 3, 16 at 1). Identical census in 41.sav,
    46.sav, 60.sav (same 71 sites, same 58 distinct targets), so it is a
    property of the build, not of a save.
  - DISCRIMINATOR H1 (true target = live-P0) vs H2 (true target = the stale
    file value, i.e. the base is off): H1 has a function PROLOGUE opcode
    (push reg / sub esp) at the target in 20/71 sites, H2 in 0/71. H1 reaches
    a `ret` within 200 bytes in 41/71. The PLANLIST site 0x3b71d is in this
    class: H1 target 0x3a8fc begins `push esi / push edi / push ebp /
    sub esp,0x14` — a real prologue — while the file value 0x25d4c begins
    `and byte [eax],al` (padding).
  - So for UNALIGNED immediates the RESTORED IMAGE IS STALE and the live save
    is the authority. This is the mechanism behind F8's false negative, and it
    is a GENERAL PITFALL: any prior finding that cites an immediate read out of
    the restored image at an offset with off%4 != 0 is suspect until re-read
    from a save. 58 distinct targets are affected; 20 of them are callback
    targets of `mov r32,imm` (the +0x8fa installer class among them).
  - NOTE the data immediates in the same painter confirm the +0x242000 obj1
    base law rather than contradicting it: live 0x243e84 = 0x242000+0x1e84
    (the pool string the file shows as 0x1e84), live 0x2bc35c = 0x242000+
    0x7a35c (the window registry), live 0x2e110c = 0x242000+0x9f10c (the shape
    lib), live 0x2b5e40 = 0x242000+0x73e40 (the item-name table), live
    0x2bf3aa = 0x242000+0x7d3aa. Only the CODE-pointer immediates carry the
    +0x14bb0 delta, because they point into the RELOCATED CODE SEGMENT, which
    at runtime sits at P0+0x14bb0 relative to the payload file offset the
    linker recorded. (The 348 aligned sites were already corrected by the
    restore; this is the same relocation, uncorrected at unaligned offsets.)

## F12 H1 CONFIRMED INDEPENDENTLY: the TYPE-10 ctor's default row painter is
## 0x32498, read out of a live widget (closes the H1/H2 question)

The census (F11) lists the ctor-default install site 0x32613 in the +0x14bb0
class: file edx = 0x1d8e8, live edx = 0x1f18e8 -> d = 0x32498 (verified in
41/46/60.sav). Independently, scripts/t631SHIPLISTALIGN_b4_widgets.py scans
every save for the TYPE-10 ctor's field signature (+0xc4=0x31 +0xc5=0xf2
+0xc6=00, from 0x32589/0x32596/0x3259f) and reads +0x8fa at each hit: in
46.sav ten objects match and EVERY one reads +0x8fa = 0x1f18e8 = ctor default
0x32498, pitch (+0x8c9) = 14. One of them is the PLANLIST record itself
(member 0xfe689c, magic 0x12345678 at +0, name "PLANLIST" at +0x20, windows.txt
rect 120,120..520,420 at +8, +0xc5=0xf2 — scripts/t631SHIPLISTALIGN_a3b_widget
.py). Two independent routes (live install-site immediate, live widget field)
agree, so H1 is settled: LIVE-P0 is the truth for unaligned immediates.

HONEST NEGATIVE (do not read F12 as witnessing the install): the PLANLIST
record in these 20 saves holds the CTOR DEFAULT 0x32498 and pitch 14, NOT the
msg-51 install's 0x3a8fc / pitch 75. So the install at 0x3b743 is UNWITNESSED
in the captured sittings — either the msg-51 fill never ran in them (the
planet build list was never opened, or PLBUILD never sent msg 51; S15 says the
fill runs only when PLBUILD sends SENDPARAM1 1), or the object the fill
handler writes is the 0x56d1c lookup result for pool string 0x1e90, which this
scan has not been shown to be the same allocation as the registry record. The
install law therefore rests on the CODE (F6 + the live immediate at 0x3b71d),
not on a runtime witness, and R2 (pitch 75 vs the 71.9-px measured band)
stays open on exactly that ground. A capture with the planet build list OPEN
would settle it; that is the cheapest remaining witness.
COROLLARY — A LANDED FINDING IS CORRECTED: docs/re/_wip_tSHIPYARD4b.md F2
states "The TYPE-10 ctor's field init 0x32546 installs the GENERIC painter
0x1d8e8 (0x32612 mov edx,0x1d8e8 / 0x3262a call 0x33458)". The 0x1d8e8 is the
UNRELOCATED image value; the live installed default is 0x32498. The same F2
cites GIZLIST's override 0x4df8a edx=0x4d6c4 and the fleet's 0x51d86
edx=0x50d10 — BOTH of those sites are 4-ALIGNED (0x4df80, 0x51d7c) and are NOT
in the +0x14bb0 class, so those two values stand unchanged (verified: the
fleet immediate reads live 0x210160 = P0+0x50d10 exactly).

## F13 THE REAL PLANLIST ROW PAINTER 0x3a8fc — FLOW MAP (read from LIVE bytes,
## scripts/t631SHIPLISTALIGN_b3_livepaint.py; 122 bytes, fn start 0x3a880+124)

Call convention matches the generic list painter's call site 0x32a9c
(`mov eax,esp / call [esi+0x8fa]`): eax = the ROW RECT STRUCT
{+0 surface, +4 win.x0+1, +8 win.y0+1, +0xc win.x1-1(-scrollbar), +0x10 this
row's bottom y}, edx = the row record pointer, ecx = selected flag.
D46 ROLES, every address live-verified (the restored image disagrees at 16
byte offsets inside this function — 12 of them unaligned immediates):
  PREDICATE 0x3a90b `test ecx,ecx` -> colour 0x96 selected else 0xf2,
    painted over the whole row rect by 0x3a916 call 0x5e940(eax=rect,
    edx=colour). This is the hover/selection band.
  PREDICATE 0x3a924 `cmp byte [edi],0xff / je 0x3a9c0` — a row record whose
    item byte is 0xff draws NO art and jumps straight to the label.
  0x3a93c call 0x56d1c — registry lookup of pool string 0x1e84 (live
    0x243e84), the PLANLIST's own record, for the resolver's use.
  RESOLVER 0x3a94b call 0x3c84c(eax=record, dl=item byte, ebx=&out) — the
    SAME item->shape resolver the PLBUILD strip painter uses (F4), writing the
    selector WORD to [esp+0xc]. So strip and list resolve art identically.
  PREDICATE 0x3a954..0x3a95e THE SCALE LAW, live bytes:
        mov ebp,0x10000 ; cmp dl,0x17 ; jne +7 ; mov ebp,0x8000
    i.e. 16.16 scale 1.0 for every item EXCEPT item 23 (Ship) = 0.5. Same law
    F4 read off the strip painter, now confirmed at the LIST painter with live
    bytes. ebp goes to BOTH scale args (0x3a98d/0x3a98e push ebp twice), so
    the Ship's 0.5 is uniform x and y — matches the measured width agree
    (F2: vendor 26.6 vs port 26.8 px).
  ANCHOR 0x3a986 call 0x2fed0(eax=row rect, edx=shape record from 0x1fc34,
    ebx/ecx/stack = the selector + out pointers) -> writes two OUT params:
    [out_x] and [out_y]. Read LIVE (0x2fed0..0x2ff81, live bytes): it calls
    0x5e14d to get the shape's scaled/clipped bbox, then computes
        out_x = ((rect.x1 - rect.x0) - bbox_width)/2 - bbox.x0
        out_y = ((rect.y1 - rect.y0) - bbox_height)/2 - bbox.y0
    with the halving rounding toward -inf corrected by `sar 0x1f`
    (0x2ff4b..0x2ff54 / 0x2ff63..0x2ff6c) — i.e. THE ART IS CENTRED IN THE
    ROW RECT, then offset back by the bbox's own left/top.
    NOT YET DERIVED: 0x5e14d's slot indirection (`esi = [arg0*9 + 8]`,
    0x5e176..0x5e182) and which rect extent the caller really passes as
    eax — with the full 398-px row width, centring a 68-px structure bbox
    would land it near x=167, while the WITNESS measures 12.5 (F2). So either
    the rect handed to 0x2fed0 is narrower than the row, or 0x5e14d's slot
    table supplies a per-slot clip whose left the maths then subtracts. THE
    X LAW IS THEREFORE STILL NOT PINNED — named residue R3.
  ART BLIT 0x3a9b8 call 0x5d5a1(surface=esi rect, rec from 0x1fc34, ...) with
    the arg block {0, scale, scale, 0, table 0x48c44(live 0x28ac44),
    rec-idx word, 0x28 = stride 40, selector word, selector word high, ...}.
    The stride-40 table 0x48c44 and the 0x28 stride arg are NEW: the strip
    painter (F4) has no such argument, so the LIST's blit goes through a
    per-item 40-byte table the strip does not use. That table is the prime
    suspect for the per-row art column R3.
  LABEL 0x3a9c0..0x3a9fb: name string = [0x73e40(live 0x2b5e40) + item*0x28 +
    0xa] (the stride-40 item table, name at +0xa — matches tLISTLABEL-1's "the
    row's text is the bare item name"); the row rect is COPIED (5x movsd into
    the scratch rect 0x7d3aa live 0x2bf3aa); edx = 0x50 = 80; flags pushed
    (0, 0xff, -1, 1); then 0x3a9fb call 0x2fb38 (the text fn, whose 0x2fc53
    `and al,0x10` / 0x2fc71 `and al,1` legs reposition x by the measured text
    WIDTH). So the label's x is a CONSTANT 80 offset off the row rect plus a
    width-dependent alignment leg INSIDE 0x2fb38 — not a per-row-type column.
    The witness's 96.9/94.5/95.3 vs 56.2 spread (F2) is consistent with the
    width-dependent leg, NOT with the port's single `nameX` formula.

## F14 WHAT THIS ITERATION PROVES / DOES NOT PROVE
PROVES (measurement, live image):
 - F8's negative is REFUTED: 0x25d4c was never the row painter; it is the
   UNRELOCATED image value of an immediate whose live value is 0x3a8fc, and
   0x3a8fc IS a row painter (prologue, rect convention, scale law, blit, label).
 - The +0x14bb0 unaligned-immediate class (71 sites, 58 distinct targets,
   identical in 3 saves) is a HARNESS-LEVEL PITFALL in
   work/ascend_restored.bin: r1_restore_sites.py rewrites only ALIGNED
   differing u32s, so unaligned link-time code pointers survive stale. Any
   prior finding that cites an immediate read from the restored image at an
   offset with off%4 != 0 is suspect until re-read from a save.
 - The Ship row's 0.5 scale is UNIFORM and is the only per-item branch in the
   real painter too (F4's conclusion survives, now at the right address).
DOES NOT PROVE: the vendor's per-row art x. The anchor arithmetic routes
through 0x2fed0 + 0x5e14d + the stride-40 table at 0x48c44, none of which is
yet read. NO CODE CHANGE, NO LEDGER ROW CLOSES (strict-close).
NEXT (R3): read 0x5e14d's slot indirection and the stride-40 table at obj
0x48c44 (live 0x28ac44) — that table is passed ONLY by the list painter, so it
is where a per-row-type art column can live; then re-measure the port against
the derived law. R2 (pitch 75 vs the 71.9-px teal band) stays open and is
likely answered by the same rect: the band is painted by 0x3a916 over THE ROW
RECT, whose bottom comes from the generic loop's pitch, so the band's measured
71.9 px is a measurement of the pitch-minus-clip, not of the pitch field.

## F15 0x2fed0 / 0x5e14d READ LIVE (t631-SHIPLISTALIGN-C 2026-12-16, save 46 B=0x1bf4d8 P0=0x1bf450)
MAPPING CORRECTION FIRST (my own earlier slip, recorded so nobody repeats it):
a live LINEAR address L (the kind code immediates carry, e.g. 0x243e84 =
0x242000+0x1e84) lives at save-member offset **L + 0x88**, NOT L - 0x88.
(B = P0 + 0x88 and member = B + (L - P0).) Verified: member[0x243e84+0x88] =
"PLANETALLOC\0PLANLIST\0PLSQUARE\0.." and member[0x2b5e40+0x88] = the item
table whose name@+0xa strings run Factory, Agriplot, ... item 22 'Shipyard',
23 'Ship', 24 'Orbital Docks', 26 'Orbital Shield', 28 'Orbital Missile
Base' — exactly the item numbering the painter's `cmp dl,0x17` scale law uses.
So F13's "pool string 0x1e84" is **PLANETALLOC**, and PLANLIST is the NEXT
name at 0x1e90: the registry lookup the painter makes at 0x3a93c looks up
PLANETALLOC, not PLANLIST (and its return value is DISCARDED — eax is
overwritten at 0x3a973 and ebx was zeroed at 0x3a936 so 0x56d1c's `mov
[ebx],cx` cannot fire). That lookup is dead code in the row painter.

0x2fed0 ANCHOR LAW (live bytes, 0x2fed0..0x2ff81, `ret 4`):
  edi = eax = the ROW RECT; esi = ecx = out_x ptr; [esp+0x28] = out_y ptr.
  Calls 0x5e14d with (base, slot, +0, +0, flags 0, out block at esp), then:
    edx = out[2] - out[0]      ; INK width
    ebx = out[3] - out[1]      ; INK height
    eax = rect[0xc] - rect[4]  ; x1 - x0
    eax -= edx ; [esi] = eax ; if eax != 0: eax = eax - (eax>>31>>31..sar) ->
    truncating divide by 2 (0x2ff4b..0x2ff54) ; then [esi] -= out[0]
  => out_x = (rect_w - ink_w)/2 - ink_min_x   (truncating halve)
     out_y = (rect_h - ink_h)/2 - ink_min_y
  0x5e14d is NOT a bbox-table reader: 0x5e176..0x5e184 is slot indirection
  (`esi = *(base + 8 + slot*8); esi += base`) and 0x5e1e2..0x5e26c WALKES THE
  SHAPE'S DRAW-COMMAND BYTE STREAM accumulating min/max of x (edi) and y
  (edx) — i.e. it returns the shape's TRUE INK bbox, and flags bit0/bit1
  (0x5e272..0x5e29c) mirror x/y about the passed origin.
CONSEQUENCE, MEASURED AGAINST F2 (this is the finding): pure centring in the
row rect is ARITHMETICALLY INCOMPATIBLE with the witness. A common rect width
W would need (W-67.2)/2 = 12.5 (structure rows) AND (W-26.6)/2 = -0.8 (Ship)
=> W = 92.2 vs W = 25.0. No single W fits both, so the vendor's per-row art x
CANNOT come from row-rect centring alone: there must be a per-item offset
(input) or the Ship row's shape/anchor differs. R3 stays OPEN and is now
narrowed to that disjunction.

## F16 F13's "stride-40 table at 0x48c44" IS REFUTED: IT IS AN IMAGE SURFACE
## (t631-SHIPLISTALIGN-C)
VERIFIED (live bytes, save 46, B=0x1bf4d8): the object the row painter pushes
at 0x3a991 as immediate 0x28ac44 begins `47 49 46 38 37 61 80 02 e0 01 d7 00`
= "GIF87a" + width 0x280 + height 0x1e0 + packed 0xd7. It is a decoded IMAGE
SURFACE (640x480, matching the game's screen mode), not a per-row table. F13's
"prime suspect for the per-row art column" is therefore dead, and with it the
hypothesis that a per-row-type art column exists in a table at all.
CORROBORATION that it is a surface, not a table: the blit 0x5d5a1 stores the
same argument into the FIRST field of the rect struct it builds
(0x5d5f6 `mov edx,[ebp+0x1c] / mov [ebx],edx`), and in the unscaled sibling
0x5caac that first field is read back as the SURFACE (`0x5caac: mov esi,
[ebp+8]; mov ebx,[esi]` then reads ebx+4/+8/+0xc/+0x10 as the rect's
x0,y0,x1,y1 -- shp.cpp:176-178's quad). So the list painter blits into a
640x480 GIF surface while the strip painter does not.

NOTE: the sentence in an earlier draft of this section claiming the 0x2fed0 centring
result is discarded depended on the blit ARGUMENT MAP, which F18 shows is
disputed. It is withdrawn here; the centring REFUTATION that stands is the
arithmetic one in the next paragraph, which needs no arg map.

VERIFIED, THE 0x2fed0 CENTRING LAW (live 0x2fed0..0x2ff81, `ret 4`; the
0x5e14d callee WALKES THE SHAPE'S DRAW-COMMAND STREAM accumulating min/max x/y
at 0x5e1e2..0x5e26c and stosd's {minx,miny,maxx,maxy} at 0x5e2aa..0x5e2bc -- it
is a true-ink bbox, not a header read):
    out1 = ((rect.x1-rect.x0) - (maxx-minx))/2 - minx      [truncating halve]
    out2 = ((rect.y1-rect.y0) - (maxy-miny))/2 - miny
CENTRING IS ARITHMETICALLY INCOMPATIBLE WITH THE WITNESS, so it cannot be the
row's x law: a single rect width W would have to satisfy BOTH
(W-67.2)/2 = 12.5 (structure rows, F2) AND (W-26.6)/2 = -0.8 (Ship row), i.e.
W = 92.2 AND W = 25.0. No W exists. The witness itself refutes centring.

HONEST NEGATIVE (R3 is NARROWED, NOT CLOSED): the row painter's blit at
0x3a9b8 takes ten args, and among them is the CONSTANT 0x28 (=40) pushed at
0x3a99d plus one of the two 0x2fed0 output slots; the unscaled blit 0x5caac
adds rect.x0 to its arg4 and rect.y0 to its arg5 (0x5cb44 / 0x5cb4a), so the
destination is (arg4 + rect.x0, arg5 + rect.y0) and 40+rect.x0 is the x law
candidate while a 0x2fed0 output supplies the y. WHICH of the two 0x2fed0
outputs reaches the blit is NOT settled: 0x1fc34 and 0x2fed0 share the one
pushed out slot at 0x3a972 (0x1fc34 ends in a plain `ret`, 0x2fed0 in `ret 4`,
so the single push serves both calls and 0x2fed0 cleans it), and my hand trace
of the ten-push block is ambiguous by exactly one slot between the two
candidates. DO NOT SHIP A PORT OFF THIS TRACE. Settling it needs either a
frame-accurate trace (single-step, not a linear disasm read) or the live
witness: a capture with the planet build list OPEN, which also settles R2
(pitch 75 vs the 71.9-px teal band measured F1).
DO NOT re-derive this by hand-tracing pushes again -- the trap is that a
callee's `ret N` vs `ret` decides whether the caller's esp moved, and a linear
disassembly does not show it. Trace with the return convention made explicit.

## F17 THE SHIP ROW DOES NOT DRAW FROM planitem.shp (VERIFIED, 0x3c84c live)
0x3c84c(item dl, ebx -> out_lib, ecx -> out_shape):
  *out_lib = word [0x2b1d80]  (live value 30; the shape-lib manager at
     0x2e110c indexes its entry table at +0x7cd with stride 50, and entry 30
     reads 'ata\planitem.shp', 29 'planets.shp', 31 'restree.shp',
     35 'shipicon.shp' -- read live, strings verbatim)
  *out_shape = item byte (0 when item == 0xff)
  if item == 0x17 (Ship):  *out_lib = word[ [0x285508]+0x57 *2 + 0x2b1d60 ]
                           *out_shape = 0
  (live: [0x285508] = 0x26fe77, byte +0x57 = 0, table[0x2b1d60] =
   14,15,16,...,33; entries 14..20 are SMSHIP19/02/11/00/09/05/06 and 21..27
   DKSHIP19/02/11/00/09/05/06 -- race hull shape libraries.)
So the Ship row draws SHAPE 0 OF A RACE SHIP SHAPE LIBRARY (lib chosen by a
byte at the player record +0x57), at uniform scale 0x8000 = 0.5, while every
other row draws planitem.shp shape[item] at scale 1.0. The rewrite draws the
Ship from planitem record 23 -- A DIFFERENT SPRITE, which is a second
independent defect beside the position, and it means F3's planitem bbox table
(all L=-34) does not describe the Ship row at all. This also explains why the
port's Ship art WIDTH agrees with the vendor by luck (both ~26-27 px) while
its position does not.
CORRECTION TO THE PARAGRAPH ABOVE (this iteration, after reading the port):
the rewrite ALREADY implements the lib swap — ui.cpp ~:4959-4985 (tPF-4 SHIP
LEG) draws the Ship row from `smshipLibs[rowOwner].record(0)` at scale 0.5 and
only falls back to planitem record 23 when the owner is out of range. So the
lib swap is a CONFIRMATION of the port's existing arm, not a new defect; the
Ship row's defect remains POSITION ONLY (F2: art 35 px right, label 30 px
right). Its art width agreeing (26.8 vs 26.6) is expected, not luck.
D46 ROLES: 0x3c84c = RESOLVER## F18 HONEST NEGATIVE: THE BLIT ARG MAP IS STILL DISPUTED — DO NOT PORT AN X
## OFFSET FROM STATIC TRACING (t631-SHIPLISTALIGN-C 2026-12-16)
What is settled this iteration (VERIFIED, live bytes save 46 B=0x1bf4d8):
 - F13's "stride-40 table at 0x48c44" is REFUTED: live bytes there are
   `47 49 46 38 37 61 80 02 e0 01 d7` = "GIF87a" 0x280x0x1e0 = a 640x480 IMAGE
   SURFACE. The blitter stores that argument into the surface slot of the rect
   struct it builds (0x5d5f6 `mov edx,[ebp+0x1c] / mov [ebx],edx`), and the
   unscaled sibling 0x5caac reads that slot back as the surface. So there is
   NO per-row art table.
 - The blitters' destination law has the shape
   dest = (rect.x0 + XARG + bbox.L, rect.y0 + YARG + bbox.T) — 0x5caac
   0x5cb41/0x5cb44 `add [ebp+0x14], rect.x0` and 0x5cf96 0x5d02e/0x5d810 the
   same, with the bbox corner added from 0x6108c's packed (L<<16)|T and the
   scale affine supplied by 0x604e9. So the row's x IS a constant offset off
   rect.x0 plus the shape's own bbox.L, NOT a centring (F15 already refuted
   centring against the witness).
 - The row rect is MEASURED from the selection band the vendor itself paints:
   band left edge guest 121.6 abs, right edge 479.4 (scripts run this
   iteration on the t631 witness) -> rect.x0 = 121 = widget[+8]+1 (generic
   painter 0x32a0b), rect.x1 = 480 (widget[+0x10]-1 = 519 minus a ~39 px
   scrollbar). PLANLIST widget rect read live from 41/46/60.sav:
   120,120,520,420 — matches windows.txt.
What is NOT settled, and why the iteration stops here: the argument map of the
blit 0x3a9b8 -> 0x5d5a1 has now produced THREE mutually inconsistent readings
across three attempts, and a numeric prediction from any of them misses the
witness:
  (a) F13's reading: arg5 = the 0x28ac44 surface, arg-with-0x28 = "stride".
  (b) scripts/t631SHIPLISTALIGN_c1_argmap.py (mechanical esp walk) says
      arg3 = 0x28 (the `push 0x28` at 0x3a99d), arg4 = edx, arg5 = 0x28ac44.
      THAT SCRIPT HAS A KNOWN BUG: it does `esp += 4` AFTER a `call`, but a
      call's return address is popped by the ret, so esp is UNCHANGED after
      the call. The intervening `call 0x1fc34` (plain `ret`, caller cleans
      nothing) therefore shifts every later slot by one in its output.
  (c) the hand-corrected map puts arg3 = the lib-index word and arg4 = edx.
The disambiguator that makes (b) self-contradictory and is NOT yet resolved:
callee 0x61058 does `esi = arg2; esi += 8 + 8*arg3; esi = *esi; esi += arg2`
— a SELF-RELATIVE dereference, so arg3 must be a small per-shape INDEX, yet
the push feeding it in reading (b)/(c) is the immediate `6a 28` = 40, a
constant, which would give every row the same geometry entry — and the rows
demonstrably do NOT share a bbox (planitem.shp decoded with the port's own
shp.cpp:176-178 law: rec22 L=-35 R=34, rec23 L=-34 R=34, rec26 L=-35 R=32,
rec28 L=-34 R=34).
NUMERIC CHECK THAT KILLS EVERY CANDIDATE SO FAR: with rect.x0 = 121 and the
structure rows' bbox.L = -35/-34, a constant XARG of 40 predicts drawn ink
left = 121+40-35 = 126 abs = 6.0 panel-relative, while the witness measures
12.5/14.8/11.7 (F2). A 6.5-px residual, larger than the measurement error the
F2 numbers carry. The port's current `lr.x0 + 12` agrees with the witness to
0.2 px on the structure rows, so NO static candidate beats what ships.
CONCLUSION: R3 STAYS OPEN. The next witness, not more static tracing: a live
capture with the planet build list OPEN, which also settles R2 (pitch 75 vs
the 71.9-px band) and would let the blit's actual arguments be read out of a
stack dump instead of inferred. Static tracing of this frame has now cost
three sessions' worth of effort with a known-buggy helper as one cause; the
helper is banked WITH its bug documented so nobody re-derives from it.

## F19 THE F18 "DISPUTED ARG MAP" WAS MY OWN HELPER'S BUG — THE MAP IS SETTLED,
## AND THE LAW PREDICTS 6.0 WHERE THE WITNESS MEASURES 12.5 (honest residual
## named precisely; t631-SHIPLISTALIGN-C 2026-12-16)
scripts/t631SHIPLISTALIGN_c1_argmap.py is WRONG and its output must not be
used: it does `esp += 4` AFTER a call, but the ret has already popped the
return address, so esp is UNCHANGED after a plain `ret` and +4 after `ret 4`.
Because 0x2fed0 ends `ret 4` and 0x1fc34 ends `ret`, that bug shifted every
slot by one after 0x3a986. Hand-redone with the correct rule (E = esp at
0x3a98b = E0, since the `call 0x2fed0` pushes retaddr then `ret 4` pops it and
adds 4), and CROSS-CHECKED three ways against callee bodies, the map is:
   arg1 [ebp+8]  rect struct (esi)
   arg2 [+0xc]   loaded shape LIBRARY pointer (0x1fc34's return)
   arg3 [+0x10]  SHAPE INDEX  = 0x3c84c's *out_shape (the slot at E0+0x8)
   arg4 [+0x14]  0x28 = 40
   arg5 [+0x18]  0x2fed0's out_y (the Y centring result, slot E0+0x4)
   arg6 [+0x1c]  0x28ac44 = the 640x480 GIF surface
   arg7 [+0x20]  0 ; arg8/arg9 [+0x24/+0x28] the two 16.16 scales; arg10 flags
THE ARG MAP IS SETTLED — my earlier "ambiguity" note was MY OWN arithmetic
slip (I evaluated the 0x3a996 load at esp = E0-24; five pushes had run, so esp
= E0-20). With E0 = esp at 0x3a98b and the pushes walked one at a time
(0x3a98b -4, 0x3a98d -8, 0x3a98e -12, 0x3a98f -16, 0x3a991 -20, 0x3a99a -24,
0x3a99d -28, 0x3a9a6 -32, 0x3a9b6 -36, 0x3a9b7 -40; 0x1fc34's plain `ret`
leaves esp at -32), arg_k = [esp + 4(k-1)] at the 0x5d5a1 call gives:
   arg1 -40 = esi        THE ROW RECT            (0x5caac [ebp+8]: `mov esi,
                          [ebp+8]; mov ebx,[esi]` reads its surface — agrees)
   arg2 -36 = eax        the LOADED shape LIBRARY from 0x1fc34's return
                          (0x61058 `esi=[ebp+8]` indexes it — agrees)
   arg3 -32 = [E0+8]     THE SHAPE INDEX, 0x3c84c's *out_shape (0x3a99f reads
                          [esp+0x24] at esp=-28 -> E0+8; 0x61058's
                          `esi = *(lib + 8 + 8*arg3) + lib` demands a small
                          per-shape directory index — agrees)
   arg4 -28 = 0x28       THE X OFFSET = 40
   arg5 -24 = [E0+4]     0x2fed0's out_y, THE Y OFFSET (0x3a996 reads
                          [esp+0x18] at esp=-20 -> E0+4; 0x2fed0 writes out_y
                          through the pointer it was handed at 0x3a972, which
                          was `lea eax,[esp+4]` = E0+4)
   arg6 -20 = 0x28ac44   the 640x480 GIF SURFACE (0x5d5f6/0x5d5f9 stores
                          [ebp+0x1c] into the rect struct's surface slot)
   arg7 -16 = 0 ; arg8/arg9 = the two 16.16 scales ; arg10 -4 = 0 flags
So 0x2fed0's out_x (written to [E0+0]) is READ BY NOTHING — the centring
result for X is computed and discarded, and only the Y centring survives. That
restores the F16 claim I had withdrawn, now with the frame arithmetic shown.
THE LAW, for the UNSCALED path (every structure row: scale==0x10000 and
arg7==0 take 0x5e10b -> tail 0x5cf96 with the SAME rect/arg4/arg5):
  0x5cb44/0x5cb4a `add [ebp+0x14], rect.x0` / `add [ebp+0x18], rect.y0`, then
  0x5cb61..0x5cb82 add the geo entry's +8/+0xc/+0x10/+0x14 (L,T,R,B):
  dest = (rect.x0 + 40 + L, rect.y0 + out_y + T) .. (+40 + R, +out_y + B).
For the SCALED path (the Ship row, 0.5) 0x5d77d/0x5d786 compute the same
arg4-(-L) / arg5-(-T) pair from 0x6108c's packed corner (negated at
0x5d664/0x5d66c), 0x604e9 applies the scale transform to it, and 0x5d810/
0x5d822 add rect.x0/rect.y0 — so the same dest = rect.x0 + 40 + L form holds
with L taken through the scale transform; the exact 0x604e9 rounding at 0.5 is
NOT unfolded here (named residue, only matters for the Ship row's half-pixel).
DESTINATION LAW (VERIFIED, both blitters agree):
     dest = ( rect.x0 + 40 + geo.L , rect.y0 + out_y + geo.T )
with geo = loadedLib + 8 + 8*shapeIndex, and out_y = ((rect.h - ink.h)/2 -
ink.min_y) from 0x2fed0/0x5e14d. The X does NOT use any centring result.
THE RESIDUAL, STATED PRECISELY: rect.x0 = 121 is INDEPENDENTLY confirmed (the
generic list painter 0x32a0b sets rect.x0 = widget[+8]+1, and the PLANLIST
widget's live rect read from 41/46/60.sav is 120,120,520,420; the selection
band the vendor itself paints measures img 157 = guest 121.6, agreeing to
~1 px of anti-aliasing). With the FILE's declared planitem.shp bbox
(L=-35 rec22 Shipyard, -35 rec26, -34 rec28) the law predicts ink left =
121+40-35 = 126 abs = 6.0 panel-relative, while F2 measures 12.5. The residual
is PER-SHAPE, not a constant: row0 6.5 px, row2 8.8 px, row3 4.7 px (F2's
12.5 / 14.8 / 11.7 against predicted 6.0 / 6.0 / 7.0) — which is what
identifies the free parameter as a per-shape quantity rather than an offset
error in the law. The only free parameter left is geo.L — the LOADED library's geometry
entry, built at load time by 0x1fc34 -> 0x207ac/0x209d8, which is NOT
necessarily the file's declared bbox quad (0x5e14d proves the vendor computes
true INK bboxes by walking the draw-command stream, so a load-time ink bbox is
plausible). Shape libraries are NOT resident in any banked save (the loaded-lib
pointer table at shapeMgr+idx*4 reads 0 for indices 14/21/22/29/30/31/35 in
41/46/60.sav), so geo.L cannot be read offline: it needs the live capture.
THE PORT NEEDS NO CHANGE ON THE X LAW until that gap is closed: the port's
`lr.x0 + 12` already matches the witness to 0.2 px on the structure rows (F2),
so shipping `+40 + file.L` (= +5) would make it WORSE by 6.5 px. The Ship-row
defect (art 35 px right, label 30 px right) is therefore NOT explained by this
law either — the Ship row's shape comes from a race smship/dkship library
(F17) whose geo.L is unknown, which is exactly where the 35 px must come from.
NEXT WITNESS (unchanged, and now it is the ONLY blocker): one live capture
with the planet build list OPEN, which settles (a) geo.L for the drawn shapes,
(b) R2 pitch 75 vs the 71.9-px band, (c) the un-witnessed msg-51 painter
install (F12). No further static reading of this frame is worthwhile — it has
now produced one wrong arg map from a helper bug and the remaining unknown is
runtime state.
