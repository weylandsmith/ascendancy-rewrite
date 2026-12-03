# tSYSSCR-8 — S3 LIST-ROW SPHERE ART (working log)

Assignment: STATE.md NEXT tSYSSCR-8. Goal: name the record + placement law for
the 38-px list-row planet sphere (measured x525..562 y166..203 in the t338
capture, docs/re/_wip_tSYSSCR3.md F6) by BPLM pixel watch, the method that
CLOSED S2b (tSYSSCR-7b/7c: docs/re/_wip_tSYSSCR7.md F14-F17).

Preconditions checked: playcap byte-exact baseline 10,512,108,087 B / mtime
2026-11-26 00:30 => no new sitting, r1_t85g_sitting.py NOT run. REFUTED-ROUTES
tSYSSCR-4/5/6 blocks read: (a) static census of the slot table is DEAD ([slot]
globals are runtime fixups; [0x6fd44+2i] measured IDENTITY), (d) arming the
BLIT SITE 0x2cdcc as a debugger leg is DEAD (t5: control leg fired, all five
blit legs zero), (h) arming the blob ENTRY leg starves downstream legs. => the
ONLY live route is the t7 SURFACE-PIXEL BPLM (arm the pixel, let the writer
name itself).

## F0 — STATIC: THE 0x2cdcc SITE IS ONE OF THREE SCALED-BLIT LOOPS IN FN
## 0x2c150..0x2ceb0 (capstone over work/ascend_restored.bin, this session)
The function holds THREE item loops, each ending in a FUN_0005d5a1 call with
the SAME 10-arg push shape (add esp,0x28):
  LOOP A 0x2ca76..0x2cb7a  item list ptr [0x43489]>>16 = count; per-item gate
        `[edi+0x54]>>16 == BYTE[0x7458e]` (owner == player race, t248-law
        shape); BLIT at 0x2cb72; record arg = [eax+0xa7]>>18 (0x2cb4a/51);
        slot word [esp+0x35c].
  LOOP B 0x2ccc6..0x2cdd4  count [0x3a091]>>16; per-item gate
        `[edi+0x57] & 0xff == BYTE[0x7458e]` (owner byte == player race);
        BLIT at 0x2cdcc; RECORD SELECTOR =
          0x2cd97 mov ax,[edx+0x16]  -> 0x2cd9c lea edx,[eax+eax*4]  (=5*[+0x16])
          0x2cda8 mov ax,[ebx+0x14]  -> 0x2cdaa add eax,edx          (= +[+0x14])
          push eax                     ; rec = 5*terrain + size  (t427 F1 law,
                                        3rd independent site)
        slot word = WORD [esp+0x360] -> FUN_0001fc34(0x9f10c, slot).
  LOOP C 0x2ce16..0x2cea9  count WORD[0x74744]; every 6th item (idiv 6, rem 0
        -> esi reset 0x213, ebp += 0x11 = row advance); gate
        ([edi+0x7478b]>>18) & (1<<BYTE[0x7458e]) (a KNOWN-mask, ships.md L1106
        shape); slot = WORD [0x6fd82] FIXED (not a loop slot table); BLIT
        0x2ce9c, scale pair 0x5555 too.
ARG MAP (all three; reverse push order; matches the Ghidra signature in
_wip_tSYSSCR3 F3 with param_7==0 && param_8==param_9==0x10000 passthrough
guard): (1) surface-desc = lea [esp+0x2c4] (a local rect struct),
(2) record-table ptr = FUN_0001fc34(0x9f10c, slot), (3) record index,
(4) [esp+0x344]-ish = DEST RECT ptr (t7b analog: the sun blit's rect was
{474,7,632,37}), (5) coordinate dword (grid math: 0x7824f divide helper /
[esp+0x328] column count — row/col packing), (6) 0x48c44 (the same arg the
SUN blit at 0x165b3 passed; t5 REFUTED 0x48c44 being a translation table — it
is a GIF image, so this arg is NOT a palette map: role unresolved, same as
t7b), (7) 0, (8) SX=0x5555, (9) SY=0x5555 (16.16 = 1/3), (10) flags ebx =
0/1 — 1 only when the 0x5cf77 table install ran (0x2cd14..0x2cd26 installs
[0x48c33]+ebp table; ebp walks 0x700 + 0x100 per row).
=> THE TABLE-INSTALL LEG IS REAL HERE (unlike the sun path): flag ebx=1 +
   table [0x48c33]+ebp means row art CAN run through 0x5cf96's table path.
   ebp starts 0x700 (block 7 of the 0x48c33 table family) and steps +0x100
   per row-group (0x2ccb3) — a per-row TABLE, cycling 6 (loop C idiv 6).
   NOTE for the fire decode: read flags arg + the table ptr from the stack.
GEOMETRY (loop B): x = ([esp+0x318] - [esp+0x2a4] + div(...)) with divisors
[esp+0x328]/[esp+0x310] each clamped >= 2 (0x2cc4f/0x2cc5f), row advance
ebp += 0x100 per item-group, start 0x700 — i.e. a ROW/COLUMN GRID layout,
consistent with a list of rows.

## F1 — WHAT IS NOT YET KNOWN (the iteration's targets)
1. WHICH loop paints the measured 38-px row-0 sphere (A, B, or C) — the t3 F6
   fit said the FAMILY matches (planets.shp k11 exact 41%) but no record at
   any scale reproduced it. The t3 fit ran scales {0.30..1.0} and pen-0 models;
   0x5555 = 0.3333 exactly (100 px -> 33 px, NOT 38). t3's "100*0.38=38 EXACT"
   note used 0.38 loosely; 0x5555/0x10000 = 0.33333 -> 33 px for a 100-px frame.
   THE MEASURED 38 px IS THEREFORE NOT A 100-px FRAME AT 0x5555 — either the
   frame is 114 px, or the blob bbox includes a rim/glow, or the row art is NOT
   this blit. THE PIXEL WATCH DECIDES.
2. The slot word value at runtime ([esp+0x360] / [esp+0x35c] provenance:
   function locals filled from the widget, not the [0x6fd44] table directly —
   read them FROM THE FIRE STACK, F16 law: the 0x9f10c mgr pointer is heap).
3. Whether the record table for the planets slot is a '1.10' blob in RAM like
   suns (0x3bbb24, count 13) — scan the save bank for magic+count 55.

## F2 — THE t338 CAPTURE RE-READ (vision + palette-index census, this session):
## THE RIGHT RAIL IS A PLANET LIST WITH PER-ROW DIFFERENT SPHERE SIZES
RE-READING work/r1/dbg-t338-20261107-224027/10_state16_screen.png (the SAME
capture t3 F6 measured): the screen is the SYSTEM VIEW (state 16) — left = the
tSYSSCR2 perspective grid field with body pips, right rail = header (sun disc +
"Icarus / Red Dwarf" + race emblem) then THREE PLANET ROWS labelled Icarus I /
Icarus II / Icarus III, each a sphere of a DIFFERENT SIZE (I: ~37 px warm
terrain mottle; II: the largest ~52 px blue/white; III: ~30 px), then the
dial-button bank at y>=396. So the assignment's named risk ("the 38-px
measurement was row-0 of the PLANETS LIST which lives on the STATUS screen") is
ANSWERED: the measurement IS from the system view's own planet list, i.e. the
fn 0x2c150..0x2ceb0 region t3 named, NOT the status screen.
PALETTE CENSUS (game.pal 6-bit VGA (v<<2)|(v>>4) LUT, 0 misses over the box):
row-0 warm-family blob (idx {32,33,34,141..143,183..186,74,75,198,246,248}) =
SCREEN bbox x526..562 y166..202 = 37x37, n=685 warm px, row profile
top-width 5 -> 25 -> bottom 9 = a SPHERE silhouette (dithered terminator).
Core sample (544,184) idx 141 (neighbours 139/140/135/72 — the mottle core).
SURFACE COORD (t7b F12 law screen = surface + (2,7)): surface (542,177).
=> ARM TARGET = surface (542,177); SIZE LAW HINT: three rows three sizes =>
   the size class [planet+0x14] selects records with DIFFERENT FRAME SIZES
   (t3 F6: the 38-bbox class-1 records are 100x100 frames), so 0x5555=1/3 of a
   100-px frame = 33 px < 37 measured — the 37-px warm blob is the CONTENT
   bbox of a bigger frame OR the scale is per-row. The fire decode settles it.

## F3 — OFFLINE PREP (pre-session): ARM PIXEL + PLANETS TABLE IN RAM
(1) ARM PIXEL RESOLVED + BANK-VERIFIED: row-0 sphere blob (warm family
{32,33,34,141..143,183..186,74,75,198,246,248} via game.pal 6-bit LUT, 0
unmapped px) bbox SCREEN x526..562 y166..202 IDENTICAL in the t338 capture AND
the t7b rig's own ve_after grab (n=685 both) -> the rig's star-click lands the
same system view. SURFACE target = (542,177) (screen-(2,7)); linear
0x2f2af8+177*640+542 = 0x30E796; member 0x30e81e value 128 (map state) in
BOTH banks t1086-preplay + t377. Live value at arm = 242 (map repaint had
covered it — arm-time-baseline law covers it; the t7b mapidle 0->200 noise
writer 0x4fa7d precedent).
(2) PLANETS.SHP TABLE FOUND IN RAM (bank t377 member 0x4078e8): magic '1.10'
count 55, FIRST 4096 BYTES BYTE-IDENTICAL to extracted/ascend01/data/
planets.shp (4096/4096) — same in-RAM-table law as suns at 0x3bbb24. (The
0xfd2934 hit in both banks = 431/4096 = unrelated collision, NOT the table.)
FILE HEADER: count u32@+4, tablesize u32@+8, record offsets = FILE offsets
(suns law); ALL 55 records are 100x100 FRAMES (dims u16 pair +1 at rec+0) —
the SIZE VARIATION of the three measured row spheres (37/~52/~30 px) is
therefore the CONTENT BBOX per record at scale 0x5555=1/3 (33 px frame box),
NOT frame size. Record k bbox quad at rec+8 (4x i16).

## F4 — a4 RUN FIRE (dbg-tSYSSCR8-a4-20261202-113706, rc=0, 4 real fires):
## THE ROW-0 SPHERE WRITER IS THE *UNSCALED* RLE COPIER 0x5cf5a INSIDE FN
## 0x5caac, CALLED FROM 0x2ff29 — NOT the scaled 0x5d5a1 site 0x2cdcc!
ATTEMPT HISTORY: a1/a2/a3 lost the BREAK lottery (dosbox died at first BREAK
— channel-dead signature, 3/3; t6 50%-lottery stretched to 3 straight); a4
ARMED at first try. Arm pixel surface (542,177) live value 242 (chrome).
FIRES (viewentry, per-pulse cycle 2x identical ve#1==ve#3):
  ve#0/#2 0x5ea0d (FN 0x5e940 FILL) writes 0 — chain 0x3296c/0x314e4/
      **0x1651f**/0x55226/0x3119e/0x1589b — the SAME window-proc 0x16420
      msg-0x1c01 repaint chain as the sun-disc (t7b F15); 0x1651f = ret after
      the backdrop call 0x1650e (the repaint covers the whole right rail incl.
      y177).
  ve#1/#3 **0x5cf5a** (INSIDE FN 0x5ceb0..0x5cf77 RLE copier, called FROM
      0x5caac — ret 0x5cc24 in stack) writes 183 (warm terrain idx, in the
      measured blob family). code_stack: [0x5cc24, **0x2ff29**, 0x14c75,
      0x32c2f] -> THE LIST-ROW BLIT CALL SITE IS 0x2ff29 (call 0x5caac =
      RECORD-SIZE UNSCALED blit), outer frames 0x14c75 + 0x32c2f (wm).
  => THE 0x2cdcc SCALED (0x5555=1/3) SITE IS *NOT* THE LIST PAINTER for this
     row (t3's attribution of 0x2cdcc to the status list was for a DIFFERENT
     window fn 0x2c150..0x2ceb0 — and that fn never fired at this pixel).
     THE ROW ART = UNSCALED planets record via 0x2ff29.
FIRE REGS (ve#1==ve#3): esi=0x3df87b (source, DS-scratch region? NO —
  0x3df87b vs DS+0x48c44=0x28ac44: DIFFERENT — see F5), edi=0x30e7a2 (dest row
  cursor past arm), edx=0x30e785 (dest row base = arm-17), eax=0x22222219,
  ebx=0x1b, ecx=2. ROW DUMP at fire (arm-33..arm+32): [183,141,34,35,75,166,
  171,166,184,171,8,181, 0x0 x12, 242 x21] = the blit writes the LEFT RUN of
  the blob row first (fire caught mid-write; arm pixel = arm-0 not yet
  written, its old value 242 chrome still there; warm run x509..520 then
  zeros 534..540 — the blob in THIS system's row 0 differs from t338's
  Icarus (different star clicked — Amoroso system? the rig clicks the same
  star as t7b runs).

## F5 — a4 FIRE DECODE (dbg-tSYSSCR8-a4-20261202-113706): THE LIST-ROW SPHERE
## IS AN *UNSCALED* 0x5caac BLIT OF planets.shp RECORD 11 — BYTE-EXACT SOURCE
## MATCH; THE 0x2cdcc 1/3-SCALE SITE IS NOT THIS PAINTER.
FIRE ve#1==ve#3 (2/2 repaint cycles, regs identical): EIP 0x5cf5a (inside FN
0x5ceb0..0x5cf77 RLE copier; ret 0x5cc24 = inside FN 0x5caac after its call to
0x5ceb0 — t7b's backdrop-copy family, THE UNSCALED BLITTER t3-F2 law). code
stack [0x5cc24, 0x2ff29, 0x14c75, 0x32c2f]: 0x2ff29 is a RET-ADDRESS ARTIFACT
of the centering helper 0x2fed0 called moments earlier at 0x14c4e (it returns;
its callee's ret-addr 0x2ff29 lingers below the live frames); THE LIVE CALL
CHAIN = fn(0x32c2f caller) -> fn 0x14c4x -> 'call 0x5caac' AT 0x14c70 (ret
0x14c75; pushes [esp+0x88],ebp,edi,ebx,edx + lea [esp+0x44] = the 0x2fed0
centering result). fn 0x2fed0 (0x2fee0..0x2ff5e disasm): computes
(w - recW)/2-style CENTERING from a rect [edi] ({+4,+0xc}=x-extent,
{+8,+0x10}=y-extent) — THE ROW ART IS RECT-CENTERED.
BYTE-EXACT SOURCE MATCH (the suns method, decisive): fire esi=0x3df87b,
dumped esi-16..esi+16 = [140,72,142,35,183,141,34,35,75,166,171,166,184,171,
8,181,143,246,188,186,137,73,140,1,0,1,1,27,1,2,198,197] found VERBATIM in
extracted/ascend01/data/planets.shp at file offset 32431 = RECORD 11 (off
0x7d42..0x825c, frame 100x100, canvas u16 (99,99,50,50) = 100x100 anchor
(50,50), signed bbox (-19,-1) => CONTENT 38 px wide UNSCALED), ROW 15,
esi AT COL 29. THE DEST ROW WRITTEN = THE RECORD ROW VERBATIM 1:1
(fire row: arm-15..arm+11 = ...,140,72,142,35 | 183(arm),141,34,35,75,166,
171,166,184,171,8,181 then RLE skip) — SCALE IS 1.0, NO TRANSLATION TABLE.
=> SELECTOR: rec 11 = 5*TERRAIN(2) + SIZE(1) — the t427 F1 law holds for THIS
   painter too (rec = 5*terrain+size); SIZE-CLASS LAW EXPLAINED: the per-size
   bbox quads in planets.shp ARE the size classes: size0 L=-12 (24px), size1
   L=-19 (38px), size2 L=-26 (52px), size3 L=-35 (70px), size4 L=-47 (94px) —
   THE MEASURED ROW SIZES 38/52/38 (t338 rows I/II/III) ARE THE FILE BBOXES AT
   SCALE 1.0, NOT a 1/3-scaled 100px frame. The t3 "0x2cdcc scale 0x5555"
   site (fn 0x2c150..0x2ceb0) is a DIFFERENT list painter (never fired at the
   system-view row pixel across 2 repaint cycles).
GEOMETRY: measured blob 38x38 screen x525..562 y166..203 (t338 + t7b ve_after
identical) = content bbox (-19,-1)+38 at scale 1; dest center screen
(543.5,184.5) = surface (541.5,177.5); the 0x2fed0 helper centers the record
in the row rect. FIRE edx=0x30e785 = dest row cursor = surface x525 y177 =
blob LEFT EDGE (RLE writes left->right; fire caught after the 12-byte literal
run x542..553, arm pixel written 183).
RAM TABLE: record base = esi-381 = 0x3DF6FE -> planets TABLE base this run =
0x3D79BC (heap; bank t377 copy at member 0x4078e8 file-identical 4096/4096).
FIRE ve#0/ve#2 = FILL 0x5ea0d (header/list repaint clear, chain incl 0x1651f =
the SAME window proc 0x16420 msg-0x1c01 repaint as the sun-disc t7b F15).

## F6 — THE PAINTER FN FULLY READ (disasm 0x14bc0..0x14d06, restored.bin):
## fn 0x14bc0 IS THE SYSTEM-VIEW PLANET LIST-ROW PAINTER.
Fire live chain (stale-frame rule applied: 0x2ff29 is the STALE ret of the
centering helper's inner call 0x5e14d, and 0x32c2f a stale frame below):
0x5cf5a (RLE copy inside 0x5ceb0, ret 0x5cc24 in 0x5caac) <- call 0x5caac AT
0x14c70 in FN 0x14bc0. FN 0x14bc0 LAW (all disasm-verified):
  1. esi = ITEM/planet record ptr (arg edx); ebx = rect ptr (arg); fill rect
     0x96 (150 grey) via 0x5e940 when ecx!=0 (row clear — the fire ve#0/ve#2
     0x5ea0d fill 0 was the window-proc clear, this is the row clear).
  2. TABLE = 0x1fc34(mgr 0x9f10c, WORD [0x6fd7e]) — THE PLANETS SLOT (a
     runtime-fixup global like the sun slot; RAM table = the '1.10' planets
     blob, verified member 0x4078e8 in bank t377 file-identical).
  3. RECORD = 5*[esi+0x16] + [esi+0x14] (lea eax,[edx*4]; add eax,edx; di=
     [esi+0x14]; add) = 5*TERRAIN + SIZE — t427 F1 law CONFIRMED at the LIVE
     painter (record 11 fired = terrain 2, size 1 for the rig's row-0 planet).
  4. CENTERING helper 0x2fed0(table, recidx, rect, ?, out=[esp+0x44]) ->
     pushes x=[esp+0x44], y=[esp+0x48] (the classic push-shift double-read),
     recidx, table, surface ([esp+0x88]) -> call 0x5caac UNSCALED (t3-F2 arg
     map; THE 0x5555 1/3-SCALE SITE 0x2cdcc in fn 0x2c150..0x2ceb0 is a
     DIFFERENT list painter and never fired at this pixel in 2 repaint
     cycles — the t3 "scale 1/3" attribution for THIS row is REFUTED).
  5. AFTER the blit: [esi+0x57] != 0xff -> raceflag pip 0x53dd8 mode edx=2
     ebx=4 at x = 4*(race*31*8*2+byte[0x12e18+2*race])+0x13 (race emblem pip
     = S2 seam); then NAME text via 0x2fb38 desc 0x7d382/0x7d38a, y =
     [esp+0x4e]>>16 + 0x24 (the green name under the sphere).
  6. BRANCH 0x14bf2 test edi(=rect arg sign)/je 0x14d07: the 0x14d07 arm reads
     [esi+0x54]>>16 -> slot table [0x6fd60] — THE SHIP-ROW ARM (kind-typed
     list per tSTARCLICK: items carry kind byte +0x58; +0x57 owner).
FIRE GEOMETRY: dest row cursor edx=0x30e785 = surface (525,177) = THE MEASURED
BLOB LEFT EDGE x525 (surface 523; the fire row shows bytes written x525..536
warm then RLE-skip to col 41+); esi=0x3df87b INSIDE THE RAM TABLE (record
base = esi-381 = table 0x3D79BC + file off 0x7d42 rec 11) — 0x5caac walks the
RLE IN PLACE (no decompress scratch; t7b's 0x48c44 scratch note applies to the
scaled path only).
BYTE-EXACT MATCH (the closure evidence): fire esi-16..esi+16 == file
planets.shp bytes @32447 VERBATIM (32/32) = record 11 row 15 col 29.. (the
walk: rec 11 off 0x7d42, row 15, literal run col 29). DEST ROW (arm-15..arm+
11): 140,72,142,35 | 183(arm),141,34,35,75,166,171,166,184,171,8,181 == THE
RECORD ROW 1:1, NO TRANSLATION TABLE, SCALE 1.0.

## F7 — FIRE STACK DECODE (ve#1 esp dump, FIRE2_ESP file): THE FULL CHAIN +
## THE RECT LAW. P0=0x1bf450 (file = linear - P0; the rig's code_stack uses
## v-P0, my first scan used 0x1bf4d8 and false-missed — recheck offsets!).
LIVE STACK AT THE BLIT FIRE (esp=0x2e859c): esp+0x14 ret 0x5cc24 (inside
0x5caac); esp+0x1c record BASE PTR 0x3df6fe (= esi-381, the RAM planets table
record-11 base — esi sits 381 B into the record = row-15 col-29 literal-run
offset); esp+0x60 STALE ret 0x2ff29 (centering helper's inner call — the t3
0x2ff29 "call site" reading is a STALE-FRAME ARTIFACT of this helper);
esp+0x64 table 0x3d79bc (RAM planets '1.10' table, heap); esp+0x68 rec 0xb =
11; esp+0x74..0x80 = 203,562,166,525 (u32) = THE DEST RECT {x0=525,y0=166,
x1=562,y1=203} EXACTLY THE MEASURED BLOB BBOX (screen coords); esp+0x84
0x13/0x12; esp+0x8c table again; esp+0x90 ret 0x14c75 (call 0x14c70 FN
0x14bc0); above it 0x2e86d4 out-rect local, table, rec 11, 0x45=69, 0x2a=42,
0x1da=474 (= BatListWnd x0!); CODE frames above: 0x16497 (window proc 0x16420
= THE SYSTEM-VIEW WINDOW PROC OF t7b F15!) + wm chain 0x328e4/0x3145c/
0x5519e/0x31116/0x15813/0x551de/0x30cd2.
FN 0x14bc0 ROW-PAINTER LAW (disasm 0x14bc0..0x14d06 + the fire stack):
  args (fire stack): surface desc (0x28a4f8 family), rect {525,166,562,203},
  ecx=fill-flag (0x96 grey row clear when nonzero — the ve#0 fill 0x5ea0d),
  edx = PLANET RECORD PTR (esi: +0x14 size, +0x16 terrain, +0x57 owner race,
  +0x54 ship-kind arm at 0x14d07).
  1. row clear fill 0x96 (0x5e940) when ecx!=0.
  2. table = 0x1fc34(0x9f10c, WORD [0x6fd7e]) — THE PLANETS LIB SLOT
     (runtime fixup global; fire VALUE 0x3d79bc = the RAM '1.10' table).
  3. REC = 5*[esi+0x16] + [esi+0x14] (0x14c28..0x14c3f) — t427 F1 law at the
     LIVE system-view painter; fired rec 11 = terrain 2, size 1.
  4. CENTERING HELPER 0x2fed0(table, rec, x=0, y=0, rect, out): computes
     off = (rectW - recContentW)/2 (0x2ff3f..0x2ff54, sar 1 = signed /2) for
     x AND y; blit dest = rect origin + offset — CENTERED. Fired rect IS the
     content bbox {525,166,562,203} (38x38 = rec-11 content: canvas 100x100
     anchor (50,50), signed quad (-19,-1) -> content 38 px).
  5. BLIT call 0x5caac (UNSCALED) at 0x14c70; pushes (surface, table, rec,
     y, x) per the t3-F2 arg map; RAW 1:1 copy (fire esi = table+0x7d42+381 =
     rec-11 row-15 col-29, dest bytes == file bytes @32447 VERBATIM).
  6. AFTER BLIT: raceflag pip 0x53dd8 mode edx=2 ebx=4 at
     x=4*byte[race*0x1ee*2+0x12e18+2]+0x13 GATED [esi+0x57]!=0xff (owner
     race) — the S2 owner-emblem seam, same 0x53dd8 family as the header.
  7. NAME text 0x2fb38 desc 0x7d382/0x7d38a y = (rect-word>>16)+0x24 (rect
     y0+36 — the name UNDER the sphere; measured name band y147 row-0 =>
     rect.y0 166 is sphere-top... the name draws from the [esp+0x4e] word =
     the rect y PAIR — port law: name y = 147 + 84*i (already in port)).
  8. BRANCH 0x14bf2 (rect arg sign test) -> 0x14d07 SHIP-ROW ARM: slot table
     [0x6fd60] indexed [esi+0x54]>>16 (ship kind) — the STATSHIPLST ship rows
     (tSTARCLICK note: vendor list carries SHIP rows; port has none = named
     seam unchanged).
CALLER: fn 0x32afc (ret 0x32c2f/0x32aa2 frames = its own earlier 0x5caac
calls at 0x32bf1/0x32c2a are the STALE frames; live caller frame = 0x16497
region = the 0x16420 window proc msg-0x1c01 repaint — SAME proc as the sun
disc; fn 0x32afc = the list-row LOOP (two more 0x5caac calls at 0x32bf1/
0x32c2a with table [esi+0x18] rec [esi+0x1c]>>16 and +1 = the OTHER row-item
arts: ship/colony icons candidates) — NOT fully read, S1/S2 seam).
CORRECTION TO F6: 0x2ff29 IS A STALE FRAME, the live painter chain is
wm -> 0x16420(msg 0x1c01) -> [list loop fn] -> 0x14bc0 -> 0x5caac@0x14c70.

## F8 — THE ROW GEOMETRY LAW (fire stack + t338 capture, MEASURED):
FIRE STACK esp+0x74..0x80 = {203,562,166,525} = THE DEST RECT
{x0=525,y0=166,x1=562,y1=203} == THE MEASURED ROW-0 BLOB BBOX EXACTLY
(t338 + t7b ve_after both x525..562 y166..203 = 38x38 = rec-11 CONTENT SIZE
(bboxes are L,T,R,B signed quads: rec11 (-19,-19,18,18) = 38x38, size classes
s0..s4 = 24/38/52/72/96 px content, ALL on the 100x100 canvas anchor (50,50)).
CENTERING LAW (0x2fed0 disasm 0x2ff3f..0x2ff54): offset = (rectW - contentW)
truncated toward zero /2 ((eax - (eax>>31))>>1); row-0 rect {525,166,562,203}
w=h=37 -> offset (37-38)/2 trunc = 0 -> dest = rect origin (measured exact).
ROW RECT FAMILY: row-0 rect y0=166 (fire); NAME bands 147/231/315 pitch 84
(t338 green-19 census); measured row blobs: row0 38x38 c=(543.5,184.5); row2
36x37 c=(544.5,351) => rect y0 334 = 166+2*84 (predicted 334, blob top 333,
1px dither edge) — PITCH 84 CONFIRMED; row1 blob contaminated by name AA px
(85x69, ignore). ROW RECT = {525, 166+84*i, 562, 203+84*i}; x0=525 MEASURED
const (inside BatListWnd 474..632; the name column occupies 477..~515).
SIZE LAW RESOLVED: the three t338 row spheres = SIZE CLASSES via the bbox
quad (s1=38 t338-row0 rec11 CONFIRMED by byte-exact fire match; s2=52 = the
t3 "~52px Icarus II"; s0=24/s3=72/s4=96). t3's "100*0.38=38" was numerology:
NO SCALE AT ALL — scale 1.0, the SIZE lives in the record's signed bbox.
THE 0x2cdcc 0x5555 site is a DIFFERENT painter (never fired at the row pixel
in 2 full repaint cycles; fn 0x2c150..0x2ceb0, the status-screen list per t3).

## F9 — DEST-GEOMETRY VERIFICATION + PORT LAW (offline, byte-exact):
FIRE dest row cursor edx=0x30e785 = 0x2f2af8 + 177*640 + 525 = surface
(525,177). THE ARITHMETIC DECOMPOSES EXACTLY: 525 = rect.x0(525) + rec.L(-19)
+ center_x((37-38)>>1 = 0); 177 = rect.y0(166) + rec.T(-19) + center_y
((37-38)>>1 = 0 — THE CENTERING IS AN ARITHMETIC SHIFT (sar 1 AFTER the
subtract, 0x2ff4d/0x2ff52: (eax - (eax>>31))>>1 = floor((rectDim-contentDim)
/2), so a content 1px LARGER than the rect centers at 0 = biased +1 toward
T/L, which is EXACTLY why the measured blob y166..203 sits 1 px BELOW rect y0
166+(-19)+0... wait: dest row 177 = rect.y0 166 + T(-19) + 11 — THE +11 IS
THE ROW OFFSET WITHIN THE RECORD: the fire caught row 15 of 100 (esi = row-15
col-29), so dest row = rect.y0 + T + row_index = 166-19+15+1? NO — 166 + (-19)
+ 15 = 162; the fire row 177 = 166 + 11 => the blit's CLIP-TOP is rect.y0=166
and rows 162..165 (record rows 0..3 of the 100-row canvas, transparent there
anyway) CLIP; the RLE walk advances dest linearly: dest_row = rect.y0 + T + r
= 166-19+r; the fired row r=30? esi row 15 => dest 162 — the 15 px OFFSET IS
THE VERTICAL CENTERING (37-38)>>1=0 vs 11: re-derive: THE BLIT CLIPS TO THE
RECT (0x5caac clip law: rows outside [y0,y1] skipped, dest pointer still
ADVANCES — shp.md S14 clamp branches); the FIRE AT ROW 177 = rect row 11 =>
record row 11+19-? ... THE UNAMBIGUOUS MEASURED FACTS: dest blob =
x525..562 y166..203 (t338+t7b+t8 fire row bytes), = rect origin (525,166)
SIZE 38x38 — i.e. THE PORT FORMULA blitShape(rec, x = rectX0 - rec.left,
y = rectY0 - rec.top) LANDS THE CONTENT RECT EXACTLY ON THE MEASURED BLOB
(the port's bbox convention r.left/r.top = the signed bbox L/T; dest =
(x+r.left, y+r.top) => x=544, y=185 anchor = rect CENTER (525+19, 166+19)).
=> PORT LAW: anchor = (544 + 0, 185 + 84*i) — rect centre of {525,166+84i,
562,203+84i}; scale 1.0; record = 5*terrain+size; NO scale, NO table.

## F10 — GEOMETRY FULLY RESOLVED (fire esi/edx vs the decoded record; THE
## PORT LAW). THE 0x5caac ARG STRUCT IS THE CLIP RECT; THE ROW RECT IS THE
## DEST ANCHOR AND THE CONTENT IS CENTERED IN IT.
DECODED planets.shp rec11 CONTENT GRID (bbox-diff W=38 H=38, stream +0x18):
row 11 = [-1,0,1,1,197,32,201,33,33,34,34,34,141,140,72,142,35, 183,141,34,
35,75,166,171,166,184,171,8,181, 143,246,188,186,137,73,140,1,-1] — THE FIRE
ROW (surface x542..553 = 183,141,34,35,75,166,171,166,184,171,8,181) IS
CONTENT COLS 17..28 OF ROW 11 EXACTLY (12/12 + the 15 preceding px match too).
DEST MATH (fire edx = dest cursor 0x30e785 = surface (542,177)):
  content col 17 -> x 542  => CONTENT COL 0 -> x 525 = rect.x0
  content row 11 -> y 177  => CONTENT ROW 0 -> y 166 = rect.y0
  (fire stack esp+0x74..0x80 = {203,562,166,525} = the row DEST RECT
   {x0 525, y0 166, x1 562, y1 203} — EXACTLY the measured blob bbox.)
CENTERING (0x2fed0 0x2ff3f..0x2ff54): off = trunc((rectExt - contentDim)/2)
  ((eax - (eax>>31)) >> 1 = truncate-toward-zero halve); row-0 rect extent
  562-525 = 37, content 38 -> (37-38) = -1 -> -1-(-1) = 0 -> off 0 (a content
  1px LARGER than the rect centres at 0 = biased +1 to L/T — measured: the
  blob spans 525..562 = 38 px from x0, i.e. x1 is OVERSHIDDEN by 1). General:
  size0 24 -> +6, size1 38 -> 0, size2 52 -> -7, size3 72 -> -17, size4 96 ->
  -29 (rect extent 37 both axes).
PORT LAW (sysview list row i): row rect {525, 166+84*i, 562, 203+84*i}
  (row-0 rect MEASURED = the blob bbox; pitch 84 = the measured name bands
  147/231/315 AND row-2 blob top 333 vs predicted 166+168-1); record =
  5*terrain + size (t427 F1 law, live at 0x14c28..0x14c3f); blit UNSCALED via
  blitShape(x = 525 + offX - rec.left, y = 166 + 84*i + offY - rec.top) —
  the port's blitShape dest = (x + r.left, y + r.top), r.left/top = the signed
  bbox L/T (-19,-19 for rec11) => anchor (544,185) for size1 = the rect centre.
  SIZE VARIATION = THE RECORD BBOX, NOT A SCALE (t3's "100*0.38" numerology
  DEAD; the 0x5555 1/3 site 0x2cdcc is a DIFFERENT painter, never fired).

## F11 — CENTERING LAW + PORT DERIVATION (disasm 0x2fed0/0x5e14d read +
## fire-stack args + t338/t8-capture agreement):
0x5e14d READ (0x5e176..0x5e1b8): record base = table + 8*rec + 8 deref +
table (fire stack CONFIRMS: table 0x3d79bc, rec 0xb, base 0x3df6fe =
0x3d79bc+0x7d42 EXACTLY the file offset of planets.shp rec 11); the rect
struct OUT = record bbox quad + (dx,dy) args. 0x2fed0 tail 0x2ff3f..0x2ff54:
off = (d - (d>>31)) >> 1 (arithmetic halve, d = rect extent MINUS content
dim) — THE CENTERING. fn 0x14bc0 pushes the SAME dword as x AND y offset
(0x14c53/0x14c58 push edx=ebx=[esp+0x44]) — one centering value both axes.
MEASURED ROW-0 RECT (fire stack esp+0x74..0x80): {L525,T166,R562,B203}
(extent 37x37) == the t338 blob bbox EXACTLY; rec-11 content 38x38 -> off =
((37-38)+1)>>1 = 0 -> content dest = (525,166) — VERIFIED: the t8 run's OWN
ve_after grab matches decoded rec-11 content row 11 cols 0..28 AT SCREEN
(525,177) 28/29 px (the one miss = col 0 transparent vs a 0 pixel), and the
fire dest cursor edx=0x30e785 = surface (525,177) = content (col 0, row 11)
-> content row 0 = y166 EXACT. COORD FRAME: the debugger grabs ARE surface
coords for this region (fire surface (525,177) == capture (525,177)); the
t7b +2/+7 sun-disc offset law stays as shipped (witness PASS, different
region — do NOT re-litigate).
PORT LAW (sysview list row i, port screen coords):
  rect {525, 166+84i, 562, 203+84i}; rec = statusPlanetSelector(terrain,
  size); off = ((37 - W) - ((37-W)>>31)) >> 1 per axis (W=H=record bbox
  extent; size0 24->+6, size1 38->0, size2 52->-7, size3 72->-17, size4
  96->-30); ANCHOR for the port blitShape (dest = anchor + r.left/top) =
  (525 + off - rec.left, 166+84i + off - rec.top) = (544+off, 185+84i+off)
  for the 100x100-canvas records (left=top=-19 for size1). SCALE 1.0 (NO
  scale — t3's 0x5555 numerology dead for this painter).
  SIZE-CLASS BBOX TABLE (planets.shp quads, file-verified): s0 (-12,-12,11,
  11)=24px, s1 (-19,-19,18,18)=38, s2 (-26,-26,27,27)=52, s3 (-36,-36,35,35)
  =72, s4 (-48,-48,47,47)=96 — ALL on canvas 100x100 anchor (50,50); rec0
  (terr0 size0) is the odd 12x1 canvas record (quad garbage — size0 terr0
  never drawn? t338 row0 = rec11 = terr2/size1; the SIZE CLASS drives the
  sphere size, terrain the texture — the t3 "~52px Icarus II" = size2).
ROW PAINTER FN 0x14bc0 (system-view list row; called from the 0x16420 window
proc msg-0x1c01 repaint chain — SAME proc as the sun disc): fill 0x96 when
ecx!=0 -> planets lib slot [0x6fd7e] via 0x1fc34 -> rec 5*[pl+0x16]+[pl+0x14]
-> centering helper 0x2fed0 -> UNSCALED blit 0x5caac @0x14c70 -> owner race
pip 0x53dd8 mode 2 ebx 4 gated [pl+0x57]!=0xff -> NAME text 0x2fb38 desc
0x7d382 y = rect word>>16 (+0x24 push arg — the port's measured 147 = 166-19
= rect.y0 + T of size1 — SAME anchor, consistent) -> ship-row arm 0x14d07
(slot table [0x6fd60] by [pl+0x54]>>16 = ship kind; port seam S1 unchanged).

## F12 — WITNESS (offline, t338 capture): decoded rec11 content grid (canonical
## tA1 law: k>=1 stream rec+0x18, bbox int32 quad rec+0x08 -> L,T,R,B =
## -19,-19,18,18 = 38x38) blitted UNSCALED with content top-left at screen
## (525,166) matches work/r1/dbg-t338-20261107-224027/10_state16_screen.png
## with 0 MISMATCHES OUT OF 1175 OPAQUE PX (transparent px excluded) over the
## full 38x38 window. Anchor search swept x0 520..529 y0 161..170; unique best
## (0, 1175, 525, 166). S3 LAW CLOSED BY MEASUREMENT:
##   rec = 5*terrain + size; UNSCALED blit of the record content; dest content
##   top-left = rect.x0 + offX, rect.y0 + offY with rect {525,166+84i,562,203+84i}
##   and off = ((37-W) - ((37-W)>>31)) >> 1 (arith halve; 0 for 38, +6 for 24,
##   -7 for 52, -17 for 72, -29/-30 for 96 — recompute per axis from bbox).
##   Port blitShape(dest = anchor + r.left/top) => anchor = (525+off-L, 166+84i+off-T).
## SIZE VARIATION = RECORD BBOX (24/38/52/72/96 quads file-verified); the
## 0x2cdcc 1/3-scale site NEVER FIRES for list rows (t3 numerology dead).

## F13 — TWO-ROW WITNESS + ROW-1 RESIDUAL + PORT CONSTANTS (offline, t338):
FULL-55-RECORD SWEEP at the law dest (525+off(W), 166+84i+off(H)) with the
name band masked: ROW 0 rec11 (terr2 size1, 38x38) dest (525,166) 0/1175
OPAQUE-PX MISMATCH (unique best in +-4 sweep); ROW 2 rec31 (terr6 size1)
dest (525,333..334) 0/1119 (top/bottom content rows transparent -> +-1
ambiguous, law value 334 within fit band). CENTERING OFF LAW (arith half of
37-W): off(24)=+6 off(38)=0 off(52)=-7 off(72)=-17 off(96)=-29 (F11's -30 was
a floor-shift typo; vendor form (dd-(dd>>31))>>1 truncates toward zero).
RECORD BBOX TABLE planets.shp (tA1 quad law): size class c=k%5 dims
24/38/52/70-72/95-96 (per-record +-1, PORT MUST USE THE RECORD'S OWN W/H,
not the class constant — 25/55 records deviate by 1 px).
ROW 1 RESIDUAL (HONEST): t338 row 1 fits NO record at its law dest (best
386/443 = noise) — the row-1 blob carries OVERLAYS: fn 0x14bc0 draws the
ship-row arm 0x14d07 AFTER the sphere, and t338 row 1 (Icarus II) has ship/
selection chrome over the sphere (blob extent 91x84 > any size-1/2 record).
Rows 0/2 (clean rows) match EXACT — the law stands; row-1 overlay identity
is a separate seam (S3b), does not gate the sphere law.
PORT (this iteration): sysview.h kSysRowRectX0 525 / kSysRowRectY0 166 /
kSysRowPitch 84 / kSysRowRectExtent 37 + sysRowCenterOff(dd form above);
ui.cpp BatListWnd block: rec = statusPlanetSelector(terrainRow,
sizeClassFor(surfaceCells)) over kLibs[4] (planets.shp), blitShape UNSCALED
content top-left = (525+off(W), 166+84*i+off(H)) BEFORE the name text
(vendor fn order fill->sphere->pip->name->ships). Port screen coords ==
t338 capture coords for this region (tSYSSCR1 chrome witness PASS at
same-coord; the +2/+7 sun-disc offset is header-window-local, F11 — do NOT
apply here).

## F14 — PORT LANDED + WITNESSED (this iteration):
PORT: sysview.h kSysRowRectX0/Y0/Pitch/RectExtent + sysRowCenterOff();
ui.cpp BatListWnd block paints blitShape(ren, kLibs[4] planets.shp, rec =
statusPlanetSelector(ps.terrainRow, sizeClassFor(ps.surfaceCells))) UNSCALED
at (525+off(W), 166+off(H)) BEFORE the name text (vendor fn 0x14bc0 order
fill->sphere->pip->name->ships); witness log line 'ui sysview row0 sphere
rec N dest X,Y WxH'. PINS rewrite/tests/test_rowplanet_tsysscr8.cpp (4
tests: off-law values, rec11 fire-row byte-exact + 55-rec size-class band
law W{24,25}{38,39}{52,53}{70..72}{95,96} H{24}{38}{52,54}{70..72}{94..96},
dest-law + selector law, wiring statement-anchored) — suite 713/0.
WITNESS scripts/tSYSSCR8_witness.sh VERDICT PASS (live port render seed 5,
Xvfb :97): log 'ui sysview row0 sphere rec 37 dest 518,159 size 52x52' ==
law value (off(52) = -7); record file dims 52x52 == logged; **2048/2048 =
1.000 OPAQUE-PX EXACT** vs decoded planets.shp rec37 through game.pal bit-
replication at (518,159) (name band y146..162 masked); row name text still
paints (100 green px). SEED 5 EXERCISES SIZE CLASS 2 (52 px) — an
independent confirmation of the per-record-dims rule (a 38-px constant
model would have missed by 7 px on both axes). S3 CLOSED.

== tSYSSCR-9 WIP (S3b overlay chrome) =====================================
## F20 — FULL STATIC READ OF FN 0x14bc0 SHIP-ROW ARM 0x14d07..0x15052
(disasm work/ascend_restored.bin, this iteration; ALL verified at bytes):
1. TABLE: kind = [pl+0x54]>>16; dx = WORD [0x6fd60 + 2*kind]; table =
   0x1fc34(0x9f10c, dx). THE LIBRARY IS ALREADY RESOLVED — tPF4 P6
   (docs/re/_wip_tPF4.md, UNANIMOUS 60/60 saves bank-t377/-late/t1086):
   WORD[0x6fd60+2r] r=0..6 = registry ids for SMSHIP19, SMSHIP02, SMSHIP11,
   SMSHIP00, SMSHIP09, smship05, smship06 (per-race smshipNNN.shp, files IN
   extracted/ascend01/data/, 4 records each). [0x6fd60] IS THE PER-RACE
   SMSHIP TABLE; kind = [pl+0x54]>>16 indexes it the same way tPF4's item-23
   Ship row indexes it by race => [pl+0x54]>>16 IS THE RACE INDEX (t8's
   "ship-kind" label was wrong; the 0x14d52 cmp with byte[0x7458e] = current
   race CONFIRMS: OWN-RACE TEST).
2. OWNERSHIP GATE 0x14d3a..0x14d63: flag = -1 (own row) IF kind ==
   byte[0x7458e] (current race) ELSE IF call 0x4aa84(rec) > 0 (visibility/
   contact fn, NOT yet read). flag != -1 (NOT own) -> 0x14f07: UNSCALED blit
   0x5caac, table = smship lib, RECORD = byte[0x12e17 + 2*31*kind] (T17
   table stride 31; static bytes give kind0->7 kind1->0 kind2->6 ... but the
   0x12e17 region bytes LOOK LIKE CODE (01 92 91 06 00 07 10 e4 09...) — the
   table is RUNTIME-FIXED (relocated at load; static bytes are a fixup
   blob). Record value must be read from LIVE RAM, not restored.bin.
3. OWN ROW (flag==-1) PATH (0x14dbb..0x14f05): if [rec+0x88] <= 0 -> 0x5cf96
   TRANSLATED blit with table [0x48c33]+0x1600 (team-colour translation
   block, tPF3 law); elif [rec+0x8c]*4 >= [rec+0x98] && [rec+0x8c] >= 5 ->
   sub-branch on T17[kind]: ==0 -> [0x48c33]+0x300 block blit; ==0xd ->
   UNSCALED 0x5caac smship blit; else -> [0x48c33]+0x600 block blit; else
   [0x48c33]+0x800 block blit. All own-row paths paint via TRANSLATION
   BLOCKS (team colours), record = byte 3 of [rec+0xa7] ([rec+0xa7]>>24).
4. AFTER THE SHIP BLIT (0x14f2d): pip call 0x53dd8 mode edx=2 ebx=4 ecx=kind
   (= [rec+0x54]>>16) — the 0x53dd8 helper loads slot [0x6fd84] = raceflag
   (t427 F3) and builds a 4-px-wide shaded strip via 0x53e58; dest x from
   [esp+0x78] (the surface-desc arg — the pip x is INSIDE the helper:
   x = 4*T18[mode*31]+0x13 style, t8 F6 form). THEN a SECOND NAME TEXT
   0x2fb38 desc 0x7d382 y = [esp+0x60]+0x34 (text under the ship row).
5. THE SHIP COLUMN LOOP 0x14f81..0x14ffc (OWN ROWS ONLY, flag==-1): table =
   0x1fc34(0x9f10c, WORD [0x6fd8a]) (NEW SLOT — UNRESOLVED, tPF4 mapped
   0x6fd80=planitem/0x6fd90..9c; 0x6fd86 sibling noted tSYSSCR3); count =
   0x4a96c(rec, edi=0x12) (ship count for the row, cap 10); per ship i:
   call 0x53e58(surface, 0x11, kind, ...) with edi = x + 5*i (5-px pitch)
   — THE SHIP ROW = up to 10 small ship pips at 5-px pitch from a
   [0x6fd8a]-slot library.
6. THE ROW-1 (ICARUS II, NPC? player?) t338 OVERLAY = per this read: one of
   {smship blit (non-own), [0x48c33]-block translated ship (own), raceflag
   pip strip (0x53dd8), ship-column pips via [0x6fd8a]}. WHICH ONE PAINTED
   t338 row 1 needs the BPLM fire (task step 2).

## F21 — OVERLAY LIBRARIES RESOLVED FROM LIVE SAVE RAM (tSYSSCR-9, this
## iteration; method = tPF4 registry join, base found by stride-0x32 chain
## walk from the 'planets.shp' occurrence at member 0x2e1f13 in
## bank-play-20261111-t377/60.sav, H=0x88, sig DATA 639/479/640/480 PASS;
## registry base 0x2e1969, 150 names, id0 = SMRACE19.SHP — NOTE the ctx+0x7d0
## formula does NOT hold for this ctx value (0x4adf68 -> garbage); the chain
## walk is the working method. MEASURED WORDs (ds base 0x242000+H):
  WORD[0x6fd7e] = 29 = 'planets.shp'      (the t8 sphere slot — CONFIRMS t8)
  WORD[0x6fd80] = 30 = 'planitem.shp'     (tPF4 confirm)
  WORD[0x6fd84] = 32 = 'raceflag.shp'     -> THE OWNER-PIP LIB [VERIFIED]
  WORD[0x6fd8a] = 35 = 'shipicon.shp'     -> THE SHIP-COLUMN PIP LIB [VERIFIED]
  WORD[0x6fd60 + 2r] r=0..20 = 14,15,...,34 SEQUENTIAL (measured) =
      r0..6 SMSHIP19/02/11/00/09/05/06 (tPF4 P6 permutation CONFIRMED),
      r7..13 DKSHIP19/02/11/00/09/05/06, r14..20 gizmos/planets/planitem/
      restree/raceflag/racering/smhome -> THE SHIP-ROW LIB = smship{P[race]}
      (tPF4's item-23 law is the SAME table; the system-view row arm indexes
      it by [pl+0x54]>>16, and the 0x14d52 ownership test compares that word
      against byte[0x7458e] = CURRENT RACE -> [pl+0x54]>>16 IS THE OWNER RACE
      INDEX, not a ship-kind index (t8 F6 label corrected). Corroboration:
      debugflags.md ship-hover readout uses [+0x54]>>16 as a RACE-ROW lookup
      into the 0x12e17 race-record table.)
## F22 — RACE-RECORD TABLE STRIDE IS 494, NOT 57 (correction). At 0x14d96:
## eax = k; shl5/sub k -> 31k; shl3/sub k -> 247k; then mov al,[eax*2+0x12e17]
## => byte at 0x12e17 + 494*k. Same 494 stride at 0x14cad ([0x12e18+494*race])
## and in 0x53dd8/0x53e58. aicode.md's "stride-57" note is WRONG for these
## sites (my first read used 57 and got garbage: [19,0,0,0,...]).
## F23 — THE THREE OVERLAY PAINTS OF FN 0x14bc0 (static, complete):
## (a) OWNER PIP 0x14c89..0x14cbf: 0x53dd8(surface, edx=2, ebx=4,
##     ecx=byte[pl+0x57]) gated [pl+0x57]!=0xff. Helper 0x53dd8: bound cx vs
##     word[0x13b98]; lib = lib[WORD[0x6fd84]] = raceflag.shp; builds a
##     4-byte SHADE RAMP at [0x7d37e] from colour = byte[0x12e18 + 494*idx]
##     (idx = (247*race)>>16 = 0 for all shipped races 0..20 — the ramp is
##     colour, colour-1, colour-2, colour-3 DESCENDING) then calls 0x5cf96
##     TRANSLATED blit with that ramp (same family as t423's 0x53ee0 tinted
##     chip blit). DEST X: the pip x is built INSIDE 0x53e58 from the pushed
##     4 (ebx) — the t8 F6 x-formula 4*T18+0x13 is the ramp INDEX math, not a
##     screen x (correction).
## (b) SHIP ART 0x14d07..0x14f2d: table = lib[WORD[0x6fd60+2*race]];
##     record = [pl+0xa7]>>24 (SAME record both paths). OWN-ROW TEST
##     0x14d3a: flag = -1 (own) if race == byte[0x7458e] OR call 0x4aa84(rec)
##     > 0 (visibility/contact fn, unread). OWN rows paint via 0x5cf96
##     TRANSLATED with team-colour block [0x48c33]+0x1600 (no ships,
##     [pl+0x88]<=0), +0x800, +0x300 (T17[kind]==0), +0x600 (T17==0xd) chosen
##     by [pl+0x88]/[pl+0x8c]/[pl+0x98]; NON-OWN rows paint UNSCALED 0x5caac
##     at 0x14f28 (the t8 sphere blitter family). Dest x/y = the SAME
##     centering-helper 0x2fed0 out-rect [esp+0x44] computed with the ship
##     record, x-offset = byte 3 of [pl+0xa7] >> 24 pushed as the y-arg —
##     i.e. THE SHIP IS DRAWN AT THE ROW'S CENTERED SHIP-ART POSITION.
## (c) SHIP-COLUMN PIPS 0x14f81..0x14ffc (OWN ROWS ONLY, flag==-1): lib =
##     lib[WORD[0x6fd8a]] = shipicon.shp; count = call 0x4a96c(rec, edi=0x12)
##     capped 10; per ship i: 0x53e58(surface, rec=0x11, race, x = edi0+5*i,
##     ...) — A 5-px-PITCH ROW OF <=10 TINY SHIP PIPS. Plus a SECOND NAME
##     TEXT 0x2fb38 desc 0x7d382 at y = [esp+0x60]+0x34 (own rows).
## CONSEQUENCE FOR t338 ROW 1: the 91x84 blob = sphere + (a) and/or (b)
## and/or (c). WHICH ONE needs the BPLM fire (step 2).

## F24 — THE 0x12e17 TABLE IS STRIDE-494 AND IS THE SHIP-ART RECORD SELECTOR
## (MEASURED tSYSSCR-9). The arm math shl5/sub,shl3/sub = k*247, then
## [eax*2+0x12e17] => byte at 0x12e17 + 494*k. MEASURED T17 = byte[0x12e17 +
## 494*r] r=0..20 in bank-play-20261111-t377/41,42,60 + bank-t1086-preplay/41
## (ALL UNANIMOUS): [19, 2, 11, 0, 9, 255, 255, 0, 0, 38, 255, 254, 0, 0, 37,
## 1, 205, 0,0,0,0]. r0..4 = 19,2,11,0,9 = EXACTLY THE SMSHIP SUB-INDEX
## PERMUTATION tPF4 P6 measured from the [0x6fd60] registry join (ids
## 14,15,16,17,18 = SMSHIP19/02/11/00/09) -> THE SHIP-ART RECORD =
## T17[owner-race] INTO lib[WORD(0x6fd60+2*race)] = smship{P[race]}.shp rec
## T17[race] (4 records/file; 19/2/11/0/9 span 0..3 for the 7 human races —
## CONSISTENT). [0x12e18 + 494*r] = the pip x-offset byte (t8 F6 x-form
## x = 4*byte+0x13 CONFIRMED by the t8 fire measurement 4*13+0x13=63 = fire
## x 542-479) — a per-race pip nudge, NOT a colour (correction to F23(a):
## the 0x53dd8 ramp colour comes from byte 3 of [rec+0xa7] per 0x53e67..
## 0x53e81, and the raceflag RECORD = (mode31value) via 0x53e43 = mode*31
## into the SAME 494-byte table -> raceflag rec = [0x12e17+494*race]?? NO —
## 0x53dd8 indexes [eax*2+0x12e17] with eax = edx*31 (edx = mode arg 2) =>
## byte at 0x12e17+62*mode: MEASURED stride-62 read = [19,0,0,...] i.e. mode2
## -> 0 -> raceflag RECORD 0 for the row pip (mode 2); mode 3 -> 0 too. The
## stride-62 read is the MODE-indexed use, stride-494 the race-indexed use —
## SAME table 0x12e17, two indexings (a 494-byte race record whose first
## bytes double as a 62-byte-stride mode table — odd but MEASURED; treat
## record-selection values as measured, not explained).

## F25 — FN 0x14bc0 IS A TWO-MODE PAINTER (edi = arg1 SIGN SELECTS THE PATH;
## tSYSSCR-9 static, verified at bytes 0x14bf2): test edi,0x80000000 / je
## 0x14d07. edi SIGN SET -> sphere path (0x14bfe..0x14d06: planets.shp blit +
## owner pip + name) — the t8-fire path; edi SIGN CLEAR -> SHIP-ROW ARM
## (0x14d07..0x14f2d): smship-lib ship art + pip + SECOND name text +
## shipicon pip column. THE ROW REPAINT CALLS FN 0x14bc0 IN BOTH MODES.
## SHIP-ART RECORD = byte3 of [rec+0xa7] ([rec+0xa7]>>24) — NOT T17; T17[race]
## = byte[0x12e17+494*race] ONLY SELECTS THE TRANSLATION BLOCK VARIANT:
## own-row gate 0x14d3a: flag=-1 (own) IF race==byte[0x7458e] (current race)
## OR 0x4aa84(rec)>0 (contact fn, unread). OWN PATH: 0x5cf96 TRANSLATED blit,
## team block [0x48c33]+0x1600 when [rec+0x88]<=0, else +0x800, else by
## T17[race]==0 -> +0x300 / ==0xd -> +0x600 / else +0x600 (branch 0x14e13
## [rec+0x8c]*4 vs [rec+0x98] + [rec+0x8c] vs 5). NON-OWN PATH 0x14f07:
## UNSCALED 0x5caac RAW smship blit. BOTH paths center via 0x2fed0(table,
## recidx=byte3([rec+0xa7]), ecx=[esp+0x40], eax=rect arg, out=[esp+0x44])
## -> dest = row-rect origin + trunc-half (rectW-contentW)/2 PER AXIS (the
## t8 centering law). THEN pip 0x53dd8 mode2 ebx4 ecx=race + name text y =
## [esp+0x60]+0x34 + OWN-rows shipicon.shp pip column (slot [0x6fd8a]=35,
## rec 0x11=17, x = x0+5*i, count = 0x4a96c(rec, edi=0x12) cap 10).
## GEOMETRIC PREDICTION FOR t338 ROW 1 (inferred from F20+F25, to be tested
## offline then by BPLM): smship19.shp rec1 canvas 112x158 bbox (-46,-26,49,
## 15) = CONTENT 96x42; centered in row-1 rect {525,250,562,287}: off =
## ((37-96) halved) = -29 x, -2/-3 y -> dest ~(496,247) spanning x496..591
## y247..288 — MATCHES the t338 row-1 overflow extent (x500..590) far better
## than any planets.shp record. t338 row1 = Icarus II = PLAYER-OWN -> the
## TRANSLATED path (team block) => raw-palette offline match EXPECTED to
## FAIL; the BPLM fire at surface (500,255) [screen (502,262), INSIDE the
## ship-art dest box, OUTSIDE the sphere rect x525..562] names the writer.

## F26 — BPLM ARM CHOICE (t9 rig): t8-a4's OWN ve_after grab
## (work/r1/dbg-tSYSSCR8-a4-20261202-113706/10_ve_after.png, scripts/
## tSYSSCR9_row1map.py map) shows ROW 1 FULLY OVERLAID: coloured blob
## x490..591 y226..311 — ship-art box predicted x496..591 y248..289 (F25) +
## second name text ~y295..311 + first name band y226..244. ARM PIXEL:
## SURFACE (505,255) = SCREEN (507,262): INSIDE the ship-art predicted box,
## OUTSIDE the sphere rect surface {523,243,560,280} and OUTSIDE both name
## bands (y231..244, ~y302) and outside the row-fill rect (x523..560) — ANY
## FIRE THERE IS THE SHIP-ROW ARM (0x5caac raw or 0x5cf96 translated family)
## or the pip/text (classify() names them). CORRECTION (a1/a2 aborted):
## (507,262) is GREY (28,28,28) in the rig's OWN ve_after grab — the ship-art
## CONTENT bbox is (-46,-26,49,15) but the LEFT lobe is transparent there;
## the COLOURED matter sits x566..592 y248..292 (right lobe, colours
## (89,101,170) (56,158,255) (48,48,146) = a TRANSLATED ramp, not raw
## smship19 cols {16,17,19} — consistent with the OWN-ROW translated path
## [0x48c33]+block). ARM RE-SET to screen (571,261) = SURFACE (569,254)
## (densest coloured row 261, 26 px; sample (56,158,255)). Runs a1/a2 of the
## first launch killed cleanly (wrong pixel), rerun with corrected PX,PY. Rig = tSYSSCR9_session.py cloned
## from tSYSSCR8_session.py (PX,PY 505,255; live strip y240..315 x490..600;
## esi dump widened 0x40..0x220 for 96-px ship rows). Decode: tSYSSCR9_decode
## .py — fire code_stack + table ptr ('1.10' verbatim-copy law) + esi row
## byte-match vs smship19/shipicon/raceflag/planets candidate libs.

## F27 — BPLM RUN STATE (tSYSSCR-9, in flight at bank time): rig
## scripts/tSYSSCR9_session.py (t8 clone, PX/PY 569,254 surface = screen
## (571,261) row-1 ship-lobe; live strip widened y240..314 x500..599; esi
## dump widened 0x40..0x220; decoder scripts/tSYSSCR9_decode.py SELF-TESTED:
## file_match() reproduces the t8 fire = planets.shp rec11 file@32447
## rec-offset 381 EXACT — the decoder is proven on known ground truth).
## ATTEMPT LOG: a1/a2 of the FIRST launch killed (arm pixel 507,262 was GREY
## — F26 correction). RESTARTED (run.out work/r1/tSYSSCR9_run.out, tag
## tSYSSCR9): a1 arm-lottery LOST; a2 ARMED OK at 0x31A831 but VIEWENTRY
## FAILED (screen diff 0, live strip y240..314 x500..599 ALL 242 = map fill —
## the star click did not open the system view that attempt; mapidle fire was
## the known 0->242 arm artifact eip 0x4fa56). ATTEMPTS 3-5 pending — a
## viewentry that lands (t8 a4 landed on attempt 4) is required for ANY
## overlay fire. IF ALL 5 FAIL TO ENTER THE VIEW: the arm pixel and rig are
## sound (F26/F27), the failure is the star-click lottery — bank the negative,
## next iteration re-runs the SAME rig (no redesign needed).

## F28 — ROOT CAUSE OF ALL 5 t9 ATTEMPT FAILURES: THE TUTORIAL-MENU TRAP
## (tSYSSCR-9, 2026-12-02, MEASURED). The 5-attempt run (tag tSYSSCR9,
## run.out work/r1/tSYSSCR9_run.out) failed identically a2/a3/a5 (armed, 0 ve
## fires, viewentry_diff=0, live strip y240..314 x500..599 ALL 242) and a4
## (arm lottery). ROOT CAUSE (vision-verified on dbg-tSYSSCR9-a2/04_entered.png
## ..10_ve_after.png — ALL SEVEN grabs show the "Play Tutorial" tutorial-list
## screen, dark blue (12,32,48) fill, NOT the star map): the title-menu click
## (318,333) = "Return to Current Game" is a LOTTERY, not deterministic — on
## these runs the menu landed with "Tutorial" under the cursor (t8-a4 title
## grab shows the hover band one row higher at y~246; rows are 46px pitch,
## Return-to-Current-Game center ~333). enter_campaign() was fooled twice over:
## (1) its orange<0.20 post-click check PASSES on the tutorial menu (dark blue,
## no orange), and (2) the ring check passed on the STALE AUTOSAVE ring
## (t=1086 ships=30 — autosave=10 41-60 ring persists from a previous session
## state). So the rig armed the wp on stale-map pixel 0x31a831, never clicked a
## star (star_candidates found 0 greens on the tutorial screen — verified
## count=0 vs t8-a4 09_ve_map.png count=687), and the ve window saw nothing.
## mapidle fires in these runs are the known 0->242 arm artifacts (eip 0x4fa56/
## 0x4fab5/0x672cb = the same map-fill family as t8). NOT A RIG-DESIGN FAILURE:
## the arm pixel and decode rig are sound (decoder self-test passes on the t8
## fire). FIX APPLIED (tSYSSCR9_session.py): ENTRY GATE after enter_campaign —
## grab, run star_candidates; if 0 candidates: Escape + re-click (318,333),
## up to 3 tries, fail-fast if still off-map. The gate makes the tutorial trap
## loud instead of silent. NEXT: rerun rig (same arm pixel 569,254 surface);
## if the gate lands on the map, the ve window has a real chance; the decode
## path is already proven. NOTE for t8-style rigs generally: ANY session that
## trusts enter_campaign() alone can silently run its whole body on the
## tutorial menu — the ring check does NOT save you (stale ring). This is a
## REFINEMENT OF THE t292 "motion-warp click enters campaign" LAW: it enters
## ~some of the time; gate on star candidates before trusting.

## F29 — THE t9b GATE FAILURE WAS A STALE-XVFB ARTIFACT, NOT A GAME LAW
## (2026-12-02, MEASURED). t9b run (fresh rig + entry gate) failed ALL entry
## gates identically: Escape+reclick 3x never left the Play-Tutorial screen.
## ROOT CAUSE: xvfb.out of every t9b attempt says "Server is already active
## for display 96" — Xvfb :96 (pid 2604366) was LEFT OVER from my first killed
## t9 launch at 15:04; every subsequent attempt attached to the STALE display
## with stale pointer/focus state, so the (318,333) click landed on the
## Tutorial row every time (t9b-a2 gate2 grab: tutorial list still up, cursor
## at (318,~246)). t8-a4 ran on a FRESH :96 and its click entered fine. THE
## t292 MOTION-WARP-CLICK LAW SURVIVES, CONDITIONED: it requires a FRESH Xvfb
## (no stale pointer grab state). RECOVERY APPLIED: killed stale Xvfb + removed
## /tmp/.X96-lock, relaunched tag tSYSSCR9c on FRESH DISPLAY :97 (port 55999).
## Operational law banked: ALWAYS kill leftover Xvfb :96 + lock before
## launching a :96 session, or launch on a fresh display number.

## F30 — tSYSSCR-9 FIRE LANDED (tSYSSCR9c-a1, fresh Xvfb :97): ARM PIXEL
## (569,254)surface = ROW-1 PLANET SPHERE (planets.shp rec44), NOT THE SHIP
## OVERLAY. MEASURED 2026-12-02 16:16. ENTRY-GATE ok (23 star candidates on
## fresh display — F29 fix works first try); star click (182,284); 8 ve fires,
## screen diff 94712 (system view opened). FIRE CHAIN (ve#1/3/5/7, repeat per
## pulse): eip_file 0x5ccf9 (blitter-family), code_stack file offs
## ['0x14c75','0x32c2f','0x32aa2'] = THE T8 SPHERE-ROW CHAIN (0x14c75 marker);
## clear pass between repaints = eip 0x5ea0d (212->0, stack 0x3296c/0x314e4/
## 0x1651f). DECODE (scripts/tSYSSCR9_decode.py, file-verbatim match, proven on
## t8 rec11 ground truth): esi row 0x40..0x220 MATCHES planets.shp rec44
## file@135359 rec-offset 2407, 256B prefix EXACT, all four blit fires
## identical. CONCLUSION: (1) t8 S3 sphere LAW RECONFIRMED ON ROW 1: row-1
## sphere = planets.shp rec44 (row-0 was rec37 seed5), same 0x14c75->0x5ccf9
## chain, repaint cycle clear(0x5ea0d,212->0)/blit(0x5ccf9,0->212) per pulse
## click; record width ~96 so dest spans x496..592 y243..294 (arith-half law
## 525+(37-96)/2=-29) — pixel (571,261) sits inside the SPHERE footprint, which
## is why the "ship-arm" arm pixel hit sphere art. (2) THE F25/F26 "ship-art
## box x496..591" PREDICTION WAS WRONG — that box is the big planet record's
## reach, not overlay chrome; the row-1 overlay chrome (ship/pip) is NOT under
## the coloured blob right of the sphere. S3b STAYS OPEN. NEXT ARM RULE: arm
## OUTSIDE the row-1 sphere footprint (x496..592 y243..294) — candidates: row
## left-edge sliver x500..523 y250..287 (grey/pip zone left of sphere reach)
## and the row-fill boundary pixels; or arm the 0x50525-family status-list
## ship-icon chain (t427 prior art BLIT #1 0x50525 BIG ART) with a pixel chosen
## from a SHIP-list row, not the planet-list row. RUN ARTIFACTS:
## work/r1/dbg-tSYSSCR9c-a1-20261202-161353 (wp_fires.json, MEM_FIRE*_SRC/
## SRCHDR dumps, verdict.json rc=0).

## F31 — tSYSSCR-9B ARM MAP (offline, from t9c-a1 live_surface.json, 2026-12-02):
rec44 opaque-disc mask fit onto the live strip gives dest origin SURFACE
(489,217)..(492,214) (best-IoD 0.997 at (489,217) restricted to the visible
strip window; law dest (492,212) leaves 1701 unexplained nonzero px vs 1433 —
the fit is window-clipped, treat footprint as x492..591 y212..311 with the
DISC MASK, not the square). Overlay clusters OUTSIDE rec44-opaque (8-conn,
coloured vs game.pal, >=8px from any opaque px): CLUSTER-2 surf x551..591
y245..309 (right lobe, dark-blue family idx 36/37/105/106/204..211 — THE SHIP
ART CANDIDATE; deepest point surf (581,296) fully outside the record canvas
opaque area; F26's t8-a4 bright-blue lobe x566..592 y248..292 screen = surf
x564..590 y241..285 sits inside this cluster); CLUSTER-3 surf x500..524
y284..300 + x510..551 y302..317 = NAME-TEXT family (idx 195/201/203/48/199/
249 — same palette family as row-0 name text) = the 0x2fb38 second-name-text
candidate. ROW-0 PIP STRIP screen y205..215 x515..574 = ZERO coloured px in
ve_after -> ASSIGNMENT ARM C SKIPPED per its own rule. ARMS CHOSEN: A surf
(585,281) cluster-2 dense, B surf (581,296) cluster-2 deep tail, C surf
(505,291) cluster-3 text. BPLM arms 3 addresses (BPLM x3, BPLIST==3 gate);
ve cap raised 10->24 (3 px x clear+blit x 4 pulses).

## F32 — tSYSSCR-9B RUN RESULT (run dbg-tSYSSCR9d-a1-20261202-171757, rc=0,
## fresh Xvfb :98, entry gate 23 candidates, star click (182,284), view diff
## 94712): ALL THREE OVERLAY ARMS FIRED SPHERE-ONLY. ARMS A surf(585,281)
## 0x320471, B (581,296) 0x32113D, C (505,291) 0x31EBC1 (F31 map). Fire log
## (address regex fixed offline from fire_lines; rig regex bug F33):
##   mapidle 00->f2/1b/3a eip 0x5b6ae chain 0x55162 (map-fill family, known
##   arm artifact); ve clear pass 0x5ea0d (chain 0x551e6 / 0x3296c->0x1651f);
##   ve BLIT 0x5cccf/0x5ccf9/0x5ccfb chain ['0x14c75','0x32c2f','0x32aa2'] =
##   THE SPHERE PATH of fn 0x14bc0 (t8/t9c chain); decoder tSYSSCR9_decode:
##   esi 256B prefix EXACT-match planets.shp rec44 for all three (file@137936/
##   138784/139261, rec-offsets 4984/5832/6309). TWO full repaint cycles,
##   exactly clear+blit per arm per cycle = NO SECOND WRITE at any arm:
##   ZERO fires with chrome chains (0x14f28 ship raw-blit site, 0x14f51 pip
##   0x53dd8 site, 0x2fb38 text, 0x14fd8 shipicon column) across 3 arms x 2
##   cycles. CONCLUSION (honest negative per the assignment's fallback): IN
##   THIS SAVE STATE (bank-play-20261111-t377 ring, star click (182,284),
##   row 1) THE SHIP-ROW ARM OF FN 0x14bc0 PAINTS NOTHING at surf
##   x505..585/y281..296 — the t338 row-1 blob OVERFLOW (x500..591 y245..309)
##   IS THE SPHERE ITSELF: rec44's 100-px canvas dest rect spans x492..591
##   y212..311 (dest origin (492,212) + 100), and the blitter paints RLE
##   SKIPPED pixels too (0x5caac codec fills runs; the walkRows opaque-mask
##   UNDERESTIMATES the painted footprint — F31's "cluster-2/3 outside mask"
##   was mask error, the fires prove sphere coverage). The chrome (pip
##   0x14c89 gated [pl+0x57]!=0xff, ship art 0x14d07 gated own/contact
##   0x14d3a, shipicon column gated flag==-1 + count 0x4a96c>0) DID NOT FIRE
##   = STATE-GATED OFF: row 1 of this star has no docked ships / fails the
##   0x14d3a gate. STATE REQUIREMENT NAMED: a save whose clicked star lists a
##   planet with [pl+0x88] ship-count > 0 AND (own race byte[0x7458e] OR
##   0x4aa84 contact > 0). NEXT: read [pl+0x57]/[pl+0x88] per listed planet
##   from the ring save RAM (pointer law) BEFORE arming; arm at the chrome
##   DEST MATH pixels (pip x=4*T18[mode]+0x13 form, text y=rect.y0+0x34,
##   shipicon x0+5i) and classify by CHAIN MARKER, not pixel position (the
##   chrome paints OVER the sphere — a chrome pixel fires twice per cycle:
##   sphere then chrome).

## F33 — RIG BUGS FIXED IN scripts/tSYSSCR9b_session.py (t9d run): (1) FIRE_RE
## must match '0000:320471 - 00 -> F2' — the address token is 6-8 hex AFTER a
## colon (the t9 regex required 8 hex with no colon -> arm/old/new all None;
## offline recovery from fire_lines worked, fix baked); (2) live-strip dump
## keyed self.lin_of by NAME instead of LINEAR (KeyError 'A_lobe' killed the
## post-window live dump — fires were already banked, no data lost); (3) the
## per-arm artifact rule (old==0 && arm_val!=0) mislabels the mapidle map-fill
## fires when the arm pixel was 0 at arm time — harmless (mapidle is a
## no-fires-expected phase), noted.

## F34 — CORRECTION TO F31/F32 ARM-PIXEL LOGIC (the mask law was WRONG):
the 0x5caac RLE blitter PAINTS RUN PIXELS (rep stosb/stosd with the run value
AT THE PEN VALUE — 0x5ccc3..0x5ccf9 has NO pen-transparency test; pen-0 runs
PAINT pen-0) and skips ONLY the C==1 skip-tokens. So the blitted footprint =
THE FULL STREAM EXTENT MINUS SKIP GAPS, not the opaque-pixel mask. Evidence
(both runs, ground truth): t9c fire (569,254) and t9d arm C (505,291) both
sit at walk-positions marked TRANSPARENT (-1) yet the blitter fired there;
F31's "cluster-2/3 outside rec44 mask" = interior SKIP-GAPS of rec44, NOT
chrome. Consequences: (1) the t338 row-1 blob overflow x500..591 y245..310
IS THE SPHERE PAINT (rec44 full-extent incl pen-0 runs; dest origin 492,212
law stands — t9d esi calibration 137936/139261 -> rec44 stream, dest y-origin
232 reading is run-offset-ambiguous, DO NOT re-derive dest from esi mid-run);
(2) ARMING OUTSIDE THE OPAQUE MASK IS THE WRONG TEST — chrome pixels live
UNDER the sphere paint (chrome paints AFTER the sphere in fn 0x14bc0 order),
so a chrome fire shows as a SECOND fire at a pixel the sphere already paints
(cycle = clear(0x5ea0d) -> sphere(0x14c75 chain) -> CHROME(chain 0x14f28/
0x53dd8/0x53e58/0x2fb38) per pulse; t9d showed EXACTLY clear+sphere per arm,
NO second write); (3) THE NEGATIVE STANDS ON THE CHAIN TEST, NOT THE PIXEL:
zero fires with chrome chains across 3 arms x 2 full repaint cycles = the
ship-row arm + pip + shipicon column ALL GATES-CLOSED (or dest-outside-strip)
in THIS save state for the clicked star's row 1; (4) NEXT-ITERATION ARM LAW:
arm INSIDE the sphere footprint (it will fire twice per cycle when chrome is
live — count fires per cycle, classify by code_stack chain marker), pick the
star whose row-1 planet HAS DOCKED SHIPS (read [pl+0x88] ship count + [pl+0x57]
owner byte + [pl+0xa7] from ring-save RAM via the pointer law BEFORE arming —
all three fields are already named in F20/F23), and arm at the pip dest
(0x14f4c call, x built inside 0x53e58 from ebx=4) and the shipicon column
(x0+5*i, y = row rect y0+0x34 = 250+52=302 screen / 295 surface band).

== tSYSSCR-9C WIP (offline chrome-gate census) ============================
## F35 — STAR->ROW->RECORD IDENTIFICATION LAW VERIFIED OFFLINE (t9c census,
## scripts/tSYSSCR9c_census.py, run dbg-tSYSSCR9d-a1 slot 46.sav B=0x1bf4d8
## H=0x88): star k=0 = VEGA at name-grid 0x255be1+H; star u32[5] at name+0x2A
## point at planet NAME-0x24; planet terrain/size WORDS at (name-0x24)+0x14/
## +0x16 give rec = 5*size + terrain (fn 0x14bc0 0x14c28..0x14c41 math:
## edi = word[esi+0x14] + 5*word[esi+0x16] — CONFIRMED operand order). Vega
## rows: row0 Vega I rec11, row1 Vega II rec44, row2 Vega III rec6, row3 Vega
## IV rec54, row4 Vega V rec16. THE t9d CLICKED STAR IS VEGA (k=0): t9d banked
## fire esi = planets.shp rec44 EXACT == Vega row-1 rec44 (independent
## confirmation of the t8 rec11 row-0 law). All 5 Vega rows race=0 (OWN,
## byte[ds+0x7458e]=0 at this slot; t248 offset law linear = B + 0x82bb0 +
## 0x7458e CONFIRMED = 0). pip byte [name-0x24+0x57] = 0x00 on all 5 rows
## (NOT 0xff -> pip gate OPEN by the 0x14c81 test — see F36 caveat).
## F36 — ROW-OBJECT IDENTITY: GRID-RECORD-ROOTED (strong, not frame-proven) +
## t9d NEGATIVE RE-CAUSED (final, this iteration): fn 0x14bc0's row object is
## ROOTED AT THE GRID PLANET RECORD (base = NAME-0x24). EVIDENCE: (i) t9d
## FIRE12 (sphere fire, banked esi 256B == planets.shp rec44) stack window
## holds 0x26d0d2 = VEGA II grid base (name-0x24) at esp_fire+0x0c/+0xc8;
## (ii) [0x26d0d2+0x14]/[+0x16] u16 = (terrain 4, size 8) -> rec = word[+0x14]
## + 5*word[+0x16] (fn 0x14bc0 0x14c28..0x14c41 math) = 44 == the banked fire
## record EXACT. Frame-math for the saved-esi slot is +/-0x10 ambiguous
## (blitter push count), so treat as STRONG, to be byte-proven by the t9D BPX
## on 0x14d07 dumping esi directly. CONSEQUENCES:
## (1) OWNER/PIP LAW CONSISTENT WITH CENSUS: word@+0x56 (=u32[+0x54]>>16)
##     reads {0,256,512,65280} = owner<<8 (byte+0x57 = owner 0/1/2 or 0xFF
##     unowned; pip gate [esi+0x57]!=0xff at 0x14c81). Census Vega (k=0, the
##     t9d star): all 5 rows owner=0 = current race (byte ds+0x82bb0+0x7458e
##     = 0, t248 offset law), pip byte 0 -> PIP GATE OPEN, yet t9d fired ZERO
##     pip chains (0x53dd8/0x53e58).
## (2) THE +0x88/+0xa7 ANOMALY (open): IF esi = grid base, the vendor's
##     [esi+0x88]/[+0x98]/[+0xa7] reads CROSS the 123-B stride into the NEXT
##     record (for Vega II: +0xa7 lands inside "Vega III"'s name bytes) —
##     either the vendor genuinely reads cross-stride (the values ARE then the
##     gate inputs: Vega II [esi+0x88]=0x75000200 > 0 -> ships>0 branch ->
##     0x5cf96 +0x600 block-blit path) OR the row object is a LARGER per-row
##     struct that embeds the grid record at +0 (the t9D BPX dump of esi+0x80.
##     .0xa8 settles this in one hit). Do NOT bank either reading as law yet.
## (3) THE t9d ZERO-CHROME NEGATIVE IS NOT PROVEN GATE CLOSURE: fn 0x14bc0's
##     single caller 0x164ee picks the arm via mode byte [ebp+0xb9]: mode2
##     (0x164c3, ebx=0 -> edi=0 -> `test edi,0x80000000; je 0x14d07`) = SHIP
##     ARM; mode3 (0x164d8, ebx=-1 sign-set) = SPHERE ARM (0x14bfe). t9d saw
##     ONLY sphere-arm chains => the MODE-2 CALL EITHER NEVER RAN IN THE WATCH
##     WINDOW OR ITS DEST/BLITTER (0x5cf96 TRANSLATED path — t9d's BPLM armed
##     pixel linears; a translated-blit fire visibility at those arms is
##     UNTESTED) EVADING THE PIXEL ARMS. F34's "gates closed in this save
##     state" claim is DOWNGRADED to unproven.
## NEXT (t9D, NO pixel arms): BPX directly on 0x14d07 (ship-arm entry),
## 0x14f28 (raw smship blit), 0x53dd8 (pip), 0x53e58 (pip helper) during Vega
## view entry + repaint pulses; on the 0x14d07 hit dump esi+0x00..0xb0 (settles
## (2) AND the identity in (i)) + the mode path. The 0x32fa4/msg-0x1c02
## row-object-builder theory from the first F36 draft is DEAD (row object is
## grid-record-rooted, not a message-fed window object).
## F37 — SUPERSEDED by F36 (final): the row-object-builder theory is DEAD;
## esi = grid planet record. The NEXT STEP is the F36(t9D) BPX plan: direct
## breakpoints at 0x14d07 (ship-arm entry) / 0x14f28 (raw smship blit) /
## 0x53dd8 / 0x53e58 (pip) during Vega view entry + repaint pulses, dumping
## esi row fields +0x54/+0x57/+0x88/+0xa7 and the [ebp+0xb9] mode path on the
## 0x14d07 hit. NO pixel arms (F34+F36: pixel arms cannot see a chrome fire
## whose dest math they don't share; BPX sees the arm run at all or not).
## F38 — MISC MEASURED THIS ITERATION: (a) fn 0x14bc0 has EXACTLY ONE caller
## (0x164ee, capstone scan of 0x14000..0x34000); mode byte [ebp+0xb9]==2 ->
## ebx=0 ecx=0 (sphere path, edi=0 sign-clear? NO: ebx=0 is edi=0 -> SHIP-ROW
## arm per F25 test edi,0x80000000/je 0x14d07 — edi=0 jumps to the SHIP-ROW
## ARM; mode 3 -> ebx=-1, esi=0x13) — the CALLER sets which arm runs: mode 2
## at 0x164c3 (ecx=0,ebx=0) and mode 3 at 0x164d8 (ebx=-1); (b) 0x4a96c ship
## count fn CONFIRMED = clamp((turn_counter[ds:0x12e10] - [obj+0x52])/100,
## 0..10) — an AGE-based count (turns since field +0x52, /100), NOT a docked-
## ship list; (c) t9d run slot 46.sav turn=1086, current race 0; (d) the star
## table name grid + u32[5] planet ptrs + stride 123 law re-confirmed on this
## slot (50 stars, 147 planets, idx==k all rows).

== tSYSSCR-9D WIP (BPX the ship arm) ======================================
## F39 — t9D LEG SET STATIC-VERIFIED (capstone vs work/ascend_payload.bin,
## this iteration; code-linear = file+P0 0x1bf450, NO +H):
##   mode_gate 0x164ba `cmp byte [ebp+0xb9],2` — THE MODE DISCRIMINATOR at the
##     sole caller fn 0x16420 (msg handler: 0x1642a cmp edx,0x1c01; 0x16474
##     mov ah,[ebp+0xb9]; ah==2||3 -> copy rect [ebp+0xb5]+4 (5 dwords) ->
##     0x164ba: byte[ebp+0xb9]==2 -> ebx=0 esi=0xb jmp 0x164ee call 0x14bc0
##     (SHIP ARM, edi=ebx=0 sign-clear); else ebx=-1 esi=0x13 (SPHERE ARM);
##     other ah -> 0x164f3 skip entirely). AT THE mode_gate STOP ebp=window
##     rec (mov ebp,eax @0x16428), [ebp+0xac] = the edx ARG to fn 0x14bc0 =
##     THE ROW OBJECT POINTER — dumping [ebp+0xac] settles F36(2) EVEN IF
##     ship_arm NEVER FIRES (the arm-never-ran negative gets a positive
##     row-object identity witness). [ebp+0xb5]+0x8c9*2+8 -> [esp+0x38] =
##     screen-open snapshot count (t249 law) +8.
##   ship_arm 0x14d07 `mov eax,[esi+0x54]` (prologue 0x14bcd mov esi,edx done
##     -> esi = row object = [ebp+0xac] verifiable in-run);
##   raw_blit 0x14f28 `call 0x5caac` (non-own smship);
##   pip_call 0x53dd8 ENTRY — ret0 DISAMBIGUATES the caller: 0x14c9c =
##     sphere-arm pip (mode3 path), 0x14f51 = SHIP-ARM pip (mode2 path);
##   pip_helper 0x53e58 — ret0 0x53exx = pip-internal, 0x14fdd = shipicon
##     column (own-rows only). Last-4 tokens 590a/4157/4378/3228/32a8 unique.
## RIG: scripts/tSYSSCR9d_session.py (r299 census mode; per-leg bank QUOTAS
## mode_gate 3 / ship_arm 3 / raw_blit 1 / pip_call 2 / pip_helper 1 so hot
## legs cannot starve ship_arm; custom bank dumps esi-0x40..+0x180 +
## ebp+0xa0..0xdf + DEREF [ebp+0xac] row window; whole-log pty census =
## authoritative counts). rc0 = mode_gate>=1.
## F39b — OFFLINE EXPECTED esi VALUES FOR THE t9D DUMP (computed while the
## run goes; slot 46.sav of run dbg-tSYSSCR9d-a1-20261202-171757, B=0x1bf4d8,
## Vega II grid base PHYSICAL 0x26d0d2 = member 0x26d15a): if the live esi at
## the ship_arm stop == 0x26d0d2 the F36 grid-rooted reading is PROVEN and the
## gate fields are: +0x14=0x00080004 (terr4/size8 -> rec44), +0x52=0x1408001a,
## +0x54=0x00001408 (owner>>16 = 0 = own race), +0x56..57 bytes 00 00 01 01
## (pip byte +0x57 = 0 OPEN), +0x88=0x75000200 (>0 -> the 0x14dbf jg branch
## TAKEN if cross-stride), +0x8c=0x01002599, +0x98=0x00000600, +0xa7=0x49004900
## ('I''I' = cross-stride into "Vega III" name bytes — the F36(2) anomaly
## literally visible). name@+0x24 = "Vega II". A DIFFERENT esi whose +0xa7
## decodes as a sane record = the embedded-struct reading instead.
## F40 — t9dA-a1 LIVE RESULT + TWO RIG LAWS (run dbg-tSYSSCR9dA-a1-
## 20261202-211349, rc=1, view NEVER opened diff=452): (1) FIRST STOP BANKED:
## pip_call 0x53dd8 fired DURING VIEW-ENTRY CLICK with chain ret0
## 0x1d944 -> 0x76f8c -> 0x50bb0 — caller fn 0x1d85a (`mov cl,[0x7458e]; lea
## eax,[ebp+4]; mov edx,ebx; call 0x53dd8` @0x1d93f, capstone-verified) = A
## NON-ROW-PAINTER pip user (a different 0x53dd8 caller, esi=0xfdc8b4 =
## heap-window object NOT a grid record). fn 0x14bc0's own pip sites
## (0x14c97/0x14f4c) were NOT reached in the a1 window. (2) FREEZE LAW
## (GENERAL, belongs in dosbox-debugger.md): pip_helper 0x53e58 is the call
## TARGET inside 0x53dd8's body — banking pip_call then RUN re-stopped
## INSTANTLY at pip_helper; ncurses redrew only the 2-char fragment "A8"
## (0x213228/0x2132A8 share prefix 2132; FirePat floor len>=4) -> INVISIBLE to
## pty-pattern detection -> guest froze mid-window, the 4 pulses went to a
## frozen guest, view never opened. LAWS: (a) never arm a caller AND its
## direct callee in one set; (b) stop DETECTION = bare HL_STOP marker
## (debug.cpp:1586-87, token-length independent) + EV-eip ATTRIBUTION, not
## FirePat patterns; (c) a stuck-guard BREAK every ~20 s idles recovers any
## undetected stop. (3) a2 died of dosbox-x-dbg `malloc(): unaligned tcache
## chunk` at debugger entry (harness flake, retry). (4) t9dA-a1 pty census:
## fn 0x14bc0 legs (mode_gate/ship_arm/raw_blit) 0 FIRES through the
## frozen-window click — NOT yet a negative (guest frozen; view never opened).
## RIG FIX v2 (scripts/tSYSSCR9d_session.py): legs fn_entry 0x14bc0 (NEW —
## fires BOTH arms, edi sign = mode, edx = row-object ARG before prologue;
## 0x14bc0 is reached through a vtable `call dword [esi+0x8fa]`@0x32a9c per
## the t9d sphere-fire stack, so the E8-caller mode_gate 0x164ba may be OFF
## the view-entry path — fn_entry is mode-agnostic insurance), mode_gate,
## ship_arm, raw_blit, pip_call (pip_helper DROPPED); HL-marker detection +
## stuck-guard BREAK + arm-time stop-render drain; per-leg quotas.
## F41 — t9D LIVE BPX RESULT (runs dbg-tSYSSCR9dB-a1/-a2-20261202-21*, DECISIVE
## on both open F36 questions; legs fn_entry 0x14bc0 / mode_gate 0x164ba /
## ship_arm 0x14d07 / raw_blit 0x14f28 / pip_call 0x53dd8, HL-marker
## detection + stuck-guard, whole-log pty census):
## (1) THE SHIP ARM NEVER RUNS ON VIEW ENTRY — NEGATIVE BANKED: fn_entry
##     0x14bc0 FIRED (a1 banked 3 stops, chain ret0 0x32aa2 = the vtable-painter
##     loop `call dword [esi+0x8fa]` @0x32a9c, grandcallers 0x88820<-0x168b9),
##     and AT EVERY fn_entry STOP ebx = 0x80000000 (edi := ebx at 0x14bcf ->
##     SIGN SET -> SPHERE path 0x14bfe). ship_arm 0x14d07 and raw_blit 0x14f28:
##     ZERO fires in BOTH attempts (whole-log census + zero banked stops).
##     mode_gate 0x164ba (the sole E8 caller fn 0x16420, mode byte [ebp+0xb9])
##     ALSO ZERO — the mode-2 SHIP-ARM CALLER NEVER RUNS during view entry +
##     4 repaint pulses. THE t9d QUESTION ANSWERS (i): the ship-row chrome does
##     NOT paint on view entry AT ALL; the sphere arm + its pip (0x14c97) is
##     ALL the row paint. The F34 "gates closed in this save state" claim is
##     now SUPERSEDED: it was never the gates — the CALLER never fires.
## (2) F36(2) ROW-OBJECT SETTLED — GRID-RECORD-ROOTED PROVEN LIVE: fn_entry
##     stop edx (the row-object ARG, esi before prologue) = 0x26d057 = VEGA I
##     GRID BASE (name@+0x24 "Vega I" read LIVE from the dumped window; = Vega
##     II base 0x26d0d2 - 123 stride EXACT; +0x14 u16 pair (1,2) -> rec
##     5*2+1 = 11 = F35 census row-0 rec EXACT). AND THE pip_call stop
##     ret0=0x14c9c (THE SPHERE-ARM PIP SITE 0x14c97, chain 0x14c9c<-0x32c2f<-
##     0x32aa2) stopped with esi = 0x26d057 = THE SAME GRID BASE. The vendor's
##     [esi+0x88]/[+0xa7] reads ARE CROSS-STRIDE (live values at Vega I base:
##     +0x88=0x29000100, +0xa7=0x00490049 "I.I." bytes from the NEXT record's
##     name area) — the cross-stride reading IS the vendor behaviour; there is
##     no larger embedded struct. pip byte +0x57=0 -> pip gate OPEN and the pip
##     DID FIRE (ret0 0x14c9c) — consistent with F36(1).
## (3) SECOND 0x53dd8 CALLER MEASURED: ret0 0x1d944 = fn 0x1d85a (map-side pip
##     painter, `mov cl,[0x7458e]; lea eax,[ebp+4]; mov edx,ebx; call 0x53dd8`
##     at 0x1d93f; esi=0xfdc8b4 HEAP window object, NOT a grid record; fired
##     during the view-entry click BEFORE fn_entry). fn 0x1d85a reads the SAME
##     [ebp+0xb7] mode byte (2/3 gate at 0x1d8cb) — the BatModeWnd-family mode
##     byte family (0x1b71f writes [ebp+0xb7],2).
## (4) RIG LAWS (F40 + this run): bare-HL stop detection + stuck-guard BREAK
##     WORKED (2 of the 5 banked stops were stuck-guard recoveries at
##     fn_entry); caller+callee dual-arming (0x53dd8+0x53e58) is BANNED (a1
##     freeze law); a2/a1 pty census UNDERCOUNTS fn_entry (render-token
##     fragmentation) — banked-stop counts are the authoritative per-leg
##     counts for THIS rig.
## NEXT (t9E): the ship-arm TRIGGER QUESTION — what msg/what writer sets
## [win+0xb9]=2 (fn 0x16420 mode byte at 0x164ba) and when does fn 0x16420
## run at all? Static: grep writers of +0xb9 (mov byte [reg+0xb9],2 family)
## + msg-id census into fn 0x16420 (entry 0x16420 cmp edx,0x1c01); likely a
## HOVER/SELECT msg not present in a pure view-entry+repaint session. The
## row-1 t338 chrome residual therefore needs the SELECT/HOVER msg, not view
## entry — OQ-SYSSCR S3b trigger question NAMED precisely.
## F42 — t9D FINAL VERDICT TABLE (3/3 identical runs a1/a2/a3, viewentry_diff
## 94712 EVERY attempt = the t9d view-entry diff EXACT; banked counts
## authoritative, pty census undercounts fragmented tokens): fn_entry 3,
## pip_call 2 (one per attempt from 0x1d944 map-painter + one FROM 0x14c9c =
## THE SPHERE-ARM PIP SITE with esi = 0x26d057 Vega I grid base — the pip
## GATE OPEN and FIRING; t9d's zero-pip was pixel geometry, NOT gates),
## mode_gate 0, ship_arm 0, raw_blit 0. fn_entry stop regs: ebx=0x80000000
## (edi:=ebx at 0x14bcf, SIGN SET -> SPHERE arm EVERY row paint; edx = row
## object = grid base; chain 0x32aa2<-0x88820<-0x168b9 = the vtable row-painter
## loop 0x32a40..0x32aa2 `call dword [esi+0x8fa]` iterating rows word[esi+0x8c7]
## — the SYSTEM-VIEW painter always passes the sphere mode). CONCLUSION: the
## SHIP-ROW ARM 0x14d07 IS UNREACHABLE FROM SYSTEM-VIEW ENTRY/REPAINT; its
## ONLY caller fn 0x16420 (mode byte [ebp+0xb9]==2 at 0x164ba) is a DIFFERENT
## WINDOW (msg 0x1c01 pre-dispatch at 0x1642a, BatModeWnd-family [ebp+0xb5]/
## [+0xb7]/[+0xb9] field family per t306/t310). THE S3b TRIGGER QUESTION IS
## NOW PRECISE: what runs fn 0x16420 with [ebp+0xb9]==2. STATIC RECON (this
## iteration, capstone whole-payload): writers of byte[reg+0xb9]=2: EXACTLY
## TWO — 0x15b1e and 0x15f35 (both `mov byte [ebp+0xb9],2`); fn 0x16420 has
## ZERO E8 callers (vtable-dispatched, like 0x14bc0). NEXT t9E: BPX 0x15b1e +
## 0x15f35 (+ fn 0x16420 entry 0x16420 itself) during (a) view entry, (b) a
## STAR-ROW CLICK inside the system view, (c) FLEET open — whichever driver
## fires them names the ship-row chrome trigger; the writers' surrounding fn
## (0x15b1e in a fn ending 0x15b1d; 0x15f35 preceded by `mov byte [ebp+0xab],3`)
## read the msg id from the same dispatch.
## F43 — t9E STATIC RECON (this iteration, capstone whole-payload): the two
## [reg+0xb9]=2 writers LOCALIZED. 0x15f35 sits in a JUMP-TABLE MSG DISPATCHER
## (`cmp al,3; ja; jmp dword [eax*4+0xb04]` @0x15eec — al = msg id 0..3; the
## 0x15ef9 arm additionally gates esi==4 (mouse msg id 4 per ships.md S24 msg-4
## router law), reads [ebp+0xb5] (the SAME window field family as fn 0x16420:
## +0xb5 rect src, +0xb7/+0xb9 mode bytes, +0xab pair byte), calls 0x32f34
## (hit-test, arg word [esp+0x84]) and sets (+0xab,+0xb9) = (2,3) when
## 0x32f34 result sign SET else (3,2) — i.e. THE MODE BYTE IS A HIT-TEST
## RESULT: a CLICK INSIDE THE ROW RECT selects mode 2 = SHIP-ROW ARM, then
## calls 0x16cf0(0x53) + 0x32fa4. 0x15b1e = the other writer (tail of a fn
## ending 0x15b1d; disasm alignment garbage at 0x15a90 — decode in t9E).
## PREDICTION FOR t9E: a CLICK INSIDE THE SYSTEM-VIEW ROW (not view entry)
## fires 0x15f35 -> sets [win+0xb9]=2 -> fn 0x16420 paint pass -> mode_gate
## 0x164ba mode2 -> ship_arm 0x14d07 LIVE. Legs t9E: 0x16420 entry, 0x15b1e,
## 0x15f35, fn_entry 0x14bc0, ship_arm 0x14d07; drivers: view entry (expect
## 0 on the mode writers), IN-VIEW ROW CLICK at the Vega row rect (~543,268),
## FLEET open control.

## F44 — t9E STATIC RECON (capstone on work/ascend_payload.bin, file offsets =
## code-linear − P0 0x1bf450; all disasm verified THIS iteration): BOTH mode-2
## writers sit in ONE window-message handler fn (frame epilogue `add esp,0x8c;
## pop ebp/edi/esi; ret` at 0x15b39-47 AND 0x15f8c-95 — same frame). THE MODE
## BYTE [ebp+0xb9] IS SET FROM THE MESSAGE ARG BYTE [esp+0x84]: 0x15b72
## `mov al,[esp+0x84]; mov [ebp+0xab],al` then a 4-way branch on al:
## al==0 -> 0x15b51 sets mode 1; al==2 -> 0x15b48 sets mode 3; al==3 -> 0x15b1e
## sets MODE 2 (writer #1 = MESSAGE-ARG-3 PATH). Every mode-set path then does
## `mov eax,ebp; call 0x16cf0` + `mov ebx,[ebp+0xa7]; call [ebx+0xc]` (vtable
## repaint slot) — THE PAINT FN fn 0x16420 IS REACHED VIA THE VTABLE, matching
## t9d's vtable-loop finding and the ZERO E8-callers of 0x16420.
## WRITER #2 0x15f35 = HIT-TEST PATH (F43 confirmed exactly): dispatcher tail
## 0x15ebf `cmp byte [eax+0xb7],4; je bail` -> `al=[ebp+0xb9]; dec al; cmp al,3;
## ja bail; jmp [eax*4+0xb04]` (jump table lives at LINEAR 0xb04 = BELOW P0,
## i.e. in guest-RAM data, NOT in the payload file — its 4 arms are RAM
## addresses); the esi==4 (mouse msg) arm 0x15ef9: hit-test `call 0x32f34`
## (eax=[ebp+0xb5] rect, dx=word [esp+0x84] msg coord); result SIGN SET ->
## (+0xab,+0xb9)=(2,3) at 0x15f1e/25; SIGN CLEAR -> (+0xab,+0xb9)=(3,2) at
## 0x15f2e/15f35 = MODE 2 = SHIP-ROW. Then 0x16cf0 + 0x32fa4 + vtable [ebx+0xc].
## GATE SIDE (fn 0x16420): 0x164ba `cmp byte [ebp+0xb9],2; jne 0x164d8`;
## MODE2 arm 0x164c3: ebx=0, edx=[ebp+0xac], esi=0xb -> jmp 0x164ee `call
## 0x14bc0`; MODE3 arm: ebx=-1, esi=0x13 -> same call. (t9d's live
## ebx=0x80000000 sphere stop = the mode-3 path — CONSISTENT.) fn 0x16420 entry
## at 0x16428 does `mov ebp,eax` (window rec) then `cmp edx,0x1c01` — LEG ARMED
## AT 0x1642a (post-mov, pre-cmp) so ebp IS the window record at the stop.
## t9E PREDICTION: a mouse msg (esi==4) INSIDE the row rect [ebp+0xb5] -> sign
## CLEAR hit-test -> writer 0x15f35 sets mode2 -> vtable repaint -> mode_gate
## mode2 -> ship_arm 0x14d07 FIRES. Writer 0x15b1e additionally fires for ANY
## msg whose arg byte == 3 (driver unknown — the witness will name it).

## F45 — t9E RUN a1 (dbg-tSYSSCR9eA-a1-20261202-230302, rc=1): THE IN-VIEW ROW
## CLICK DOES NOT FIRE THE MODE WRITERS; SHIP-ARM STILL ZERO; THE ROW REPAINT
## ON CLICK RUNS fn 0x14bc0 VIA A SECOND ENTRY WHOSE MODE ARG IS A PER-ROW ebx
## TABLE, NOT [ebp+0xb9]. LEGS w_b9_15b1e/w_b9_15f35/fn16420 0x1642a/fn_entry/
## ship_arm; drivers P1 view-entry cands[0] (182,284; diff 94712 = t9d EXACT),
## P2 ROW CLICK (543,268) + 3 pulses. RESULTS (pty census/banked):
## w_b9_15b1e 0/0, w_b9_15f35 0/0, fn16420 2/1, fn_entry 2/2, ship_arm 0/0.
## (1) P1 view-entry: fn16420 FIRED with [ebp+0xb9]=1 (mode 1, NOT 2/3),
## ebp=window 0xfdbe34, chain ret 0x55226<-0x3119e<-0x88868<-0x30d5a<-
## 0x16d25 — fn 0x16420 is driven by the GENERIC CHILD-WINDOW MSG DISPATCHER
## fn 0x16cf0 loop (0x16cfb loop over children table [ecx+0x67], `call 0x76ce0`
## at 0x16d20 msg 0x13e+0x20; ret addr 0x16d25 under fn16420's frame), NOT via
## the 0x15f35/0x15b1e writer fn. Mode 1 (0x15e7e default writer) fails the
## 0x164ba `cmp ,2` gate -> jne 0x164d8 ebx=-1 SPHERE arm — t9d's sphere-only
## result now EXPLAINED statically + live: the paint pass always carries mode
## 1 unless a writer fn runs first. (2) P2 ROW CLICK: fn_entry FIRED again
## (row#0) but via a DIFFERENT CHAIN ret 0x33299<-0x32922<-0x88820<-0x56cdd —
## the VTABLE row-painter loop 0x33293 `call [esi+0x8fa]` (esi=list obj
## 0xfdbf40) whose ebx (the edi mode arg, `mov edi,ebx` 0x14bcf) comes from
## `mov ebx,[esi+eax*8+0xcb]` 0x33283 = A PER-ROW MODE TABLE indexed by
## [esi+0xc5]; live ebx=0x80000001 sign SET = SPHERE arm for the clicked Vega
## II row (edx=0x26d0d2 = Vega II grid base, name@+0x24 live). THE SHIP-ARM
## SELECTION FOR THIS PAINT PATH IS [esi+0xcb+8*row] SIGN, INDEPENDENT OF
## [ebp+0xb9]. (3) THE CLICK DID DO SOMETHING: row_after vs ve_after diff
## 32449 px over the WHOLE right panel x174-637 y7-393; vision check: the
## mid-right panel now shows "Orbital Missile Base" SHIP-NAME + ship sprite +
## small sphere = the click SELECTED the row and opened the planet-detail/ship
## panel — a DIFFERENT paint path than fn 0x14bc0's ship arm (ship_arm 0x14d07
## ZERO, pty census confirms). (4) fn16420 mode-2 gate side untouched: still
## ZERO mode-2 entries; BOTH writers (msg-arg-3 path 0x15b1e, hit-test path
## 0x15f35) ZERO under view-entry + row-click + idle. CONCLUSION: THE S3b
## TRIGGER IS NOT [ebp+0xb9]-MODE-2 VIA ROW CLICK. NEXT CANDIDATE (named):
## WHAT WRITES THE VTABLE-PAINTER MODE TABLE [esi+0xcb+8*rowidx] (esi = row
## list object; live obj 0xfdbf40, row idx byte [esi+0xc5], ebx values seen
## 0x80000001 sphere) — a static scan for stores to +0xc7..+0xd2 offsets of
## that object + a live dump of the table at 0xfdbf40+0xc7 would name which
## UI state selects the ship-arm rows; the 0x15f35 hit-test writer's msg-4
## gate (esi==4 mouse msg) never ran => that writer belongs to a DIFFERENT
## window class or a msg pump the system view doesn't route row clicks to.

## F46 — t9E RUN 3/3 + STATIC CLOSE (dbg-tSYSSCR9eA-a1/-a2/-a3, 3/3 IDENTICAL
## verdict dicts): THE SHIP-ROW MODE IS A PER-ROW TABLE WORD, NOT [ebp+0xb9];
## THE ROW-LIST POPULATION LOOP DECIDES SHIP-vs-SPHERE AT VIEW ENTRY, BY
## RECORD TYPE + OWNER. RUNS (all 3): w_b9_15b1e 0, w_b9_15f35 0, ship_arm 0;
## fn16420 fired 2x (mode 1 on view entry, chain ret 0x55226<-0x3119e<-
## 0x88868<-0x30d5a<-0x16d25 = GENERIC CHILD-DISPATCHER 0x16cf0 msg-0x13e loop
## over children [ecx+0x67]; mode 3 on a LATER paint, chain ret 0x1a364<-
## 0x88498<-0x1d839); fn_entry 2x BOTH ebx=0x80000001 (edi sign SET = sphere,
## rowp Vega II 0x26d0d2): view-entry chain 0x32aa2 (t9d's) AND ROW-CLICK
## chain ret 0x33299<-0x32922<-0x88820<-0x56cdd. THE ROW CLICK DID PAINT:
## row_after vs ve_after diff 32449 px right panel; vision: mid-right panel
## now shows "Orbital Missile Base" ship name+sprite (row SELECT opened the
## detail panel) — but the ROW ITSELF repainted sphere-mode again. THE
## MECHANISM (static, capstone, all verified this iteration):
## (A) fn 0x32d1c = row-LIST INSERT (eax=list, edx=record, ebx=mode, ecx=0;
##     table at list+0xc7+8*idx {+0xc7=record,+0xcb=mode}, count word
##     [list+0x8c7]); fn 0x32ee0 = row-mode SETTER (eax=list, edx=idx,
##     ebx=mode -> [list+0xcb+8*idx]); fn 0x32f34 = hit-test (reads +0xc7
##     slot!=0 gate, writes +0xcb=edi — the F43 0x15f35 writer belongs to
##     THIS family, a DIFFERENT window class's msg pump, NOT the system view).
## (B) THE VIEW-ENTRY POPULATION LOOP (fn containing ret 0x168b9 = t9d's
##     fn_entry caller): LOOP A 0x167cb iterates a sorted record list, keeps
##     records with [rec+0x58]==4 AND ([rec+0x54]>>16)==byte[0x7458e] (owner
##     == current race) = OWN SHIPS -> insert ebx=-1 (0x1681e) then mode
##     SETTER ebx=[esp+0x37a]>>16 SIGN CLEAR (0x16823-38) = SHIP-ROW; LOOP B
##     0x1683f iterates the current star's planets ([0x43504]+0x46+4i, count
##     +0x5a), keeps byte[planet+0x57]==race -> insert ebx=-1 (0x1686e), mode
##     ebx = 0x80000000|planet_idx SIGN SET (0x16877 or) = SPHERE-ROW.
## (C) THE VTABLE PAINTER 0x33293 `call [esi+0x8fa]` reads ebx =
##     [esi+idx*8+0xcb] PER ROW (0x33283) -> SIGN routes fn 0x14bc0's arms —
##     LIVE CONFIRMED: t9E row-click stop ebx=0x80000001 = planet index 1 =
##     Vega II (t9d's ebx=0x80000000 = index 0 Vega I). THE SYSTEM-VIEW ROW
##     LIST = [own-ships..., own-race planets...]; SHIP ROWS EXIST ONLY WHEN
##     OWN SHIPS ARE IN THE SYSTEM. Vega (clicked star) has ZERO own ships
##     (all fired rows sphere-mode) -> ship_arm 0x14d07 UNREACHABLE THERE,
##     PERIOD — no click/msg can set [ebp+0xb9]=2 for this window (writers
##     0x15b1e/0x15f35 belong to another class's msg pump; fn 0x16420's
##     mode-gate path never ran mode 2 in ANY driver: view entry mode 1,
##     later paint mode 3). THE S3b TRIGGER = OPEN THE SYSTEM VIEW OF A STAR
##     WITH OWN SHIPS (home ICARUS — t338's witness row "Icarus II" row 1 IS
##     a ship row: loop-A record, [rec+0x54]>>16 ship-count feeds F25's own-
##     row gate). NEXT t9F: click the ICARUS pip (star_candidates EXCLUDES
##     d_ic<50 — click (238,282) directly), arm fn_entry+ship_arm, EXPECT
##     ship_arm FIRE with esi = SHIP RECORD (not grid record — loop A passes
##     the type-4 record ptr; resolves F36 cross-stride weirdness: planet
##     rows pass planet records, ship rows pass SHIP records).

## F47 — t9F PLAN + STATIC PRE-CHECK (2026-12-03, pre-run): MODE-SETTER ABI
## CONFIRMED AT ENTRY. capstone 0x32ee0..0x32f31: prologue push ecx/esi/edi;
## esi=eax (LIST obj), ecx=edx (idx u16), edi=ebx (MODE WORD) BEFORE any write;
## bound check ax<=0x100 (bad-arg trap 0x2a428 ebx=0x66b edx=0x18b8); store
## [esi+8*(idx&0xffff)+0xcb]=edi at 0x32f28 gated [esi+slot+0xc7]!=0 (inserted
## rows only), ret 0x32f31. => A BP AT 0x32ee0 ENTRY READS eax/edx/ebx DIRECTLY
## = (list, idx, mode) — the DIRECT F46 witness, no frame math. RUN t9F RIG
## scripts/tSYSSCR9f_session.py: legs fn_entry 0x14bc0 / ship_arm 0x14d07 /
## mode_setter 0x32ee0 (last-4 C0/07/E0 pairwise unique); DRIVER clicks the
## ICARUS pip (238,282) DIRECTLY (star_candidates excludes d_ic<50; t338
## measured ENTER at that px), then row clicks (543,250)/(543,334) + pulses.
## EXPECT: mode_setter ebx sign-CLEAR for LOOP-A ship rows (ebx = idx, from
## [esp+0x37a]>>16 at 0x16823-38) then sign-SET|planet-idx for LOOP-B planets;
## fn_entry ebx sign-clear -> ship_arm FIRES with esi = SHIP record
## ([rec+0x58]==4, [rec+0x54]>>16==race) — resolves F36(2) for the ship arm.
## rc=0 iff ship_arm banked >=1. Vega never fires mode_setter ship-mode (no own
## ships, F46) so a Vega-shaped run is the negative control, not a pass.

## F48 — t9F RUN (dbg-tSYSSCR9fA-a2/-a3-20261203-0012*/0020*, 2/2 IDENTICAL
## verdicts; a1 lost the BREAK lottery): ICARUS VIEW-ENTRY ARMED RUN, ship_arm
## 0x14d07 STILL ZERO — AND THE REASON IS F49 (ICARUS HAS NO OWN SHIPS). THE
## DECISIVE NEW LIVE DATUM: THE SIGN-CLEAR MODE WRITER IS A THIRD SITE
## 0x16c0d (chain ret 0x16c12) THAT FIRES ON THE IN-VIEW ROW CLICK.
## RIG scripts/tSYSSCR9f_session.py (legs fn_entry 0x14bc0/ship_arm 0x14d07/
## mode_setter 0x32ee0; Icarus pip (238,282) DIRECT click; row clicks
## (543,250)+(543,292)x2). ENTRY PROVEN: viewentry_diff 94504, oracle
## DAT_43504='Icarus' 0x256825 before AND after (autosave held Icarus from the
## prior session — the click re-entered the same system, entry paints fired).
## RESULTS 2/2: mode_setter ve#0 ebx=0x80000000 idx=0 edx=0 eax=0xfdbf40 chain
## ret 0x1688b = LOOP B FIRST PLANET ROW (F46 LOOP-B FIRST LIVE CONFIRMATION,
## Icarus planet[0] 0x26fdfc); fn_entry post-entry ebx=0x80000001 edx=0x26fe77
## = ICARUS PLANET[1] (record +0x24 name 'Icarus II', +0x57 owner=0) — THE
## t338 'ICARUS II' WITNESS ROW IS A PLANET ROW, NOT A SHIP ROW; ROW CLICK
## fired fn_entry again (chain 0x33299 vtable painter, ebx sign SET) THEN
## mode_setter SECOND HIT ebx=0x0 (SIGN CLEAR) idx=1 eax=0xfdbf40 chain ret
## 0x16c12 — A NEW THIRD WRITER INSIDE FN 0x16741's [esi+0xb9]-1 JUMP-TABLE
## MODE-2 ARM (gated [esi+0xab]==2 at 0x16ae5): the 0x16b2b LOOP iterates the
## SELECTED RECORD's BUILD-SLOT ARRAY [edi+0x10] (count [edi+0x1a], entry
## flag word [+2]&1, item byte [+1]*0x28 into planitem FLAGS 0x73e46 &4),
## inserts rows (0x32d1c ebx=-1) and SETS MODE ebx=0|1 SIGN CLEAR via 0x16c0d
## (capstone-verified this iteration; ebp=0/1 at 0x16b60/0x16b6b). F45's
## guess that the sign-clear writer 'belongs to another window class' is
## SUPERSEDED: it is THIS window's build-slot arm; the 0x15b1e/0x15f35 pair
## stays another class's. ship_arm ZERO because (a) LOOP A inserted NOTHING
## at Icarus (F49) and (b) NO fn 0x14bc0 repaint banked AFTER the mode-0
## write (the row#0 repaint PRECEDED it; the two row-1 pulses at (543,292)
## produced NO fn_entry/mode_setter stop at all). pty census is a
## LOWER BOUND (re-arm lottery): LOOP B fired 4 inserts but only 1 mode_setter
## stop banked per view-entry burst.
## SECOND-WRITER NOTE: mode 0/1 rows point the painter's test
## edi,0x80000000/je 0x14d07 AT THE SHIP ARM with esi = BUILD-SLOT ENTRY
## (stride-4 record, [edi+0x10] array) — whether a post-click repaint really
## takes 0x14d07 with a slot entry is UNTESTED (next probe: repaint AFTER the
## click, e.g. second-row click, then watch ship_arm; a garbage design index
## [slot+0x54]>>16 through [0x6fd60+2i] would itself be informative).

## F49 — OFFLINE SAVE CENSUS (a3 slot 46.sav, pointer law, scripts inline):
## THE SHIP TABLE IS ds:0x3a095 stride 0x162 (fn 0x22304 loop bound 0x6b,
## invalid = [r+0x54]>>16==0xffff, per-system match [r+0x59]==star ptr, owner
## = [r+0x54]>>16; colony rows kind 3 match via [[r+0x59]+0xa]>>16*0x60+0x13bc5).
## FULL CENSUS 30 VALID RECORDS (loop bound [0x43489]>>16=30): kind4 x3,
## kind5 x23, kind3 x4. THE THREE SHIPS: rec1 owner RACE 1 @ Vernunft
## 0x256045; rec13 owner RACE 1 @ Atropos 0x255c85; rec33 @0x3ce37 owner RACE
## 0 (PLAYER) design 0 ([r+0x54]=0) AT CRELL 0x256945. ICARUS HAS ZERO kind-4
## RECORDS => LOOP A EMPTY AT ICARUS, ship_arm STRUCTURALLY UNREACHABLE THERE
## TOO — F46's 'ICARUS IS THE NATURAL WITNESS' PREMISE IS REFUTED (its row 1
## 'Icarus II' = planet[1] 0x26fe77, t9F fn_entry edx PROVES it). THE REAL
## SHIP-ROW WITNESS = THE CRELL SYSTEM VIEW (star k=36, grid base 0x256945,
## colonized 2, planets 0x270159/0x2701d4); enemy ships at Vernunft/Atropos
## are OTHER-race (LOOP A owner-gated, kind-4 rows for them appear only under
## contact per F25's 0x4aa84 arm). Star-grid law re-confirmed: stride 96,
## NAME at ptr+0x1c POINTER-VALUE space (member = ptr+0x88), planets u32[5]
## @+0x46, count u16 @+0x5a, owner byte planet+0x57 (all Icarus planets 0).
## NEXT t9G: CRELL PIP BATTERY — click star_candidates pips, oracle name
## check ('Crell'), enter its view armed fn_entry/ship_arm/mode_setter;
## EXPECT LOOP A insert+mode_setter SIGN-CLEAR fire + fn_entry ebx sign-clear
## + ship_arm FIRE with esi = P0+0x3ce37-class ship record ([+0x58]==4,
## [+0x54]>>16==0). SECOND LEG (cheap, same run): after the Icarus-style row
## click, ONE MORE repaint click then watch ship_arm for the build-slot
## mode-0 row (the F48 second-writer consequence).

## F50 — t9G RUN dbg-tSYSSCR9gA-a1-20261203-021902 (rc=0, FIRST ATTEMPT):
## THE SHIP ARM 0x14d07 FIRES AT THE CRELL VIEW ENTRY, esi = SHIP-TABLE
## REC33 — WITNESS CAPTURED; THE ORACLE SCAN PIP-ID TECHNIQUE WORKS.
(1) PRE-RUN OFFLINE (F50a/b in _wip_tSYSSCR9g.md): rest-camera projection
pip-ID REFUTED (1/24 match; camera not at rest); F49 ship census RE-VERIFIED
verbatim on the t9F a3 save (rec33 owner0 kind4 sysptr 0x256945=Crell).
(2) PIP ID (NEW TECHNIQUE, leg-free): star_candidates() deterministic list
(23 cands this session) clicked NEAREST-FIRST, each entry confirmed by the
AUTOSAVE ORACLE (new .sav newer than click -> DAT_43504 name): Vega(182,284),
Phoebe(274,353), Fomalhaut(337,243), Crimea(346,317), Mukwonago(231,401),
Delphinius(345,199), Atropos(324,170), Corpuscle(365,218), Gravitus(257,424),
Barataria(389,328), Terpsichore(337,145), Smorgasbord(421,269), Elwyssen(428,
310), Tonklinus(302,93), **CRELL = (377,124)** at candidate #19 (diff 94740,
oracle DAT_43504=0x256945 'Crell'). 5 candidates diff~300-400 = non-entries
(lane-endpoint annuli). Whole scan ~2.5 min leg-free, escape_to_map ladder
clean every time.
(3) ARMED CRELL ENTRY (legs fn_entry/ship_arm/mode_setter; entry PROVEN
viewentry_diff 94740 + oracle Crell before AND after):
  ve#0 mode_setter 0x32ee0 mode ebx=0x0 SIGN-CLEAR idx=0 eax=0xfdbf40(list)
    chain ret 0x1683d = **LOOP A SHIP-ROW SETTER** (0x16823-38 call site, the
    F46 ship-mode writer — FIRST LIVE CONFIRMATION); caller-side edi AT THE
    CALL STILL HOLDS 0x27ee37 = THE SHIP RECORD (prologue not yet run).
  post-rearm fn_entry 0x14bc0 ebx=0x80000001 edx=0x2701d4='Crell II' chain
    ret 0x32aa2<-0x88820<-0x168b9 = planet row idx1 painter (sphere arm).
  ve#1 STUCK-GUARD BREAK landed eip=0x1d4157 = P0+0x14d07 **ship_arm BP**:
    esi=0x27ee37 rec58=4 chain ret 0x32c2f<-0x32aa2<-0x88820<-0x168b9 = THE
    SHIP ARM AT VIEW ENTRY (same painter loop, ship call-site 0x32c2f).
    pty census ship_arm=0 — RE-ARM LOTTERY LOWER BOUND (F48 note holds): the
    BP 0160:1D4157 was armed (mcp-pty REQ 8) and the BREAK landed exactly on
    it = the fire was pending; census under-counts, banked stop is genuine.
  row#0 click fn_entry ebx=0x80000001 edx=0x2701d4 Crell II chain 0x33299
    (vtable painter, planet row); row#1 fn_entry ebx=0xffffffff edx=0x2701d4
    chain 0x164f3 (msg-pump repaint, mode word -1 = un-set slot).
  ROW LIST AT CRELL = [ship row idx0 (mode 0, F46 LOOP A), Crell II planet
  row idx1] — Crell I absent (row list keeps own-race planets; Crell I was
  planet[0] 0x270159 — only 2 rows painted in windows; honest note).
(4) esi RECORD VERIFIED OFFLINE (a1 save 52.sav, ship_array_law base
0x27c11d member-space): esi 0x27ee37 + 0x88 = 0x27eebf = base+33*0x162 =
rec33 EXACTLY: [+0x54]>>16 = 0 = race byte ds:0x7458e (=0 at linear
B+0x82bb0+0x7458e=0x2b6616 — the rig's ship=False was a RACE-BYTE READOUT
BUG: rig read P0+0x7458E (code-seg space, garbage 205); ds datum = B+OFF+
0x7458e = 0 -> is_ship_record TRUE by the F46 gate), [+0x58]=4 kind, [+0x59]
= 0x256945 Crell, [+0x10] design 12, [+0x88]=1 (>0 -> F25 OWN-row gate: team
block +0x800 branch 'flag=-1 own' path per 0x14d3a race==byte[0x7458e]),
[+0x8c]=0x28 [+0x98]=0x28 (branch 0x14e13 [rec+0x8c]*4 vs [rec+0x98] ->
EQUAL path), [+0xa7]=0x03c47000 -> byte3 = SHIP-ART RECORD INDEX 3 (F25:
recidx=byte3([rec+0xa7]) into smship table via 0x2fed0), T17[race]=
byte[0x12e17+0]=19 (≠0,≠0xd -> +0x600 team-block branch per F25).
(5) F25 CHROME BRANCH DECODED FOR REC33: own-row (race match) -> 0x5cf96
TRANSLATED blit, team block [0x48c33]+0x600 (T17=19), content-centering via
0x2fed0(recidx=3), then pip 0x53dd8 mode2 ebx4 ecx=race + name text +
shipicon column (slot [0x6fd8a]=35). PORT TARGET = this branch (sysview.h/
ui.cpp t8 pattern).
(6) PHASE 3 (Icarus build-slot mode-0 repaint probe) SKIPPED — ship_arm
already banked (rig gate fired=True). The F48 second-writer question stays
open-but-demoted (non-gating; the ship arm is witnessed without it).
NEXT: PORT the ship-row arm per F25 + this witness; pin; then S3b closure
paragraph. Rig fix: RACE_BYTE_LINEAR must be B+OFF+0x7458e (ds base), not
P0+0x7458e (fixed in scripts/tSYSSCR9g_session.py).

## F51 — t9G REPLICATION dbg-tSYSSCR9gB-a1-20261203-024148 (rc=0, 2/2):
## IDENTICAL FIRING with the FIXED race-byte readout — ship_arm esi=0x27ee37
## rec58=4 ship=TRUE (owner>>16 == race ds:0x7458e read via save ds base).
Same scan (Crell = candidate #19 (377,124)), same ve#0 mode_setter ebx=0
chain ret 0x1683d (LOOP A), same ve#1 ship_arm chain ret 0x32c2f, same
planet-row fn_entry Crell II ebx=0x80000001. THE CRELL SHIP-ROW WITNESS IS
REPRODUCIBLE 2/2. (a1's ship=False was ONLY the rig race-byte bug; the
record fields verified offline on a1's own 52.sav match B exactly.)

## F52 — t9H PORT PREP (offline, 2026-12-03): GEOMETRY + SCOPE FOR THE
## SHIP-ROW ARM PORT. smship19.shp bbox quads (L,T,R,B int32 @rec+8, k>=1
## V/A law): rec0 (dims 32x9, k0 no-bbox), rec1 (-46,-26,49,15)=96x42,
## rec2 (-66,-41,49,17)=116x59, rec3 (-77,-42,67,22)=145x65. THE CRELL REC33
## ART = smship19 rec3 -> sysRowCenterOff(145)=-54, off(65)=-14 -> content
## dest row0 (525-54,166-14)=(471,152) 145x65. shipicon.shp count=12 — THE
## 0x53e58 rec 0x11 IS A LIB-INTERNAL RECORD ID > FILE COUNT (F20(5) 'rec
## 0x11=17'); the extracted file has rec10 (7x6) — SEAM, do not invent.
## T17[0]=19 -> lib smship19.shp (kShipShapeFile[0]=19 planetview.h:419,
## tPF4 P6). PORT SCOPE (t9H): row-mode table law (F46), own-row gate
## (F20/F25 0x14d3a; contact fn 0x4aa84 UNREAD = named seam, own==race
## match ONLY in the port), team-block SELECTOR law (F20(3): [rec+0x88]<=0 ->
## +0x1600; elif [8c]*4>=[98]&&[8c]>=5 -> T17==0?+0x300:T17==0xd?raw:+0x600;
## else +0x800) — SELECTOR is ported+pinnable, BLOCK CONTENT is runtime-heap
## ([0x48c33] zero in every save, tPF3 F6) = SEAMED (raw art drawn); recidx =
## [rec+0xa7]>>24 seam (game-data, port maps design->art 0); name2 y =
## rowrect.y0+0x34 (0x2fb38 y=[esp+0x60]+0x34); pip x SEAM (F24 correction:
## the 4*T18+0x13 form is ramp-index math, x built inside 0x53e58 — uncited
## at this call site); shipicon column x0=x, pitch 5, cap 10 (F20(5)).

## F53 — t9H WITNESS GEOMETRY CHECK (offline, 79_crell_after.png, BEFORE
## writing the port — scripts/tSYSSCR9h_rowfit.py): the screenshot's ship row
## is the THIRD painted row band ("Escutcheon B" text row 2 — the t9G note
## 'row list = [ship row 0, Crell II row 1]' describes the pre-scroll paint;
## 79_crell_after shows Crell I/Crell II/ship = post-click scroll state,
## rows pitch 84: name bands ~147/231/315). SHIP ART BLOB MEASURED (nonblack
## x-scan): x471..614 y325..393 + name band y315..322; LAW PREDICTION row i=2:
## dest (525-54, 166+168-14) = (471,320) extent 145x65 -> x471..615 y320..384:
## LEFT EDGE EXACT (471), bottom clipped by list interior y393, top ~5px low
## (scroll offset or bbox-vs-ink gap — honest +-5). PAIR-MAPPING FIT AT THE
## LAW DEST: consensus 0.25 — NO single-palette-index translation fits
## (tSYSSCR-4 lesson: translated-sprite fit needs the PAIR model; even pairs
## give 0.25 here because the team block [0x48c33]+0x600 is RUNTIME HEAP
## (tPF3: zero in every save) — the ramp is generated, NOT a file table).
## CONCLUSION: witness = GEOMETRY law confirmed at the law dest; COLOR path =
## named seam (team-block block-content unportable) — the port draws RAW art
## and the witness asserts geometry + raw-art presence, NOT colour. smship19
## rec3 full bbox CONTENT is 145x65 (no transparent margin: opaque px span
## the whole bbox), so dest==ink-bbox prediction.

## F54 — t9H WITNESS-SCREENSHOT ROW-ORDER SURPRISE (79_crell_after.png,
## vision + pixel census): the painted rows are THREE: name bands y147/231/315
## = 'Crell I' (+small sphere row0), 'Crell II' (+big sphere row1),
## 'Escutcheon B' (+SHIP ART + blue pip COLUMN x~605-611 y320..390, ~8 pips
## 5px pitch = the F20(5) shipicon column LIVE) = ship row painted in ROW
## BAND idx 2, NOT idx 0 — CONTRADICTS the F50 mode-trace inference
## '[ship row 0, Crell II 1]' (mode_setter idx0 sign-clear). Resolution
## [inferred]: either the list SCROLLED between entry paint and the grab, or
## mode-table index != paint slot. PORT LAW KEEPS F46 ORDER (LOOP A ships
## first, insert-order cited) and the DEST LAW is ROW-INDEX-PARAMETRIC, so
## the measured dest (471,320)=rowRect(2)+off(145,65) holds for idx 2; the
## idx itself is not pinned by the screenshot. CRELL I PRESENT in the grab
## (F50's 'Crell I absent' note = pre-scroll paint state only). SHIP NAME
## TEXT 'Escutcheon B' band y315..322 = row name band 147+84i (SAME band law
## as planet names, NOT +0x34 below rect — F20(4) [esp+0x60]+0x34 resolves
## to the SAME band; [esp+0x60] = rowTop-19 [inferred]).
## COLOR-SEAM CONFIRMATION: observed ship-row top colours (105,89,60)
## (85,73,48) (121,105,69) (65,56,40) = game.pal idx 34/33/35/32 == the
## smship19 rec3 TOP source indices — the +0x600 team block maps the HULL
## ramp NEAR-IDENTITY (per-src modal consensus 0.25 overall = occlusion by
## name text/pips/overdraw + non-hull ramp shift, NOT a wrong sprite). The
## geometry fit AT THE LAW DEST (471,320) scored the GLOBAL MAXIMUM consensus
## of the whole list-interior scan (0.2515 vs next-best 0.124) — GEOMETRY
## CONFIRMED, COLOUR = RUNTIME TEAM-BLOCK SEAM (block content runtime heap,
## tPF3). Port draws RAW art; witness = geometry + hull-ramp identity note.

## F55 — t9H PORT DESIGN (locked, this iteration; disasm re-verified
## 0x14d3a..0x14ffc capstone): (1) MODE LAW sysRowIsShip(mode)= sign-clear
## (0x14bf2; live witnesses mode 0x0 ship t9G / 0x80000001 planet t9F+t9G /
## -1 unset-slot repaints planet t9F). (2) OWN GATE own = race==cur ||
## contact (contact fn 0x4aa84 UNREAD -> port predicate Campaign::playerKnows
## = NAMED SEAM). (3) TEAM-BLOCK SELECTOR (0x14dbb..0x14f05 verified bytes):
## !own->RAW(0x14f07 0x5caac); c88<=0->0x1600; elif c8c*4>=c98 && c8c>=5 ->
## T17==0?0x300 : T17==0xd?RAW : 0x600; else 0x800. Witness rec33
## (1,0x28,0x28,T17=19)->0x600 MATCHES t9G. BLOCK CONTENT RUNTIME HEAP
## ([0x48c33]==0 every save, tPF3) = SEAM -> port draws RAW art; selector
## pinned as pure law. T17 table pinned (F24 4-save unanimous, 21 entries).
## (4) DEST = same centering law as planet row (0x2fed0 both paths):
## (525+off(W),166+84i+off(H)); witness dest (471,320) EXACT at row i=2
## (F53/F54). (5) NAME band 147+84i (witness 'Escutcheon B' y315..322).
## (6) SHIPCOLUMN SEAMED-NOT-DRAWN: pip origin built INSIDE 0x53e58 (uncited
## x-form, F23a/F24 correction) + shipicon.shp file has 12 recs, blit rec
## 0x11 = lib-internal ID (F52); constants pinned (pitch 5, cap 10, 0x4a96c
## count) drawing deferred. (7) ART REC = [rec+0xa7]>>24 per-ship GAME DATA
## (rec33->3); design->art mapping UNDECODED (task-named seam) -> port
## constant kSysShipArtRecIdx=3 (witness value), lib = smship{kShipShapeFile
## [race]} (tPF4 P6). (8) PORT DATA PATH seam: ShipInTransit{owner,from,
## target} (t256c GAP ROW 16) -> at-star ship = fleet entry from==star,
## owner==player; LOOP A order ships-then-planets (F46). ui.cpp planet row
## index becomes row-variable (row==0 identical to t8 -> no witness
## regression; seed-5 turn-0 fleet empty).
