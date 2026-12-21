# tP9-SHIPBUILD-B1 (2026-12-20) — THE VENDOR'S FRESH-SHIP-RECORD INITIAL
# HULL CLASS: STATIC TRIGGER->PREDICATE->RESOLVER CHAIN FROM THE CREATOR

Assignment (STATE.md Q6): the port's fresh design defaults hull class 3
(campaign.h:250/:323); the vendor's INITIAL class for a brand-new ship record
is unmeasured. EVIDENCE-ROLE LAW: find TRIGGER -> PREDICATE -> RESOLVER for
the seed; do not fill the seam from the resolver alone.

## W1 — THE CREATION CHAIN (static, restored image work/ascend_restored.bin,
## all addresses file offsets; scripts/tP9SHIPB1_dis.py linear sweep)

TRIGGER 1 (order-time): 0x3f84b `call 0x40de0` (orderProject path,
  _wip_tORBITCELL W2 / _wip_t631SHIPINPROG S4).
TRIGGER 2 (design-window open): 0x3b837 `call 0x40de0` when [ebp-0x1c]==0
  (no existing record), then 0x3b860 `call 0x39760` (bind ring marker) and
  0x3b8a3 `call 0x4da1c` which at 0x4da32 stores the record at [win+0xab].
  => BOTH player paths to a fresh design run through 0x40de0.

0x40de0 (get/create ship record for planet ecx=eax arg, edx=slot arg):
  0x40e02 `call 0x402d8` (count probe, assert >0 at 0x40e0b)
  0x40e25 mov eax,0x12e10 ; 0x40e2a `mov dl,BYTE [ecx]` (race byte of arg)
  0x40e2c `call 0x24918`  -> ecx = the record (assert 0x40e37)
  0x40e4c `call 0x4a41c`  (cost recalc on the fresh record)
  0x40e9c `mov BYTE [ecx+0x58],1`   (kind := 1 mid-build)
  0x40ea2 `mov [ecx+0x59],esi`      (owning planet record)
  0x40e96/ea0/ea6 [ecx+0x52] = cost/cost-progress stamp
  0x40ea9 `mov eax,ecx` return.

0x24918 (record allocator + init caller):
  0x24926 bounds-check vs [ecx+0xd88]; 0x24940 [ecx+0x30679] count<0x6b check;
  0x2495f ebx = ecx+0x27285 (record array base), stride 0x162 (354 B);
  0x24978 finds a FREE slot ([rec+0x54]>>16 == -1);
  0x24987 `call 0x4904c`  <- THE INIT (edx survives from 0x40de0's edx=0 at
       0x40e25 — between 0x40e2c and 0x24987 only eax/movsx/test/jmp touch
       flags/regs; VERIFIED in the sweep: 0x2491f movsx eax,dx / 0x24926 cmp
       si,[ecx+0xd88] / 0x24940..0x24983 no edx write).
  0x2498c `mov WORD [ebx+0x56], si` (slot index), 0x24992 inc count.

0x4904c (record init): 0x4904f `call 0x4929c` (zero the record) then
  0x49054 movsx edx,dl ; 0x49057 mov eax,ebx ; 0x49059 `call 0x49534`.
  => the init passes the CALLER'S edx straight into the class writer.

0x4929c (zero): clears the stat block, filled [rec+0x15e]:=0, slots
  [rec+0xaf..] := 0xff id words, [rec+0x56]:=0xffff, [rec+0x8c]:=1,
  [rec+0x5d]:=0. NO class write.

0x49534 (THE CLASS RESOLVER — same writer the HULL button uses via 0x497a8):
  0x4953a `mov BYTE [eax+0xaa],dl`      <- class := dl (NO clamp before the
                                          store; 0x49540 cmp dl,4 / jl only
                                          guards the assert below)
  0x49556 mov eax,[ecx+0xa7]; sar 0x18; mov eax,[eax*2+0x6842]; sar 0x10;
       0x49569 `mov [ecx+0x15a],eax`    <- slot cap := cap_table[class]
  0x4956f mov eax,[ecx+0x31]; sar 0x18; test; je 0x4958b
  0x49579..89: if [rec+0x54]>>16 == BYTE ds:0x7458e (player race) SKIP the
       name copy; else 0x4958b.. copy class-name string DAT 0x78484 +
       class*20 into [rec+0x34].

## W2 — THE MEASURED CONTRADICTION (must resolve before porting)

W1 says BOTH creation callers arrive at 0x49534 with edx=0 (0x40de0 zeroes
edx at 0x40e25 before calling 0x24918) => naive read: a fresh record's class
is 0 ("Small", cap 5).  But tORBITCELLC C2/C3 MEASURED (667 saves, 21626
live records): class 0 appears on ZERO live kind-1/kind-3 records; human
kind-1 records are class 3 in 534/554 and class 1 in 20/554; AI is class 1
9811/9811.  If creation wrote a durable 0, fresh never-edited mid-build
records would show 0 in saves.  They never do.

Candidate resolutions (to test in W3+):
 (a) edx at 0x24987 is NOT 0 — re-read the sweep between 0x40e2c and 0x24987
     more carefully (the 0x40e25 `xor edx,edx` is followed by `mov eax,
     0x12e10` and `mov dl,[ecx]`: dl := the race byte!  If [ecx] (race byte)
     is nonzero for a human planet, class := race index?!).
 (b) the design-window open path re-seeds the class via another writer
     before any save can capture class 0.
NOTE (a) is already visible in the W1 dump: 0x40e2a `mov dl, byte ptr
[ecx+0]` loads dl with the race byte AFTER the xor — so edx at 0x40e2c is
0x00RR where RR = BYTE[ecx] (the arg-planet's race byte), NOT zero.  What
0x24918's prologue does with edx (movsx eax,dx -> bounds cmp vs [ecx+0xd88])
suggests edx is the SLOT INDEX there, and 0x2498c stores si (=dx) as the
slot at [rec+0x56].  So the class arg at 0x49059 is whatever edx survives
as — slot index?? — needs the exact register discipline pinned.


## W3 — THE SEED FOUND: THE ORDER PATH'S CLASS CHOOSER 0x40358 (static, this iteration)

Register-true sweep (scripts/tP9SHIPB1_dis.py) resolves the W2 contradiction:

1. CREATION SEEDS CLASS 0. 0x40de0 -> 0x24918 (allocator): the slot-scan loop
   CLOBBERS edx — 0x24965 `xor edx,edx` (loop index), and 0x24985
   `xor edx,edx` immediately before `call 0x4904c` (0x24987). 0x4904c
   (0x49054 movsx edx,dl -> 0x49059 `call 0x49534`) therefore writes
   BYTE[rec+0xaa] := 0 on every fresh record. 0x4929c (the zeroing init) also
   zeroes +0xa7..0xaa via its slot loop (0x49340 lea edx,[eax+0xaf];
   ebx=eax+7 stride 7; [ebx+0xa7]=ecx(0) covers +0xa7..+0xaa on iteration 1).
   The W2(a) "dl = race byte" reading is DEAD: 0x40e2a `mov dl,[ecx]` feeds
   edx INTO 0x24918 as the owner index (bounds `cmp si,[ecx+0xd88]` there),
   and 0x24918 zeroes it before the init call.

2. THE ONLY NON-ZERO INITIAL WRITE IS THE ORDER-PATH CHOOSER 0x40358, called
   at 0x3f86d — the ORDER path (0x3f80d: 0x3f837 order item 0x17=Ship ->
   0x3f84b 0x40de0 create -> 0x3f86d 0x40358(rec=esi, planet=eax=ebx) ->
   0x3f87b 0x39760 ring stamp). 0x3b80d (design-window open) only CREATES
   when no record exists and NEVER calls 0x40358 — per t631SHIPINPROG S4 the
   order precedes the window open, so the window binds an ALREADY-SEEDED
   record. THE CHOOSER LAW (0x40358, verbatim):
     PREDICATE-1 TIER MASK (0x4037a..0x403c3): bit = 1 << BYTE[planet+0x00]
       (the planet OWNER byte — same 1<<owner idiom as the HULL-cycle gates
       0x4e675/0x4e694 which use BYTE ds:0x7458e for the player);
       class := 0; if byte3(ds:0x747d6) has bit -> 1; if byte3(ds:0x74d1c)
       has bit -> 2; if byte3(ds:0x750a0) has bit -> 3.  (0x74d1c/0x750a0 =
       restree rows 19/31 ownership bytes — EXACTLY the hullCycleNext gates
       already ported per t631SHIPBUILD2R1.)
     ASSERTS: class==0 -> assert 0x5c3 (0x403cb); class>=4 -> assert 0x5ca.
       CLASS 0 IS UNREACHABLE THROUGH THE CHOOSER -> explains C2 (0 of 21626
       live records carry class 0) WITHOUT any durable class-0 survivor: the
       creation seed 0 is always overwritten before the record is playable.
     PREDICATE-2 AFFORDABILITY WALK-DOWN (0x40435..0x4048b): start at the
       tier class cx; each pass writes class cx into the record via 0x49534
       (0x40441 — the record is stamped with each trial class because the
       cost fn 0x4a41c reads the class for the hull-cost table term),
       computes turns = (0x4a41c cost + (u16-clamped [esp] value * cap)) /
       max(1, [planet+0x44]) + 1; if turns >= [planet+0x1ae]>>24 -> `dec ecx`
       retry one class lower. FLOOR: class 1 (decrementing past 1 -> 0 ->
       0x40435 jl-exits at -1 and the 0x4048d tail would write 0xff ->
       assert; the walk terminates at 1 in practice).
     RESOLVER 0x40492 `call 0x49534` final write of the chosen class.
   [planet+0x1ae]>>24 = the SHIP_PATIENCE field (tADJAI named the 0x1b0
   patience gate in this same chooser; 0x1ae-vs-0x1b0 adjacency UNRESOLVED —
   cite as read: the dword at +0x1ae shifted >>24).

3. CONSEQUENCE FOR THE PORT (B1): the port default 3 (campaign.h:250/:323)
   matches the MEASURED human majority (534/554 kind-1 class 3, C3) but is
   wrong for a race lacking the row-19/row-31 tier masks: the vendor seeds
   the HIGHEST TIER THE OWNER HOLDS (1, 2 or 3), never a constant. The port
   already models the mask pair in hullCycleNext (restree rows 19/31). The
   port fix: seed a new ship order's pendingHullClass = highest t in {3,2,1}
   whose mask bit (owner index) is set — rows 19/31 owned -> 3, row 19 only
   -> 2, else 1 — instead of constant 3. The affordability walk-down is a
   NAMED RESIDUE (needs [planet+0x1ae] patience semantics; the port has no
   patience field; the 20/554 class-1 human kind-1 records are its likely
   witness).


## W4 — TRIGGER ROLE OF 0x40358: IT IS THE AI BUILDER'S CALL SITE, NOT THE
## HUMAN'S (this closes the EVIDENCE-ROLE question and SHARPENS B1)

0x40358 has exactly ONE caller in the whole code slab: 0x3f86d, inside fn
0x3f758 — the AI per-planet orbital build chooser (full read
_wip_tADJAI.md W0). Its ship branch 0x3f80b runs `0x38818(planet,0x17,0)`
availability probe -> `0x40de0` create -> `0x40358(row,rec)` class chooser ->
`0x39760` stamp. THE HUMAN ORDER PATH (the shipbuilder's order button) does
NOT call 0x40358: it creates the record via 0x40de0 (0x3b837, design-window
open) and never touches the class writer before the player presses HULL.

=> EVIDENCE-ROLE STATUS FOR B1:
   AI fresh-design seed: TRIGGER(0x3f758 AI chooser, per-turn build tick)
     -> PREDICATE(0x4037a..0x403c3 tier-mask count over byte3 of
     ds:0x747d6/0x74d1c/0x750a0 at bit 1<<BYTE[planet+0]) -> walk-down
     0x40435..0x4048b -> RESOLVER 0x40492 0x49534. CLOSED statically, and it
     EXPLAINS C3's AI distribution (mask triple (31,0,0)/(7,0,0) lineages ->
     every class 1; (15,3,1) -> t0=3,t1=2,t2=1,t3=1).
   HUMAN fresh-design seed: the creation path seeds class 0 (0x24985
     `xor edx,edx` before `call 0x4904c` — verified register-true this
     iteration, W3 point 1), and NO HUMAN-path TRIGGER writes the class
     before the HULL button (0x4de1a msg 50 -> 0x4e63c). C2 says class 0 is
     NEVER witnessed live on 21626 records across 667 saves. So either:
       (H1) the human design screen's first paint or a window-open handler
            writes a class through a path not yet found (candidates:
            0x4dc60/0x4dc6c copies [arg+0xaa] into [win-rec+0xaa] — a
            record-COPY, and 0x4b0ca in the load path — neither is an
            initialiser), or
       (H2) the human ALWAYS presses HULL before ordering/construction
            completes... contradicted: 20/554 kind-1 records are class 1 and
            the tier-mask law for the human lineage (15,3,1) gives t0=3 —
            class-1 human records exist mid-build, so SOMETHING seeds 1 for
            them; the tier law alone cannot (human owner bit 0 -> class 3).
            The walk-down leg 0x40435 (affordability: turns >= patience ->
            dec class, floor 1) is the ONLY static path from 3 to 1 — and it
            lives in 0x40358, the AI chooser. UNRESOLVED.
     TRIGGER: UNKNOWN for the human seed. Per the EVIDENCE-ROLE LAW the
     human fresh-design initial class stays BLOCKED — the port's default 3
     (measured mode 534/554) stands; do NOT port the AI chooser's tier law to
     the human default.

## W5 — WHAT B1 CAN SHIP WITHOUT INVENTING (AI side)

The port's AI never queues Ship (campaign.cpp scorer loops id<22 —
_wip_tORBITCELLC F3), so the AI seed law has no port surface today either.
The honest B1 outcome is: (a) the vendor's fresh-record seed is class 0 at
creation (0x24985 xor edx,edx -> 0x4904c -> 0x49534) — the port's default 3
is NOT the vendor creation value but IS the measured live mode for human
kind-1 records; (b) the only static seed-to-nonzero path is the AI chooser
0x40358 tier-mask law (fully cited above); (c) the human TRIGGER stays
UNKNOWN and B1's "port the default" half is BLOCKED on a live witness: the
first HULL-button state of a fresh design in a live capture (the design
screen's initial class readout IS the witness — one screenshot of a freshly
opened design window answers it).

RESIDUE for the ledger row OQ-SHIPBUILD2 B1: a live-capture witness request —
open the ship design screen on a fresh order and screenshot the HULL readout
BEFORE pressing HULL (class shown = Small(0)/Medium(1)/Large(2)/Enormous(3)).
The 20/554 class-1 human kind-1 records say the seed is not always 3; the
creation law says the pre-HULL value is 0. A witness settles which the
design screen SHOWS (the port's defect report says fresh designs show
Enormous).


## W6 — THE W2 CONTRADICTION RESOLVED: THE FRESH-RECORD SEED IS CLASS 0, AND
## THE USER'S OWN SCREENSHOT IS THE PRESENTATION WITNESS (tP9-SHIPBUILD-B1)

REGISTER-TRUE READ OF THE CREATION CHAIN (resolves W2(a) — the "dl = race
byte" reading was WRONG in one detail and right in its doubt):
  0x40de0(eax=row-ptr, edx=arg2): 0x40e25 `xor edx,edx`; 0x40e2a `mov dl,
  BYTE[ecx]` (ecx=row-ptr; BYTE[row+0] = the OWNER index per the roster law)
  -> edx = 0x00RR; 0x40e2c `call 0x24918`.
  0x24918: ecx=eax=ds base ([ecx+0xd88]=ds:0x13b98 ship-count cap — the same
  datum 0x4a45b compares against; [ecx+0x30679]=ds:0x43489 live count),
  edx=si=OWNER index bounds-checked, ebx = free-slot scan cursor over the
  pool base ecx+0x27285 stride 0x162 (0x2495f/0x24969). THE SCAN CLOBBERS
  edx: 0x24965 `xor edx,edx` (loop index) and the found-slot leg 0x24985
  `xor edx,edx` IMMEDIATELY BEFORE `call 0x4904c` (0x24987). So the class
  argument that reaches the init is ZERO for EVERY owner, human and AI.
  0x4904c: 0x4904f 0x4929c (zero: stat block, filled 0x15e, slots 0xff —
  the slot loop 0x49340..0x49361 covers +0xab..+0xb1 stride 7 and does NOT
  touch +0xaa), then 0x49054 `movsx edx,dl` -> 0x49059 `call 0x49534`.
  0x49534 (RESOLVER): 0x4953a `mov BYTE [rec+0xaa], dl` = CLASS := 0;
  0x49556..0x49569 cap [rec+0x15a] := u16 cap_table[class] = cap_table[0]
  = 5 (tSHIPYARD3 cap law {5,10,15,25}); 0x4956f NAME COPY: skipped iff
  byte3[rec+0x31] != 0 AND owner == player (0x49577 je / 0x49587 je) —
  byte3 of dword +0x31 IS name byte +0x34, which 0x4929c just zeroed, so
  THE COPY RUNS on a fresh record FOR EVERY OWNER INCLUDING THE PLAYER:
  rec+0x34 := DAT 0x78484 + class*20 = "Small".
  => FRESH RECORD (any owner, both creation callers): class 0, cap 5, name
     "Small". The AI chooser 0x40358 (sole caller 0x3f86d, inside the AI
     builder 0x3f758 — W4) then RE-STAMPS the class by the tier-mask law;
     the human path (design-window open 0x3b837) never re-stamps until the
     HULL button (0x497a8 redesign, sole caller 0x4e6d2 — verified this
     iteration: 0x49534 callers are EXACTLY {0x40441,0x40492,0x49059,
     0x4982a rededign-inner,0x49d06 completion-idempotent-restamp};
     0x497a8 caller is EXACTLY {0x4e6d2}). No window-open handler writes
     the class.

EVIDENCE-ROLE CHAIN (complete, terminates in the seed):
  TRIGGER: opening the design window on an order with no record yet —
    SHIPDESSCREEN msg-0x34 dispatch 0x3b8c8 `cmp dx,0x34 / je 0x3b80d`;
    PREDICATE 0x3b817 `[ebp-0x1c]==0` (no bound record);
  RESOLVER: 0x3b837 0x40de0 -> 0x24918 -> 0x4904c -> 0x49534 class := 0
    (the chain above). NOT a resolver-alone citation: the input edge is the
    window-open message, the predicate is the no-record test, and the chain
    terminates in the seed store.
  PRESENTATION: the design-window readout prints rec+0x34 quoted (0x4ebe5
    `%s "%s"%s`, arg2 = rec+0x34 — tSHIPYARD5). THE USER'S OWN VENDOR
    SCREENSHOT scratchpad/t631-shipbuilder-screen-rewrite-vs-original.png
    RIGHT HALF READS 'Chamachies "Small"' WITH AN EMPTY GRID, and
    _wip_t631SHIPBUILD2 F1 measured EXACTLY THE FIVE CLASS-0 CELL DIAMONDS
    (centres (403,166)(367,292)(151,400)(439,436)(43,454)) in that band —
    cap 5, Small silhouette. The original's fresh design IS class 0; the
    rewrite showed Enormous. (Honest caveat: cycling 3->wrap->0 also shows
    "Small" because the redesign copy 0x49838 re-writes the class name
    unconditionally, so the screenshot alone cannot distinguish fresh-from-
    the-seed from cycled-to-0; the STATIC CHAIN is the primary evidence and
    the screenshot is the corroborating presentation witness.)

TENSION WITH C2, RESOLVED NOT CONTRADICTED: tORBITCELLC C2 measured 0 class-0
records in 21626 LIVE records (667 saves). A fresh class-0 record only stays
class 0 while the player leaves the design untouched; the corpus ships were
all cycled (534 class-3, 20 class-1 human kind-1) and NO corpus player ever
COMPLETED a class-0 ship (0 kind-3 class-0) — exactly tORBITCELLC R3's
standing note ("class 0 ... either unreachable in normal play or reachable
only via a design choice the corpus never contains. Not refuted, just
unwitnessed"). The save census measured OUTCOMES, the creation chain measures
the SEED; they are consistent.

PORT (B1): orderProject seeds pendingHullClass = 0 (was 3) — the vendor's
creation seed; designName follows via designNameView kHullClassNames[0] =
"Small" (the 0x49534 fresh-record name copy); the fresh design grid becomes
the 5-cell Small silhouette (kCap[0]=5 via placePendingGizmo's existing
0x4969b gate), matching the screenshot's five diamonds. The completion tail
carries whatever class the design carried (unchanged t631SHIPINPROG-A2
handoff); ShipInTransit::hullClass default 3 STAYS (aggregate-init starting
fleets are not designs — the tSYSSCR-9k witness, tORBITCELLC F3). AI side:
no port surface (the port AI never queues Ship); the 0x40358 tier law is
banked above for whenever it does.

RESIDUES (named, not this iteration):
  B1-R1 the 0x40358 AFFORDABILITY WALK-DOWN (0x40435..0x4048b: turns =
    (0x4a41c cost + clamped-ind-value * cap)/max(1,[planet+0x44]) + 1 >=
    [planet+0x1ae]>>24 -> dec class, floor 1) is the AI chooser's second leg
    and the only static path producing the 20/554 class-1 human records IF
    the human ever routed through it — it does not (sole caller is the AI
    builder). The human's class-1 records are HULL-cycled. No human-side
    walk-down exists.
  B1-R2 [planet+0x1ae]>>24 patience field: tADJAI named SHIP_PATIENCE at
    +0x1b0 (aicode.md W6-A6 "semantics open"); the chooser reads +0x1ae
    dword-sar24. Adjacency unresolved; AI-side only.
