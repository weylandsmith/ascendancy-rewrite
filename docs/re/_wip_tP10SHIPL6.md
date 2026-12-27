# tP10-SHIPCMD-L6 — THE WEAPON-TARGET TRIGGER CHAIN (D48 L6, D46 TRIGGER leg)

Task: STATE.md NEXT tP10-SHIPCMD-L6. User law D48 item L6: after selecting a
WEAPON SYSTEM row in the L2 ship pane, clicking a targetable object issues an
attack order. D46 required the TRIGGER, not just the resolver.

Method: decode from SAVE runtime bytes (scripts/tP10SHIPL2_decode.py,
save 49.sav H=0x88 P0=0x1bf450 — the restored image is corrupted across this
page, tNOTATION-1). Capture of BatModeWnd msgs is REFUTED (t299/t306/t322), so
every leg is cited statically, same epistemic status the L2/L4 legs were
accepted at.

WINDOW-ROLE NOTE (settles a naming ambiguity in _wip_tP10SHIPL2_F2/_wip_tP10SHIPL4):
the msg-post helper 0x56ca4 is called as (eax = SENDER record DS 0x7a35c,
ebx = msg id, ecx = ACTION byte, edx = DESTINATION window, push = one arg).
The handler receives: esi = the pushed pointer arg, byte [esp+0x84] = the ecx
action, ebp = the receiving window record. Proof: the L4 commit posts
ecx=5 + push &[win+0x1d0a] (0x1b122..0x1b148) and the consumer reads
`cmp byte [esp+0x84],5` (0x1638f) and the float triple from [esi] (0x1639c).
So the MAP window (BatModeWnd, msg handler 0x1aef8, mode byte +0xb7, hovered
clip +0xaf, armed clip +0xb3) posts to the GAME/RAIL window (the one whose
handler spans 0x15b5a..0x1641f: pane mode +0xb9, selected-object KIND byte
+0xab, object record +0xac, selected-system flag +0xb0, selected-system row
record +0xb1, child +0xbb). Their same-numbered fields are DIFFERENT FIELDS of
different classes; do not conflate them.

## F1 (MEASURED) — THE TRIGGER: A TARGETABLE SYSTEM ROW PUTS THE MAP INTO MODE 1.
Rail msg 0x1c01 mode-2 arm (runtime 0x16019..0x16180, _wip_tP10SHIPL2_F2 F4
corrected here):
  0x16033 design = cidx*0x6a + DS 0x7650c ; dx = [design+0x33] (the flag word)
  0x16044 PASSIVE (0x80) set -> ret -1                       (PREDICATE, F2)
  0x16058 TOGGLEABLE (0x20) set -> 0x49e78(ship,rowrec) + self-relay 0x1c01
  0x16076 ELSE [win+0xb0]:=1 ; [win+0xb1]:=rowrec   (SELECTED-SYSTEM STORE)
  0x16083 al = flags & 0x40 ; 0x1608c `test eax,eax; je 0x16147`
*** CORRECTION TO _wip_tP10SHIPL2_F2 F4 (it had this branch INVERTED): ***
  flags & 0x40 == 0  (TARGETABLE — weapons read 0x0007, gizmos.md §1)
      -> 0x16147: posts msg 0x51 (ecx=0, push [[win+0xbb]+0x41]) and repaints
         WITHOUT clearing [win+0xb0]/[win+0xb1] and WITHOUT changing the pane
         mode -> the selected system row STAYS selected.
      -> the map's msg-0x51 arm 0x1b7dd: `mov byte [ebp+0xb7],1` = MAP MODE 1
         = TARGET-SELECT MODE (0x1b7dd..0x1b7ec, the arm F6 already mapped).
  flags & 0x40 != 0 (bit 0x40 SET — NOT the "NOTARGET" reading F2 assumed;
      weapons do NOT have it) -> 0x16094..0x1611b writes the REQUEST BLOCK into
      the ship record [ship+0x62]=1 armed, [ship+0x63]=rowrec, [ship+0x67]=5,
      +0x68.. the 0x28-byte stack struct, THEN 0x1611b clears
      [win+0xb0]/[win+0xb1], 0x1612c sets pane mode 1 (object list) and
      repaints. So the bit-0x40 gizmos are the FIRE-IMMEDIATELY-WITHOUT-A-
      TARGET family; the targetable ones are the ones that arm the map.
  => TRIGGER (D46) FOR L6 IS RECOVERED. It is a two-click, two-window chain:
     rail row click -> msg 0x51 -> map mode 1; then the MAP click resolves it.

## F2 (MEASURED) — THE MAP CLICK IN MODE 1 = THE WEAPON-TARGET POST.
Map msg-4 (click) arm 0x1b070 -> clip != 0 -> dispatcher 0x1b91c (ecx=1).
Mode-1 arm 0x1b953..0x1b9e9 (runtime bytes):
  0x1b962 edi = hovered clip [win+0xaf] ; bh = byte[clip] = CLIP KIND
  0x1b96a..0x1b984 ACTION MAP: kind 2 (SHIP clip) -> al=3 ; kind 1 (PLANET
      clip, `cmp bh,ah` against mode 1) -> al=2 ; kind 3 (LANE clip) -> al=4.
  0x1b987..0x1b9a6 posts msg 0x322: ecx=al (the action), push [clip+1] (the
      OBJECT RECORD), edx = [[win+0xab]+0x41] (the destination window).
      *** NO OWNER/VALIDITY GATE IN THE MAP: any clip kind posts. The
      targetability PREDICATE lives in the consumer (F3). ***
  0x1b9ab `cmp eax,-1` — THE CONSUMER'S RETURN IS THE ACCEPT SIGNAL:
      accepted (-1) -> 0x1b9b4 [win+0xb7]:=0 (LEAVES TARGET MODE), 0x1b9c7
      posts msg 0x326 with the SAME ecx/pushed-object, 0x1b9df [win+0xb3]:=0.
      NOT accepted -> mode 1 STAYS ARMED (the player may click another target)
      and no 0x326 is posted.
  ebp stays 0 on this path, so the 0x1bb1f tail (the [win+0xb3] msg-0x320
  relay) is SKIPPED — the L4-mode kind arms are the 0x1b9ee chain, not this one.
  NOTE the kind arms F-named "kind-1 planet arm 0x1ba45 / kind-3 lane arm
  0x1bad3" belong to the mode-2/3 chain (post 0x326 with ecx=2/ecx=4 directly,
  no 0x322 pre-check) — they are the MOVE-TO-TARGET arms, not the weapon arm.

## F3 (MEASURED) — THE CONSUMER: msg 0x322 = THE ORDER REQUEST, msg 0x326 = THE
## ORDER COMMIT. Handler 0x162ac tree (condition codes re-read: after
## `cmp dx,0x322` the CF is already consumed by the first `jb`, so the second
## `jbe` fires ONLY on equality): 0x322 -> 0x15baa; 0x323 -> 0x1573b (the
## DEFAULT arm, 0x163e4 falls through); 0x324 -> 0x158c0; 0x325 -> 0x158f3;
## dx > 0x325 (which is how 0x326 arrives) -> 0x162ce; <0x322 -> 0x163f4 ->
## {0xd -> 0x158a7, 0x320 -> 0x15b5a, 1 -> 0x15758, else 0x1573b}.
### msg 0x322 ARM 0x15baa (the REQUEST — writes [ship+0x62..] and kicks):
  0x15bac bh = [win+0xab] (the rail's selected-object KIND);
  0x15bb8 `cmp bh,3; jne 0x15cdb`  *** PREDICATE: a SHIP must be selected in
      the rail (kind 3 = ship, set by the row click 0x15f2e) — else the
      request is dropped at 0x15cdb. ***
  0x15bc1 `cmp byte [esp+0x84],0; jne 0x15c14` — action 0 (the plain
      empty-click relay) takes the 0x15cdb cancel path.
  0x15c14 BUILDS THE REQUEST BLOCK on the stack at esp+0x50 (0x28 bytes, the
      coordinate slots zeroed first at 0x15c18..0x15c31):
      [esp+0x50] = 1                    (the ARMED byte)
      [esp+0x51] = [win+0xb1]           (THE SELECTED SYSTEM ROW RECORD)
      [esp+0x55] = SUB-ACTION, from the incoming action al=[esp+0x84]:
          al==3 (SHIP clip)  -> 0x15bdd: if bl(1)==[win+0xb0] -> 0 ; else 0x15bf4 -> 0
          al==2 (PLANET clip)-> 0x15bd0: 1
          al==4 (LANE clip)  -> 0x15c00: if 1==[win+0xb0] -> 2 ; else NO OVERRIDE
          al>4 / other       -> 5 (the 0x15c3e default)
      [esp+0x56] = esi (THE CLICKED TARGET OBJECT RECORD)
  0x15c63 STORES THE BLOCK into the ship record [win+0xac]:
      [ship+0x62]=armed byte, [ship+0x63]=system row record,
      [ship+0x66]=target object, [ship+0x67]=sub-action,
      +0x68 dword, +0x6c/+0x70/+0x74 triple, +0x78/+0x7c/+0x80 triple,
      [ship+0x84] = esp+0x72 — THE SAME SLOT MAP as the L4 common tail 0x15d8f.
  0x15cc5 call 0x49f28(ship, edx=0)  *** THE SHIP-UPDATE KICK ***
  0x15cd0 `test byte [ship+0x84],1` -> SET: 0x15d25 eax=-1 (ACCEPTED);
      clear: 0x15d2a eax=0 (REFUSED). THE ACCEPT PREDICATE IS A BIT THE KICK
      SETS ON THE SHIP RECORD, NOT A RANGE CHECK IN THE UI.
  0x15cdb (the drop path) re-tests `[win+0xab]==2 && action==3` -> 0x15cee
      copies [win+0xb1] into [ship+0x6b..0x73] (3 dwords) + kick 0x39c10 +
      `test byte [ship+0x73],1` -> -1. That is the PLANET-pane (kind 2)
      variant, NOT the weapon path.
### msg 0x326 ARM 0x162ce (the COMMIT, posted by the map ONLY after a -1):
  cl = [win+0xab]; cl!=3 -> 0x15e43 (the kind-2/other arms).
  cl==3 -> 0x1632f zeroes the coord slots, dl=2, [esp]=2,
      0x1636a [ship+0x5d] := 0            (ORDER STATE CLEARED FIRST)
      dh = [win+0xb0] (the selected-system flag from 0x16076 — STILL SET,
      because the targetable branch 0x16147 never cleared it):
        dh != 0 -> 0x15e23 (NO order-state write; pane mode := 1 at 0x15e7e,
                     repaint, return) *** A SYSTEM IS STILL SELECTED, SO THE
                     VENDOR DOES NOT WRITE THE MOVEMENT ORDER ***
        dh == 0 -> al = the action:
            al==5 -> 0x1638f THE L4 POINT ORDER ([ship+0x5d]:=7, target 0)
            else  -> 0x15d36 `cmp al,dl` (dl==2):
                al==2 (PLANET target) -> [ship+0x5d]:=3, [ship+0x5e]:=target
                al==4 (LANE target)   -> 0x15d59 [ship+0x5d]:=1,
                     [ship+0x5e] = ([target]==DS 0x43504 ? [target+4] :
                     [target]) — the lane's star resolution
                al==3 (SHIP target)   -> falls through with [ship+0x5d]=0
  BOTH paths then fall into the L4 common tail 0x15d8f (the same slot map +
  the 0x49f28 kick), and 0x15e02/0x15e21/0x15e23 -> 0x15e7e sets the rail pane
  mode [win+0xb9]:=1 (back to the OBJECT LIST) + repaint + 0x17224(child).

## F4 (THE SYNTHESIS — WHAT THE VENDOR ACTUALLY DOES FOR L6)
WEAPON ROW -> TARGET -> ATTACK ORDER is TWO WRITES, and the movement-order
field is only one of them:
  (a) THE WEAPON REQUEST is written by msg 0x322 (0x15c63): [ship+0x62]:=1
      armed, [ship+0x63]:=the selected gizmo row record, [ship+0x66]:=the
      clicked target, [ship+0x67]:=sub-action (0 vs SHIP, 1 vs PLANET, 2 vs
      LANE). The kick 0x49f28 decides acceptance via [ship+0x84] bit 0.
  (b) THE MOVEMENT ORDER (state 3 = goto-target / state 1 = goto-lane-star)
      is written by the FOLLOW-UP msg 0x326 — and ONLY WHEN NO SYSTEM ROW IS
      SELECTED ([win+0xb0]==0). With a weapon row selected (0x16076 set
      [win+0xb0]=1 and the targetable branch kept it), 0x15e23 SKIPS the
      movement write: firing at something does NOT retarget the ship's
      movement. That is a player-visible law, not a detail.
  (c) The map leaves target mode ONLY on acceptance (0x1b9ab cmp eax,-1), so a
      refused shot leaves the crosshair armed — retry without re-clicking the
      system row.
  (d) After a commit the rail returns to the OBJECT LIST (0x15e7e mode:=1).
## F5 (MEASURED) — THE KICK 0x49f28 IS A DISPATCH ON THE ARMED BYTE, AND THE
## ACCEPT VALUE IS A RANGE/GEOMETRY RESULT, NOT A PERMISSION.
  49f2c cl = [ship+0x62]  (the ARMED byte the UI writes)
  cl == 0 -> call 0x49f54(eax=ship, edx=0)   (the MOVEMENT path)
  cl == 1 -> call 0x4a360(eax=ship)          (THE TARGET-REQUEST path)
  49f4a   [ship+0x84] := eax                 *** THE ACCEPT WORD ***
  So the UI's `test byte [ship+0x84], 1` at 0x15cd0 reads back what 0x4a360
  returned. The 0x15dfb consumer (the movement-commit path) tests bit 8.
  fn 0x49f54 (the movement leg, read 0x49f54..0x4a1f0 — it is the same
  geometry helper both arms share):
    0x49f63 PREDICATE: [ship+0x58] must be 4 (the ship's position KIND —
      4 = free/flying; see _wip_tP10SHIPORDERG kind census) else assert 0x309.
    SUB-ACTION DISPATCH ON [ship+0x67] (0x49f8e):
      3 -> dest triple = [ship+0x6c]/+0x70/+0x74   (the L4 POINT TRIPLE)
      1 -> dest triple = [[ship+0x68]+0/+4/+8]     (TARGET OBJECT POSITION)
      2 -> dest triple = [[ship+0x68]+0x14/+18/+1c] (THE LANE'S FAR END)
           + 0x49ff2 EXTRA TEST: if [ship+0x59] == [[ship+0x68]] (the lane's
             ORIGIN star == the ship's current star) the dest becomes
             [[ship+0x68]+8/+c/+10] = the lane's NEAR end instead.
             *** THE REVERSAL LAW: clicking the lane you are standing on
             targets the other end. ***
      other -> 0x4a016 ebx=0 -> 0x4a342 (bail)
    RANGE MATH (0x4a021..0x4a161): delta = dest - [ship+0x9e/+0xa2/+0xa6];
    dist = sqrt(dx^2+dy^2+dz^2) * [DS 0x25ff]; clamped to >= 1 by
    ceil((dist+1) * [ship+0x10] / [ship+0x1c]) compared with [ship+0x88]
    (the per-turn MOVE allowance), and bit 8 is set in the result when
    `fcomp` at 0x4a152 says EQUAL (i.e. the target is exactly reachable in
    the ship's move this turn). THE BIT-0 ACCEPTANCE SEMANTICS OF 0x4a360
    ARE STILL UNREAD — 0x4a360 is the target-request leg, the next probe.

## F6 (MEASURED) — fn 0x4a360: THE WEAPON-REQUEST RESOLVER AND ITS CHARGE GATE.
  4a365 ecx = [ship+0x63] = THE SELECTED GIZMO ROW RECORD (what the rail row
      click stored at 0x1607d — the same pointer, so the request IS "fire the
      system row you selected").
  4a368..0x4a373 edi = cidx*0x6a + DS 0x7650c (the gizmo DESIGN record, the
      same table F1 uses); ebp = [design+0x42] (a design flag word — nonzero
      means the gizmo is a CHARGING/limited-use type).
  4a37f..0x4a389 edi = [rowrec+1] (the slot's CHARGES word); ==0 -> esi=0 ->
      0x4a394 `cmp esi,-1; jne 0x4a3cb` RETURNS ebx=0 = *** REFUSED: THE SLOT
      IS OUT OF CHARGES *** (a dead slot never fires and the map stays armed).
      edx==1 -> `dec word [rowrec+1]` (the CHARGE SPEND happens on the caller
      that passes edx=1 — the per-turn fire pass, NOT the UI kick, which
      passes edx=0 from 0x15cc5).
  SUB-ACTION DISPATCH ON [ship+0x67] (0x4a399), the return value IS
  [ship+0x84] (0x49f4a) — the value the UI tests bit 0 of for ACCEPTANCE:
    0 -> 0x4b8e4  TARGET = SHIP
    1 -> 0x4c794  TARGET = PLANET
    2 -> 0x4ca50  TARGET = LANE
    5 -> 0x4cd90  (no target — the bit-0x40 fire-without-target family, F1)
    other -> ebx stays 0 (refused)

## F7 (MEASURED) — fn 0x4b8e4: THE SHIP-TARGET PREDICATE (sub-action 0).
  4b8ff eax = [ship+0x63] (row record) -> 0x4b937 gizmo cidx -> design DS
      0x7650c + cidx*0x6a (edi).
  4b94b PREDICATE 1 (RANGE CAP): eax = [design+0x36], edx = [ship+0x88];
      design cap <= ship cap -> [esp+0x4d4] = [design+0x36] (the range used
      below); design cap > [ship+0x88] -> ebx=0 REFUSED at 0x4b961.
  4b96a PREDICATE 2 (TARGET PRESENT): esi = [ship+0x68]; 0 -> assert 0xad.
  4b982 PREDICATE 3 (BOTH IN SPACE): [ship+0x58] == 4 AND [target+0x58] == 4
      (the position KIND, same field the movement leg 0x49f63 asserts) —
      else 0x4bad2 (the not-in-range/not-legal exit).
  4b997 PREDICATE 4 (SAME STAR SYSTEM): [ship+0x59] == [target+0x59] — THE
      SHIP AND THE TARGET MUST ORBIT THE SAME STAR. *** This is the vendor's
      "can I shoot it" rule, and it is a SYSTEM test, not a distance test. ***
  4b9a3 PREDICATE 5: [design+0x3a] == 0 -> 0x4bad4 (no-range-type branch:
      weapons with a zero word there skip the distance maths entirely); else
      0x4b9ad.. computes the target-ship delta from the 0x9e triples (the same
      float triple the movement leg uses) and compares against the range cap.
  => L6'S FULL VENDOR CHAIN, EVERY LINK CITED:
     TRIGGER   rail row click 0x16076 (store system) + 0x16147 (targetable ->
               msg 0x51) -> map msg-0x51 arm 0x1b7dd mode:=1
     TRIGGER   map click msg 4 -> 0x1b070 -> dispatcher 0x1b91c mode-1 arm
               0x1b953 -> action map (kind2->3 ship, kind1->2 planet, kind3->4
               lane) -> POST msg 0x322 (0x1b9a3)
     PREDICATE consumer 0x15baa: [win+0xab]==3 (a ship is selected in the rail)
               + action != 0; writes the armed block; kick 0x49f28 -> 0x4a360
               (charges != 0, then the per-target validator 0x4b8e4/0x4c794/
               0x4ca50); return -> [ship+0x84], bit 0 tested at 0x15cd0
     EFFECT    accepted (-1) -> map 0x1b9ab leaves mode 1 + posts 0x326 (which,
               WITH a system selected, writes NO movement order — 0x15e23) and
               the rail returns to the object list; refused -> mode 1 STAYS
               armed so the player can click another target.
  *** CORRECTION TO THE STATE.md ASSIGNMENT (and to _wip_tP10SHIPL4 F5b's
  framing): the weapon attack order is NOT the [ship+0x5d]:=3 write. That
  write (0x15d4a) is the MOVE-TO-TARGET order and it fires on the follow-up
  msg 0x326 ONLY WHEN [win+0xb0]==0, i.e. when NO system row is selected.
  Clicking an enemy with a weapon row selected writes the ARMED REQUEST BLOCK
  [ship+0x62]=1 / [ship+0x63]=row record / [ship+0x66]=target / [ship+0x67]=0
  and moves nothing. Clicking the same enemy with NO system selected writes
  order-state 3 (goto that target). D46's role confusion was in the vendor
  reading, not the port: 0x15d4a is a RESOLVER of the movement order, and the
  L6 trigger terminates in 0x15c63, a different resolver. ***

  ## F8 (MEASURED) — WHO SPENDS THE CHARGE: the UI-side caller 0x16de8, NOT a
## per-turn pass. `call 0x49f28` call-site census (all 13, runtime-byte scan):
  0x15cc5 (msg-0x322 arm, edx=0)   0x15df0 (the 0x326 commit tail, edx=0)
  0x16de8 *** edx := 1 ***         0x16ee1 (edx=0)   0x25569 (edx=1)
  0x415c5, 0x4240a, 0x4247f, 0x433ba, 0x4342f, 0x438af, 0x439c9, 0x4a5f1
  (all edx:=0 or xor edx,edx — the AI/turn-engine arms).
  fn 0x16de8 (rail-window family, same window as the row-click handler):
    0x16dee `cmp byte [win+0xab],3; jne ret`  *** RAIL SELECTION MUST BE A SHIP ***
    0x16df7 edx := 1 ; 0x16dfc eax := [win+0xac] (the selected ship record)
    0x16e02 call 0x49f28  -> [ship+0x62]==1 -> 0x4a360(edx=1) ->
    0x4a38b `dec word [rowrec+1]` THE CHARGE SPEND.
  So the charge is spent by a rail-window action with a ship selected, NOT by
  the turn engine, and NOT by the map click (0x15cc5 passes edx=0). The AI
  arms 0x415c5/0x4240a/... all pass edx=0 too — they only VALIDATE.
  0x25569 (edx=1, the caller right after `call 0x41260` = the AI order issuer)
  is the AI's spend site. [the 0x16de8 caller chain — which msg id reaches it —
  is NOT traced this iteration: NAMED OPEN.]

## F9 (MEASURED) — THE ORDER-STATE-3 CONSUMER 0x41bb3 (the switch case-3 arm
## of the order-state table 0x200694; the leg STATE.md's assignment asked for).
Clean linear disassembly 0x41bb3..0x41c52 (the state-3 arm of the [ship+0x5d]
switch; case arms 1->0x419cf 2->0x41cc6 3->HERE 4/5/6->0x41ded 7->0x41c56):
  0x41bb3 edx := [DS 0x7458e] (the CURRENT race byte); eax := [ship+0x54]>>16
          (the ship's OWNER halfword); `cmp eax,edx; je` else ASSERT 0x9a6 —
          *** THIS ARM ONLY EVER RUNS FOR THE CURRENT PLAYER'S SHIPS. The AI
          never takes the order-state-3 path. ***
  0x41bd6 cl := [ship+0x58] (the KIND byte, NOT the order byte):
    kind == 3 (orbiting, ships.md two-state model):
      0x41bde ASSERTS [ship+0x59] == [ship+0x5e] (0x9aa) — the ship's parent
        star MUST equal the order target when state 3 is consumed;
      0x41bff [ship+0x5d] := 0  ORDER CLEARED (arrival completion);
      0x41bf7 if ([DS 0x7e582]>>16) != 0x10 posts msg 0x10 (ecx=[ship+0x5e]
        the star, ebx=the ship) to COSMOSWnd DS 0x7a35c — an ARRIVAL NOTIFICATION.
    kind == 4 (in free space): 0x41c2f RE-ARMS THE MARCH — [ship+0x62]:=0,
      [ship+0x63]:=0, [ship+0x68]:=[ship+0x5e] (the target OBJECT pointer moves
      into the request block's target slot), [ship+0x67]:=1 (sub-action 1 =
      the TARGET-POSITION triple leg of the movement fn 0x49f54 F5), and
      0x41c4b/0x41c4e write 3 + the ship pointer into the march-queue entry
      at [esp+0x394]. THE SHIP KEEPS MARCHING TOWARD THE ORDER TARGET.
    any other kind: 0x41c26 [ship+0x5d] := 0 (order dropped).
  => ORDER STATE 3 IS A MOVE-TO-TARGET ORDER THAT RE-ARMS ITSELF EACH TURN
  until the ship arrives (kind flips to 3 at the target's star), where it
  clears and announces. It is NOT an attack state. This settles the
  assignment's open question ("read the state-3 arm for what the
  weapon-target order DOES per turn"): the weapon-target order does NOT live
  in [ship+0x5d] at all — see F7's CORRECTION. The [ship+0x62..] REQUEST
  BLOCK is the attack carrier, and the per-turn fire pass is the 0x4a360
  edx=1 caller family (F8), not the order-state switch.

OPEN, NAMED (do not fill in from imagination):
  - The per-turn FIRE pass: which caller invokes 0x4a360 with edx=1 (the
   charge-spending call at 0x4a38b). Not traced this iteration — the combat
   turn loop owns it (OQ-010 territory, docs/re/combat*.md).
  - fn 0x4c794 (planet target) and 0x4ca50 (lane target) bodies: unread. The
   ship-target predicate 0x4b8e4 is fully read (F7); the planet/lane variants
   are the same shape with a different validator.
  - msg 0x323 has NO arm (F3 correction: it falls to the default 0x1573b);
    the `mov ebx,0x323` callers, if any exist, hit the default — no open
    question remains there.
  - Whether [win+0xb0] is ever cleared between shots other than 0x1611b /
   0x15b5a / 0x15e8a — the msg 0x320 arm 0x15b5a clears it (mode reset).
  - [design+0x36] / [design+0x3a] field NAMES (weapon range cap / range-type
   word): the offsets are measured, the gizmos.md name mapping for +0x36 is
   NOT yet confirmed against the extracted gizmo table.

## F10 (MEASURED, PORT ITERATION 2026-12-26) — THE COMMIT TAIL'S DEAD WRITE,
## THE POST-COMMIT STATE CLEAR, AND THE +0x36/+0x3a ROLE CORRECTION.
Runtime bytes (save 49.sav H=0x88 P0=0x1bf450, scripts/tP10SHIPL2_decode.py):
  0x15e23 (the msg-0x326 commit arm WITH a system row still selected) builds
  a 0x28-byte block on the STACK ([esp]=1, [esp+1]=[win+0xb1], [esp+5]=0,
  [esp+6]=[win+0xac]) and then `jmp 0x15e7c` — it SKIPS the 0x15d8f common
  tail that stores the block into the ship and kicks 0x49f28. THE STACK BLOCK
  IS DISCARDED. F7's "NO order-state write" is confirmed at the byte level:
  with a weapon row selected the commit writes NOTHING to the ship record.
  0x15e43 (the kind!=3 fall-through) asserts cl==2 ([esp+0x84]==3) and
  asserts again — a dead arm for the ship path.
  0x15e7c..0x15e9b THE POST-COMMIT CLEAR (every msg-0x326 path lands here):
  [win+0xb9]:=1 (pane -> OBJECT LIST), call 0x16cf0 (repaint), [win+0xb0]:=0
  and [win+0xb1]:=0 (the SELECTED-SYSTEM store is cleared). [win+0xaf] (the
  selected OBJECT) is NOT touched — the ship stays selected after a commit.
  => PORT LAW: an ACCEPTED attack drops the armed system-row selection and
  returns the pane to the object list, and KEEPS the ship selected.
  FIELD-ROLE CORRECTION to F7 (binding for the port): PREDICATE 1 at 0x4b94b
  reads [design+0x36] against [ship+0x88]. +0x36 is the gizmo POWER COST
  (gizmos.txt col 2; shipsim.h SimDesign::power = +0x36; the handler-1
  affordability gate 0x4c7c9 reads the SAME pair: affordable := design[+0x36]
  <= power), NOT a range cap. The RANGE is [design+0x3a] (PREDICATE 5 at
  0x4b9a3: `cmp dword [edi+0x3a],0 / je 0x4bad4` skips the distance maths —
  the same range==0-unlimited leg shipsim.cpp gunEngageFlag already cites at
  0x4baae with limit = design[+0x3a]<<5). F7's "(RANGE CAP)" label on +0x36
  is wrong; the gate ORDER is: affordability -> target non-null -> both
  kind-4 -> same star -> range-type/range maths.

## F11 (MEASURED, PORT ITERATION) — THE 0x326 COMMIT ARM HEAD, AND THE
## DEAD al==3 PATH (closes F3's "al==3 falls through with [ship+0x5d]=0").
0x1632f (msg-0x326 arm, cl==3 ship kind, runtime bytes save 49.sav):
  0x16331..0x1635b zero the 0x28-byte stack block's coordinate slots;
  dl:=2, [esp]:=2; 0x16364 eax=[win+0xac];
  0x1636a `mov byte [eax+0x5d],0` — THE MOVEMENT-ORDER CLEAR IS
  UNCONDITIONAL ON EVERY SHIP-KIND 0x326 COMMIT (both the dh!=0 weapon path
  and the dh==0 move path pass through it). *** PLAYER-VISIBLE LAW: an
  ACCEPTED weapon commit CANCELS the ship's pending movement order. ***
  (The map posts 0x326 only after acceptance — F2 — so this clear only ever
  runs on accepted commits.)
  Then dh=[win+0xb0]: dh!=0 -> 0x15e23 (the F10 dead stack block + pane
  clear); dh==0 -> al dispatch: al==5 -> 0x1638f point order; al==2 ->
  state-3 move-to-planet; al==4 -> state-1 lane move; al==3 (SHIP target, NO
  system selected) falls to the 0x15d8f tail with [esp]=2 — the armed byte
  would be 2, not 1 — and [esp+6] left at the zeroed slot (target 0). THE
  PATH IS DEAD IN PRACTICE: mode 1 (the only publisher of a kind-3/action-3
  0x322 pair, 0x1b953->0x1b9a3) is entered ONLY by 0x1b7dd, which is reached
  ONLY by the msg-0x51 arm 0x16147, which runs ONLY after 0x16076 set
  [win+0xb0]=1; nothing clears +0xb0 while mode 1 is armed (0x15b5a clears
  the mode WITH it). So dh==0 && al==3 never co-occur — F3's "al==3 falls
  through" line is the dead-arm reading, now closed.

## F12 (MEASURED, tP10-SHIPL6-FIRE) — WHO REACHES THE SPEND CALLER 0x16de8:
## ALL THREE CALLERS ARE UI-COMMIT SITES, AND THE AI SPEND IS COUPLED TO
## ORDER ISSUANCE, NOT TO A TURN PASS. (instrument
## scripts/tP10SHIPL6FIRE_scan.py xref; runtime bytes of save 49.sav, H=0x88,
## P0=0x1bf450 — the restored image is unusable here per tNOTATION-1.)
  E8-rel32 census over the whole code span 0x14bb0..0x82bb0 for target 0x16de8:
  EXACTLY THREE call sites, no u32 table entry anywhere in the image points at
  0x16de8 (so it is never a vtable/msg-table target).
    (a) 0x1b8e3  BatModeWnd msg-id dispatch, arm reached for msg id >= 2 and
        != 3 and != 4, GATED by `cmp byte [ebp+0xb7],4; jne 0x1b8e8` (0x1b8d2)
        — i.e. WINDOW MODE 4 ONLY. eax=[win+0xab] (the selected record),
        edx=0 (0x16de8 overwrites edx itself, see (d)). After the call,
        0x1b8e8..0x1b902 posts msg 0xffffffff to the core (0x56434,
        [win+0x41]) then 0x1d17c + 0x336b4 (the repaint pair).
        THE MSG TREE IS A BINARY SEARCH, NOT A JUMP TABLE (measured: no
        indirect jump and no u32 table anywhere reaches the arms 0x1af2a..
        0x1b8c2 — the dispatch is the cmp dx / jb-jbe tree rooted at 0x1af2a:
        dx<3 -> 0x1b8c2 {dx<1 -> default 0x1af4e; dx==1 -> 0x1b017; else the
        mode-4 arm 0x1b8d2}; dx==3 -> 0x1afe1; dx==4 -> 0x1b070 (the map
        click, F2); dx>4 -> the 0x50/0x51/0x52../0x54 band).
    (b) 0x1764d  the tail of the [win+0x4f37] switch (0x175dc `al =
        [win+0x4f37]+1; cmp al,0x10; ja 0x175c6` (assert 0xf8) else
        `jmp [eax*4+0x1d66b4]` — a REAL jump table, entries 0x1d6a0c.. ->
        code 0x175bc, 0x174ca, ... reached only through that indirect jump).
        The arm 0x17611..0x17651 loops the [win+0x5032]>>16 entry list calling
        0x176fc per entry, then vtable-call [ebx+0xc](eax=win, edx=1),
        `inc dword [win+0x4f38]`, and ONLY when edi == -1 (success) posts
        assert-id 0x52 to the core and calls 0x16de8(eax=[win+0xab],
        edx=edi=-1 — again edx is overwritten inside the callee).
    (c) 0x16f09  inside fn 0x16e4c (the GROUP-ORDER COMMIT): 0x16e58 loops the
        [win+0xd2] list, per entry `imul design,0x1ee + 0x254e16` ->
        `call 0x41260` (THE AI/GROUP ORDER ISSUER — the same callee the AI
        sweep uses at 0x2554f), stores the result word into [win+ebx*4+0xe8],
        and repeats while the result byte [esp] != 0; then 0x16ecd copies the
        result record into [win+0xab] and: kind==3 -> `call 0x49f28` with
        edx=0 (VALIDATE ONLY); if the loop ended with result == -1 -> 0x16f05
        `call 0x16de8` (THE SPEND).
    (d) fn 0x16de8 ITSELF (0x16de8..0x16e4a): `cmp byte [eax+0xab],3; jne
        0x16e09` (selected kind must be 3 = SHIP) -> `edx=1; eax=[win+0xac]`
        (the selected SHIP record) -> `call 0x49f28`; else kind==2 ->
        `call 0x39c10` with edx=1 (the movement-commit twin); and in BOTH arms
        0x16e22 `mov byte [win+0xab],0` — *** THE SELECTION IS CLEARED. ***
        fn 0x16de8 is therefore "FINISH WITH THIS SELECTED OBJECT": it spends
        the pending request and deselects.
  THE AI CADENCE (0x2547c..0x2559d, the executor sweep that probe 2 asked
  about): per list entry, `call 0x41260` (0x2554f) issues the order and
  returns a KIND BYTE at [esp+0x10]; 0x25580 dispatches on it —
  kind<=1 -> assert 0x8f5; kind==2 -> 0x25570 `edx=1; call 0x39c10` (the MOVE
  commit); kind==3 -> 0x25560 `edx=1; call 0x49f28` (THE WEAPON SPEND). The
  spend is INSIDE the per-entry loop (the loop head 0x2550c/0x2551b is the
  block that follows every arm), so it fires ONCE PER ISSUED ORDER, at issue
  time — there is no per-turn re-fire and no "request block stands, so fire
  again next turn" leg anywhere in this sweep.
*** CONCLUSION (FIRE probe 1+2): THE CHARGE IS SPENT AT ORDER-COMMIT TIME,
    ONCE PER ORDER, BY THE SAME CODE PATH THAT ISSUES/CLEARS THE ORDER — NOT
    BY A TURN-EDGE PASS. The vendor has no per-turn weapon cadence for a
    standing request block: the request block [ship+0x62..] is written by the
    click (F3), validated by 0x4a360(edx=0), and the charge word [rowrec+1]
    decrements only when a commit path calls 0x49f28 with edx=1 — the AI at
    issue time (0x25560), the UI at finish-with-the-selected-ship (0x16de8 via
    0x1b8e3 / 0x1764d / 0x16f09). ***

## F13 (MEASURED, tP10-SHIPL6-FIRE) — THE CHARGE SPEND IS UNIQUE AND THE
## PER-TURN WEAPON PASS NEVER SPENDS. Closes F9's first open item.
  BYTE-EXACT CENSUS over the whole runtime code span [0x14bb0,0x82bb0) for
  every word-decrement form (66 FF /1 all modrm/mod encodings, 66 81 /5
  imm16=1, 66 83 /5 imm8=1): the ONLY instruction in the game that decrements
  a word at displacement +1 is `dec word [ecx+1]` AT 0x4a390 — the edx==1
  leg of 0x4a360 (F6). So there is exactly ONE charge-spend site, and it is
  reached ONLY through the kick 0x49f28 with edx==1 (instrument
  scripts/tP10SHIPL6FIRE_scan.py; the naive capstone linear sweep MISSES this
  site — desync — the byte-pattern census is the sound form).
  THE edx==1 CALLER CENSUS of 0x49f28 (F8's 13-call census, re-read with the
  edx assignment in front of each site) is exactly TWO spend paths:
    (SPEND-A) 0x25569 in fn 0x25400 (the AI ORDER-ISSUING pass; caller
        0x25056 inside the race-turn routine fn 0x249b4, which begins by
        zeroing DS 0x48304 and ends with the per-ship loop 0x2503c..0x25052
        over count [ebp+0x27281]>>16 — a once-per-turn pass). Inside 0x25400:
        loop the race's ship list (stride 0x60 at [race+0xdb5], count
        [race+0x3335]), skip enemy races (race-bit mask DS 0x7458e), per ship
        `call 0x2547c`; inside 0x2547c the per-order loop calls THE ORDER
        ISSUER 0x41260 (0x2554f; its ONLY two callers in the whole program
        are here and the UI group-commit 0x16eb0), reads the returned kind
        byte at [esp+0x10], and 0x25580 dispatches: kind==2 -> 0x25570
        `edx=1; call 0x39c10` (MOVE commit, spends nothing); kind==3 ->
        0x25560 `edx=1; call 0x49f28` -> 0x4a360 SPENDS ONE CHARGE; kind<=1
        -> assert 0x8f5. THE SPEND IS INSIDE THE PER-ORDER LOOP: the AI pays
        the charge AT ORDER-ISSUE TIME, once per issued order. There is NO
        re-fire leg: nothing in this sweep re-calls 0x49f28 for an order that
        merely stands.
    (SPEND-B) fn 0x16de8 (F8): the UI finish-with-the-selected-object helper,
        reached from exactly 3 sites (full E8 census + full-image u32
        table-entry census: ZERO table entries point at it):
          0x1b8e3  BatModeWnd msg-tree arm gated `[win+0xb7]==4` (the
                 ship-DETAIL mode set by 0x17224 — the fn the 0x326 commit
                 tail and the row-click arm both call when entering detail);
                 the arm's tree interval is msg ids 1..2 (the enter/leave
                 broadcast family — msg 1 = enter, msg 2 = leave per
                 research.md's 0x30f40/0x3cb00 propagation pair), so
                 LEAVING THE SHIP-DETAIL PANE spends the pending request of
                 the still-selected ship; then 0x1b8e8 posts msg -1 to the
                 core and repaints. (Walker caveat, named: the msg-id
                 interval walk from head 0x1af0a also routes msg 8 through
                 0x1b87e -> 0x1b232; whether msg 8 can ALSO reach the 0x1b8d2
                 mode-4 arm is WALKER-AMBIGUOUS — the fall-through interval
                 bookkeeping at 0x1b87e/0x1b889 disagrees between two walk
                 variants; msg 1..2 is the sound floor.)
          0x1764d  the [win+0x4f37]-switch arm 0x17611 (jump table
                 [win/DS 0x1d66b4], reached only via the indirect jump
                 0x175eb): sweeps the [win+0x5032]>>16 entry list calling
                 0x176fc per entry, vtable-call [ebx+0xc](edx=1), `inc
                 [win+0x4f38]`, and ONLY on success (edi==-1) posts msg 0x52
                 to the core and calls 0x16de8(eax=[win+0xab]).
          0x16f09  the tail of the GROUP-ORDER COMMIT fn 0x16e4c (callers
                 0x159f9 and 0x15a7e — the msg 0x324/0x325 arms F3, gated on
                 empty selection lists + own-race mask; and 0x16e43 from
                 0x16de8's own tail). 0x16e4c loops the pending-order list
                 calling THE SAME ORDER ISSUER 0x41260 (0x16eb0) per entry,
                 copies the result record into [win+0xab] (0x16ecd movsd),
                 kind==3 -> `call 0x49f28` edx=0 (VALIDATE ONLY at issue),
                 and when the loop's last result was -1 -> 0x16f05/0x16f09
                 `call 0x16de8` — THE SPEND at group-finish.
        fn 0x16de8 itself: kind 3 -> edx=1 kick 0x49f28 (spend); kind 2 ->
        edx=1 call 0x39c10; BOTH arms then `mov byte [win+0xab],0` — the
        spend and the DESELECT are one atomic UI event.
  THE NON-SPEND PATHS (the F8 list re-read at the byte level): the per-turn
  weapon-slot pass 0x4a5c5..0x4a5fc (the loop shipsim.cpp's dispatcher
  already ports) calls 0x49f28 with `xor edx,edx` at 0x4a5ec — THE VENDOR'S
  PER-TURN WEAPON PASS NEVER SPENDS A CHARGE; it validates only (0x4a38b
  `cmp edx,1; jne` skips the dec). Same for 0x15cc5 (the click validator),
  0x15df0 (the 0x326 commit tail), 0x16ee1 (group-commit kind-3 validate)
  and 0x4240a/0x4247f/0x433ba/0x4342f/0x438af/0x439c9/0x4a5f1 (all edx=0 —
  the 0x42xxx/0x43xxx family is the movement-commit family via 0x39c10's
  sibling paths, not a second spend road).
*** FIRE LAW (the cadence answer, MEASURED): A WEAPON CHARGE IS SPENT EXACTLY
    ONCE PER ORDER, AT ORDER-ISSUE TIME — by the AI at 0x25560 inside the
    once-per-turn issue pass, and by the PLAYER at the finish edge (fn
    0x16de8: leaving the ship-detail pane in mode 4, the 0x4f37 switch arm,
    or the group-order commit) — NEVER by the per-turn weapon pass, which
    passes edx=0 and only validates. THE ASSIGNMENT'S "fire at the turn edge"
    READING IS REFUTED for the spend; the D48 ruling (click = the order)
    stands, and the port's click-time request + aggregate once-per-fire
    charge consumption in shipsim.cpp (the 0x4a5f1-leg model, `if (mode==1)
    --slot.use` at shipsim.cpp:608/842) is cadence-equivalent to the vendor
    (one decrement per issued fire) — NO PORT CHANGE SHIPS for the cadence.
    THE RESIDUAL SEAM, NAMED (unchanged, OQ-019-owned): the vendor's
    player-side spend EVENT (leave-detail/group-finish, with the
    deselect-at-0x16e22 coupling) has no port analog because ShipInTransit
    carries no per-slot charge word; the port spends at the aggregate fire,
    the vendor at the UI finish edge — same count, different instant.
