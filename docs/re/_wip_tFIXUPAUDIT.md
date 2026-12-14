# _wip_tFIXUPAUDIT — auditing every "reads zero in every save" claim for wrong addressing

Task: tFIXUPAUDIT (STATE.md NEXT ACTION 2026-12-13). Apply the tSTYLEBLOCK
FIXUP LAW to prior zero-claims that addressed a DAT site at its raw static
immediate. Scope: docs/re/*.md + docs/OPEN-QUESTIONS.md.

## F0 — CALIBRATION: the tree has THREE addressing conventions and only ONE is right

`scripts/tFIXUPAUDIT_calib.py` on `work/r1/playcap/save-bank-20261213/{41,58}.sav`
(B=0x1bf4d8, unanimous 6/6 anchor vote, identical in both saves). Positive
controls whose true values are independently known (turn ~1086 per the live
watcher log; shipped scenario race count 4; star count 50):

    read of static X            41.sav        58.sav     verdict
    B + 0x82bb0 + X  (A)        turn 1086     1086       CORRECT
                                race 4        4          CORRECT
                                stars 50      50         CORRECT
    B + X            (N1)       13042354      13042354   garbage (DOS low area)
    (B-136) + 0x82bb0 + X (N2)  0             0          zero — WRONG, and it
                                                          reads as a PLAUSIBLE
                                                          zero (the dangerous
                                                          failure mode)

So, with member = the offset into the save's `Memory` member:

    member(static obj1 offset X) = B + 0x82bb0 + X              [A — correct]
    guest-linear(X)              = member(X) - 0x88             [the t308 law]

The 0x88 skew is already a known law (`scripts/r319_gate_read.py` docstring,
cited to t308: "The patched code imm 0x2bc35c is the GUEST-LINEAR core addr;
the sav member is 0x88 lower — the t308 law. Do NOT index the sav by guest
linear"). F0 re-derives it independently from positive controls instead of
from a patched-immediate comparison.

## F1 — THE FIXUP LAW IS RIGHT; ITS DEREFERENCE STEP IN tSTYLEBLOCK F6 IS WRONG

Fixup half CONFIRMED again here: the code immediate at file 0x4eb47 is
static 0x6978, runtime 0x248978 = 0x242000 + 0x6978 in BOTH saves (obj1 guest
base 0x242000). That part of tSTYLEBLOCK F5 stands untouched.

What F5/F6 then did wrong: it took the runtime dword 0x248978 and used it as a
MEMBER offset (`mem[0x248978]`). Correct member = guest + 0x88 = 0x248a00.
Measured in both saves:

    member B+0x82bb0+0x6978 = 0x248a00  -> 00 00 00 00 ... (32 bytes ZERO)
    member 0x248978 (the 0x88-low read F6 used) -> "InVoid", "InShipyard"...

So the "orbiter state-name pool" F6 identified at the readout's block address
is NOT there: the pool lives at static obj1+0x68f0 (member 0x248978; the file
holds the same strings at 0x8943c=obj1+0x688c and 0x894a8=obj1+0x68f8, i.e.
that region is FILE-BACKED, not BSS). The block the code actually copies from,
static obj1+0x6978, reads ZERO at the correct address in these saves — so the
ORIGINAL tSHIPYARD-6 F6(b) observation ("block @0x6978 reads all-zero") was
addressed wrongly (N1) but its observation was accidentally right, while
tSTYLEBLOCK F6's "it's the name pool" correction is REFUTED by the corrected
address. Net for the shipped code: NONE. The readout anchor that shipped
(box {7,7,304,102} + flags-2 centring + y0+3, big face, pal 0x13) rests on the
static disassembly of the draw site plus the pixel witness (tSTYLEBLOCK
F7/F7b), not on the block contents, so it is unaffected. Residue F7(c)
("is the 0x6978 pre-fill ever visible in the readout text") is back to OPEN on
its original terms, now with the correct address named.

## F2 — AUDIT OF THE ZERO-CLAIM CANDIDATES (docs/re/*.md + OPEN-QUESTIONS.md)

Pattern swept: `all-zero|reads zero|zero in every|zero-claim` over
docs/re/*.md + docs/OPEN-QUESTIONS.md (71 hits), then classified each by the
addressing the citing script actually used. Classes:
  A  = B + 0x82bb0 + X (correct; claim unaffected)
  N1 = B + X (raw static immediate as member offset — reads DOS low memory)
  N2 = mem[<fixed-up guest value>] (reads 0x88 BELOW the target)
  R  = record-relative / content-anchored (found by magic+name scan, or by a
       self-verifying signature) — addressing-independent, unaffected
  F  = file-image claim (extracted file offsets, no RAM) — unaffected

| claim | citing script | class | verdict |
|---|---|---|---|
| t316 "registry TABLE (obj 0x2bc35c area) reads zero in 685/685 saves" (the OQ-019 honest negative) | r316_registry_dump.py `REG = B + 0x7a35c`; r316_registry_probe.py `obj = patched imm; mem[obj+...]` | N1 and N2 | VOID — re-measured in F3 |
| t205/diplomacy §17.3 `[0x48304..+0x3f]` all-zero 20/20 | r205_table_identity.py `P = B + OFF` with `OFF = 0x82BB0` | A | UNAFFECTED (verified: the script's own docstring states the law and its code adds the base) |
| tSYSSCR9i `[ds:0x48c33]` block family (refutes t9H/tPF3 "zero in every save") | tSELGREY_block21.py | R | UNAFFECTED — self-verifies by the 639/479/640/480+'DATA' signature at ds:0x48518, so a 0x88 skew could not have produced the hit |
| t437 SOUNDCHANNEL +0x59 == 0 on 2400/2400 | t437_soundchannel_store_census.py | R | UNAFFECTED — records located by magic 0x12345678 + NAME at +0x20, offset read record-relative |
| audio §3.4 DS:0xa200c all-zeros 10/10; research mask all-zero 872/872; ships/research/shp/audio zero-claims | (various) | F or A | not in scope: file-image or already base-correct; see F4 |

Method note: grepping the SCRIPTS (not the prose) for `0x82bb0` / the 0x88
correction is what makes this audit decidable — prose says "guest addr" or
"DS:" loosely and both conventions are written the same way.

## F3 — THE t316 REGISTRY NEGATIVE IS REFUTED: the window registry IS readable
## from every banked save, populated, with FLEETWND at slot 95

`scripts/tFIXUPAUDIT_registry.py` over **789 saves** (all
`work/r1/t299-leg-*/save/*.sav` + `work/r1/playcap/save/*.sav`, the same corpus
family t316's 685-save claim rested on; 789 = the corpus as it stands today):

    convention A  member = B + 0x82bb0 + 0x7a35c   (the r1_slot.OFF law)
      count word == 0 in  0/789   valid entries total 97047  (= 123 x 789)
      slot 95 names a magic rec in 789/789 saves: FLEETWND
    convention N1 member = B + 0x7a35c  (r316_registry_dump.py's habit)
      count == 0 in 0/789, valid 1578 (= 2 x 789) — 2 "valid" entries are the
      garbage that happens to be nonzero; slot95 names nothing in 789/789
    convention N2 member = the patched guest immediate 0x2bc35c read straight
      out of the Memory member (r316_registry_probe.py's habit)
      count == 0 in 789/789, valid 0   <-- THIS is where "reads zero in 685/685
      saves" came from: the probe indexed the save with a GUEST-LINEAR value,
      landing 0x88 below the registry, inside zeroed BSS.

Cross-check that convention A is the right one and not just the one that gives
an answer I like: every one of the 97047 entry pointers V is a guest-linear
value whose magic rec sits at member V+0x88 — 97047 hits at V+0x88, ZERO hits
at V (the discriminator printed as "entry-pointer magic hits at member V: 0, at
member V+0x88: 97047"). A wrong base could not produce 123 self-consistent
window names per save across 789 saves.

REGISTRY CONTENT (identical in 41.sav and 58.sav; slot: name, 123 entries, slot
0 empty): 1 INTRO 2 PLAYTUTORIAL 3 FRESHGAME 4 RESUME 5 LOAD 6 SAVE 7 EXITTODOS
8 RACES 9 COSMOSWnd 10 ROTRIGHT 11 ROTLEFT 12 ROTUP 13 ROTDOWN 14 ZOOMOUT
15 ZOOMIN 16 CENTERHOLO 17 TOGLANES 18 TOGEMPIRE 19 TOGSHIPS 20 TOGCOLONIES
21 RACECONTROLS 22 RESEARCH 23 FLEET 24 STATUS 25 SPECIALAB 26 TURNCOUNT
27 NEXTTURN 28 NEXTTURNCONT 29 NEWGAMEWND 30 GALAXY_MORE 31 PLAYERS_MORE
32 DIFFICULTYMORE 33 Player^Color 34 RACELIST 35 LOADSCREEN 36 LOADLIST
37-43 RACE_1..RACE_7 44 Intelligence 45 SHIPDESSCREEN 46 GIZLIST 47 WEAPONS
48 HULL 49 DEFENSES 50 ENGINES 51 SENSORS 52 ENERGY 53 SPECIAL 54 STATUSWND
55 STATPLANLST 56 NEGSCREEN 57 ALIENDIP 58 PLAYERDIP 59 INTELSCREEN 60 INTELLIST
61 BatControlWnd 62 BatListWnd 63 BatModeWnd 64 TOGGRID 65 BATROTLEFT
66 BATROTRIGHT 67 BATZOOMIN 68 BATZOOMOUT 69 RECENTER 70 TOGELEV 71 ABANDON
72 My^Items 73 Other^Items 74 Repeat 75 Pass 76 Auto 77 W 78 S 79 Z 80 I
81 PLANETALLOC 82 PLANLIST 83 PLSQUARE 84 PLRES 85 PLIND 86 PLPRO 87 PLPOP
88 PLBUILD 89-94 PLSQBUT0..5 95 FLEETWND 96 STATSHIPLST 97 RESWIN 98 RESROTLEFT
99 RESROTRIGHT 100 RESMOVEUP 101 RESMOVEDOWN 102 INTROFLIC 103 STARTGAME
104 ENDGAME 105 WMGRDEBUG 106 W 107 M 108 C 109 P 110 N 111 EXIT 112 DBGWNDLIST
113 HELPWINDOW 114-118 HELPBUTTON0..4 119 ABILITYWIN 120 ABILBUTTON0
121 ABILBUTTON1 122 EVENTWIN 123 EVENTBUTTON0

CONSEQUENCES, each a correction to a banked claim:
1. `_wip_t316.md` S4 "u32 [obj+0x4226] == 0 in 685/685 AND u32 [obj+0x3000] ==
   0 in 685/685" — BOTH FALSE at the correct address. Measured at A:
   [obj+0x3000] == 124 in 789/789, and mode4226 = {0x12 x130, 0x10012 x309,
   0x110012 x338, 0x100012 x12}. fn 0x56ca4 bails only when
   `[[obj+0x4226]>>16] < 0`; the measured high words are 0, 1, 0x10, 0x11 — all
   >= 0 — so THE EMIT PATH IS NOT GATED OFF in any captured game state. t316's
   "the accessor returns 0 and every index lands on a zero entry -> win=0 ->
   call [0+0xa7+8]" conclusion is void.
2. `_wip_t316.md` S5 / OPEN-QUESTIONS OQ-019 line "HONEST NEGATIVE: registry
   table zero in 685/685 saves (save-time blindness re-confirmed for a third
   mechanism class)" — REFUTED. The registry is not save-blind; the probe was
   blind. This removes the premise that the registry can only be witnessed with
   a live debugger leg.
3. t316 S4's slot-95 claim is CORROBORATED by an independent route: reading the
   registry directly gives slot 95 = FLEETWND and slot 96 = STATSHIPLST, which
   is exactly what "STATSHIPLST rec[+0x63] == 95 targets FLEETWND" predicted.
   That claim was made by magic-back-walk (addressing-independent) and survives.
4. WIDTH CORRECTION (independent of the base bug, cited to disasm): the
   registry count field is a WORD — `0x56d3b cmp si, WORD PTR [edi+0x3000]`
   inside fn 0x56d1c (work/t91_code_disasm.txt:79898), with siblings
   `0x5716c inc WORD PTR [ecx+0x3000]` and `0x57523 dec WORD PTR [esi+0x3000]`.
   t316 S1 cites it as "count at [obj+0x3000]" read as u32; the u32 at the
   correct base is 0x0002007C (131196) — nonsense as a loop bound, 124 as a
   u16. Loop bound is min(count, 0x400) per 0x56d34.
5. BatModeWnd (63), BatControlWnd (61), BatListWnd (62), EVENTWIN (122),
   ABILITYWIN (119) all HOLD LIVE REGISTRY SLOTS in captured play. This does
   not re-open the REFUTED-ROUTES t322/t323 negatives (those are about the
   click road and the activation switch, measured separately and addressing-
   independently), but it does mean "the window is not registered" is NOT
   available as an explanation for them.

## F4 — SECOND ERROR CLASS FOUND (worse, and it refutes a BINDING refuted-route):
## r339 read the RAW .sav FILE, not the Memory member — "window records are NOT
## in the save image at all" is FALSE

REFUTED-ROUTES.md t339 AMENDMENT clause (3) (line ~1213, binding): "the
t299-leg-20261105-112859 saves 41..49 contain ZERO window-record name strings
and ZERO magic 0x12345678 — window records are NOT in the save image AT ALL.
Any future question about window fields ([w+0x63], slot-ids, class ptrs) is
LIVE-LEGS-ONLY ... do not re-run save scans for records."

MECHANISM (measured this iteration): scripts/r339_rec_census.py line 31 does
`data = open(path, "rb").read()` — the .sav is a ZIP (members Memory, CPU, Vga,
...; DEFLATE-compressed, compress_type=8). Searching the raw zip bytes for
0x12345678 or any window name finds NOTHING because every byte of the Memory
member is compressed. The correct read (zipfile.read("Memory"), the method
every other census script uses) shows, in ALL 20 saves of the cited dir:

    magic 0x12345678 occurrences in Memory member: 126 (raw-file count: 0)
    family-name hits (My^Items/Other^Items/Pass/Auto/Repeat/BatControlWnd/
      BatModeWnd/BatListWnd): 16 per save (raw-file count: 0)

So clause (3) is REFUTED BY MECHANISM, not by a re-measurement of the same
quantity: the probe never looked at memory at all. Window records ARE in the
save image; [w+0x63], slot-ids and class ptrs ARE save-readable (at member =
guest + 0x88, per F0). The "LIVE-LEGS-ONLY" extension for window-FIELD
questions is void; the live-store witness questions (who WRITES DAT_43508/43504
on a click) remain live-leg questions for other reasons (t297-A: those globals
move without input, so they need before/after deltas around a click, not
because saves are blind).

## F5 — THE t315 GATE-BYTE CLAIM SURVIVES; THE CHAIN THAT DERIVES ITS ADDRESS
## DOES NOT (named residue, honest negative both ways)

Claim audited (_wip_t315.md:155-164, REFUTED-ROUTES t315 clause): "gate byte
[rec+0x58] = 0x600058 == 0 and datum 0x600059..c == 0 in 212/212 saves; record
block 0x600000..0x600078 all-zero."
scripts/tFIXUPAUDIT_gate.py on 120 frozen t299-leg saves: mem[0x600058] == 0
in 120/120 AND mem[0x600058+0x88] == 0 in 120/120 (datum zero under BOTH
spellings). The zero-claim is not a wrong-address artifact — the negative
STANDS.

The DERIVATION chain, however, does not reproduce. t315 walked
FLEETWND-rec+0xab -> 0xfe7ac0 ("the FLEETWND instance block"). Measured on the
769-save frozen corpus with the registry walk of F3 (scripts/
tFIXUPAUDIT_livegate.py + a follow-up histogram): FLEETWND rec+0xab is
0xfe7ac0 in 398 saves and 0x0 in 371. And 0xfe7ac0 IS the guest address of
slot 96's record — STATSHIPLST (registry slot 96 pointer V=0xfe7ac0, magic rec
at member V+0x88=0xfe7b48, name STATSHIPLST). So the value t315 called
"FLEETWND's instance block" is the NEXT registry record in this corpus, and
the t315 chain's downstream reads ([0xfe7ac0+0xc7]=0x600000, the "gate record")
are reads of STATSHIPLST's record body, not of a FLEETWND instance. [SELF-
CORRECTION: an earlier probe this iteration reported gate=3 at that chain —
that was this script mis-reading STATSHIPLST's own +0x58 record field as a
gate; discarded.] Whether +0xab is an instance pointer that happens to
coincide with the next slot record, or a list link whose meaning t315
mislabelled, is NOT decidable from saves alone (instance blocks carry the
lowercase name at +0x20, not the magic; no instance-block discriminator was
found). NAMED RESIDUE: the gate byte at 0x600058 reads 0 in every save under
every addressing, but the OBJECT it belongs to is no longer identified; the
t316 live-leg design that targeted it (watchpoint 0x600058) should re-derive
the gate's owner from the fn 0x51cc4 disasm before any capture spends a leg on
it.

## F6 — VERDICT TABLE FOR THE ASSIGNED AUDIT (all candidates from the sweep)

| # | claim | verdict |
|---|---|---|
| 1 | t316 "registry reads zero in 685/685 saves" | REFUTED (F3): populated 789/789, slot95=FLEETWND 789/789; both citing scripts mis-addressed (N1/N2) |
| 2 | t316-amendment(3) "mode4226 true value is 0" | REFUTED (F3): at the correct base mode4226 in {0x12,0x10012,0x110012,0x100012}, never 0, high word 0..0x11 — the fn 0x56ca4 bail test (>>16 < 0) does NOT fire in any captured state; t315's 0x23c7969f was the N1 mis-address, t316's 0 was the N2 mis-address |
| 3 | t339-amendment(3) "window records not in the save image at all" | REFUTED (F4): raw-zip read artifact; 126 magic recs + 16 family names per save in the exact cited dir |
| 4 | t315 gate byte 0x600058 == 0 in 212/212 | STANDS (F5): zero under both spellings, 120/120 frozen saves; the ADDRESS-DERIVATION chain flagged (F5 residue) |
| 5 | tSTYLEBLOCK F6 "0x6978 block IS the orbiter state-name pool" | REFUTED (F1): pool is at obj1+~0x68f0 (member 0x248978), the +0x6978 block reads ZERO at the correct address; shipped readout anchor unaffected |
| 6 | t205/diplomacy [0x48304..+0x3f] all-zero 20/20 | UNAFFECTED: r205_table_identity.py uses P = B+0x82bb0 (verified in source) |
| 7 | tSYSSCR9i [ds:0x48c33] block family | UNAFFECTED: signature-self-verifying read (639/479/640/480+'DATA' at ds:0x48518), content-anchored |
| 8 | t437 SOUNDCHANNEL +0x59==0 2400/2400 | UNAFFECTED: record-relative offsets from magic+NAME anchored records |
| 9 | audio.md DS:0xa200c all-zeros 10/10 | UNAFFECTED: cited read method "member B+0x82BB0+0xa200c" (correct class A) |
| 10 | t402 WORD[+0x14]/[+0x16]/[+0x18] zero | UNAFFECTED: r402_listobj_census.py docstring states "pointer values are guest-PHYSICAL (member = value+0x88)" — correct class |
| 11 | research mask all-zero 872/872 boot saves | UNAFFECTED: tPF8_startmask_census.py uses DB_OFF=0x82BB0 |
| 12 | tRES2-1 progress word 0x764a0 | UNAFFECTED: tRES21_eventflag.py uses DB_OFF=0x82BB0 |
| 13 | t316 "STATSHIPLST rec[+0x63]==95 in 685/685" | CORROBORATED independently (F3): registry slot 95 = FLEETWND, slot 96 = STATSHIPLST, 789/789 |
| 14 | t315 gate chain address 0x600000 | FLAGGED not settled (F5); zero-value claims stand |

THE STANDING LAW this audit adds (candidate for docs/re/r1-savestate.md):
  (L1) member(static obj1 offset X) = B + 0x82bb0 + X   [r1_slot.OFF — correct]
  (L2) a POINTER VALUE read out of memory is guest-linear: member = value + 0x88
       (t308 law; independently re-derived this iteration from 97047 magic-rec
       hits at V+0x88 vs 0 at V, and from the turn/race/star positive controls)
  (L3) .sav is a ZIP: read zipfile.read("Memory"); raw-file byte searches see
       compressed noise (F4). Grep the tree: scripts must not open(".sav") raw.
A zero read is only meaningful under L1/L2/L3; the t316/t339 negatives were
artifacts of violating L2 (registry) and L3 (records).
