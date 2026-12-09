# tSHIPYARD-3 (2026-12-09) — placing modules on the hull grid

Method per tSHIPYARD2 F0: scripts/tSHIPYARD2_disasm.py (capstone recursive
descent, RANGE-bounded) over work/ascend_restored.bin. No linear objdump.

## F1 — THE SHIPDESSCREEN MSG MAP IS FULLY READ (0x4dd50 dispatch, recursive)

Dispatch tree (0x4dd66..0x4e5e3, all leaves read this iteration):
  msg 0x32(50) HULL      -> 0x4de1a  (the cycle, DONE tSHIPYARD-2)
  msg 0x33..0x35(51-55)  -> 0x4de52/0x4de64/0x4de79/0x4de8e + 0x4e560(53)/0x4dea3(57)
                            = the six CATEGORY SELECTOR arms (0x4e5e4)
  msg 0x36(54)           -> 0x4de79 (ENGINES, edx=2)
  msg 0x37(55)/0x39(57)  -> 0x4de8e / 0x4dea3
  msg 0x1c01             -> 0x4ddaf (rail hover/selection-change; see F4)
  msg 0x1c02             -> 0x4dde5 (rail click: 0x32f34(gizlist, idx, ecx=4),
                            then 0x56ad4(0x7a35c, edx=5) = SFX/manifest hook)
  msg 0x01               -> 0x4df15 (init: wires [win+0xab]=ds:0x784d4, looks up
                            window pool "0x27aa" -> [win+0xc5], sets
                            [giz+0x8c9]=0x40, sets [giz+0xc6]=0xf2, and IF
                            [win+0xbb]==0xff selects CATEGORY 4 by default)
  msg 0x02/0x03          -> 0x4e019 (the design-object REFRESH: copies the record
                            at [win+0xab] field-by-field into the STATIC working
                            copy at ds:0x784d4, then propagates msg to children;
                            [0x7862e]=[rec+0x15a] cap, [0x78632]=[rec+0x15e]
                            filled -- the cap/filled pair is a MIRROR of the
                            record, confirmed at the copy site)
  msg 0x04               -> 0x4e3bb  *** PLACE A MODULE (F2/F3) ***
  msg 0x05               -> 0x4e485  *** REMOVE A MODULE (F2/F3) ***
  msg 0x06               -> 0x4e34b  (drag/leave: 0x56730(0x7a35c,8) then
                            invalidate+repaint when [0x6974]>=0)
  msg 0x07               -> 0x4e2f1  (repaint-all gate [win+0x39]&[0x35]&[0x3d]==-1)
  msg 0x08               -> 0x4deb8  *** THE PICK: 0x4d748 -> [0x6974] (F3) ***
  default                -> 0x336b4 (base-class passthrough)

## F2 — THE PLACE/REMOVE WRITERS (0x49698 / 0x496e4) — MEASURED

msg 4 (0x4e3bb, LBUTTONDOWN-in-window guarded by [win+0x35], coord bounds
[win+8..0x14], [win+0x233]!=-1, [0x89524]>=0):
    ebx = [0x6974]                      ; the CELL INDEX set by the msg-8 pick
    edx = [win+0xb8] >> 24              ; the SELECTED GIZMO ID byte
    eax = [win+0xab]                    ; the design record
    call 0x49698                        ; PLACE
  if it returns nonzero AND [win+0x57]>>16 != -1 -> 0x4fb30(0x78638) (SFX),
  then [win+0xbd] = -1 (dirty), [win+0x22f] = -1, repaint [class+0xc](win,0).
  If it returns 0 (refused): NO repaint, NO dirty stamp — silent refuse.

0x49698 PLACE(design=eax, cell=ebx, gizmo=dl):
    if (cell > [design+0x15a]) return 0            ; cap check (SIGNED jg)
    slot = design + 0xab + cell*9                  ; gizmo slots, STRIDE 9
    ch = [slot]
    if (gizmo == ch) return 0                      ; same gizmo already there
    if (ch == 0xff) inc [design+0x15e]             ; filled++ only on first place
    [slot] = gizmo
    call 0x49acc                                   ; design recompute
    return -1
0x496e4 REMOVE(design=eax, cell=ebx):  (msg 5 at 0x4e485; NO [0x89524] gate,
    NO coord-bounds re-check beyond the window rect)
    slot = design + 0xab + cell*9
    if ([slot] == 0xff) return 0
    dec [design+0x15e]
    [slot] = 0xff
    call 0x49acc
    return -1
CONFIRMS the tSHIPYARD-2 field family: [design+0x15a]=cap (u32), [design+0x15e]
=filled counter, and pins the SLOT STRIDE at 9 bytes starting design+0xab
(the +0xab..+0x15a span = 175 bytes = 19 slots x9 + 4 slack: cap is at +0x15a,
so slots occupy +0xab..+0x1b6 for cell<0x15a? NO — cap max value bounds it;
the cap VALUE for each hull class is what limits cells, see F4).

## F3 — THE GRID PICK 0x4d748 (msg 8 hover) — MEASURED, full decode

Caller msg 8 (0x4deb8): eax = click Y (stack [esp+4]), edx = click X ([esp]),
ebx = hull class ([design+0xa7]>>24); result eax -> GLOBAL ds:0x6974 (cell
index, -1 = no cell). Guarded by [win+0x233] != -1.

PICK(eax=y, edx=x, ebx=class) -> cell index or -1:
  dx = x - 0x94 ; dy = y - 0x16f          ; grid origin (148, 367)
  if dx <= 0: -1
  row  = (dx - dy//2 + 18) sdiv 36       ; two signed divs: (v - v>>31)>>1 then idiv 0x12
  col  = (dx - 18) sdiv 36               ; 36-px column pitch, skew -1/2 px per row
  if row >= 14: -1                        ; 14 grid rows (0x4d7e2 cmp 0xe)
  if col < LEFT[row]: -1                  ; LEFT table ds:0x684c (14 bytes)
  if col >= LEFT[row] + WIDTH[row]: -1    ; WIDTH table ds:0x685c (14 bytes)
  if bit (col-LEFT[row]) of MASK[class + row*4] is 0: -1
  ebx = popcount(MASK[class + r*4] bits 0..WIDTH[r]-1 for r < row)
      + popcount(MASK[class + row*4] bits 0..(col-LEFT[row]))  ; inclusive of own bit
  return ebx   ; row-major ordinal among the hull's VALID cells

ADDRESSING (pointer-law consistent): the pick's immediates 0x684c/0x685c/
0x764cc are obj1 INTRA-object offsets (loader fixup); the paint code at
0x4e7d2 uses the fixed-up form 0x893fc == 0x82bb0+0x684c for the SAME table.
So LEFT = file 0x893fc (14 B), WIDTH = file 0x8940c (14 B). MASK at
0x82bb0+0x764cc = 0xf907c > file size 0x8cc83 -> obj1 BSS, runtime-built;
writers 0x7ccc/0x7ee5/0x7eee/0x7f27/0x8479/0x8489/0x84a0/0x85a9 (init family)
and 0x494d5/0x494e5/0x49505/0x4950f (ship-design family) — not yet read.
Runtime guest address = B + 0x82bb0 + 0x764cc (r1_t101 anchor law).

PAINT CONFIRMATION (0x4e7cd..0x4e830, repaint path): row loop esi 0..13
(0x4e7c4 cmp 0xe); per row reads LEFT[row] (0x893fc), WIDTH[row] (0x685c),
MASK[class + row*4] (0x764cc); sprite origin edi = (LEFT[row]+row)*0x12+0xa6,
esi_y = (LEFT[row]-row)*0x24+0x193 — the isometric draw whose inverse is the
pick's algebra (dx-0x94, dy-0x16f, pitch 36px/col, -1/2 skew per row).

## F4 — RUNTIME WITNESS OF THE TABLES (scripts/tSHIPYARD3_grid.py)

MEASURED (scripts/tSHIPYARD3_grid.py, RC=0, 4141 banked saves):
  LEFT/WIDTH are FILE-RESIDENT obj1 data and identical in RAM in 4141/4141
  saves: LEFT = [0,0,1,2,3,4,5,5,4,3,2,1,2,3], WIDTH = [2,3,3,3,3,3,3,4,5,5,
  5,5,3,1] (14 rows). The file bytes at the pick's UNFIXED immediates
  (0x684c/0x685c) are CODE, not these tables -- proof the pick's operands are
  intra-object offsets the loader fixes up by +0x82bb0 (0x893fc-0x684c ==
  0x82bb0 == 0x8940c-0x685c, the obj1 mem base from the pointer law).
  MASK[class + row*4] at B+0x82bb0+0x764cc is NON-ZERO and NON-RECTANGULAR in
  every save (42 of 56 bytes are neither 0x00 nor 0xff; ONE distinct triple
  across the whole corpus -> a static silhouette, not per-design state), and
  THE POPCOUNT LAW HOLDS EXACTLY: over the 14 rows,
  popcount(MASK[class+row*4] masked to WIDTH[row] bits) sums to
  {5,10,15,25} for classes 0..3 == THE CAP LAW (ships.md S18, 1234/1234).
  So the mask IS the hull silhouette, and the ordinal the pick returns lands
  in [0, cap-1] -- exactly the slot domain 0x49698 admits (it admits
  idx<=cap: the ships.md phantom off-by-one, unreachable from a UI click
  since the pick can only return <= cap-1).
  THE MASK (byte order class 0,1,2,3; bit0 = column LEFT[row]):
    row 0 W2: 01 01 01 03     row 7  W4: 08 02 01 0a
    row 1 W3: 00 00 02 02     row 8  W5: 00 04 09 0a
    row 2 W3: 00 01 02 05     row 9  W5: 00 08 02 15
    row 3 W3: 00 04 04 02     row10  W5: 02 08 09 0a
    row 4 W3: 01 00 04 05     row11  W5: 00 08 04 15
    row 5 W3: 00 04 00 02     row12  W3: 00 00 01 02
    row 6 W3: 00 00 01 05     row13  W1: 01 01 01 01
  Class 3 sums 2+1+2+1+2+1+2+2+2+3+2+3+1+1 = 25 WITH gaps (row1 W3 mask 0x02
  = 1 usable of 3), so even the Enormous hull leaves envelope cells unusable:
  the silhouette is the MASK, not the LEFT/WIDTH envelope.

## F5 — THE PAINT PATH IS THE PICK'S INVERSE (0x4e6f8 repaint, recursive walk)

0x4e6f8 (class slot 3 = repaint): esi = [design+0xa7]>>24 (hull class),
[ebp+0x5a] = class + 4*row (the MASK index), [ebp+0x62] = row 0..13
(0x4e7c4 `cmp esi,0xe`), bit cursor [ebp+0x7e] starts 1 and doubles per column
(0x4e864 `add bl,bl`), width [ebp+0x72] = WIDTH[row], per-column advance
edi += 0x12 / esi_y += 0x24, row origin edi = (LEFT[row]+row)*0x12 + 0xa6,
esi_y = (LEFT[row]-row)*0x24 + 0x193 (0x4e7e4/0x4e7ed). Cell draw is gated on
`test MASK[class+4*row], bit` (0x4e823/0x4e82e je 0x4e864) — INVALID CELLS ARE
NOT DRAWN AT ALL, so the drawn grid IS the mask silhouette.

SLOT ORDINAL PROOF (the F2/F3 cross-check): the slot counter [ebp+0x4e] is
incremented ONLY on the DRAW path (0x4e934 `inc edx` sits after the draw at
0x4e92b, reached from 0x4e93b; the skip branch 0x4e864 does NOT touch it), and
the slot byte read is `[design + 7*[ebp+0x4e] + 0xab]` (0x4e8b5/0x4e8be/0x4e8c0
— and the gizmo id drawn is byte3 of the dword at design+0xa8+7k, i.e. the
same byte at design+0xab+7k). So the paint's slot index == the number of
VALID cells drawn before this one == the popcount ordinal the PICK returns.
The two paths agree by construction: CELL INDEX = row-major ordinal over the
mask's valid cells, SLOT = design + 0xab + 7*ordinal.

STRIDE CORRECTION to F2 above: `lea edx,[ebx*8]; sub edx,ebx` (0x496a3) is
7*ebx, NOT 9 — SLOT STRIDE IS 7 BYTES. Sanity: slots +0xab..+0x15a = 175
bytes = 25 slots x 7 = exactly the cap-25 (Enormous) domain, which is also
ships.md's "scans all 25". Gizmo id byte at slot offset 0, must be < 0x4c = 76
(0x4e8cb `cmp bh,0x4c; jl ok` else error 0x2a428 code 0x291) == gizmos.txt's 76
rows, so the slot byte IS the gizmo record index and doubles as the sprite
record index for the cell blit (0x4e8f0 -> 0x1fc34/0x5caac).

HOVER GHOST (0x4e832): the ghost of the SELECTED gizmo is drawn at the cell
whose ordinal equals [0x89524] — and 0x89524 - 0x82bb0 = 0x6974, i.e. THE SAME
GLOBAL THE PICK WRITES. So: pick (msg 8) -> hover cell -> paint draws the
selected gizmo as a ghost there -> msg 4 places it. Condition to draw the
ghost: [0x89524] >= 0 AND == this cell's ordinal AND [win+0xbb] != 0xff (a
gizmo is selected); the ghost id is [win+0xb8]>>24.

## F6 — THE PICK ALGEBRA, CORRECTED, AND ITS RELATIONSHIP TO THE PAINT

F5's first draft mis-signed the y term. Re-read of 0x4d748 instruction by
instruction (0x4d76f..0x4d7d2):
    dx = x - 0x94 ; dy = y - 0x16f          (x = handler arg ebx, y = arg ecx
                                            per msg-4's rect test at 0x4e3c6:
                                            ebx in [win+8..win+0x10], ecx in
                                            [win+0xc..win+0x14])
    if dx <= 0: -1                                             (0x4d767)
    h  = trunc(dy/2)                       (0x4d773..0x4d778: (dy-(dy>>31))>>1)
    row = trunc(trunc((dx - h + 18)/2)/18)  (0x4d77c..0x4d7a2, two signed
                                            truncating divs = /36)
    col = trunc(trunc((dx + h - 18)/2)/18)  (0x4d7a8..0x4d7cc)
    row >= 14 -> -1 ; col < LEFT[row] -> -1 ; col >= LEFT[row]+WIDTH[row] -> -1
    bit = col - LEFT[row] ; MASK[class + 4*row] bit test -> -1
    result = -1 + SUM_{r<row} popcount(MASK[class+4r] & (2^WIDTH[r]-1))
                 + popcount(MASK[class+4*row] & ((2 << bit) - 1))   ; bit INCLUSIVE
  (0x4d756 seeds ebx=-1; the outer loop 0x4d84b/0x4d855 walks r with ebp =
  class + 4*r — NOTE ebp is re-loaded from [esp+0x10] each row, so the mask
  index DOES advance with r; the inner loop 0x4d86e bounds bits by WIDTH[r]
  and the tail loop 0x4d8b1..0x4d8bf adds the clicked row's bits 0..bit
  inclusive.) So the return value IS the 0-based row-major ordinal among the
  hull's VALID cells — matching the paint's slot counter (F5) exactly.

PAINT CROSS-CHECK (0x4e7e4/0x4e7ed + the +0x12/+0x24 column advance; the two
paint registers, NAMES ARE REGISTERS NOT SCREEN AXES — see the AXIS
CORRECTION below for the screen assignment):
    edi(r,c) = 0xa6  + 18*(LEFT[r] + r + c)   (18-pitch register)
    esi(r,c) = 0x193 + 36*(LEFT[r] - r + c)   (36-pitch register)
Substituting into the pick: col = LEFT[r]+c EXACTLY, and the pick's hit region
for (r,c) is the parallelogram whose CENTRE is
    (0x94 + 18*(L+r+c) + 18, 0x16f + 36*(L+c-r) + 36) = (0xa6+18(L+r+c),
     0x193+36(L-r+c)) = the paint origin.
So the vendor centres each cell's hit-parallelogram on its sprite origin —
[inferred] that the cell sprite is centre-anchored at 0x5caac; the algebra
between the two MEASURED formulas is exact, no free parameter.
AXIS ASSIGNMENT CORRECTED (same iteration, before any port shipped): the
msg-4 arm bounds-checks ebx against [win+8]/[win+0x10] (x0/x1) and [esp]
against [win+0xc]/[win+0x14] (y0/y1), and the pick is called with edx=[esp]
— so the pick's esi axis (the −0x94 origin, the 18-pitch one) is SCREEN Y
and its ecx axis (−0x16f, the 36-pitch one) is SCREEN X. THE CELL CENTRES
ARE THEREFORE
    SCREEN X = 0x193 + 36*(LEFT[row] + bit − row)     (36-pitch)
    SCREEN Y = 0xa6  + 18*(LEFT[row] + bit + row)     (18-pitch)
(the script passed with the same numeric pairing, names swapped — the
pairing 18-pitch -> −0x94-arg is what the disasm mandates). CROSS-CHECK THAT
SETTLES IT: over ALL 55 valid cells this orientation gives X in [43,439] and
Y in [166,454] — EVERY cell inside the SHIPDESSCREEN manifest rect
7,114..476,472, consistent with msg 4's rect clip admitting every cell; the
swapped orientation put 5-7 cells OUTSIDE the rect. RESIDUE CLOSED: no cell
is click-dead, and the witness image (grid spanning the panel's lower-left
quarter, ~x 65..455, y ~170..440) matches this orientation.

## F7 — PICK-vs-PAINT CROSS-CHECK RUN (scripts/tSHIPYARD3_picklaw.py RC=0)

Both formulas were decoded independently (the pick from 0x4d748's arithmetic,
the paint from 0x4e6f8's row/column loops) and replayed over the F4 tables:
  FOR ALL 55 VALID CELLS (5+10+15+25 across the four hull classes) the cell's
  PAINT ORIGIN (0xa6+18(L+r+c), 0x193+36(L+c-r)) fed back into the pick
  returns EXACTLY the slot ordinal the paint assigns (its counter at 0x4e934,
  which advances only on DRAWN cells). 55/55 PASS. Per-class valid-cell counts
  also reproduce the cap law {5,10,15,25} from the mask alone (independent
  confirmation of F4's popcount law).
Probe around class-3 row0 bit0 (screen centre X=403,Y=166 -> ordinal 0),
deltas (dX,dY) SCREEN axes: d=(0,0)->0 (17,0)->0 (18,0)->2 (-18,0)->-1
(0,17)->0 (0,18)->0 (9,9)->0 (-9,-9)->0 (18,18)->1 (-18,-18)->-1 — the hit
region is a DIAMOND of half-width 36 in X and 18 in Y centred on the cell's
sprite origin (row-major neighbours sit dY+18 = next bit, dY+18&dX+36... =
next row's first valid cell).

WITNESS CHECK (work/screens/t253/design2_defenses.png, the t253 live capture):
the lattice's x span 166..454 matches the diamond pads' visible x span
(~330..455 for the right-hand column and the bottom row reaching x~65..350 at
y~420), and the bottom row's y~403..439 matches the pads along the panel's
bottom edge. The lattice's TOP rows (class 3 rows 11..13, y 43..79) fall
ABOVE the SHIPDESSCREEN manifest rect (windows.txt:871-874 Y0 114) and are
covered by the top-left sub-panel in the witness — consistent with msg 4's
rect clip (0x4e3c6/0x4e3d1 tests [win+8..0x10]x[win+0xc..0x14]) making those
7 of 25 Enormous cells unclickable in the vendor. RESIDUE (open, honest): the
vendor's live rect fields are not measured, so whether those cells are
genuinely dead or the rect is taller at runtime is UNPROVEN; the port clips to
the manifest rect (the cited reading) and records the residue.

PORT DECISION (named, not measured): the port models the grid with the
measured law and clips to the manifest rect, so a port player can reach the
same 48-of-55 cells the vendor's clip admits (55 minus the 7 above Y0=114).

## F8 — RAIL SELECTION -> THE PLACEMENT SOURCE (0x4e575/0x4e59d arms, partial)

msg 0x1c01 (0x4ddaf, rail hover/select-change): al = 0x32f34([win+0xc5],
param) = [gizlist + idx*8 + 0xcb] (0x32f61, idx bounds-checked 0..0xff at
0x32f42); if al != [win+0xbb] then [win+0xbb] = al and repaint via class slot
+c. msg 0x1c02 (0x4dde5, rail CLICK): same accessor with ecx=4 (arg c=4 at
0x4ddf2 — the accessor ignores ecx in its body: it indexes on edx only, so
0x1c01/0x1c02 read the SAME entry array; c is dead), then
0x56ad4(0x7a35c, edx=5) = the manifest broadcast (SFX per windows.txt
SOUNDCHANNEL law) and return -1.
PLACEMENT SOURCE — CLOSED, SAME FIELD: msg 4 reads `[ebp+0xb8] >> 24`
(0x4e42b `mov edx,[ebp+0xb8]; sar edx,0x18`) and the ghost paint reads the
identical expression (0x4e84e); 0x4ddaf WRITES `byte [ebp+0xbb]`, which IS
byte 3 of that dword — ONE field, the selected gizmo id, written by the rail's
select-change and read by place + ghost. No residue.
CATEGORY SELECT AUTO-SELECTS (0x4e5e4, F6): after [win+0xbc]=cat it sets
[win+0xbb]=0xff, then copies 0x32f34(gizlist, 0) = [gizlist + 0*8 + 0xcb]
(0x32f61) when WORD [gizlist+0x8c7] != 0 — i.e. switching category resets the
selection to the rail's FIRST row when the rail is non-empty, else none.
0x4dcb4 (the category-select refresh, called from 0x4e5e4): walks [win+0xb7]
entries of a table at 0x7653e stride 0x6a (obj1 BSS, runtime-built gizmo
table), filters by CATEGORY ([+0x0]==[win+0xbc]) and by the RESEARCH GATE
([+0x3]==0xff OR restree row [+0x3]*0x4b byte+3 owner-bit for race [0x7458e])
— the SAME row+3 ownership byte as the OQ-013 live-table law — then calls
0x32d1c/0x32ee0 on the gizlist to refill+select. So the rail's visible rows
ARE the research-gated gizmo list for the selected category, gated per-row by
restree byte+3 owner bit. (The port's gizmoListForTab already filters by
category; the per-row research gate is the port's techRowOwnedFor check.)

## F9 — THE RAIL SELECTION FIELD + OPEN-STATE CATEGORY (0x4dfb8, 0x4ddaf,
## 0x32f34 — closes the F8 residue)

[win+0xbb] IS byte 3 of the dword at [win+0xb8]: msg 0x1c01 (0x4ddaf) writes
`mov byte [ebp+0xbb], al` and msg 4 / the ghost paint read `[ebp+0xb8]>>24` —
ONE field = THE SELECTED GIZMO ID. Writer 0x4ddaf: al = 0x32f34(gizlist, p1)
= `[gizlist + p1*8 + 0xcb]` (0x32f61; p1 bounds-checked 0..0xff at 0x32f42) —
the rail window's per-row entry array; the write happens only when the value
CHANGES, then repaint. msg 0x1c02 (0x4dde5, the rail CLICK) does NOT write it:
it reads the same entry and broadcasts 0x56ad4(0x7a35c, edx=5, ebx=gizmo).

OPEN STATE (msg 1 init 0x4dfb8): `cmp byte [win+0xbb],0xff / jne skip /
edx=4 / call 0x4e5e4` — when no gizmo is selected at open, the window SELECTS
CATEGORY 4 = GENERATOR = the ENERGY tab (msg 55 arm passes edx=4; the tSHIPYARD-2
map), and 0x4e5e4 then auto-selects the rail's FIRST ROW when the rail is
non-empty (`WORD [[win+0xc5]+0x8c7] != 0 -> [win+0xbb] = 0x32f34(gizlist,0)`).
So the vendor's design screen OPENS ON ENERGY (55), not WEAPONS — the port's
default designTabMsg=51 ("vendor opened-tab unrecovered, named seam") is
REFUTED by 0x4dfb8; seam closed.

RAIL LIST FILTER (0x4dcb4, called from the category selector 0x4e5e4): walks
[win+0xb7] entries of the runtime gizmo table at obj1 BSS 0x7653e stride 0x6a;
an entry is listed iff entry[+0x0] == [win+0xbc] (the CATEGORY byte) AND
(entry[+0x3] == 0xff OR restree row entry[+0x3] (stride 0x4b, base 0x7478b)
byte +3 has the player-race bit of ds:0x7458e set). That is the SAME
OQ-013 ownership byte — the rail shows RESEARCH-OWNED gizmos of the selected
category only. The port's rail (gizmoListForTab) must apply the
techRowOwnedFor gate to match; placement itself (0x49698) has NO research gate
— availability is enforced at the RAIL, not at the slot.

CLICK FLOW, FULL (msg numbers from the windows.txt manifest dispatch):
  msg 8  (0x4deb8) HOVER: pick 0x4d748 -> ds:0x6974 (cached cell ordinal, -1
          off-grid), repaint. THE CLICK MESSAGES DO NOT RE-PICK.
  msg 4  (0x4e3bb) LEFT-CLICK IN RECT: gates [win+0x35] enabled + rect
          [win+8..0x10]x[win+0xc..0x14] + [win+0x233]!=-1 + [0x6974]>=0, then
          PLACE(0x49698) with the CACHED cell and gizmo [win+0xb8]>>24; on
          success also SFX 0x4fb30(0x78638) when [win+0x57]>>16 != -1, stamps
          [win+0xbd]=-1 (dirty), repaints.
  msg 5  (0x4e485) RIGHT-CLICK IN RECT: same gates (no [0x89524] check, reads
          ds:0x6974 directly), REMOVE(0x496e4) at the cached cell, same
          dirty+repaint tail.

## F10 — REDESIGN SWEEP 0x497a8 (measured full body, 2026-12-09)

0x497a8(design=eax, new_hull=dl) (called ONLY from the hull cycle 0x4e6d2):
  if dl == [rec+0xaa]: return -1 (no-op, 0x497b5/0x4986f)
  new_cap = WORD table[new_hull] at 0x6842+2*h  (0x497c8 `mov edx,[edx*2+0x6842]`
            + `sar edx,0x10` — the u16 sits in the dword's HIGH half)
  if new_cap < [rec+0x15e] filled: return 0 REFUSE (0x497da/0x497dc)
  SWEEP 0x497ec..0x4981f over OLD slots esi = 0..[rec+0x15a)-1 (old cap),
  edi = 0: bl = [rec+0xab+7*esi]; if bl != 0xff: REMOVE(esi) then
  PLACE(edi, bl); edi++. That is a STABLE COMPACTION of occupied slots to
  indices 0..filled-1 preserving order (remove-then-place keeps `filled`
  invariant). Slots >= new cap are therefore all 0xff after a successful
  shrink (filled <= new_cap was the refuse condition).
  THEN 0x49534 re-init (writes [rec+0xaa]=new class per tSHIPYARD-2 F6), hull
  NAME re-copy from DAT 0x78484 + hull*20 (0x49838..0x49867, stride-2 chars,
  UNCONDITIONAL — bypasses the player-name gate), recalc 0x49acc. Return -1.
NOTE the cap table read `mov edx,[edx*2+0x6842]; sar edx,16` — the file bytes
at 0x893f2 read as u32 LE are [0,5,10,15] i.e. the u16 PAIRS {0,5},{10,15}:
byte-swapped halves, cap[hull] = HIGH HALF of the u32 at 0x6842+2*hull*... the
sweep reads [hull*2] as a DWORD then takes bits 16..31: cap0=5? check: dword at
0x6842+2*0 (file 0x893f2) = 0x00050000? file bytes 00 00 05 00 0a 00 0f 00 =
u32s [0x00050000, 0x000f000a] -> sar16: hull0 -> 5, hull1 -> 0x000f=15?? NO:
edx = [hull*2] reads at BYTES 0,2,4,6: hull0 u32@0 = 0x00050000>>16=5; hull1
u32@2 = bytes 05 00 0a 00 = 0x000a0005>>16 = 10; hull2 @4 = 0x000f000a>>16=15;
hull3 @6 = 0x??000f00>>16 = 25 (next u16 0x19). VERIFIED: {5,10,15,25} — the
ships.md S18 cap table read EXACTLY as the sweep reads it (file 0x893f2 bytes
`00 00 05 00 0a 00 0f 00 19 00`, u16 stride-2 at +2).

## F11 — PORT LANDED (2026-12-09, rewrite/src, suite 877/877)

WHAT SHIPPED (tests: rewrite/tests/test_hullgrid_tshipyard3.cpp, 5 tests):
  * shipdesign.h/.cpp: kHullGridLeft/Width/Mask tables (F4), hullGridPick
    (0x4d748 verbatim incl. the two signed idiv pairs and the F6 AXIS
    ASSIGNMENT: SCREEN X = 0x193+36*(L+c-row), SCREEN Y = 0xa6+18*(L+c+row)),
    hullGridCellCentre (the paint origin == pick centre, 55/55),
    hullGridCellValid, shipDesignRailRows (the 0x4dcb4 research gate over the
    t264 category list: resReq 0xff or owned row).
  * campaign.h ShipInTransit: designSlots[25] (stride-7 slot byte 0 = gizmo
    id, 0xff empty) + designFilled ([rec+0x15e]); placeDesignGizmo (0x49698:
    idx>cap refuse — idx==cap ADMITTED; same-id-same-slot refuse; filled++
    only on empty->occupied); removeDesignGizmo (0x496e4); setOrbiterHullClass
    NOW RUNS THE REDESIGN SWEEP (0x497a8: refuse iff new_cap < filled — EQUAL
    ADMITS; else order-preserving compaction to 0..filled-1).
  * ui.cpp: the screen OPENS ON ENERGY (0x4dfb8 — refutes the tPLN2-5
    'default WEAPONS' seam); tab press = category select 0x4e5e4 (auto-selects
    the rail's FIRST row when non-empty); rail row click selects the gizmo
    ([win+0xbb] writer 0x4ddaf); MOUSEMOTION caches the pick (msg 8 ->
    ds:0x6974 analogue designHoverCell) and the click arms READ THE CACHE
    (0x4e3bb/0x4e485 do not re-pick); left-click PLACE, right-click REMOVE;
    the paint draws every valid silhouette cell at its measured centre, the
    occupied slots' gizmo ids, the hover box, and the selected-rail box.
  * test_tpln25_wiring_t5 pin updated: the rail draws via shipDesignRailRows
    (superset of shipDesignGizmoRows).

AXIS RESOLUTION (the F6 residue): the msg-4 rect clip (0x4e3c6 bounds against
[win+8]/[win+0x10] = the manifest x0/x1 = 7/476, y 114/472) + the handler
prologue's arg spill settle it: the pick's 18-pitch axis is SCREEN Y, its
36-pitch axis is SCREEN X. All 55 cells land inside the manifest rect
(X 43..439, Y 166..454) under this pairing; the swapped pairing puts cells at
X 475 > 476-1 boundary-hugging and Y 130 < 114+16 — the witness
work/screens/t253/design2_defenses.png grid (bottom-left row of 2 near
(45,450), tip near (400,170)) matches THIS pairing.

NOT MEASURED / SEAMS (kept honest): the gizmo ICON per slot is text stand-in
(gizmo id number) — the slot-sprite record index law is unmapped; the ghost
paint is a box stand-in; the rail row art (SHAPEFRAME 7 bands) is text-only
(tPLN2-5 seam unchanged); hover pick uses SDL mouse motion (the vendor's msg 8
cadence is framework-internal); slot stride bytes 1..6 (per-slot stats,
OQ-019) are not modelled; SAVE/LOAD of designSlots is NOT wired (the
ShipInTransit serializer does not carry them yet — OQ-019 owns persistence;
the NEXT ACTION (tSHIPYARD-5) takes persistence + the HULL-tile readout.
