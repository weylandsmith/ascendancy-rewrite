# WIP tSYSSCR-17 — COLONISED-ORBIT INDEX CENSUS (offline save corpus)

Question (residual of tSYSSCR-16, income-law.md S-TSYSSCR16): when a colony
ship settles a NON-home star, which planet record (orbit index 0..4) of that
star gets the owner byte (+0x33 == record+0x57)? Home stars are settled by the
cited 0x239af draw; the colonisation writer's orbit choice is the one named
non-port.

Branches to discriminate (STATE.md NEXT ACTION):
  (a) always orbit 0 unless taken -> port record-0 default nearly right
  (b) lowest-vacant (fills gaps from 0 up) -> port needs first-free rule
  (c) uniform random -> needs its own cited draw site before any wire
  (d) colonies fill every orbit -> one-planet-per-star port model is the
      named abstraction; index question moot

## F0 STATIC — THE VENDOR TARGET-PLANET CHOOSER FOUND (cited, banked disasm)

The colonisation writer itself does NOT choose the orbit: the arrival handler
(FUN_0041b8f region, work/r331_disasm.txt) takes the destination PLANET
pointer straight out of the transport record:
  0x41ce3  mov al,[ecx+0x57]        ; ecx = transport+0x5e target-planet ptr
  0x41ce6  cmp eax,0xff             ; already owned -> abort arrival
  0x41cf9  type==3 branch (transport arrived)
  0x41d2f  call 0x49768(planet,0)   ; count planets at the star
  0x41d3b  cmp -1 -> error 0x84d08
  0x41d57  call 0x496e4(planet,idx) ; REMOVE planet from star list
  0x41d5c  mov al,[edi]             ; carrier's owner byte
  0x41d5e  mov WORD [ecx+0x42],2    ; pop := 2  (== port seedColonyBaseColony)
  0x41d64  mov [ecx+0x57],al        ; OWNER ASSIGNMENT (record+0x57 == name+0x33)
  0x41d76  mov [ecx+0x67],[0x12e10] ; turn stamp
  0x41d7b  call 0x38818             ; CB picker (t41 law, already ported)
So the ORBIT is fixed at LAUNCH time: transport+0x5e is set at 0x40228 from
the return of FUN_004105c(edi=carrier star?, esi=ship record) — the sole
call site 0x4021b.

FUN_004105c (0x4105c..0x411fe, cited): ARGMAX chooser over the star's planet
list [esi+0x46 + i*4], i < [esi+0x5a]:
  - guard 0x4107c..0x410c5: if ANY race r != owner has relation byte
    [state+0x1c0 + r*starstride]==3 (ALLIANCE) AND owns the star
    ([esi+0x14] bit r) -> return 1 ("do not colonise ally's system").
  - threshold: ebx=0x1e(30); if the owner does NOT own the source star
    (relation scan ==2 branch 0x411a3..0x411dd) -> shr -> 15.
  - loop 0x410e3..0x41116: candidate iff [planet+0x57]==0xff (unowned) AND
    score = FUN_0039b28(planet, ebp) STRICTLY > best-so-far (0x4110d jbe
    skips ties -> FIRST argmax wins).
  - FUN_0039b28 (0x39b28..0x39b69): walks the planet's item slots
    ([planet+0x10] dword array, count WORD [planet+0x18]): item id<2 -> +1
    (only when ebp!=0); item id>=2 -> +2. (Item-id meaning of 0/1/2 NOT yet
    pinned — the score is item-count-shaped, NOT orbit-shaped.)
  - return 0x411e4: best-ptr if best > threshold else 0 (no target).

SCORE FUNCTION FUN_0039b28 (0x39b28..0x39b69, cited): loops the planet's
slot array [planet+0x10] over WORD [planet+0x18] slots, reading BYTE0 of each
slot dword = TERRAIN CLASS (income-law.md S6g slot shape: {byte0 terrain
class, byte1 itemIdx, word+2 flags, word+4 sub}):
    score += (terrain >= 2) ? +2 : ((ebp != 0) ? +1 : 0)
The ebp gate: at 0x410d1 `setne al` on `[edi+0x19d] != 2`, `movzx ebp,al`,
`dec ebp` -> ebp = -1 iff race-row trait byte +0x19d == 2, else 0 (row+0x19d
== raceneg byte+1, aicode.md:934 — a species trait). In FUN_0039b28 the +1
leg fires only when ebp != 0, so a species WITH trait +0x19d==2 counts
terrain<2 cells at +1; other species count them at 0 (eco-preference).
THRESHOLD: ebx=30; if the owner ALREADY owns the star (owner-bit test on
[esi+0x14] at 0x4112f takes the 0x411a3 relation==2 branch) `shr WORD[esp+0xc],1`
-> 15. Accept iff best score STRICTLY > threshold (0x411ec jbe -> return 0 =
no target). First argmax wins ties (0x4110d `jbe` skips equal scores, so the
LOWEST orbit index among tied best scorers is kept).

READ: the vendor picks the colonisation TARGET PLANET by TERRAIN-QUALITY
ARGMAX with a first-tie-wins tie-break and a 30/15 score threshold — NOT an
orbit-index draw, NOT first-free. The orbit index is a CONSEQUENCE of terrain
quality; on ties the lowest orbit wins. [unverified: exact trait semantics of
row+0x19d==2; whether the HUMAN launch path routes through the same 0x4105c
chooser (sole call site 0x4021b is inside the ship-task region that also does
the alliance check — no separate human chooser found yet in this function).]

## F2 PASS-2 LANDING-EVENT CENSUS (scripts/tSYSSCR17_land2.py, corpus 5141
savs / 967 runs; work/tSYSSCR17_land2.out + .json) — NEGATIVE CONTROL RESULT:
the corpus contains NO genuine mid-game landing transitions. All 872
255->owner delta events sit on a run's FIRST save transition (turn 0 ->
1086/1254/1255 — the r1ad/bank runs start mid-game or jump turns), so the
pass-2 orbit histogram (0:33.7% 1:25.6% 2:20.5% 3:13.8% 4:6.4%) is a
MATERIALISATION artefact, NOT a landing law. 8 conquest flips (r1->r2) seen.
Landing-law discrimination by DELTA is IMPOSSIBLE on this corpus (honest
negative banked). Pass-1 numbers stand only for the branch-(d) SHAPE: 61.4%
of non-home owned stars hold MULTIPLE owned planets (multi sets with gaps
((1,3),(0,2)) prove strict prefix/lowest-vacant branch (b) is FALSE).

## F3 STATIC LAW — THE COLONISATION TARGET-PLANET CHOOSER (cited, above F0):
end-state VALIDATION (scripts/tSYSSCR17_argmax_endstate.py, 1147 saves,
1152 targets: last save of every run + both r1ad checkpoint chains):
  trait byte +0x19d == 0 for EVERY owning race in every save (races 0..4)
  -> trait leg dead for all observed races: score = 2*(cells terrain>=2).
  T1 SINGLETON non-home owned planets (first colonisation, owner-eligible
     candidate set = own + unowned): argmax match 4144/4182 = 99.1%; strict
     mismatches 38/4182 = 0.9%, ALL from the SAME star (Zoroaster, bank-play
     HUMAN run, orbits {0:4,1:10,2:2} — player deliberately took orbit 0
     over argmax orbit 1 in 38 consecutive saves = one human choice, not a
     law violation; AI races: ZERO mismatches).
  T2 m>=2 owner sets == greedy top-m: 892/2568 = 34.7% SET match (score
     multiset match identical count). The greedy model does NOT explain
     multi-planet sequences: arrival-time contention (the arrival handler
     0x41ce6 aborts when the pre-picked target was claimed first), conquest,
     and human choices all perturb the end-state set. HONEST READ: the cited
     chooser law is validated for the ONE-PLANET case (99.1%, AI 100%); the
     multi-planet sequence needs per-turn captures the corpus does not have.
  T3 PORT COST OF THE record-0 ABSTRACTION: orbit 0 IS the argmax in only
     2441/4182 (58.4%) singleton cases — the port's colonisedOrbit()==0
     display picks the wrong planet name in ~42% of colonised non-home stars.
VERDICT: branch (c)-like but NOT a draw — the orbit index is a DETERMINISTIC
ARGMAX of the terrain score FUN_0039b28 (2 pts per cell class>=2, trait leg
dead for all observed races), first-tie-wins lowest index, threshold 30
(15 when colonising your own star) at 0x4112f/0x411df shr / 0x411ec jbe.
Branches (a) first-orbit, (b) lowest-vacant, (c) uniform-draw are ALL
REFUTED as the landing law (orbit-0 only 58%, gapped sets exist, no draw
site exists anywhere on this path).

## PORT DECISION (see STATE.md NEXT ACTION)
The law needs per-planet terrain-cell-class counts the port does not model
(mapgen Planet = {index,name} only) -> wiring the argmax needs a terrain
count per planet at mapgen. Options recorded in STATE; the display accessor
colonisedOrbit is the only consumer today.

## F4 CORRECTION (tSYSSCR-18, 2026-12-04) — THE FUN_0039b28 SCORE LAW AS BANKED
## IN F0/F3 IS A MISREAD. Re-read of the banked disasm (work/r331_disasm.txt
## 44650..44679, addresses verbatim):

   39b4a  xor esi,esi / movsx ecx,bx / mov si,[edi+0x18] / cmp ecx,esi / jge exit
   39b5b  xor ecx,ecx ; mov cl,[edx]        ; cl = slot byte0 (zero-extended)
   39b5f  cmp ecx,0x2 ; jl 0x39b3a          ; class < 2 -> small leg
   39b64  add eax,0x2 ; jmp 0x39b46         ; class >= 2 -> +2
   39b3a  test cl,cl  ; je 0x39b41          ; *** class == 0 (BARREN) goes to the
                                           *** trait leg; class == 1 falls THROUGH
   39b3e  inc eax     ; jmp 0x39b46         ; *** class == 1 -> +1 UNCONDITIONALLY
   39b41  test ebp,ebp; je 0x39b46          ; barren + trait-dead -> +0
   39b45  inc eax                           ; barren + trait-live -> +1

THE TRAIT LEG IS BARREN-ONLY. F0/F3 wrote "class>=2 -> +2, else +1 iff trait
leg live" — the `test cl,cl / je` at 0x39b3a/0x39b3c is the discriminator the
banking skipped. Correct law (ebp = (race row +0x19d == 2) ? -1 : 0 per
0x410ca..0x410dd, so trait-live means +0x19d == 2):

    score(planet) = 2*#{byte0 >= 2}  +  1*#{byte0 == 1}
                                   +  (trait ? 1*#{byte0 == 0} : 0)

With the measured trait byte == 0 for ALL observed races (F3: races 0..4, every
save), the live law is score = 2*rich + 1*class1 = nonbarren + rich, where rich
= cells with byte0 >= 2. NOTE the byte is RAW, rock bit included: `mov cl,[edx]`
+ `cmp ecx,2` means a rock cell (class|8 >= 2) scores +2 whatever its class —
same reading rule the port's cellClasses already stores.
COROLLARY (sanity): score = nonbarren + rich, and capBase = nonbarren/3 + 5
(0x37f8b) — the vendor's colonisation preference is capacity-shaped, which is
the behaviour the 2*rich-only reading under-determines.

IMPACT: scripts/tSYSSCR17_argmax_endstate.py score() implements the STALE law
(mode 0 = 2*rich only; mode 1 = 2*rich + 1*(class<2)). Mode 1 is correct ONLY
for a trait-live race; for the measured trait-dead races NEITHER mode is the
vendor law. The 99.1% T1 figure and the T3 58.4% orbit-0 cost were therefore
measured against a wrong scorer and MUST be re-measured before tSYSSCR-18 wires
anything on top of them.

## F5 MEASURED (tSYSSCR-18, scripts/tSYSSCR18_lawdelta.py + tSYSSCR18_tiecheck.py
## + tSYSSCR18_tiedbg.py; work/tSYSSCR18_lawdelta.out, tSYSSCR18_argmax_law{0,2}
## .out) — THE CORRECTION IS REAL BUT THE CORPUS CANNOT DISCRIMINATE IT, and
## THE PORT COST IS UNCHANGED:
  - LAW-A re-run reproduces the banked numbers EXACTLY (mode 0: T1 4144/4182 =
    99.1%, T3 orbit0==argmax 2441/4182, T2 892/2568, 38 strict mismatches all
    human race-0 Zoroaster) -> the re-run harness is faithful.
  - LAW-B (corrected, barren +0 / class1 +1 / class>=2 +2 for the measured
    trait-dead races): T1 4145/4182 = 99.1%, T3 orbit0==argmax 2442/4182 =
    58.4%, T2 892/2568, 37 strict mismatches (same human Zoroaster family).
  - DISCRIMINATOR (the only stars where the two argmaxes differ): n = 3 of
    4182 (99.9% agreement). LAW-B picks the owned planet in 2/3, LAW-A in 1/3,
    neither 0/3. n=3 is NOT evidence either way -> the correction rests on the
    DISASSEMBLY (primary source, 0x39b3a `test cl,cl/je`), not on corpus fit.
    HONEST READ: the corpus is insensitive to the score-law correction because
    the argmax is dominated by the rich-cell term; the correction DOES change
    the score VALUES (A has 23 distinct values, B 60; e.g. Yorbins orbit0 A=28
    B=48) which is what the 30/15 THRESHOLD leg consumes, so the correction
    matters for the accept/reject gate, not for the argmax ordering.
  - TIE STRUCTURE (tiedbg joint, 580 singleton-owned non-home stars, avail =
    own+unowned): (tieA,tieB) = (F,F) 460, (F,T) 100, (T,T) 20 -> argmax ties
    are 3.4% under A and 20.7% under B, so the LOWEST-INDEX tie-break
    (0x4110d jbe) is LOAD-BEARING under the corrected law (1 in 5 stars needs
    it) — the port's tie-break must be lowest-index, not arbitrary.
  - Threshold leg re-read (0x41118..0x411f6, verbatim): ebx=30 stored at
    esp+0xc; if the owner ALREADY owns the star (0x4112f test owner-bit) the
    relation==2 branch 0x411a3..0x411dd requires SOME race r with relation
    byte [edi+0x1c0+r]==2 AND that race's owner bit == the star's owner bit
    EXACTLY (cmp ebp,edx / jne), then `shr WORD[esp+0xc],1` -> 15; accept iff
    best > threshold (0x411e8 cmp ax,[esp+0xc] / 0x411ed jbe -> return 0). The
    0x41137..0x4119f leg (star+0x44 list walk) returns 1 (error) when a list
    entry's star is owned by the launcher — NOT part of the score.

## F6 CORRECTION #2 (tSYSSCR-18) — THE "TRAIT LEG IS DEAD" CONCLUSION WAS A
## ROW-BASE BUG (6 bytes). scripts/tSYSSCR18_traitbase.py, 1147 saves:
tSYSSCR-17 read the trait byte at B+OFF+0x12e10 + r*0x1ee + 0x19d and got 0 for
every race, concluding "+0x19d == 0 for EVERY owning race -> the +1 leg is
dead". 0x12e10 is the TURN COUNTER (r1_slot.py:92 `"turn": u32(0x12e10)`), NOT
the race-row base. The documented race-row base is 0x12e16:
  * docs/re/aicode.md 8.2: "esi = 0x12e16 + ds:0x7458e * 0x1ee (LOCAL race row)"
  * docs/re/diplomacy.md:667 (MEASURED 20/20 playcap saves): scale-2 disp
    [eax*2 + 0x12fb3] with eax = 247*a IS diplo-row(a)+0x19d -> base =
    0x12fb3 - 0x19d = 0x12E16.
  * scripts/r270_homeplace.py:129 home-star pointer at 0x12e1d + r*0x1ee ==
    row+7 under the SAME base (independently verified law).
MEASURED at the doc base (1147 saves, 4881 race-samples):
  byte histogram = {0:1100, 1:6, 2:987, 3:21, 4:39, 5:100, 6:10, 7:84, 8:8,
  9:148, 10:33, 11:944, 12:25, 13:162, 14:14, 15:9, 16:100, 17:8, 18:28,
  19:1021, 20:34} — i.e. the SPECIAL-ABILITY NUMBER 0..20, exactly the
  SpeciesAbility enum (rewrite/src/game/species.h), NOT a constant zero.
  IDENTITY CHECK: dword[row+0x19a]>>24 == doc-base byte in 4881/4881 samples
  (aicode.md 6.2 identity) -> the base is CONFIRMED, the old read was the bug.
  987/1147 saves contain a race with ability == 2.
SEMANTIC LOCK: +0x19d == 2 is SA_BuildOnBlack (SpeciesAbility::BuildOnBlack ==
2, species.h:20). The barren-cell leg of FUN_0039b28 therefore reads: a
BUILD-ON-BLACK race scores BARREN cells at +1. The ability name and the score
leg agree — this is the trait leg's meaning, not an anonymous flag.
OWNERS COLONISING NON-HOME STARS BY ABILITY (same script): owner 1 == ability 2
(BuildOnBlack) in 838 save-star pairs -> THE BARREN LEG IS LIVE FOR AN AI RACE
THAT COLONISES. owner 0 == ability 19 (FreeResearch) 865 pairs (leg dead for
the player's observed races), owner 2 == ability 11 838 pairs (leg dead).
CONSEQUENCE FOR THE SCORE LAW: the correct per-coloniser score is
    score = 2*#{byte0 >= 2} + 1*#{byte0 == 1} + (ability(row)==2 ? 1*#{byte0==0} : 0)
The tSYSSCR-17 T1 99.1% figure was measured with the leg forced DEAD for every
race including the BuildOnBlack AI (838 of the colonising observations) — so
that AI's colonisation choices were scored under the WRONG law and the 99.1%
is an upper bound measured on partly-wrong inputs. RE-RUN required with the
per-owner leg (below).

## F7 MEASURED (tSYSSCR-18) — THE CORRECTED LAW + CORRECTED ROW BASE LIFTS THE
## END-STATE VALIDATION; AI RACES HIT 100% (work/tSYSSCR18_argmax_law2_traitfix
## .out, same 1147 saves / 4182 singleton targets as tSYSSCR-17):
Per-coloniser score applied (mode 3 barren+1 iff row+0x19d == 2 else mode 2
barren+0; row base 0x12e16):
  trait census on colonising owners: {(0,19):16937, (0,0):150, (1,2):4190,
  (2,11):3784, (2,10):27, (3,13):27, (4,11):27} — owner 1 is ability 2
  (BuildOnBlack, barren leg LIVE) in 4190 owner-star samples.
  T1 SINGLETON argmax match BY ABILITY:
     ability 11 (BumpShipsInLanes, leg dead)   2973/2973 = 100.0%
     ability  2 (BuildOnBlack,  leg LIVE)       838/ 838 = 100.0%
     ability 10 (Cornucopia,     leg dead)        27/  27 = 100.0%
     ability 13 (ShieldPlanets,  leg dead)         27/  27 = 100.0%
     ability 19 (FreeResearch, human, leg dead)   300/ 327 =  91.7%
     ability  0 (SuperMarines, human, leg dead)     7/  17 =  41.2%
     TOTAL                                     4145/4182 =  99.1%
     strict mismatches 37, AI-ONLY COUNT = 0 (all 37 are human race 0 — the
     bank-play Zoroaster family plus 10 SuperMarines human picks).
  T2 MULTI-PLANET greedy top-m SET EQUALITY: 1730/2568 = 67.4% under the
     corrected law vs 892/2568 = 34.7% under the stale banked law — the fix
     nearly DOUBLES the multi-planet explanatory power, the strongest single
     piece of evidence that the barren leg and the row base were both wrong
     before (tSYSSCR-17's "multi-planet sequence not derivable" conclusion was
     an artefact of the wrong scorer, not a capture limitation).
  T3 port-default orbit-0 == argmax: 2442/4182 = 58.4% (UNCHANGED by the law
     fix — the rich-cell term dominates the ordering, so the port's record-0
     abstraction still misnames ~42% of colonised non-home stars).
VERDICT: the chooser law is CONFIRMED at 100% on every AI race once the score
reads (a) barren cells +1 only for ability-2 SA_BuildOnBlack colonisers and
(b) the trait byte at row base 0x12e16. The residual human misses are player
choice, not law. HUMAN SuperMarines 7/17 = 41% is small-n (17) and human picks
are known to override (the Zoroaster family).

## F8 LANDED (tSYSSCR-18) — PORT WIRED + MUTATION-PROVEN + SPIN-OFF SUSPECT.
PORT: campaign.h colonisedOrbit() = home star -> drawn homeOrbit_ (tSYSSCR-16
unchanged); else argmax over colonTerrain_[star] under traitLive = (ability_
[owner] == SA_BuildOnBlack), latched on first ownership (vendor fixes the
target at LAUNCH 0x40228 -> transport+0x5e; conquest does NOT re-pick);
colonTerrainScore = 0x39b28 legs verbatim (>=2 -> +2 RAW incl rock |8; ==1 ->
+1; ==0 -> +1 iff trait); colonArgmaxOrbit strict->, ties lowest index
(0x4110d jbe); seedColonisationOrbits() draws per-RECORD size%5/row%11 +
class cells + rock rng%7 on the ISOLATED colonLcg_ stream (t295 precedent;
worldLcg_/rng_ untouched -> gate-3l byte identity preserved); threshold 30/15
+ alliance guard NOT ported (WHETHER not WHERE). PINS x7
test_colonorbit_tsysscr18.cpp; suite 753 -> 760/0; MUTATION 10/10 CAUGHT
(scripts/tSYSSCR18_mutate.py; M8 accessor->record-0 = 1892 failures, M10
wrong-ability trait leg = 205, AFTER-RESTORE md5-verified green). tSYSSCR-16
P3 pin (non-home keeps record 0) superseded -> domain fence (was vacuous:
fresh campaigns own no non-home stars).
SPIN-OFF SUSPECT (queued tSYSSCR-19, NOT acted here): the tpld1 scripts read
"specnum = row[0x07]" at the 0x12e10 base = row+0x01 at the TRUE base 0x12e16,
which is the ABILITY byte (aicode.md 6.2 identity; probe 150 saves: row+0x01
histogram {0:130,2:130,9:20,10:20,11:150,13:20,19:150}, identity row+0x01 ==
dword[row+0x19a]>>24 620/620). The vendor table index at 0x23ae7 is mov
dl,[eax+0x7] where eax = race-row base + r*0x1ee (0x23a47 imul + [esp+0x110])
— needs a disasm reconciliation against r270's home-pointer-at-row+7 before
the tPL-D1 join can be re-keyed; blast radius if wrong = AI home size/row =
terrain+capBase for 6 homes/game. MEASURE FIRST, port untouched.
