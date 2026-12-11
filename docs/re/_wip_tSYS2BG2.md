# tSYS2-BG2 (D44 item 7) — system-view BACKGROUND ART: galaxies/nebulae

Assignment (docs/STATE.md NEXT ACTION 2026-12-09): the galaxies and nebulae
pictures are MISSING from the system-view background. Star behaviour under
camera movement is confirmed correct by the user, so this is ART + PLACEMENT,
not camera.

Unmeasured going in:
  (a) is extracted/ascend01/data/nebulae.shp (15,973 B) the galaxy/nebula art
      at all;
  (b) its record -> placement law (which record, which position, which scale);
  (c) its layer order relative to the star field.

Base (already closed, do NOT re-derive): docs/re/_wip_tSYS2BG.md F1..F16 —
background star pass fn 0x1e698 inside frame painter fn 0x1d85d, sprite table
[window+0xab], index 4*star-art-index + distance-class, thresholds 220/440/660,
no zoom (focal f = B*s0 = 766.7 px, principal row Hc = 438.2), pin
bgstars_law_tsys2bg.

Method mandated by the assignment: windows.txt + shape-library registry census
FIRST, not a sprite sweep (the lane-sprite lesson).

## SITTING CHECK (before working, per loop contract)
live-timeline.jsonl mtime moves every ~10 s because the capture rig re-banks
save slots 41..60 continuously; the TURN has been 1086 since 01:13 (watch.out
line 184098 `52.sav 01:13:42 t=1086`) and is still 1086 at 04:06. No new
sitting -> scripts/r1_t85g_sitting.py correctly NOT run, assignment stands.

## FINDINGS

## BG2-F1 (MEASURED 2026-12-09, scripts/tSYS2BG2_registry.py on
## work/r1/playcap/save/*.sav, 20/20 saves) — nebulae.shp IS LOADED DURING
## SYSTEM-VIEW PLAY, at shape-cache slot 54, and it is batfx.txt LINE 3.
Registry census (ctx ds:0x9f10c, name at +0x7d0+id*0x32 cp437, 145 slots
populated in a live turn-1086 SYSTEM-view save) puts the battle/system libs
contiguously: 16battle.shp=51, suns.shp=52, lanes.shp=53, **nebulae.shp=54**,
shield.shp=55. cos_star.shp and stars.shp/galaxy.shp are ABSENT from the
registry (cos_star is the star-dot lib per _wip_tSYS2BG F7 and is loaded
elsewhere/not cached here).
  THE LIBRARY INDEX TABLE IS batfx.txt LINE ORDER, LOADED AT 0x1ad96..0x1ae5f
  (measured in _wip_tSYS2LANES-F20.md S3): 0x1ad96 opens batfx.txt (count line
  `81`), 0x1ae42 `mov eax,0x9f10c; call 0x1fe20` registers each NAME line and
  0x1ae4c `mov word [esi+0x19c6],ax` stores the slot into TABLE[i], i = LINE
  INDEX. extracted/ascend00/batfx.txt line order: 0 planets, 1 suns, 2 lanes,
  **3 nebulae**, 4 shield, 5 destroy, 6 destroy2, ... So CLASS 3 == nebulae.shp
  in the system-view item producer's class->lib table, and the runtime slot
  54 I measured IS the third name line. This is the cheap registry join the
  lane-sprite lesson asked for: no sprite sweep was needed.
  TOOL PITFALL BANKED: the shp.md S11 REGISTERED flag is the byte at
  ctx+id*0x32+0x7d0 — which is the NAME FIELD'S FIRST BYTE (NAME_OFF is also
  0x7d0). Gating on +0x7cd reads the previous slot's NUL padding and yields a
  false "0 slots registered" (my first run). Gate on non-empty name.

## BG2-F2 (MEASURED 2026-12-09, work/r331_disasm.txt 0x1d714..0x1d7a8) — THE
## VENDOR EMITS A DEDICATED NEBULA ITEM KIND 4, CLASS 3 (= nebulae.shp), ONE PER
## TABLE RECORD, FROM A 9-RECORD WORLD-POSITION TABLE AT ds:0x4348d STRIDE 13.
Inside the system-view item producer FUN_0001d39c (the same producer that emits
kind 0 = star/suns.shp class 1 at 0x1d417, kind 1 = planets class 0, kind 3 =
lanes class 2 at 0x1d60c) the NEBULA loop is:
    1d716  mov dx, WORD ds:0x43502      ; COUNT (u16)
    1d725  test dx,dx / jle skip        ; zero count -> no nebula items at all
    loop 1d730..1d785:
      1d740 mov edx, 0x4348d
      1d737 mov eax,[esp+0x1be]; sar eax,16; imul eax,eax,0xd   ; i*13
      1d748 add edx, eax               ; record ptr = 0x4348d + i*13
      1d745 mov BYTE [esi], 4          ; *** item KIND = 4 (nebula) ***
      1d74a mov ebx, 0x3               ; *** CLASS = 3 = batfx.txt line 3 =
                                       ;     nebulae.shp (via TABLE[3] at
                                       ;     win+0x19c6, loader 0x1ae4c) ***
      1d74f mov [esi+1], edx           ; item payload = the record pointer
      1d754 movsx ecx, BYTE [edx]      ; *** record byte 0 = the SHAPE RECORD
                                       ;     INDEX into nebulae.shp ***
      1d759 call 0x1ce1c               ; the shared item builder
                                       ; (eax=win, edx=item, ebx=class,
                                       ;  ecx=record index) -> 0x1a270 stores
                                       ;  item+5 = TABLE[class], item+7 = rec
So the nebulae are OBJECT-LIST items like planets/lanes/suns, not a separate
background pass. The star-field pass fn 0x1e698 (F1/F2 of _wip_tSYS2BG) is a
DIFFERENT layer (cos_star dots); the nebula pictures ride the display list.

## BG2-F3 CORRECTION (MEASURED 2026-12-09, 702 saves across ALL banks — the
## earlier "static in every save" claim in F3 above was a 2-lineage sample
## artifact and is WITHDRAWN). THE TABLE IS PER-SCENARIO RANDOM, DRAWN FROM A
## STRICT SHAPE LAW. 702/702 saves decoded have count(WORD ds:0x43502) = 9 and
## exactly TWO distinct tables exist across the corpus (682 saves of the main
## lineage, 20 of the tutorial lineage bank-t273-tutorial645), so the values are
## per-game while the SHAPE below holds 702/702:
  * record count 9, always (702/702).
  * shape-index byte == record index (identity) in BOTH tables.
  * RADIUS IN THE x/z PLANE IS EXACTLY 1000.0: measured r = sqrt(x^2+z^2) =
    999.999..1000.001 for all 18 records of both tables (float rounding only).
  * THE AZIMUTH IS AN EXACT INTEGER NUMBER OF DEGREES: az = atan2(z,x) is
    355.0000, 331.0000, 268.0000 ... (table A) and 349.0000, 335.0000, 286.0000
    ... (table B) — every one within 0.01 deg of an integer. So the generator
    draws an INTEGER DEGREE and stores x = 1000*cos(az), z = 1000*sin(az).
  * THE y COORDINATE IS AN EXACT INTEGER (all 18 records; table A y in
    89..429, table B y in 52..588 — observed span 52..588, bounds not pinned).
  * RECORD ORDER IS DESCENDING AZIMUTH: table A record order 355,331,268,242,
    193,148,122,95,27 and table B 349,335,286,252,212,164,133,90,50 — both
    strictly decreasing. Two independent tables agreeing on the order is not
    coincidence (1/9! each), so sorting by descending azimuth IS the law.
  * ELEVATION y/r therefore spans ~2.98..30.46 deg: a band ABOVE the plane, not
    a full sphere — consistent with "background behind the system" seen from a
    camera that looks slightly downward.
  NOT YET MEASURED (named residue, does not block the port): the RNG law that
  picks the 9 azimuths and 9 heights for a NEW scenario. Two samples cannot pin
  a generator. The port therefore generates its own ring from ITS seeded RNG
  under the measured shape law (n=9, r=1000, integer degrees, descending sort,
  integer height in the observed band) and names the seam.
  The table is NOT in any extracted data file: scripts/tSYS2BG2_findtable.py
  searched every byte of extracted/ and game/ for the exact 12-byte float
  triple of record 0 (bytes 76 0c 79 44 00 80 a9 43 bd 4f ae c2) — ZERO hits.
  So it is runtime-generated per scenario, NOT vendor data. Hard-coding the
  main lineage's 9 positions would be fitting the sample, not the law.


## BG2-F4 (MEASURED 2026-12-09, work/r331_disasm.txt 0x1c248..0x1c355, the
## item PROJECTION pass) — KIND 4 IS PROJECTED WITHOUT THE STAR-RELATIVE
## SUBTRACTION, GATED ON camera-z>0, AND APPENDED TO DISPLAY LIST A.
The projection pass loops the item array (`mov ebx,[ecx+0x1d32]` at 0x1c1c5,
stride 0x35, cap `win+0x1d2e` = 0x80 allocated at 0x1cfd2) and branches on the
kind byte at 0x1c290 `cmp bh,4 / jne 0x1c37a`. THE KIND-4 BRANCH:
    1c299 mov edx,[esi+1]        ; the record pointer the producer stored
    1c29c mov eax,[edx+0x1]      ; float record+1  -> x
    1c2a6 mov eax,[edx+0x5]      ; float record+5  -> y
    1c2a9 inc edx / 1c2b1 mov eax,[edx+0x8]  ; float record+9 -> z
    1c2c2 lea eax,[esp+0xc4]; 1c2c9 call 0x530b4   ; camera rotation (F11:
                                  pure 3x3, no translation column)
    1c2ce fldz / fcomp [esp+0xcc] / jae 0x1c355    ; DRAW ONLY IF rotated z>0;
                                  a culled item is NOT appended to any list
    1c2dc..0x1c30d call 0x53374(out1, out2,
              sar16[win+0x4f22], sar16[win+0x4f20], [win+0x4e6e])
                                  ; THE SAME pinhole + yaw/elev + focal pair
                                  the background STAR pass 0x1e698 uses
    1c319 mov WORD [esi+0x27], ax  ; screen X
    1c324 mov WORD [esi+0x29], ax  ; screen Y
    1c32f mov DWORD [esi+0x1b], 0
    1c336 mov DWORD [esi+0x23], 0  ; visible flag = 0 (renderer 0x1a88d draws
                                  when [item+0x23]==0, skips when nonzero)
    1c33d mov edx,esi / 1c342 mov eax,[esp+0x134] (= win+0x2d3e = DISPLAY
                                  LIST A) / 1c350 call 0x1a344  ; APPEND
    1c349 mov DWORD [esi+0xf], 0x10000   ; SCALE = 1.0 in 16.16 (S29 law:
                                  0x10000 = 1.0) — set for kind 4 on EVERY
                                  frame, so the nebula never depth-scales.
** NO CURRENT-STAR SUBTRACTION ON THIS PATH ** — contrast the object path at
0x1c43d..0x1c468 which subtracts [win+0x1d1e] xyz from the item xyz before
rotating. The nebula xyz is used RAW, so the ring is anchored to the WORLD
ORIGIN, not to the current star: it rotates with camera yaw (the 0x530b4
matrix) and does not translate when you change system. That is exactly the
user's stated law ("rotates behind the system when rotated, not affected by
zooming") arriving from a completely different mechanism than the star dots.

## BG2-F5 (MEASURED 2026-12-09, renderer 0x1a4f8) — HOW KIND 4 BLITS, AND THE
## ONE GATE THAT CAN HIDE IT.
Renderer FUN_0001a4f8(list, win) walks the list; per item:
    0x1a876 cmp BYTE [esi],4 / jne 0x1a888
    0x1a87f cmp DWORD [win+0x504a],0 / je 0x1a848   ; ***THE NEBULA GATE***
So kind-4 items draw ONLY while win+0x504a != 0. Init 0xffffffff at 0x1ad9b
(window setup, i.e. ON by default); writers: 0x1ef52 (and readers 0x1f50c).
The blit path for every kind except 8 (0x1a5b6 `cmp byte[esi],8 / jne 0x1a6d8`):
    0x1a6f6 mov eax,0x9f10c; 0x1a6fb call 0x1fc34     ; cache lookup by
                                          WORD [item+5] = the batfx TABLE slot
    push ebp(surface), payload, [item+7] (record), [item+0x25]>>16 (x),
         [item+0x27]>>16 (y), 0x48c44 (off-table), 0 (offXY),
         [item+0xf] (SX), [item+0xf] (SY), 0 (flags)
    0x1a702 call 0x5d5a1   ; THE SCALED BLITTER (shp.md S29) — with
                           ; SX=SY=0x10000 it passes straight through to the
                           ; plain blitter FUN_0005caac, i.e. record-size 1:1
The screen coords are the u16 pair the projection wrote (item+0x27 = x,
item+0x29 = y; the blit reads them as u32>>16 — same 16 bits).

## BG2-F6 (LAYER ORDER, from F1 + F4 together) — nebulae are APPENDED TO
## DISPLAY LIST A (win+0x2d3e), which the frame painter 0x1d85d draws FIRST at
## 0x1d893, BEFORE the star-field pass 0x1e698 (0x1d89a), before list B
## (win+0x253a, 0x1d8a7) and before the object list (win+0x1d36, 0x1d92f).
So the answer to assignment question (c) is: NEBULAE BEHIND THE STAR DOTS,
behind everything else in the view. (The star dots are NOT the background art
the user means — they are the separate cos_star pass; both layers exist.)

## BG2-F7 (MEASURED 2026-12-09, extracted/ascend01/data/nebulae.shp container
## per docs/re/shp.md S1) — 9 RECORDS: ONE 26x34 AND EIGHT 72x63.
Container "1.10", N=9, table size 80 = 8*(N+1) (invariant holds). record 0 sits
at table_end=96 (no slot) with the WIDE header `1a 00 00 00 22 00 00 00` =
26 x 34. Records 1..8 have the NARROW header `48 00 3f 00 24 00 20 00` =
72 x 63 with a 36x32 inner box. Library metadata slots N-1/N:
(72,63,36,32) and hotspot i32x2 (-29,-35) — i.e. the 72x63 art is centred on
its anchor to within a pixel (shp.md S1 "shape box + signed hotspot" reading).
Spans 1020..2433 B. THE SHAPE-INDEX BYTE OF THE PLACEMENT TABLE INDEXES THESE
DIRECTLY (byte 0 of record i == i for i=0..8, measured in F3), so nebula slot 0
draws the small 26x34 record and slots 1..8 draw the 72x63 ones.

## BG2-F8 (MEASURED 2026-12-09) — THE KIND-4 DRAW GATE win+0x504a IS A SAVED
## WINDOW OPTION, DEFAULT ON. Init `mov DWORD [ebp+0x504a],0xffffffff` at
## 0x1ad9b (the same setup block that inits the grid toggle 0x503a and the two
## sibling toggles 0x5042/0x5046). Its ONLY writer is 0x1ef52, which stores
## `eax = [esp+0x340c]` inside the window-options LOAD block (the neighbours
## 0x503a/0x503e/0x5042/0x5046 are loaded from [esp+0x33fc..0x3408] in the same
## block), and its only reader other than the renderer is 0x1f50c, which stores
## it back into the options struct at [esp+0x1a04] for SAVING. So it is a
## persisted display option, ON by default, NOT a per-frame condition.
PORT DECISION: draw nebulae unconditionally (the option has no port analogue
yet; adding a toggle would be inventing UI the vendor's option block does not
expose through any measured control).

## BG2-F9 (MEASURED 2026-12-09, work/r1/playcap/save/41.sav) — THE VENDOR'S
## STAR FIELD IS NOT A UNIT SPHERE: the star triple at star-block+8/+0xc/+0x10
## for T=50 stars spans axis0 -412.92..376.95, axis1 -421.93..436.32, axis2
## -421.27..402.44 (spread ~790..860 in all three axes), mean hypot(a0,a2)=286.
## So the nebula ring at radius EXACTLY 1000.000 in the same units sits well
## OUTSIDE the star volume — a background shell, consistent with the user's
## "decorative background behind the system". It also means the port CANNOT
## reuse the star-dot pass's scale-cancelling pure-ratio projection verbatim
## and expect the ring to sit at a plausible depth: the ring's radius is a real
## world radius (1000), and the ring's y (89..429) is a real height.
## THE PORT GAUGE QUESTION (the one real risk in this port): the vendor feeds
## the nebula xyz to 0x530b4 (rotation) then 0x53374 with focal [win+0x4e6e],
## exactly like the star dots, and the port's bgstars_law_tsys2bg pin already
## fixes that gauge at f = B*s0 = 766.7 px with principal row Hc = H + f*tan30.
## The nebulae use THE SAME two calls with THE SAME operands, so the port's
## already-pinned gauge applies unchanged — no new gauge to fit.

## BG2-F10 (WHAT IS STILL NOT MEASURED, honest residue) — (a) the axis MAP for
## the nebula triple into 0x530b4's three input floats: 0x1c29c reads record+1
## into [esp+0xc4], +5 into [esp+0xc8], +9 into [esp+0xcc], and the z>0 cull
## tests [esp+0xcc] — the THIRD float is the depth axis. The port's existing
## star-pass axis map is a named open seam (BG-3 in sysview.cpp); the nebula
## path gives the same three-slot layout as the object path, so the port reuses
## its established map and inherits the same named seam. (b) whether the vendor
## ever shows MORE than 9 nebulae (the count word is 9 in 24/24 saves; a
## scenario with a different count is unobserved). (c) the nebulae's palette
## behaviour (no palette op appears on the kind-4 blit path — flags=0 to
## 0x5d5a1, so plain blit, no tonal table).



## BG2-F11 (MEASURED 2026-12-09, scripts/tSYS2BG2_nebfit.py + _nebident.py on
## the t338 capture work/r1/dbg-t338-20261107-224027/10_state16_screen.png) —
## THE PORT'S BBOX-DIFF DECODER GIVES nebulae.shp RECORDS 44..64 PX ACROSS,
## WHICH IS THE SIZE OF THE PAINTED BACKGROUND PICTURES; THE EARLIER "26x34 +
## EIGHT 72x63" READING IN F7 ABOVE WAS THE WRONG DIMS LAW AND IS WITHDRAWN.
F7 read the dims as a u32/u16 PAIR at the record head. The port's shipped
decoder (rewrite/src/formats/shp.cpp tA1, decompile FUN_00061058) uses the
BBOX-DIFF law dims = (short)[hdr+0x10]-[hdr+8]+1, (short)[hdr+0x14]-[hdr+0xc]+1
with the RLE stream at rec+0x08 (k==0) / rec+0x18 (k>=1) and the bbox quad at
stream-0x10. Under THAT law nebulae.shp is:
    rec0 56x70 L,T=-29,-35   written 1815 px   rec5 47x51 L,T=-24,-27   812 px
    rec1 63x51 L,T=-31,-25   written 1075 px   rec6 60x73 L,T=-31,-36  1033 px
    rec2 44x38 L,T=-24,-20   written 1067 px   rec7 64x46 L,T=-32,-21  1306 px
    rec3 59x51 L,T=-30,-25   written  990 px   rec8 62x51 L,T=-31,-24  1134 px
    rec4 61x45 L,T=-31,-25   written  403 px
The library metadata slot pair is (72,63,36,32 | -29,-35) = the MAX record box
plus rec0's own (L,T), which is why F7 mistook it for the record size. The
(L,T) hotspots are all ~(-W/2,-H/2): the art is CENTRE-ANCHORED, so the
blitter's dest = anchor + (L,T) (FUN_0005d5a1, cited in shp.cpp) puts the
picture CENTRED on the projected table point. THAT is the placement anchor law.

## BG2-F12 (MEASURED, same two scripts) — IDENTITY FIT IS NOT SETTLED BY PIXEL
## CORRELATION, AND THE HONEST NEGATIVE IS BANKED HERE.
Two independent fits over the BatModeWnd field (x1..466 y7..473) of the t338
system-view capture:
 (a) PALETTE-INDEX-SET fit (exact game.pal index match; the kind-4 blit passes
     flags=0 so a painted px must carry one of the record's written indices):
     best score 683/1075 for rec 1 and NO placement anywhere has clash == 0.
 (b) RGB near-fit (tol 24/chan, step 1): best 45.2% (rec 7 at top-left
     (141,200)), runner-up 36.0% — not separated.
 A blob-segmentation pass (scripts/tSYS2BG2_nebident.py) finds 6 candidate
 blobs >=120 px in the field; the two 30x30 ones (x125..154 y125..154 and
 x383..412 y189..218, IDENTICAL index histograms 204/105/194/203/36) are the
 PLANET discs, not nebulae — index-set coverage by rec 1 is 99% for them too,
 which shows index-set coverage ALONE cannot identify a nebula record: the
 nebula palettes are broad (40..84 distinct indices each) and overlap the
 planet/galaxy palette families. The one blob with a warm (index 197/198 =
 brown/maroon) histogram is x150..175 y193..217 (26x25, 284 px) = the visible
 spiral-galaxy smudge.
 WHY THE FIT CANNOT SETTLE IDENTITY: the grid, sun, planets, lanes and text are
 all drawn AFTER the nebulae (F6 layer order), so a true placement's pixels are
 partly overpainted, and the capture's camera yaw is unknown so position is a
 free 2-parameter slide. A 2-parameter free slide over a 466x467 field with a
 40-index palette has no discriminating power. IDENTITY STAYS OPEN (named
 residue F10(a)); the port therefore draws record = table byte 0 (the MEASURED
 producer law, F2: `movsx ecx, BYTE [edx]` = record byte 0 indexes nebulae.shp
 directly, F3: byte 0 == the record's own index) and does NOT guess a mapping.
 USEFUL POSITIVE FROM THE SAME RUN: the painted smudge is 26x25 visible px of a
 record whose bbox is 44..64 px wide, i.e. the visible core is about half the
 record box and the faint halo is BELOW the black-background threshold —
 consistent with scale 1.0 (F4's 0x10000) and NOT with a downscale.

## BG2-F13 (MEASURED 2026-12-09, scripts/tSYS2BG2_nebitems.py + the 20-save
## playcap bank) — THE PLACEMENT TABLE'S AXIS MAP IS MEASURED BY THE TABLE'S OWN
## GEOMETRY, AND IT IS NOT THE STAR TRIPLE'S AXIS ORDER. THE PORT MUST SWAP.
The table's own geometry picks out its axes: for ALL 9 records of the playcap
table (work/r1/playcap/save/*.sav, 20/20 saves identical table)
    sqrt(slot0^2 + slot2^2) = 1000.0000 +- 0.0007   (EXACT circle)
    slot1 = a positive INTEGER, 89..429 in this table (52..588 corpus-wide, F3)
so slot0/slot2 are the IN-PLANE pair and SLOT 1 IS THE HEIGHT. The star triple
(star-block +8/+0xc/+0x10) cannot discriminate: BG-F9 measured its three axis
spreads as ~790/860/823 — a near-isotropic shell, so ANY permutation of it
looks the same, which is exactly why seam BG-3 was unmeasurable from stars
alone. The nebula ring is the anisotropic object that breaks the tie.
CROSS-CHECK THAT PICKS THE SIGN (the decisive one): the port's PINNED visible
elevation band for the background layer is -32.5..-0.65 deg (docs/re/
_wip_tSYS2BG.md F16, rows 7..473 of BatModeWnd, f = B*s0 = 766.7 px,
Hc = H + f tan30 = 438.2). Reading slot1 as DEPRESSION below the plane level,
the 9 records sit at
    az 355 y339 e=-18.73 | 331 y118 e=-6.73 | 268 y333 e=-18.42 |
    242 y305 e=-16.96 | 193 y418 e=-22.68 | 148 y 89 e= -5.09 |
    122 y270 e=-15.11 |  95 y304 e=-16.91 |  27 y429 e=-23.22
ALL NINE inside the visible band. Read the other way (slot1 = elevation ABOVE)
every one of the nine lands ABOVE the horizon row H = -4.5, i.e. off-window, and
the vendor would paint NO nebulae ever — contradicted by the t338 capture, which
shows one. So: SLOT 1 POSITIVE = DEPRESSED BELOW THE CURRENT STAR'S PLANE LEVEL,
and the vendor's ring is designed to sit inside the visible band. Projected
rows for the nine (port gauge, yaw = az so each faces the camera) = 82..347,
inside BatModeWnd y7..473; the t338 visible smudge (blob box x150..175 y193..217,
centre row ~205) inverts to elevation -13 deg, matching the 15..19 deg cluster.
CONSEQUENCE FOR THE PORT (this is the seam-BG-3 tie-breaker): the nebula triple
feeds 0x530b4 in slots (+1, +5, +9) = (plane_a, HEIGHT, plane_b) while the star
triple feeds (+8, +0xc, +0x10) and the port's star map reads those as
(plane x, plane y, height z). The port must therefore feed the nebula ring to
its OWN projector as (x = slot0, y = slot2, z = -slot1) — the height moved to
the port's third slot and negated to the depression sign.

## BG2-F14 (NEGATIVE, banked so nobody re-tries it) — THE VENDOR'S PROJECTED
## KIND-4 ITEM ARRAY IS NOT RECOVERABLE FROM THE BANKED SAVES. [CORRECTED
## 2026-12-11 tSYSVIEWBANK-1: the ITEM-ARRAY half of this finding STANDS and is
## now shown over 786 blobs across 403 save dirs; the WINDOW-OBJECT half was
## WRONG — scripts/tSYS2BG2_nebwin.py:124 indexed its u32 candidate view as if
## it were a byte view (base = int(c)-CAP_OFF instead of 4*c), read the wrong
## bytes, and mistook the resulting zeros for absence. The BatModeWnd window
## object IS resident in every readable save at ds 0xd9a89c (magic 0x12345678,
## class name at +0x20), and its focal [win+0x4e6e] reads 726.2952270507812 —
## a game/ascend02.cob constant, 14 copies, neighbourhood {0.0,1.0,35.0,FOCAL,
## 1.0,100000.0}. See docs/re/_wip_tSYSVIEWBANK1.md F1..F10 before re-reading
## this paragraph.] The producer stores
the item payload as the LITERAL ds-relative dword 0x4348d + 13*i (0x1d740 +
0x1d748, then `mov [esi+1],edx`), which is a near-unique needle; scanning the
whole 17.1 MB Memory blob of every playcap save for `kind byte 4 at p-1 AND
dword[p+1] == 0x4348d+13i` finds ZERO hits (scripts/tSYS2BG2_nebitems.py). A
wider signature scan (cap [win+0x1d2e]==0x80 AND toggle [win+0x504a]==0xffffffff
AND count [win+0x1d32] <= 0x80) finds exactly ONE candidate block and its count
is 0 with focal 0.0. Conclusion: the system-view window object and its item
array are NOT resident in these turn-1086 saves (the bank is not a
system-view-open state), so the vendor's own projected screen x/y for a nebula
cannot be read this way. The camera yaw for the t338 capture is likewise not in
any save. THE PORT THEREFORE DOES NOT FIT A CAMERA: it projects the ring with
the port's ALREADY-PINNED background gauge (F16, f = 766.7, Hc = 438.2, yaw
from the view's own rotation control) and inherits seam BG-3's yaw convention —
the ring's ABSOLUTE azimuth on screen is a seam, its relative rotation and its
elevation band are measured.


## BG2-F15 (PORTED 2026-12-09, tSYS2-BG2) — THE PORT NOW DRAWS THE BACKGROUND
## GALAXY/NEBULA PICTURES. `ascend::ui::systemNebulae(seed, fc)`
## (rewrite/src/ui/sysview.h/.cpp) emits the ring; ui.cpp paints it immediately
## after the BatModeWnd black fill and BEFORE the star field, which is the
## vendor's layer order (kind-4 items are appended to DISPLAY LIST A at 0x1c350
## and the frame painter 0x1d85d draws list A first at 0x1d893, ahead of the
## star pass 0x1e698 at 0x1d89a). Library = nebulae.shp loaded as batfx.txt
## LINE 3 (class 3 at producer 0x1d74a, runtime shape-cache slot 54 measured
## 20/20 live saves by scripts/tSYS2BG2_registry.py). Record index = the table
## ROW index (byte 0 == row, F3). Blit scale 1.0 always, centre-anchored
## (0x1c349 writes item+0xf = 0x10000 every frame; the records' bboxes are
## centred, hotspot (-29,-35) of a 72x63 box per the library metadata slot).
## The projector is the ALREADY-PINNED background gauge (F16 of
## _wip_tSYS2BG.md: f = B*s0 = 766.7, Hc = H + f*tan30 = 438.2) with the F13
## axis map (x = slot0, y = slot2, z = -slot1) and NO current-star subtract
## (0x1c299 feeds the triple raw, unlike the object path's 0x1c43d) — so the
## ring is WORLD-ANCHORED: it rotates with yaw and does not translate when you
## change system. Depth cull at rotated-depth <= 0 = 0x1c2da.
## NAMED SEAMS SHIPPED WITH, NOT STUBBED SILENTLY (header comments carry them):
##  BG2-A the vendor's RNG that picks the 9 azimuths/heights for a NEW scenario
##  is unpinnable from two observed tables, so the port draws its OWN ring from
##  Campaign::scenarioSeed() under the measured SHAPE law (n=9, r=1000 exact,
##  integer degrees, integer height in the observed band 52..588, sorted
##  DESCENDING by azimuth, record index == row). Absolute azimuths therefore
##  differ from a vendor game's; radius, elevation band, rotation behaviour,
##  layer order, scale and record choice do not.
##  BG2-B the vendor's per-capture yaw is not recoverable from any banked save
##  (F14), so the port uses the view's own rotation control.
##  BG2-C the vendor's kind-4 draw gate [win+0x504a] is a saved display option,
##  init 0xffffffff = ON (F8); no port analogue, so the port draws unconditionally.

## BG2-F16 (WITNESSED 2026-12-09, scripts/tSYS2BG2_witness.sh + _witness.py on
## a headless port render of the live campaign) — THE SHIPPED BUILD PAINTS THE
## ART WHERE THE LAW PREDICTS, ABOVE THE FIELD'S NOISE FLOOR. The witness
## re-derives the ring independently in Python from seed 5, picks the record
## whose predicted anchor lands inside the BatModeWnd field, and counts pixels
## whose palette index EXACTLY matches the nebulae.shp record's own painted
## pixels: rec 7 az 81 anchor (359,236) -> 105 exact-match px of 1321 written
## (the rest are the record's transparent/occluded span and the star dots drawn
## over it), and the CONTROL (the same record shifted +140 px away from the
## predicted anchor) -> 0 exact-match px. Predicted total 105, control band 0 of
## 1042: the match is positional, not a colour-paleness artefact. A visual read
## of the same frame confirms a spiral-galaxy picture in the dark field where
## none was drawn before this change. Pins: rewrite/tests/test_nebring_tsys2bg2.cpp
## (nebring_law_tsys2bg2, nebring_elevation_band_tsys2bg2 — 25 CHECKs: n=9,
## r=1000, distinct integer azimuths, height in band, DESCENDING order,
## record==row, world-anchored (star argument absent from the signature),
## depth cull, and GOLDEN screen anchors for seed 5. MUTATION VERIFIED 2026-12-09: flipping `z = -double(h[i])` to
## `+double(h[i])` at sysview.cpp:541 makes nebring_law_tsys2bg2 FAIL 4 CHECKs
## (lines 89 `!a.empty()`, 119 `moved`, 148 `g0.size() == 2`, 184 `ringDiffers`)
## = 865 tests / 4 FAILED; the restored file is 865/0. The elevation-band pin
## does NOT catch the flip (it constrains the band, not the sign) — the golden
## anchors are the pin that holds the sign.
