# tSYSSCR-9M WIP — S3c: PLANET-ROW NAME INK RAMP 0x13+4*T18[race] — PORTABILITY CENSUS

Task (STATE.md NEXT ACTION 9M): decide PORT vs CLOSE-INELIGIBLE for the
planet-row name ink ramp. Law (t9L F2/F3, re-verified in bytes this session):
0x14c9c..0x14cbf — al = byte[247*owner*2 + 0x12e18], ink = al*4 + 0x13;
owner byte [esi+0x57]==0xff -> ink stays the 0xf3 DEFAULT (0x14c6b mov edi,0xf3;
gate 0x14c81 je 0x14cc3 skips the ramp write). Ship arm ink = 0xf constant
(t9L). T18 = byte +2 of the stride-0x1ee race/diplo row at 0x12e16 (t425b F6).

## F1 [MEASURED — scripts/tSYSSCR9m_t18.py, 642 saves / 34 banked runs]
Per-race T18 (race-record byte +2) over EVERY decoded save in the corpus:

    race 0: {0: 622, 5: 20}      race 4: {1:260, 2:61, 3:99, 4:162, 5:40, 6:20}
    race 1: {1: 622, 3: 20}      race 5: {0: 642}   (absent row, byte+0=0xff)
    race 2: {6: 642}             race 6: {0: 642}   (absent, byte+0=0xff)
    race 3: {2: 642}
    (races 5 AND 6 are absent rows in all 642 saves: byte+0 = 0xff.)

    per-run vectors (race0..6): (0,1,6,2,1,0,0) x13 runs; (0,1,6,2,4,..) x8;
    (0,1,6,2,3,..) x5; (0,1,6,2,2,..) x4; (0,1,6,2,5,..) x2; (0,1,6,2,6,..) x1;
    (5,3,6,2,4,0,0) x1  <- bank-t273-tutorial645 (THE TUTORIAL scenario).
    INTERNAL disagreement across 20 saves inside any one run: NONE (0 runs).
    byte+0 == row index (or 0xff absent) 642/642 saves: read path VALIDATED.

## F2 [MEASURED] — T18 IS A PER-GAME SCENARIO DATUM, NOT A SPECIES ATTRIBUTE
Race-record byte+1 = specnum, byte+2 = T18 colour (read together, same census):
    slot0 spec19 -> colour 0   (622 saves)   | spec20 -> colour 5 (tutorial)
    slot1 spec2  -> colour 1   (622)         | spec4  -> colour 3 (tutorial)
    slot2 spec11 -> colour 6   (642)         | spec18 -> colour 6 (tutorial)
    slot3 spec0  -> colour 2   (642)
    slot4 spec9  -> colours 1,2,3,4,5,6 ACROSS RUNS (same species, 6 values)
SPEC 9 IS THE PROOF: one species (specnum 9 every run), six different T18
values across the corpus, each constant within its run. T18 is therefore
ASSIGNED AT SCENARIO/NEW-GAME TIME (randomised or scenario-tabled), NOT read
from any species file — no .dip/static-file law can reproduce it.
STATIC CORROBORATION: the restored image has ZERO writers of byte[0x12e18]
(grep of work/r331_disasm.txt: 36 refs, ALL reads; the only write in the whole
0x12e1x window is BYTE ds:0x12e17 at 0x52ccc = the current-race mirror, not
the colour byte) — the value enters with the scenario load, above the static
image (the 0x12e16 window is zero-filled in the image itself).

## F2b [MEASURED — same-map variance proof] Seven banks
(bank-t261-final-1096/-1150/-1236/-1255, bank-t261-t1116/-t1176/-t1255) share
the IDENTICAL star-name grid (md5 e2b1e53f of the 960 B at guest
0x255bc5+H, t9F grid law) yet carry T18[race4] = 5,3,4,1,3,4,1 respectively —
SAME scenario map, DIFFERENT colour, each constant across its own 20 saves.
T18 is therefore RANDOMISED AT NEW-GAME TIME (team-colour assignment), not
scenario-tabled and not species-derived. The tutorial bank
(bank-t273-tutorial645, 20 saves) breaks the slot<->species binding the other
way: slot0 spec20 colour 5, slot1 spec4 colour 3, slot2 spec18 colour 6 (the
default scenario is spec19/2/11 with colours 0/1/6) — the tutorial's PLAYER
colour is 5 = pal 0x27 (36,117,207) BLUE, the one witnessed non-zero player
value. WRITER CENSUS (work/r331_disasm.txt): 36 refs to 0x12e18, ALL reads;
the ONLY write anywhere in the 0x12e1x window is BYTE ds:0x12e17 at 0x52ccc
(the current-race mirror dl, NOT the colour byte) — the colour enters by a
bulk scenario load, above the static image (the window is zero-filled in
work/ascend_restored.bin itself). The randomiser law is a NAMED UNCLOSED
SUB-QUESTION; it does not affect the verdict (the census already proves
run-variance directly).

## F3 [CONSEQUENCE — THE S3c VERDICT, FINAL]
THE RAMP LAW IS FULLY MEASURED (ink = 0x13 + 4*T18[owner], palette values
game.pal 6-bit scaled: T18 0=(0,170,81) 1=(158,81,174) 2=(255,235,97)
3=(239,154,174) 4=(121,105,69) 5=(36,117,207) 6=(235,121,4) 7=(158,121,211)
8=(48,77,81) 9=(77,113,117) 10=(105,154,154) 11=(134,195,195) 12=(138,85,73)).
THE INPUT IS NOT PORTABLE: the port has no per-game team-colour datum and no
file-derived source exists (F2). BUT the law is still PORTABLE AS A LAW with
a cited per-race datum + witnessed default, exactly the t9K hullClass pattern
(paint-side datum, witnessed default, never invent a value):
  - the port's planet rows are OWN-race rows only (systemRowList LOOP B keeps
    byte[planet+0x57]==race), so the ink the player ever sees is
    0x13 + 4*T18[PLAYER].
  - T18[PLAYER] = 0 in 622/642 saves (96.9%) = the DEFAULT-SCENARIO value =
    pal19 (0,170,81) = the port's current constant kSysNameGreen EXACT.
  - the tutorial scenario (bank-t273-tutorial645) has player colour 5 =
    pal 0x27 = (36,117,207) BLUE — the ONE witnessed non-zero player value.
So: PORT the ramp as a law function + a race-colour datum whose default is the
census value 0 (green), NOT an invented per-race table. The per-race VECTOR
(0,1,6,2,?,0,0) is a SCENARIO fact, not a law — shipping it as a constant
table would be exactly the invented per-race table the assignment forbids.

## F4 [VERDICT — S3c CLOSES INELIGIBLE (the assignment's named honest-negative
## branch), NO PORT CHANGE] The assignment's condition FIRED: T18 is
## RUN-VARIABLE across saves at the same race (F1 race 4: six values; F2b:
## SAME star-map md5, different colour). The ramp's INPUT is a per-game
## team-colour assignment with NO file-derived source and NO writer in the
## static image — the port cannot reproduce a randomised per-game datum, and
## baking the census VECTOR (0,1,6,2,?,0,0) would be exactly the invented
## per-race table the assignment forbids (it isn't even stable at slot 4).
## THE PORT'S CONSTANT GREEN IS THE CENSUS-CORRECT VALUE for the scenario the
## port models: the player slot (race 0, byte[0x7458e]=0 in every banked run
## incl. the tutorial) carries T18=0 in 622/642 saves — every default-scenario
## save; the only non-zero player value (5 = pal 0x27 blue) is the TUTORIAL
## scenario (bank-t273-tutorial645), which the port does not model. kSysName-
## Green (0,170,81) = game.pal[0*4+0x13] EXACT = witnessed t9L planet rows.
## S3c DISPOSITION: 'constant green = race-0 census value; ramp not portable
## (per-game randomised input)' — CLOSED-INELIGIBLE, census = evidence, no
## invented table, no port-side behaviour change, nothing to pin.
## NAMED UNCLOSED SUB-QUESTION (does not block S3c): the randomiser itself
## (who writes byte+2 at new-game time — no direct writer in the restored
## image, enters via a bulk scenario copy above the static image).
## BONUS FACT (F4b): the owner==0xff DEFAULT ink 0xf3 = pal243 = (255,255,255)
## WHITE (game.pal measured) — unknown-owner planet rows would name WHITE,
## same ink as ship rows; consistent with the t9L ship-ink 0xf finding.

## F5 [artifacts] scripts/tSYSSCR9m_t18.py (NEW, census tool: pointer-law
## reader over work/r1/bank-*/save, per-race T18 distribution + per-run
## vectors + validation byte+0==idx; 642 saves / 34 runs / 0 undecodable).
## Law text ships at docs/re/ships.md S73; REFUTED-ROUTES entry kills the
## 'port the census vector' route.
