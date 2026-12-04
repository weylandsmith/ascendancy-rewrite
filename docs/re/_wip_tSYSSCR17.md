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
