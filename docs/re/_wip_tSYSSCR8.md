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
