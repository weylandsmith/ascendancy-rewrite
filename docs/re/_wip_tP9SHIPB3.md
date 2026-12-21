# tP9-SHIPBUILD-B3 (2026-12-21) — the design screen's TOP-LEFT box: BLACK
# background + RACE ART. Assignment: STATE.md NEXT ACTION (queue Q6
# remainder). Witness scratchpad/t688-shipbuilder-rewrite-vs-original.png
# (right half = original, gutter x≈783). Sibling doc: _wip_tP9SHIPB2.md.

## W0 — SITTING CHECK
live-timeline.jsonl mtime 2026-12-21 01:50 (watcher streaming; dosbox pid
832745 up since Dec 19 19:22, autosave ring at 58.sav). The shared playcap dir
is a CONTINUOUS session, not a new sitting: B2's W0 adjudicated the same dir
(turn 1086, wall 21:49..22:09) and the B1/B2 commits (01:42) landed on top of
it. No NEW sitting began after 01:42, so scripts/r1_t85g_sitting.py is not
owed; the assigned task stands.

## W1 — WITNESS MEASURED (which boxes, which half)
Crops of scratchpad/t688-shipbuilder-rewrite-vs-original.png (1540x583; right
half x 784..1539 = original, scale 756/640 x, 583/480 y):

    region (guest)              original: mean RGB        black%
    topleft  {7,7}..{304,102}   [2.1  5.5  4.4]           93%
    midtop   {315,7}..{476,105} [26.5 45.1 59.8]           0%  (B2 navy box)
    drydock  {7,114}..{321,336} [51.6 48.9 44.8]           30%  (3D art)
    bottom   {7,345}..{329,472} [4.5  8.3 11.2]            83%
    rcol     {330,114}..{476,472}[4.1  7.7 10.5]           83%
    rail     {485,86}..{632,471} [27.2 45.4 59.6]          1%

Vision read of both halves (full-screen crops /tmp/b3_orig_full.png,
/tmp/b3_rew_full.png — same crops, this session):
  ORIGINAL: top-left box = BLACK ground, a small GREEN RACE-FLAG glyph pinned
    at its top-left corner, design name "Chamachies \"Medium\"" in green text
    centred along the top of the box. Middle-top box navy w/ device icon+name
    (B2, already ported). Right column and hull-cell area black.
  REWRITE: top-left box = dark navy ground, name text present (with "(22
    Days)" suffix), NO flag glyph anywhere in the box.
  => DEFECT REPRODUCES as two missing vendor legs, both in the paint fn:
     (1) the BLACK fills of the non-art regions, (2) the race-flag blit.

## W2 — VENDOR LAW, MEASURED. Paint fn = FUN_0004e6fc @0x4e6fc (SHIPDESSCREEN
class-table 0x88ac4 slot 3 paint; tSHIPYARD-2 F6 / t423c3). Fill helper
0x5e940 disassembled: rect struct arg = {surface,X0,Y0,X1,Y1}, COLOUR is the
STACK arg `push imm` — so every `push 0; call 0x5e940` below fills with
PALETTE INDEX 0 = game.pal[0] = raw (0,0,0) = BLACK [extracted/ascend01/data/
game.pal offset 0]. EVIDENCE ROLE: PRESENTATION only (D46 — B2 already proved
the selection trigger exists port-side; no state mutation ported here).

Fills in paint order (all PRESENTATION):
  F1 0x4e745 push 0; 0x4e770 call 0x5e940 — rect {0x14a,0x72,0x1dc,0x1d8} =
     guest {330,114}..{476,472} = THE RIGHT COLUMN (between the device box and
     the rail). BLACK. Unconditional (runs every paint pass).
  F2 0x4e787 push 0; 0x4e799 call 0x5e940 — rect {7,0x159,0x149,0x1d8} =
     guest {7,345}..{329,472} = THE HULL-CELL BOX (bottom-left, the hull-cell
     area below the drydock viewport). BLACK. Unconditional.
  F3 0x4e983 push 0xf2 — the B2 middle-top navy box (landed, not re-touched).
  F4 drydock dirty leg [win+0xc1] 0x4ea3f: push 0; rect {7,0x72,0x141,0x150} =
     guest {7,114}..{320,336} BLACK fill, then blit shipicon.shp
     (0x1fc34(0x9f10c, WORD[0x6fd6e]) — slot table law tSHIPYARD4c:
     [0x6fd7c]=28 gizmos.shp, [0x6fd8a]=35 shipicon.shp) record
     [design+0xa7]>>0x18 = hull class, via 0x5caac at (7,114)+bbox, then
     clears [win+0xc1] (one-shot dirty flag).
  F5 TOP-LEFT BOX LEG [win+0xbd] 0x4eae3..0x4ec84 (dirty-gated):
     0x4eaf3..0x4eb1f: push 0; rect {7,7,0x130,0x66} = guest
     {7,7}..{304,102} = THE TOP-LEFT BOX. BLACK fill.
     0x4eb24: lea edx,[ebp-0xa] (rect); eax=0x7a35c; ebx=3; call 0x55240 —
       clip-restore variant (same helper as B2's 0x55240 with different
       regs; the B2 doc notes 0x55208=clip-in; 0x55240 here restores).
     0x4eb39..0x4eb4b: RACE FLAG BLIT — ecx=BYTE[0x7458e] (LOCAL PLAYER RACE
       INDEX, closed law aicode.md §7.3 / debugflags.md:79), edx=3 (y),
       ebx=10 (x), eax=rect; call 0x53dd8 = THE SPECIES FLAG DRAW
       (closed law t427: "the thing at row x10,y4 is the SPECIES FLAG via
       FUN_0x53dd8"; payload = 0x1fc34(0x9f10c, WORD ds:0x6fd84) = slot 32 =
       data\raceflag.shp [MEASURED [0x6fd84]=32 in 60.sav]; record index =
       race via 0x53e81..0x53e93: idx = race*248+8 byte of the race-record
       table 0x12e17/0x12e18 (stride 0x1ee) then *4+0x13).
     0x4eb55..0x4eb5a: COPY 56 bytes from ds:0x6978 into stack local — the
       DESIGN NAME string buffer (0xc dwords + 1 word = 50 bytes... 0xc*4+2=50;
       the copy is 12 dword + 1 word = 50 bytes).
     0x4eb62: if [win+0xab] (design record ptr) == 0x784d4 (the null-design
       sentinel) OR [win+0x22f] != -1 -> SKIP 0x4eb79..0x4ebe2 (the "(NN Days)"
       cost-suffix composition).
     0x4eb79..: cost-suffix leg: edx=[0x43508]; eax=[edx+0x44]&0xffff,
       edx=[edx+0x50]; call 0x47010 -> days; if result==0xffff skip; if ==1
       eax=0x1c(28) else eax=0x1d(29); 0x21a20 x2 (string ids 28/29 = the
       "(N Days)"/"(N Days)" word pair); 0x76c79 formats into local buffer.
     0x4ebe5..0x4ec35: NAME DRAW — 0x76c79(dst, designRec+0x34,
       string 0x281e, local_buf): the design name at ds:[win+0xab]+0x34 (the
       design record's name field) formatted with string id 0x281e.
     0x4ec35..0x4ec84: 0x2fb38 text draw of the composed name, rect copied to
       DAT_0007d3a2 (the box rect), colour 0xf3 (GREEN — matches the witness's
       green name text), flags 2, y-off = (race-rec byte@0x12e18+race*0x1ee)*4
       + 0x13.
     0x4ed89 leg end; clears [win+0xbd] at 0x4ed?? (the leg tail sets
       [win+0xbd]=0 — one-shot repaint like the drydock leg).
  F6 the hull-grid loop 0x4e7cd..0x4e93b draws the cell diamonds (already
     ported); F2's black fill runs BEFORE it every pass.

## W3 — WITNESS CENSUS, BOTH HALVES (same guest rects; rewrite half x
0..773 scale 774/640). The rewrite's rewrite-half is the t688 screenshot
(Dec 20 00:54, PRE-B2 commit) so its midtop box is stale-empty; the three
BLACK regions are the B3 defect and they reproduce:

    region                original mean      orig black%   rewrite mean     rew black%
    topleft {7,7-304,102} (2.1,5.5,4.4)      93%           (17.0,20.5,26.7) 91%
    hullcells {7,345-329,472} (4.5,8.3,11.2) 83%           (17.2,20.7,30.3) 82%
    rightcol {330,114-476,472} (4.1,7.7,10.5) 83%          (17.2,20.7,30.2) 83%
    midtop {315,7-476,105} (26.5,45.1,59.8)   1%  (B2 navy; rewrite half stale)

i.e. the vendor paints NEAR-BLACK palette-0 ground in all three regions; the
rewrite lets the 8shipdes.tmp frame backdrop's navy (≈17,20,30) show through.
Vision read of both full halves confirms: ORIGINAL top-left box = black ground
+ GREEN RACE-FLAG glyph pinned near the box's top-left corner + green centred
design name; REWRITE = navy ground, name text, NO flag anywhere.

## W4 — TRIGGER (D46): PRESENTATION-only port; the fills are UNCONDITIONAL.
F1/F2 run on EVERY paint pass (no gate — disasm 0x4e728..0x4e799 is the fn
prologue straight line). F5 (top-left box + flag + name) is gated on
[win+0xbd] != 0 — a DIRTY flag, not a player input: writers are
0x4dfd6 / 0x4e458 / 0x4e517 (all `mov dword [win+0xbd], -1` inside msg handler
FUN_0004dd50 — open/init at 0x4dfd6 after the auto-select call, gizmo
add/remove paths at 0x4e458/0x4e517), and the paint leg CLEARS it at the leg
tail (same one-shot pattern as the drydock [win+0xc1] leg, cleared 0x4ead9).
The port has no dirty-flag repaint model for this screen (it repaints every
frame), so the port paints the leg unconditionally — observationally identical
(a dirty flag only suppresses redundant repaints of identical content). The
TRIGGER->PREDICATE chain for the NAME text already exists port-side (the
readout draws whenever a design is bound, ui.cpp ~7571 `designSlotsView() !=
nullptr`); D46 is satisfied — no state mutation is ported here.

## W5 — THE FLAG LEG, MEASURED (0x4eb39..0x4eb4b -> 0x53dd8 -> 0x53e58)
0x4eb39: eax=rect{7,7,0x130,0x66}, edx=3 (y), ecx=BYTE[0x7458e] (LOCAL PLAYER
RACE INDEX — closed law aicode.md §7.3: exactly two writers 0x21aa0/0x52cc6),
ebx=10 (x); call 0x53dd8 = THE SPECIES-FLAG DRAW (t427 F3/F4 banked the same
helper for the status-list row flag at row-local (10,4)).
0x53dd8: payload = 0x1fc34(0x9f10c, WORD ds:[0x6fd84]) = cache slot 32 =
data\raceflag.shp (t427 MEASURED [0x6fd84]=32 in 60.sav); guard `cmp cx,
word[0x13b98]` (race-count bound); bl = BYTE[0x12e17 + 494*race] (owner-row
+1, base 0x12e16 stride 0x1ee per ability-fire-tres23.md); tail 0x53e58:
blit selector = race index (stack pair (race<<32|x), sar 0x10 at 0x53e6b),
x=10 y=3 RECT-RELATIVE (same row-local idiom as t427's row flag) => SCREEN
(7+10, 7+3) = (17,10); and PALETTE-RAMP rewrite 0x53e97..0x53ea5: ramp slots
19..15 := B, B-1, B-2, B-3, B-4 with B = (4*BYTE[0x12e18 + 494*race] + 0x13)
& 0xff (race row +2, x4 — t427 F4 read the same loop as `raceByte - i` and
missed the shl 2; the disasm 0x53e89 `shl ebx,2` is unambiguous), then
0x5cf77(ramp) palette update, then blit 0x5cf96. THE RAMP IS A GLOBAL
PALETTE MUTATION (slots 15..19) — the port's existing flag blits (plaque
ui.cpp:3885, crest 3986, status rows) blit NATIVE record colours with NAMED
SEAM T427-D for exactly this. [W6 measures whether the design-screen flag
## W6 — FLAG GEOMETRY + COLOUR, MEASURED ON THE NATIVE SCREENSHOT
(t688's composite half is +-6 px off — calibration: the name-text ink centre
measures 149.1 vs the tSTYLEBLOCK-pinned 155.5 there; the NATIVE
work/screens/t253/design2_defenses_game.png (640x480, no scaling) is the
ruler). On the native shot: top-left box guest {7,7}..{304,102} is 93%
palette-0 black; the race-flag ink bbox is EXACTLY guest x 10..24 y 10..34
(15x25 = the t426 flag+outline composite) and its colours are pal 19/18/17/16
(0,170,82)/(0,141,68)/(0,113,57)/(0,85,41) at deltas <=3.
GEOMETRY RESOLVED: the 0x53dd8 call passes x=y=3 RECT-RELATIVE (ebx=3 set at
0x4eb2f serves BOTH the 0x55240 clip call and the flag call via [esp]; the
earlier "ebx=10 (x)" reading in W5 was WRONG — ebx is 3), rect {7,7} -> dest
(10,10), matching the measured 10..24 x 10..34 for the 15x25 flag+outline.
RAMP LAW CORRECTED vs t427 F4: slots 19..15 := B,B-1,B-2,B-3,B-4 with
B = (4*BYTE[0x12e18+496*race] + 0x13) & 0xff (disasm 0x53e81..0x53e93: and
0xff, SHL 2, +0x13; loop dl decrements, ecx = 0x13-i). The witness race
renders pal 15..19 UNCHANGED -> B == 19 -> its ramp byte == 0 -> the ramp is
the IDENTITY for this race, so a native-colour blit is pixel-exact here;
non-zero-ramp-byte races render tinted (same named seam T427-D the plaque/
crest/statuslist blits already carry). PORT: blit raceflag record at (10,10)
native colours, seam noted.
BLACK FILLS MEASURED (native t253 shot): topleft {7,7,304,102} 93% black;
rightcol {330,114,476,472} and hullcells {7,345,329,472} black in the
original vs navy (17,20,30) backdrop in the rewrite half of t688.

## W7 — THE FLAG COMPOSITE IS THE t426 PLAQUE FAMILY (outline+interior+glyph
in ONE record). Palette-index map of the native t253 flag region: a full
outline frame on all four sides, INTERIOR pal 0xf2 (12,32,48) navy, GLYPH pal
0x10..0x13 = the green ramp. (W7's first pass read the outline columns at
x 12..26 through a +-2 px crop offset; W8's exact-palette census corrects the
box to x 10..24.) No separate frame draw exists in the 0x4eb39 leg.
## W8 — FLAG RECORD DECODE SETTLES THE ANCHOR (the +2/+0 note in W7 was
WRONG; corrected here). Exact-palette census of the native t253 shot: the
pal-0x13 OUTLINE columns are x=10 and x=24 (each 25 px tall) and rows y=10
and y=34 (15 px wide) -> the drawn block is EXACTLY x10..24 y10..34 = 15x25.
raceflag.shp rec0 decoded with the port's OWN shp.h law (k0: stream rec+8,
bbox quad at the last directory slot) = 15x25, bbox L=0 T=0, full idx13
outline on all four sides, 0xf2 navy interior, glyph in pal 10..13 — an
EXACT pixel match to the witness glyph colours (10/11/12/13 + f2 interior +
13 outline). So: record = raceflag[player race], anchor = rect origin +
(3,3) = (10,10), bbox L=T=0 adds nothing, NO separate frame draw (the record
carries its own full frame; t426's cosmos-map plaque needed its own frame
because that screen composites it differently — not this leg). The vendor
args at 0x4eb39: eax=rect{7,7,...}, ecx=BYTE[0x7458e] (player race),
edx=ebx=3 (ebx set at 0x4eb2f), esi=0x6978; 0x53dd8 maps edx->y and the
stack arg -> x (sar 0x10); both resolve to 3 at this call site and the
witness anchor (10,10) confirms rect+(3,3). Ramp slots 15..19 rewritten by
0x53e58 but rec0's glyph uses 10..13 + f2 + 13 — UNTOUCHED by the ramp, so
the witness is ramp-identity INDEPENDENT of the race byte (stronger than
W6's claim): a native-colour blit is exact for whatever record the race
selects unless that record's glyph uses 15..19 (named seam T427-D stands).

## W9 — VENDOR PAINT ORDER (for the port insertion points): F1 right-col
fill {330,114,476,472} and F2 hull-cell fill {7,345,329,472} run FIRST
(prologue 0x4e745/0x4e787, unconditional), then the grid loop (diamonds over
F2), then the B2 navy box (over the F1 overlap at x 330..476 y 7..105 — none:
F1 starts y=114), then the drydock leg, then F5 = top-left box black fill
{7,7,304,102} (0x4eb1f) + flag (0x4eb4b) + name text (0x4ebe5..0x4ec84) +
the FIVE STAT BARS leg (0x4ec97..0x4ed78, INSIDE the same [win+0xbd] leg —
the port paints stat bars after the readout; the fill must precede both).
Port insertion points: F1+F2 immediately after the shipdesTmpLib frame blit
(ui.cpp ~7406); F5 fill+flag immediately BEFORE the readout-text block
(ui.cpp ~7571 `if (const auto sv = designSlotsView()...`).
