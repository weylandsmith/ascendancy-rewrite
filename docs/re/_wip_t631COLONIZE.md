# t631-COLONIZE — colonization is a PLAYER COMMAND, not an arrival side-effect

Raised by the user 2026-12-14, verbatim:

> I'm concerned about this note: "t631-SHIPORDER d665f08f Ships now move on
> issued orders and colonize on arrival" - the only way to initiate
> colonization of a planet is to click on a ship in orbit around the planet
> that has an available colonizer module, and click "colonize".

## Verdict: the user is right; commit d665f08f shipped a rules violation.

`rewrite/src/game/campaign.cpp` (arrival resolution in `expansionPhase`, the
loop beginning `for (ShipInTransit& sh : fleet_)` at ~line 2764) does:

```
if (owner_[t] < 0 && shipCarriesColonizer(sh)) {
    owner_[t] = sh.owner;
    ... seedColonyBaseColony(t);
    events_.push_back({"owner N colonised <star>"});
}
```

i.e. ANY ordered ship carrying a Colonizer that arrives at an unowned star
settles it automatically, with no player action. That is not the vendor's law.

## Vendor evidence for the user's law

1. **The button exists.** `work/r1/game/static.txt` ids 57-64 are the ship /
   planet command-button labels:
   `"Cancel" "Create Colony" "Abandon" "Build" "Leave Orbit" "Refit"
   "Invade" "Automate"`.
   `"Create Colony"` is id **58** (`static.txt:181`). Colonizing is a button
   press, not an automatic arrival effect.
2. **The colonizer is a deliberate, single-use deployment.**
   `work/r1/game/gizhelp.txt:1398`: "The Colonizer is deployed from orbit and
   can be used only once." A module that is *deployed* and *used up* is an
   action, and the module must still be *available* (the user's wording:
   "an available colonizer module").
   `work/r1/game/ship.txt:329-332` (tutorial): "Colonizers ... allow a ship to
   colonize uninhabited worlds. Each time a world is colonized, the Colonizer
   is used up."
3. **The Colony Report is a consequence popup, not the trigger.**
   `work/r1/game/help.txt:3032` `help colonize` is the post-colonization
   report ("Our empire now contains %d colon%s") with a single `OK` button —
   it reports a completed colonization, it does not perform one.
4. **What the disassembly actually proves.** The `0x41cf9` transport-arrival
   branch (`0x41d5e` pop := 2, `0x41d64` owner store, `0x41d7b` CB picker) is
   the SETTLEMENT RESOLUTION code — it is what runs when a colonization is
   carried out (whether by an AI transport or by the player's issued command).
   d665f08f read it as "arrival with a colonizer claims", which conflates the
   resolver with the trigger. The type gate `type==3` proves transports settle;
   it says nothing about the player having to confirm. Treat the resolver as
   correct and the TRIGGER as the defect.

## Port gap that goes with it

`rewrite/src/ui/planetwin.h:175` already declares the vendor button enum
(`kPbCreateColony = 52`, `kPbLeaveOrbit = 55`, `kPbInvade = 57` — note the
port's enum is offset by 5 from the static-string ids above), but
`planetwin.cpp:134 popupButtonIds()` never emits `kPbCreateColony`: the
`cellItem == 0x17` (ship) branch pushes **no** buttons at all except the
trailing `kPbCancel` at `planetwin.cpp:159`. So the port has no Create Colony
affordance anywhere — which is why the arrival auto-claim was written: with no
button, arrival was the only reachable path.

## Fix shape (for the implementing iteration — derive, don't guess)

1. **Remove the auto-claim** from arrival resolution: an arrival lands the
   ship in orbit; ownership changes only through the explicit command path.
2. **Add the ship-popup command set** for an orbiting ship over an UNOWNED
   planet when the ship carries an unused Colonizer: `Create Colony`
   (`kPbCreateColony`). Derive the exact button list, order and rects from the
   vendor popup builder the `popupButtonIds` comments already cite
   (0x3d506 / 0x3d550 / 0x3d591 family in the planet-window handler) — the
   ship branch (`cellItem == 0x17`) needs its own disasm pass; the current
   code simply skips it.
3. **Consume the Colonizer** on a successful colonization (single use, per
   gizhelp) and drop the ship's transport predicate afterwards.
4. **Keep the Colony Report popup** (`help colonize`) as the confirmation the
   player gets after pressing the button.
5. **Re-pin**: the existing pins `shiporder_colonizer_claims_unowned_star_t631`
   (P1) and its P2 sibling in `rewrite/tests/test_shiporder_t631.cpp` pin the
   WRONG law (P1 asserts arrival claims). They must be rewritten to assert:
   arrival-with-colonizer does NOT claim; command-with-colonizer DOES claim
   and consumes the module; command without a colonizer does nothing.
   Mutation-verify the new pins.
6. CHANGELOG line (player-facing): colonization now requires the Create Colony
   command.

## Also affected

`t631-FREEPLANET` (free planets after Advanced Chemistry / Spacetime Surfing)
is a SEPARATE defect — no research-completion grant site exists in the port
(grep of `rewrite/src/game` finds none), so that one is still open on its own
merits. Do not "fix" it by assuming it was this auto-claim: the user saw
planets in ADJACENT systems, and an ordered march to an adjacent system with a
colonizer WOULD have auto-claimed there too, so this defect is a plausible
co-cause — but research completion must still be proven inert.

---

## ITERATION 2026-12-14 (t631-COLONIZE) — THE TRIGGER IS NOW MAPPED

Source: `work/r1/tPF2d_comp.txt` (banked 2026-11-25, the msg-50 planet-window
popup builder 0x3d2fe..0x3db05, restored image `work/ascend_restored.bin`,
re-read with objdump this iteration for the legs tPF2d only summarised).

### The dispatch (TRIGGER side)
`0x3d343` dispatches the popup's button message id (dx):
`<51 -> 0x3db06` (default), `==51 -> 0x3daae`, `52..54 -> 0x3dad2`
(`52 -> 0x3d828`, `53 -> 0x3d84c`, `54 -> 0x3dae2`), `55,56 -> 0x3d8b0`,
`57 -> 0x3d8f9`, `58 -> 0x3d93d`, `0x3a -> 0x3da8e`.
So button id 52 == static "Create Colony" == handler `0x3d828`.
[verified, objdump of 0x3d343..0x3d377 + tPF2d_comp.txt]

### The PREDICATE chain for the SHIP cell (cl == 0x17), 0x3d3ce..0x3d503
Roles per D46:
  TRIGGER   = popup button msg ids 52/55/56/57 at 0x3d343 (below).
  PREDICATE = this leg, which decides which buttons the popup shows:
   1. `0x3d3e7` gate: `word[cell+2] & 1` — the ship cell's flag bit0. NOT set
      -> jump 0x3d506 (the generic Abandon/Automate leg). [verified]
   2. `0x3d40c call 0x396cc(planet, cell)` -> ship record (esi).
   3. `0x3d42d call 0x49768(ship, 0x47)` != -1  AND  `0x3d444 byte[[0x43508]+0x57] == 0xff`
      (planet UNOWNED)  ->  `0x3d456` append id 0x34 = **52 Create Colony**.
   4. `0x3d464 call 0x49768(ship, 0x49)` != -1  AND  owner != 0xff  AND
      `0x4d80: owner != byte[0x7458e]` (current player)  ->  append 0x39 = **57 Invade**.
   5. `0x3d49d` append 0x37 = **55 Leave Orbit** UNCONDITIONALLY on this leg.
   6. `0x3d4b2 call 0x3958c(planet, 0x18=24)` found-cell AND that cell's
      `word2 & 1` AND owner == current player -> append 0x38 = **56 Refit**.
   7. fall-through 0x3d506: `cl != 5` -> append 0x35 = 53 Abandon; then
      checker(0x3830c, 35, cell) -> 0x3a = 58 Automate; tail 0x3d591 -> 51 Cancel.
  `0x49768(ship, cidx)` is the inventory-slot probe (ships.md:739 "scan
  0..cap[+0x15a], stride 7 from +0xab"), so 0x47 = Colonizer gizmo cidx
  (= shipsim.h kCidxColonizer) and 0x49 = Invasion Module cidx. THE USER'S LAW
  IS THE VENDOR PREDICATE VERBATIM: Create Colony iff the orbiting ship
  carries a Colonizer AND the planet is unowned.
  NOTE 0x3d503 falls through to 0x3d506, so a ship cell whose flag bit0 is
  CLEAR gets the generic [53,58?,51] set; a ship cell with bit0 set gets
  [52?,57?,55,56?,53,58?,51]. Whether 53 Abandon really shows on an occupied
  ship cell is NOT yet corroborated by a refcap — recorded, not claimed.

### The EFFECT legs (RESOLVER side) — how far the chain is mapped
  52 Create Colony -> `0x3d828`: `push 0; 0x56ca4(0x7a35c, widget[+0x63], ebx=0x32, ecx=0xc)`
     then ret. NO state mutation in this leg: it posts result 12 to the parent
     window. TRIGGER -> PREDICATE terminates here; the consumer of result 12
     (the order-issue that reaches the 0x41cf9 settlement resolver) is
     TRIGGER: UNKNOWN beyond this leg.
  53 Abandon -> `0x3d84c`: if cl==0x17 `0x396cc` then `0x49d2c(ship)` (order
     cancel), then `0x38840(planet, cell, ecx=1, item=0xff)` clears the cell.
  55 Leave Orbit -> `0x3d8b0`: `0x396cc` then `0x39894(planet, ship, ecx=0xa)`.
  57 Invade -> `0x3d93d`: builds a CONFIRM dialog (strings 0x1fba / 0x1fc5 /
     0x1fd3, race name from 0x12e16, planet art 5*terrain+size at 0x3da45) —
     invasion resolution stays the named residue.

### THE MISSING LINK: parent msg 0x32 param 0xc -> item-5 ARM -> cell-click colony leg
The button leg does NOT colonize. `0x3d828` posts `0x56ca4(0x7a35c, parent,
msg=0x32, param=0xc)`; the planet-window message handler `0x3aa0a` dispatches
msg 0x32 at `0x3b540` and its PARAM case `0xc` at `0x3b5cb` does exactly:
`movb $0x5,0xab(%eax)` — ARM ITEM 5 (Colony Base) as the window's pending pick
— plus the repaint vtable call (`*+0x8`, edx=8, ebx=0x484f0). So
**Create Colony is a two-step command: the button arms Colony-Base placement
(widget+0xab := 5), the CELL CLICK commits it.** (The port already knows this
mode: planetview.cpp orbitalGhostVisible comments "Create-Colony mode (param
0xc -> +0xab == 5)" from tPLN2-2.)

### THE COMMIT LEG 0x3aff5..0x3b0d1 (the real player TRIGGER->RESOLVER chain)
Cell-click with a pending pick (widget+0xab != 0xff) at 0x3afd6 runs the build
checker `0x3830c(item, cell)`; FAIL -> 0x3b36a (no-op). PASS -> 0x3aff5
`cmp $5, widget+0xab`: NOT 5 -> 0x3b2f0 the ordinary build-order leg; EQUAL 5
-> the COLONY LEG:
  0x3b015 ship = 0x396cc(planet, cell)      [the cell must hold a SHIP marker]
  0x3b01a edx = 0x47; 0x49768(ship, 0x47)   [PREDICATE: find the Colonizer slot]
  0x3b02c 0x496e4(ship, slot)               [RESOLVER: REMOVE it — single use]
  0x3b052 planet+0x57 != 0xff -> warning 0x1c6 then CONTINUES (the vendor's
          owned-planet guard is a warning, not a refuse; the button predicate
          0x3d444 is what keeps the player from reaching it owned)
  0x3b091 al = ship[+0x56]; planet+0x57 := al (owner := the SHIP's owner);
          1<<al ORed into star+0x14 (visibility); planet+0x42 := 2 (pop := 2);
          planet+0x67 := [0x12e10]
  0x3b0b6 0x38840(planet, edx = widget+0xae THE CLICKED CELL, ecx = 0 MODE 0 =
          ORDER, ebx = widget+0xab = 5) -> the Colony Base is ORDERED at the
          clicked cell through the ordinary activator (NOT an instant grant;
          contrast the AI transport path 0x41d7b which calls the 0x38818
          cell-less PICKER variant).
  0x3b0d6.. a report string is formatted (0x76e30) — the Colony Report.
So the AI transport resolver 0x41cf9 and the player command 0x3b007 are TWO
callers of the same settlement primitives, and BOTH consume the Colonizer:
0x41d36 0x49768(ship,0x47) -> 0x41d57 0x496e4(ship,slot) — the port's AI
aggregate branch claims WITHOUT consuming, which is the same defect class.

### EVIDENCE-ROLE TABLE for the colonize flow (D46)
  TRIGGER     0x3d343 button msg 52 (from the popup builder 0x3d3ce ship leg)
              -> 0x3d828 posts parent msg 0x32 param 0xc
              -> 0x3b5cb arms widget+0xab := 5
              -> the CELL CLICK at 0x3afd6 (msg-4 leg of 0x3aa0a)
  PREDICATE   0x3d3e7 cell word2&1; 0x3d42d 0x49768(ship,0x47)!=-1;
              0x3d444 planet+0x57 == 0xff; 0x3afd6 0x3830c(5,cell) pass;
              0x3aff5 pending item == 5
  RESOLVER    0x3b02c consume Colonizer (0x496e4); 0x3b09c owner store;
              0x3b0a6 pop:=2; 0x3b0b6 0x38840 mode 0 order CB at clicked cell
  PRESENTATION 0x3b0d6 report string; 0x3d828/0x3b5cb repaints

### Commit-leg reachability + the 0x396cc/0x3958c primitives (this iteration)
- `0x396cc(planet, cell)` (RESOLVER for the cell's ship): ship = ship-record
  base + ((WORD[cell*4+2] >> 8) & 0x7f) * 0x162 — the CELL's word2 HIGH BYTE
  is the ship index (income-law S-T345); it does NOT test byte1, so the
  caller must know the cell holds a ship.
- `0x3958c(planet, c)` (PREDICATE): first cell in [+0x18,+0x1a) whose BYTE1
  == c, else 0xffff. The popup Refit leg passes c = 0x18 = 24 = ORBITAL
  DOCKS (planitem row 24) — Refit needs an ACTIVE Orbital Docks (word2&1 at
  0x3d4d7) AND planet owner == current player (0x7458e at 0x3d4e9).
- Landing law 0x39810 (ships.md, banked): landing writes the first EMPTY ring
  slot byte1 := 0x17 + word2 := 1 ACTIVE + marker 0x39760 — an orbiting ship's
  cell IS byte1=0x17/word2&1, exactly the popup ship-leg gate 0x3d3e7.
- LEAVE-ORBIT 55 AND REFIT 56 SHARE HANDLER 0x3d8b0 (dispatch 0x3d35d `jbe
  0x3d8b0` covers BOTH 0x37 and 0x38): resolve ship 0x396cc, call 0x39894 =
  the leave-orbit fn (clear the cell byte1/word2, parent := star base
  0x13bc5, scatter position), relay msg 0x32 param 0xa to the parent. The
  relay's designer-window target (vtable call with globals 0x484ec/0x484f0)
  is UNRECOVERED — the port refuses Refit's designer half, names the seam.
- CHECKER 0x3830c item-5 legs read this iteration: 0x38326 UNOWNED PLANET
  (planet+0x57 == 0xff) -> ONLY item 5 passes the checker (every other item
  returns 0 at 0x3832b); 0x38430 item 5 FORCES the free-pop leg to pass
  (ebp := -1 — a new colony ignores the pop gate). 0x38444..0x384d6 cell
  legs: byte0 != 0 (non-rock) passes; item flags bit1 (cell-less) passes.
- PARAM-0xC ARM 0x3b5cb: `movb $0x5,0xab(%eax)` — Create Colony arms the
  window's pending pick to ITEM 5 (Colony Base) keeping the LOW WORD of
  +0xab = the clicked cell (the popup builder reads word[+0xab] as the cell
  at 0x3d3d1; the arm writes only the high byte, so the SHIP CELL SURVIVES
  THE ARM and the commit resolves the ship from it at 0x3b00e). The commit
  checker/click cell is +0xae (the NEW hover, 0x3af6d) — the player clicks
  the ship, presses Create Colony, then clicks the SURFACE CELL to found on.
  PLANLIST never offers item 5 (fill loop 0x3b6f3 skips it at 0x3b76a): the
  Create Colony button is the ONLY route to item-5 placement.

### WIDGET-UNION RESOLVED + BUTTON DISPATCH (closes the "cell 0xff05" paradox)
PLANETALLOC popup widget [ebp-0x10]+0xab = the CLICKED CELL (word, 0xffff
none; 0x3d3d1 indexes the cell array with it). The PLANET WINDOW (handler
0x3aa0a, windows ids: edi = 0x56d1c(0x7a35c,0x1e99) lookup at 0x3aa42) is a
DIFFERENT record whose +0xab byte = PENDING ITEM (0xff none — 0x3aac2/0x3ab32
clear; 5 = COLONY MODE — the msg-0x32-param-0xc arm 0x3b600 `movb $0x5,
0xab`), +0xac word = hover cell, +0xae word = committed cell (0x3af6d copies
hover->committed on every click msg 4). The commit leg reads the SHIP CELL
from the POPUP window (edi) `mov 0xab(%edi),%dx` -> 0x396cc, and the CB
target cell from the planet window +0xae (0x3b0c3) with ITEM byte +0xab
(0x3b0bd) into activator 0x38840 mode 0. Two windows, same offsets — the
arm and the ship-cell read are DIFFERENT records.
BUTTON DISPATCH (0x3d343 chain, objdump-verified this iteration):
  51 Cancel -> 0x3daae (parent msg 0x32 param 0 = close)
  52 Create Colony -> 0x3d828: parent msg 0x32 param 0xc (ARM ONLY)
  53 Abandon -> 0x3d84c: SHIP CELL (cl==0x17) additionally calls 0x49d2c
     (ship order cancel) before the shared 0x38840(mode 1, item 0xff) cell
     demolish; 54 Build -> 0x3dae2: parent msg 0x32 param 0xb (PLANLIST open)
  55 LeaveOrbit AND 56 Refit SHARE 0x3d8b0: 0x396cc + 0x39894(planet,ship,
     ecx=0xa) = the leave-orbit fn (cell byte1:=0xff/word2:=0, parent := star,
     scatter), then parent msg 0x32 param 0xa + repaint edx=8. The Refit
     designer-open half is NOT in 0x3d8b0 (unrecovered parent relay) — 56 is
     a LEAVE-ORBIT TWIN in the disasm that is there.
  57 Invade -> 0x3d93d: builds a CONFIRM dialog (strings 0x1fba/0x1fc5/0x1fd3,
     race name 0x12e16, planet art 5*terrain+size) — resolution beyond it
     UNRECOVERED (named residue).
CHECKER 0x3830c ITEM-5 LEGS (this iteration, objdump): 0x38326 UNOWNED planet
(+0x57==0xff) admits ONLY item 5 (every other item -> return 0 at 0x3832b);
0x38430 item 5 FORCES the pop gate PASS (mov ebp,-1). REQUIRES leg failure
also lands on 0x38430 -> for item 5 the tech gate is overridden too. EDI
placement legs (0x38444..0x384d6) still apply: byte0!=0 grant, rock refuses
unless item flags bit1 (ColonyBase FLAG byte = 0 -> rock REFUSES), surface
XOR ring rule (item 5 < 31 vs cell >= +0x18 -> veto 0x38515 leg).

### SHIP-POPUP BUILDER FULLY DECODED (0x3d3e6..0x3d503, objdump this iteration)
PREDICATE chain for the orbiting-ship cell (cell byte1 == 0x17, word2&1 == 1
ACTIVE — 0x3d3ec/0x3d3f5 else jump to the shared tail 0x3d506):
  ship record = 0x396cc(planet 0x43508, cell = popup widget +0xab word)
  0x3d426 `mov $0x47,%edx; call 0x49768` -> slot of gizmo cidx 0x47 COLONIZER
         (return -1 = absent). != -1 AND planet +0x57 (owner) == 0xff UNOWNED
         (0x3d437..0x3d449) -> PUSH BUTTON 0x34 = 52 CREATE COLONY.
  0x3d45d `mov $0x49,%edx; call 0x49768` -> gizmo cidx 0x49 INVASION MODULE;
         != -1 AND owner != 0xff AND owner != 0x7458e (current player)
         -> PUSH 0x39 = 57 INVADE (0x3d488).
  0x3d49a PUSH 0x37 = 55 LEAVE ORBIT — UNCONDITIONAL inside the ship branch.
  0x3d4a5 `mov $0x18,%edx; call 0x3958c` = find first cell with byte1 == 24
         (Orbital Docks planitem row); found AND that cell word2&1 ACTIVE
         (0x3d4d7..0x3d4e1) AND planet owner == 0x7458e current player
         (0x3d4e9) -> PUSH 0x38 = 56 REFIT.
  fall-through 0x3d506 shared tail: item != 5 -> PUSH 53 ABANDON;
  0x3d51d checker 0x3830c(item 0x23=35 Automation, cell) pass -> PUSH 58
  AUTOMATE; 0x3d591 tail always appends 51 CANCEL.
So the vendor ship popup set is {52?, 57?, 55, 56?, 53, 51} in that push order,
and `0x49768(ship, cidx)` is THE transport predicate (gizmo present in the
design ring, -1 = absent) — same helper the arrival/colonise chooser uses.

### THE COMMIT LEG FULLY DECODED (0x3aff0..0x3b0d1, objdump this iteration)
Planet-window click handler, colony-mode leg (window byte +0xab == 5 at
0x3affe — TRIGGER: the armed Create-Colony mode consuming a cell click):
  0x3b00e `mov 0xab(%edi),%dx; call 0x396cc`  RESOLVER-fetch: SHIP record =
         the POPUP widget's saved ship cell (edi = popup widget).
  0x3b01a `mov $0x47,%edx; call 0x49768`      PREDICATE: colonizer gizmo slot
         lookup (returns slot or -1).
  0x3b02c `call 0x496e4`                      RESOLVER: CONSUME the gizmo —
         0x496e4 IS the gizmo-REMOVE fn (same one tSHIPYARD-3 ported as
         removeDesignGizmo: clear slot, --filled). THE COLONIZER IS SPENT AT
         COMMIT, before anything else.
  0x3b052 `mov 0x57(%edx),%al; cmp $0xff`     PREDICATE: planet owner must be
         0xff UNOWNED; owned -> error string 0x1ea2 via 0x2a428 (defensive;
         the button predicate 0x3d444 already hid the button when owned).
  0x3b091 `mov 0x56(%edi),%al; mov %al,0x57(%edx)`  RESOLVER: planet.owner :=
         SHIP owner byte (0x3b09c — the UI-commit owner store).
  0x3b0a3 `or %al,0x14(%esi)`                  star visibility bit |= 1<<owner.
  0x3b0a6 `movw $0x2,0x42(%edx)`               RESOLVER: pop := 2.
  0x3b0b3 `mov 0x12e10,%eax; mov %eax,0x67(%edx)` global store (found-turn blob).
  0x3b0b6..0x3b0d1 `call 0x38840` mode 0, item = window byte +0xab (=5 Colony
         Base), cell = window WORD +0xae — THE CELL THE PLAYER CLICKED after
         arming (0x3af6d copies hover->committed on each click msg 4). NO RNG:
         the CB lands where the player clicked.
  0x3b0d6 string 0x1c -> the Colony Report popup (PRESENTATION; help.txt:3032).
FULL CHAIN (roles tagged): TRIGGER button 52 0x3d828 -> parent msg 0x32 p 0xc
-> ARM 0x3b5cb (+0xab:=5 keeping popup ship cell) -> TRIGGER cell click
0x3aa0a msg4 -> PREDICATE +0xab==5 -> PREDICATE colonizer 0x49768(0x47) ->
RESOLVER consume 0x496e4 + owner store 0x3b09c + pop:=2 0x3b0a6 + CB at
clicked cell 0x38840 mode0 -> PRESENTATION report 0x3b0d6. Arrival (0x41cf9
trio) is the AI/aggregate chooser path, NOT the human trigger — D46 upheld.

### PORT IMPLEMENTATION PLAN (decided this iteration; edits follow)
GIZMO CIDX GATE: the port's designSlots hold LOADED gizmos.txt indices;
shipCarriesColonizer hardcodes 0x47 and the t631 P1 pin passes, so loaded
"Colonizer" == 0x47 (verified by test). The Invade predicate 0x3d45d uses
0x49 — PIN the loaded index of "Invasion Module" == 0x49 in the new test
(abort-on-drift idiom, same as colonizerCidx()).
EDITS:
1 campaign.h: kCidxColonizer/kCidxInvasionModule constants,
  shipCarriesInvasionModule, bool createColony(owner, fleetIdx, orbiterIdx,
  cell) next to shipLeaveOrbit.
2 campaign.cpp expansionPhase ORDERED-ARRIVAL loop: DELETE the auto-claim
  block (owner_ store + seedColonyBaseColony + event) — arrival LANDS only
  (vendor landing law 0x39810 writes the first EMPTY ring slot byte1:=0x17 +
  marker; port: bind orbitCell to the first free ring cell AND push the
  item-23 entry so the ship occupies the slot like a built ship; no free
  slot -> orbitCell -1, the named no-scatter residue stands). The AGGREGATE
  AI branch keeps its claim (vendor chooser 0x4105c path, launch-implied;
  D46 targets the HUMAN trigger only).
3 campaign.cpp createColony = commit leg 0x3aff0 verbatim order: predicates
  (ship in orbit at star / owner==record owner / planet unowned 0x3b052 /
  colonizer aboard 0x3b01a / cell surface non-rock empty [checker item-5
  legs: rule A legal, rule D rock veto 0x38519, adjacency skipped 0x385f6,
  activator occupied-refuse]) then RESOLVER: consume ONE 0x47 gizmo (0x496e4
  leg at 0x3b02c) -> owner := ship owner (0x3b09c reads [ship+0x56]) ->
  visibility bits (0x3b0a3) -> pop:=2 (0x3b0a6) -> CB at the CLICKED cell
  (0x3b0c3 +0xae — NO drawCbCell RNG; the picker belongs to the AI arrival
  path only) -> "colonised" event = Colony Report analog (0x3b0d6,
  help.txt:3032).
4 planetwin.h/cpp popupButtonIds: ship branch cellItem==0x17 per
  0x3d3e6..0x3d503: [52 iff colonizer&&unowned, 57 iff invasion&&ownedByOther,
  55 always, 56 iff my ACTIVE Orbital Docks (0x3958c(24)+word2&1+owner),
  then shared tail 53 (item!=5) + 51]. Automate never on a ship cell (rule F
  0x385a0 refuses ship cells inside the checker — net effect identical).
  New ShipPopupFacts struct defaulted {} so old 2-arg call sites compile.
5 ui.cpp: popup site computes facts via orbitalShipForCell/fleetRowAt/
  shipCarries*/cellItemAt(Orbital Docks); dispatch: kPbCreateColony = ARM
  ONLY (0x3d828 -> parent msg 0x32 p 0xc -> 0x3b5cb +0xab:=5): set
  planetPick = 5 (item 5 = Colony Base, the vendor's armed pending item;
  PLANLIST never offers 5 — 0x3b76a/planetview.cpp:113 already agrees) +
  remember ship cell; kPbLeaveOrbit AND kPbRefit = the 0x3d8b0 twin
  (shipLeaveOrbit + dismiss; designer-open relay UNRECOVERED, seam named in
  the comment); kPbInvade = named-residue refusal log (0x3d93d confirm
  dialog, resolution unrecovered). Colony commit: in the pick-tile leg,
  item==5 branch BEFORE the generic orderProject leg -> createColony;
  refusal silent (activator return 0), popup already closed.
6 tests: rewrite P1 (arrival does NOT claim + ring-slot bind), new
  createColony pins (claim+consume, re-claim refuse, no-colonizer refuse,
  occupied/rock cell refuse, wrong-owner refuse), P3 arrival assertion,
  test_popuplaw_tpf2d ship-branch ids. Mutation-verify the consume + the
  arrival-claim removal.
7 audit --bump: all four kPb* emitted by the builder -> DEAD 4 -> 0.

### ITERATION CLOSE (2026-12-14 t631-COLONIZE-2): EVIDENCE CLOSED, PORT EDITS NOT YET MADE
WHAT THIS ITERATION PROVED (all objdump-verified, banked above):
  * The HUMAN colonize chain is FULLY MAPPED end to end with roles:
    TRIGGER button 52 (dispatch 0x3d343, builder push 0x3d44b) -> ARM 0x3b5cb
    (+0xab:=5 keeps the popup's ship cell) -> TRIGGER cell-click (planet win
    handler 0x3aa0a msg 4, commit leg 0x3aff0) -> PREDICATES (+0xab==5
    0x3affe; colonizer 0x49768(0x47) 0x3b01a; unowned 0x3b052) -> RESOLVERS
    consume gizmo 0x496e4 at 0x3b02c, owner store 0x3b09c, pop:=2 0x3b0a6,
    CB at the CLICKED cell 0x3b0c3 (activator 0x38840 mode 0; NO RNG picker —
    the picker belongs to the AI arrival path only) -> PRESENTATION Colony
    Report 0x3b0d6 (help.txt:3032 text).
  * Arrival (the 0x41cf9 trio the port wired) is the AI/aggregate chooser
    path, NOT the human trigger — the port's d665f08f arrival auto-claim is
    CONFIRMED a rules violation; the AI aggregate branch keeps its claim.
  * The ship-popup button set is fully derived (0x3d3e6..0x3d503): 52 iff
    colonizer&&unowned, 57 iff invasion-module&&owned-by-other, 55 always,
    56 iff my ACTIVE Orbital Docks, then shared tail 53 (item!=5) + 51.
    Automate never appears on a ship cell (checker rule F 0x385a0 refuses
    ship cells). LeaveOrbit+Refit share handler 0x3d8b0 (Refit's designer
    relay unrecovered — the port implements the leave-orbit twin for both,
    seam named).
  * Gizmo indices CONFIRMED against the loaded file (nameNumRecords parse,
    76 records): Colonizer = 71 = 0x47, Invasion Module = 73 = 0x49 — the
    vendor popup immediates match the loaded indices exactly.
  * DEAD AFFORDANCES baseline re-measured: 4 (kPbCreateColony, kPbInvade,
    kPbLeaveOrbit, kPbRefit) — all four are now DERIVED but not yet emitted.
WHAT REMAINS (next iteration, ready to execute — the plan above is the spec):
  1. campaign.h: kCidxColonizer=0x47/kCidxInvasionModule=0x49,
     shipCarriesInvasionModule, createColony(owner, fleetIdx, orbiterIdx, cell).
  2. campaign.cpp expansionPhase ordered-arrival loop (~2785): DELETE the
     auto-claim block; arrival lands + binds the first FREE ring cell
     (0x39810 landing law) with orbitCell -1 fallback (no-scatter residue).
  3. createColony commit leg verbatim 0x3aff0 order (predicates then
     consume->owner->vis->pop2->CB-at-clicked-cell->event).
  4. planetwin popupButtonIds ship branch + ShipPopupFacts (defaulted struct
     keeps the 2-arg test call sites compiling); ui.cpp popup-site facts +
     button dispatch (Create Colony ARMS planetPick=5; LeaveOrbit/Refit call
     shipLeaveOrbit; Invade = named-residue refusal log).
  5. Rewrite test_shiporder_t631 P1/P2/P3 (arrival never claims) + new
     createColony pins (claim+consume, second-command refuse, no-colonizer
     refuse, occupied/rock cell refuse) + popuplaw ship-branch ids;
     mutation-verify consume + arrival-claim removal.
  6. input_surface_audit --bump 4 -> 0; CHANGELOG line; gate + ledger_audit +
     commit.
STATE: no rewrite/src edits were made this iteration; tree carries only this
bank file. The loop must NOT consider the violation fixed until step 1-6 land.

## EXECUTION (2026-12-14 t631-COLONIZE-EXEC) — THE PLAN IS SHIPPED

All seven plan steps landed and are test-backed (951 tests, 0 failed).

### One objdump correction to the plan (made this iteration, not assumed)
`scripts/tSHIPYARD5_disasm_range.py 0x3aff0 0x3b0e0` re-read verbatim: the
consume at **0x3b02c runs BEFORE the owner==0xff guard at 0x3b052**, and the
guard's error leg **falls through** (0x3b068 call 0x2a428 -> 0x3b06d, no
ret) — so the vendor's own ownership guard is a non-returning error report,
and the EFFECTIVE gate is the button predicate 0x3d444 (which hides button 52
whenever the planet is owned). The port refuses BEFORE consuming. Rationale
recorded in the code comment at campaign.cpp createColony: identical
observable behaviour for every state the vendor can actually reach, and the
port never spends a Colonizer on a planet the button would not have offered.
Also confirmed verbatim: 0x3b0a6 `mov word [edx+0x42],2` (pop := 2, NOT a
capBase re-seed), 0x3b0a3 `or byte [esi+0x14],al` visibility, 0x3b0bd/0x3b0c3
activator 0x38840 mode 0 with item = +0xab (5) and cell = +0xae (THE CLICKED
CELL — no RNG), 0x3b0b3 the +0x67 day-stamp write (port residue: named, not
modelled — PlanetState::emergencyStamp's chain is unmodelled).

### What shipped
1. campaign.h: `shipCarriesInvasionModule` (cidx 0x49 == gizmos.txt row 73,
   MEASURED this iteration from extracted/ascend00/gizmos.txt: Colonizer is
   record 71 = 0x47, Invasion Module record 73 = 0x49, matching the vendor's
   0x3d426/0x3d45d immediates) and `createColony(owner, fleetIdx, orbiterIdx,
   cell)`. campaign.h now includes game/shipsim.h for the cidx enum.
2. campaign.cpp expansionPhase: the human ORDERED-ARRIVAL auto-claim block is
   GONE (D46). Arrival LANDS only, and now also performs the FUN_00039810
   RING-SLOT BINDING (first empty ring slot takes the item-23 entry so the
   planet view resolves the ship through the cell like a built one; no free
   slot -> orbitCell -1, the named no-scatter residue stands). The AI
   AGGREGATE branch keeps its claim (chooser 0x4105c, launch-implied).
3. campaign.cpp createColony = the commit leg in vendor order: predicates
   (record resolves / owner matches / colonizer 0x47 / planet unowned /
   item-5 cell legality: surface XOR 0x384e0, rock veto 0x38519, adjacency
   skipped 0x385f6, occupied refuse) then resolvers (consume one gizmo via
   removeDesignGizmo = 0x496e4 -> owner := ship owner -> visibility bits ->
   pop := 2 -> Colony Base AT THE CLICKED CELL -> "colonised" event = the
   Colony Report analog 0x3b0d6 / help.txt:3032). NO drawCbCell RNG.
4. planetwin popupButtonIds: the SHIP-cell branch (cellItem == 0x17) is
   ported — 52 iff colonizer && unowned, 57 iff invasion-module && owned by
   ANOTHER, 55 unconditional, 56 iff my ACTIVE Orbital Docks, then the shared
   tail 53 (item != 5) + 51. New `ShipPopupFacts` struct DEFAULTS to {} so
   every pre-existing 2-arg call site compiles unchanged and keeps its exact
   answers (test_popuplaw_tpf2d's surface-cell pins still pass).
   Automate on a ship cell is NOT filtered inside the law function — rule F
   0x385a0 lives in the CALLER's checker (placementBlock returns
   NotAutomatable for item 35 on a ship cell), which is where the pin asserts
   it. Putting it in the law fn would have duplicated the checker contract.
5. ui.cpp: the popup site computes the facts through
   orbitalShipForCell/orbiters() (the port's 0x396cc cell->ship-index analog)
   and remembers the ship; dispatch — kPbCreateColony ARMS ONLY (planetPick =
   5, the vendor's +0xab := 5; PLANLIST never offers 5 so this is the only
   route to it), kPbLeaveOrbit AND kPbRefit share the 0x3d8b0 twin
   (shipLeaveOrbit; Refit's designer-open relay UNRECOVERED, seam named),
   kPbInvade is a named-residue dismissal (0x3d93d confirm-dialog resolution
   unrecovered; NOT mapped onto the aggregate invasion model). The pick-tile
   leg routes item == 5 to createColony BEFORE the generic orderProject leg
   (0x3affe tests +0xab == 5 FIRST; item 5's FLAG byte is 0 so
   ordersWithoutCell is false and this is the only route).
6. tests: test_shiporder_t631 P1/P3 ASSERTIONS REVERSED to "arrival lands,
   claims nothing" (+ the new ring-slot binding assertion); new
   tests/test_create_colony_t631.cpp P0..P8 (gizmo indices abort-on-drift,
   claim+consume-exactly-one, no-colonizer refuse, owned-plate refuse with
   the gizmo unspent, rock/ring/occupied cell vetoes, transit ship refuse,
   foreign-owner refuse, the full popup id matrix); test_popuplaw_tpf2d's
   "ship cells out of domain" pin replaced with the ported branch's id set.
7. input_surface_audit --bump: DEAD AFFORDANCES 4 -> 0.

### Honest residues (do not treat as closed)
- Refit's ship-design-window relay after 0x3d8b0: UNRECOVERED. The port runs
  the shared leave-orbit leg only; named in the dispatch comment.
- Invade: the button is OFFERED per the vendor predicate but its confirm
  dialog's resolution leg (0x3d93d) is unrecovered and the invasion
  resolution model (capture check 0x39a00) does not exist in the port. It is
  a visible, honest no-op, NOT a silent mapping onto the aggregate invasion.
- The +0x67 day stamp at 0x3b0b3 is not modelled (the Surface-Mega-Shield
  chain that reads it is unmodelled in the port).
- The popup's ship identity is captured at popup-build time (the vendor
  re-resolves +0xab at commit time via 0x396cc). If the ship leaves orbit
  between the popup and the click, the commit re-resolves through
  fleetRowAt/orbiters() and refuses. Named, low-stakes.

### MUTATION TESTING + one latent defect the mutations EXPOSED (not planned)
Five mutations, each killed by named tests, tree restored after each:
  M1 gizmo consume removed (colonizer never spent) -> 4 failures
     (create_colony_claims_and_consumes / needs_a_colonizer /
      foreign_owner_refuses designFilled checks).
  M2 the D46 arrival auto-claim RESTORED -> 3 failures
     (shiporder_arrival_never_claims x2 assertions,
      shiporder_marches_one_lane_per_turn).
  M3 the HOLD guard removed (see below) -> player_ship_holds_and_never_claims.
  M4 the HOLD-ship erase guard removed -> the same test's fleet().size() pin.
  M5 Create Colony offered unconditionally -> 14 failures across
     create_colony_popup_id_set_t631 + popup_ids_occupied_tpf2d.

THE DEFECT M2/M3 EXPOSED (fixed this iteration, beyond the plan): the
aggregate claim loop in expansionPhase claimed for ANY unordered record in
fleet_, including a HUMAN one, and then erased it. Until now no port path
could put a human ship in fleet_ without an order (the launch loop skips
kPlayer at campaign.cpp:3017, and shipLeaveOrbit was only reachable from
issueShipOrder, which re-stamps orderTarget). The NEW Leave Orbit button
(0x3d8b0, ported this iteration) calls shipLeaveOrbit directly, which puts a
human ship in fleet_ with orderTarget -1 — so pressing Leave Orbit would have
handed the player a free COLONY at the star it was orbiting AND then deleted
the ship. That is the D46 violation returning through a second door. Fix:
the HOLD law (FUN_00040178 0x401ae cmp owner,player / 0x401b0 jne chooser
0x402c4 / 0x401c4-0x401c8 order := 0 HOLD, autoplay flag ds:0x10ba4 == 0 in
317/317 saves — the same disasm t631-FREEPLANET already cites) applied to
BOTH the aggregate claim loop and its erase: a human unordered record neither
claims nor is erased; the AI's aggregate claim is untouched (its launch IS the
chooser 0x4105c product). The stale pin player_arrival_claim_still_works_t631
asserted the refuted behaviour ("a player ship fed to fleet_ still claims") —
it was the same misreading as d665f08f, written in the t631-FREEPLANET
iteration; it is now player_ship_holds_and_never_claims_t631, pinning HOLD
plus the AI's unchanged aggregate claim.
LESSON (worth keeping): mutation testing the NEW laws re-tested an OLD
assumption in a neighbouring file and found a second route to the same bug
class. When a new affordance makes a previously-unreachable state reachable,
grep every consumer of that state for behaviour the old reachability was
silently protecting.
