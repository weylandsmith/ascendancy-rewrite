# _wip_tSYSSCR9i — R1: THE TEAM-BLOCK COLOUR TRANSLATION (t9H residue R1)

## F1 [measured, offline, BEFORE any live run — scripts/tSELGREY_block21.py
## reused on work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/save, 20 saves]
THE t9H PREMISE IS WRONG. t9H/F53-F55 state "[0x48c33] zero in every save,
tPF3 F6" = RUNTIME HEAP, NOT RECOVERABLE OFFLINE, so the port must draw RAW
art and the witness fit caps at consensus 0.25. DIRECT MEASUREMENT REFUTES
IT: the tSEL-GREY block reader (scripts/tSELGREY_block21.py, pointer law
ds-relative D at guest LINEAR 0x242000+D, H from the BDA signature, self-
verified per save by the 639/479/640/480+'DATA' sig at ds:0x48518) reads
[ds:0x48c33] = 0xfcdc7c in 20/20 saves of the t9G-B run dir, and blocks
idx {0,1,7,8,9,10,13,20,21,22} each hash to ONE variant across 20/20 saves
(200 tables read, zero variance). Block idx = offset/0x100, so the rec33
TEAM BLOCK = [0x48c33]+0x600 = BLOCK INDEX 6 — the same family, same read
path. (tPF3 F6 was about the polygon-fill no-op, NOT this pointer; the
"zero in every save" claim was carried forward from t9H without re-measure.)
CONSEQUENCE: no live debugger leg is needed to OBTAIN the table; the live
run is only needed if the save-time bytes differ from the fire-time bytes.
Test = fit block 6 against the t9G witness pixels offline; a >=0.95 fit is
cited measurement (pointer-law guest-physical read) and closes R1 without a
capture.

## F2 [measured, offline, scripts/tSYSSCR9i_blockfit.py + tSYSSCR9i_discriminate.py
## on dbg-tSYSSCR9gA-a1 79_crell_after.png + save 52.sav] — BLOCK 6 IS THE
## SHIP-ROW TEAM TABLE. BLOCK CONTENTS + THE SELECTOR LAW ARE NOW CITED.
DIRECTION VERIFIED IN BYTES FIRST: 0x14ecc `mov eax,[0x48c33]; add eax,0x600;
push; call 0x5cf77`; 0x5cf77 = `esi:=arg; edi:=0x8308; ecx:=0x40; rep movsd`
(install into the STATIC active-map buffer ds:0x8308, no save/restore);
0x5cf96 blit inner loop 0x5d1be..0x5d1c1 `al:=[src]; al:=[eax+0x8308]; store`
=> SCREEN := TABLE[SOURCE] (direction verified, not assumed).
FIT (smship19 rec3 at the t9H law dest (471,320), 6744 classifiable opaque px,
observed screen RGB -> game.pal index, tested screen == TABLE[src]):
  IDENTITY (the port's CURRENT raw draw)  288/6744 = 0.0427
  +0x1600 block ([rec+0x88]<=0 branch)    293/6744 = 0.0434
  +0x300  block (T17==0 branch)           408/6744 = 0.0605
  +0x800  block (else branch)               0/6744 = 0.0000
  +0x1500 block (table 21, tile-select ctl) 18/6744 = 0.0027
  +0x600  block (rec33's selector branch) 5111/6744 = 0.7579   <-- WINS 12x
Per-src-index: the modal observed dst equals BLOCK6[src] for 62 of 63 src
classes (the one miss: src 140 n=2 -> 2 vs 143). MODEL-DRIVEN ALIGNMENT SCAN
(score = block6[src]==observed, dx 461..481 dy 312..329) peaks AT THE LAW DEST
(471,320) 0.7579 with the next candidate 0.3519 at (472,320) — an INDEPENDENT
geometry confirmation of sysShipRowDest that does not rely on the consensus
scan of t9H. CONCLUSION: [ds:0x48c33]+0x600 (block index 6) IS the team-colour
translation for the rec33 own-ship row; the t9H "team block not recoverable
offline, port draws RAW" seam is CLOSED by measurement, and the port's raw
draw is a 0.043-fidelity stand-in for a 0.758-fidelity law.
RESIDUAL 1633 px (24.2%) IS STRUCTURED, NOT RANDOM (scripts/
tSYSSCR9i_residual2.py per-row ASCII map): (a) y315..324 name-text band,
(b) y336..345 a full-width 10-row band = the F20(4) SECOND NAME TEXT
(0x2fb38 desc 0x7d382 y=[esp+0x60]+0x34) drawn AFTER the blit at 0x14f2d,
(c) x599..615 = the F20(5) shipicon pip column, (d) periodic glyph-shaped
miss clusters at rows 346..348 / 360..366 = text overdraw. Residual observed
values in the band are ONE RAMP STEP off block6[src] (src74->block 34, observed
33; src35->34 observed 34/33), i.e. an adjacent-ramp repaint, not a wrong
table. Family blocks 2..20 form a shade ladder (distinct outputs 204,164,145,
137,123,103,92,80,83,140,112,82,64,42,28,16,10,4 for idx2..20).

## F3 [measured] — BLOCK 6 IS BOOT-STATIC ACROSS EVERY BANKED SAVE: PORTABLE
CITED DATA. sha1(block6[:12]) == 77caee3d03e7 in 30/30 independent run dirs
(dbg-tSYSSCR9gA-a1, 9gB-a1, 12x r1ad-*, 16x r1deep-*) = 602 .sav slots, base
[ds:0x48c33] == 0xfcdc7c in ALL of them, 1 variant per run and 1 variant
across runs. CAVEAT (honest): every banked run is a default-race (race 0)
start, so this measurement establishes the table for RACE 0 / the default
campaign; a different empire's team block may differ (the family blocks 2..20
form a shade ladder, consistent with per-team ramps). The port therefore
carries the MEASURED race-0 table and names non-race-0 as a residual seam.

## F4 [measured] — RESIDUAL ANATOMY AT THE LAW DEST (6744 classifiable px).
block6 exact 5111 = 0.7579. Residual 1633 px is LOCALISED, not spread:
 (a) post-blit PAINTERS (they draw AFTER the ship blit at 0x14f2d — F20(4)
     name text 0x2fb38 y=[esp+0x60]+0x34, F20(5) shipicon pip column): name
     bands y313..324 + y336..349 + y360..369 and the pip column x>=599. Mask
     exactly those and agreement = 3229/3415 = 0.9455.
 (b) the pip strip is directly identifiable by observed index family: green
     race ramp {16,17,18,19} = pal (0,85,40)/(0,113,56)/(0,142,69)/(0,170,81)
     plus separator 242 -> 239 px (3.5%); white name-text idx 15 -> 113 px.
 (c) THE y336..345 BAND IS A 1-PX-SHIFTED SECOND PAINT, not a wrong table:
     shift-scanning that band under the SAME block-6 model peaks at dx=+1,
     dy=0 with 979/1148 = 0.853 (vs 0.195 at dx=0) — the table is right, the
     screenshot is a COMPOSITE of two paints of the same row 1px apart (the
     grab is a post-scroll composite per F54; the whole-sprite scan still
     peaks at the law dest (471,320) 0.7579 vs 0.3519 at (472,320)).
 (d) the x483..492 / y325..335 cluster (186 px of the masked residual) is the
     race-pip strip region (F20(4) 0x53dd8 mode2 ebx4 = a 4-px-wide shaded
     strip; observed ramp 16..19 + 242 separators visible as vertical bands in
     the pixel dump at y322..339 x476..500).
CONCLUSION: NO pixel evidence contradicts screen := BLOCK6[src]; every
residual cluster has a named post-blit painter or a composite-paint
explanation. R1 (team-block colour) is CLOSED as cited data; the port applies
BLOCK6 for the Block600 selector branch.

## F5 [measured + PORTED] — THE PORT NOW TRANSLATES: ui/teamblock_law.h +
## blitShapeIndexed + selector->offset. Cross-validation BONUS: the generated
## block +0x800 sha256 c987d6c07b36125e48e880649bfea1c868b563248f32760158d4053e0c51374f
## is BYTE-IDENTICAL to the INDEPENDENTLY generated rampfill_law.h idx-8 entry
## (tPF-3e, generated months earlier from a different bank set by
## scripts/tPF3e_gen_tables.py) — two independent generators over different
## corpora produce the same bytes for the same [ds:0x48c33] block. The family
## is one object and the read path is right.
PORT (all builds green, suite 720/0):
 1. scripts/tSYSSCR9i_gen_teamblock.py (NEW generator, same pointer law +
    self-verification as tPF3e_gen_tables.py; refuses to emit on cross-save
    disagreement) -> rewrite/src/ui/teamblock_law.h: 4 blocks (+0x300/0x600/
    +0x800/+0x1600, the four selector arms), sha256 provenance handles,
    generated from 80 verified saves (2 t9G run dirs + r1ad + r1deep +
    bank-play-t377), 1 variant per block, base 0xfcdc7c in every save.
 2. sysview.h: sysShipBlitBlockOffset(SysShipBlit) -> the block offset the
    vendor pushes to 0x5cf77 (0x1600/0x800/0x300/0x600, Raw->0), and the
    witness selector ARGS kSysShipWitnessC88/C8c/C98 = 1/0x28/0x28 (rec33's
    live record fields; the port's ShipInTransit has no per-ship damage/fuel
    state = GAP-ROW-16, so the RECORD fields are the named seam, not the
    table). The stale "block content is runtime heap / port draws RAW" note
    is replaced by the F1..F4 citation.
 3. vendortext.cpp blitShapeIndexed(ren,lib,rec,x,y,blockOffset): the vendor
    install-then-translate composition (game.pal[block[src]]), cache-keyed by
    BLOCK OFFSET not pointer (mode 4) so two tables can never alias; unknown
    offset = identity = the vendor Raw arm (0x5caac path, no install).
    ui.cpp ship row now calls it with the selector's offset; the log line
    prints '(team block 0x600)'.
 4. test_hovercpu_tpf6cpu.cpp blit_texture_cache_law pin updated 4->5 sites
    (the new indexed path is a 5th composition path) + NEW pins that the
    indexed path's key carries blockOffset on both get and store legs.

## F6 [MEASURED, MUTATION-VERIFIED] — PORT WITNESSED + PINNED; R1 CLOSED.
## (1) LIVE-RENDER WITNESS scripts/tSYSSCR9i_witness.sh PASS 14/14 on the
## port render (--dbg-fleet-home, seed 5): the ship row at the law dest
## (471,320)-class renders game.pal[BLOCK6[src]] 5967/5967 = 1.000 opaque px
## (name band masked), NEGATIVE CONTROL raw identity draw 306/5967 = 0.051 —
## the translation is doing the work, not the geometry. (2) t9h witness
## REWIRED (it had asserted the now-refuted RAW draw law): it re-reads block
## +0x600 FROM A BANKED SAVE by the pointer law (BDA-signature H unique,
## surface-descriptor SIG self-check) and asserts translated paint 5967/5967
## = 1.000 at (471,152) — INDEPENDENT of the port's embedded table. PASS.
## (3) PINS rewrite/tests/test_teamblock_tsysscr9i.cpp (5 tests, suite
## 725/0): selector->offset law (0x14dc8/24/66/cc + Raw->0), four tables
## distinct + Raw/unknown->nullptr + block600 non-identity (ident<64),
## block600 measured bytes (head 24, t[74]=34 t[75]=35 t[33]=249 t[34]=32,
## distinct==123 — note t[33]=249 NOT 33: the hull ramp COLLAPSES, the F2
## modal fit values re-verified against the embedded table), sha256
## provenance handle (block600 ed0496ac...539271), witness selector args +
## T17 arm boundaries (0->+0x300, 0xd->Raw). MUTATION-VERIFIED: (a) offset
## law Block600->0x300 broke exactly the 2 offset pins; (b) table byte
## t[75] 0x23->0x24 broke exactly the byte pin; (c) ui.cpp wiring
## blitShapeIndexed->blitShape broke the LIVE WITNESS (VERDICT FAIL). All
## reverted, 725/0 + both witnesses PASS re-confirmed after revert.
## (4) tPF6-CPU cache pin updated: blit_texture_cache_law_tpf6cpu now pins
## FIVE cache consult sites (blitShapeIndexed added, mode 4 key = block
## offset; no SDL_DestroyTexture added — the pin's invariants hold).
## RESIDUES R2 (design->art-recidx), R3 (pip column), R4 (per-ship name)
## UNCHANGED — S3b stays open on those three only.
