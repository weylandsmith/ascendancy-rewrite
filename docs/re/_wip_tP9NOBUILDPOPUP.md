# _wip_tP9NOBUILDPOPUP — the REPLACEMENT new-ship notice (topics 0x11/0x12)

TASK (STATE.md NEXT ACTION 2026-12-22, ledger P9-NOBUILDPOPUP): the port
faithfully ports the vendor's 0x39117 SKIP of event01 for item 23 but never
ported the REPLACEMENT notice the vendor posts at 0x49c9d/0x49cc2, so the
player gets NO popup where the original shows "Construction of ship "X" is
complete on <planet>." Static RE only — no capture, no rig.

## W1 THE PRODUCER (TRIGGER -> PREDICATE -> POST) [verified runtime bytes]

TRIGGER: the build-completion tail of the item-23 leg calls 0x49c14 (ships.md
S76 W1.1). Function 0x49c14 entry asserts kind in {1,2} and [ship+0x59]!=0.

    0x49c71  cmp BYTE [esi+0x58],1          ; kind 1 = UNDER CONSTRUCTION
    0x49c77  [ship+0x52] := ds:0x12e10      ; birth day (pip-count operand)
    0x49c81  edx = [ship+0x54]>>16          ; ship OWNER
    0x49c84  al  = ds:0x7458e               ; player race
    0x49c8c  cmp edx,eax / jne 0x49cd3      ; PREDICATE 1: player-owned only
    0x49c90  eax = ds:0x7e582>>16
    0x49c98  cmp eax,0x11 / je 0x49cd3      ; PREDICATE 2: mode != 0x11
    0x49c9d  edx := 0x11                    ; TOPIC 17 = event17
    0x49ca4  (kind != 1 branch, i.e. kind 2 = REFIT): same two predicates
    0x49cc2  edx := 0x12                    ; TOPIC 18 = event18
    0x49cc7  eax := 0x7a35c (campaign ctx); ebx := esi (THE SHIP RECORD)
    0x49cce  call 0x55a60                   ; POST
    0x49cd3  BYTE [esi+0x58] := 3           ; kind := 3 ORBIT (AFTER the post)

POST ARGS (0x55a60 writes {u16 edx topic, u32 ebx, u32 ecx} at the FIFO slot):
  topic = 0x11 (new construction) / 0x12 (refit)
  p1 (ebx) = THE SHIP RECORD
  p2 (ecx) = [ship+0x59] — the BUILD PLANET record (ecx survives from 0x49c4e
             `mov ecx,[esi+0x59]`; no intervening ecx write on either leg).
So the ring record is {17|18, ship, build-planet} — the handler reads +2 as
the ship and +6 as the planet (W3), which cross-checks the register trace.

EVIDENCE-ROLE (D46): TRIGGER = the build-completion edge 0x391ba -> 0x49c14
(the same edge the port already models as buildPhase item-23 completion);
PREDICATE = owner==player (0x49c8c) AND mode!=0x11 (0x49c98); RESOLVER = the
ring post 0x49cce; PRESENTATION = topic handler 0x2ad76 + help.txt event17.
The chain terminates in the post, so porting the post is licensed.

MODE GATE NOTE: ds:0x7e582>>16 is the current screen/mode word (the mode
handler writes it at 0x35561, _wip_t315); 0x11 = 17 = the PLANET view. It is
the same guard event01/event15 already carry (_wip_tEVENTS S2.2 gate (2)), and
the port does not model a screen-mode term in its model-layer notice queue —
kept as named residue, NOT invented.

## W2 THE TOPIC -> HANDLER TABLE (the unlock) [verified runtime bytes]

0x2ab04 (the EVENTWIN filler) dispatches with `jmp DWORD cs:[edi+DISP]`,
edi = topic*4. The DISP in the FILE IMAGE (work/ascend_restored.bin) reads
0x15eec and the table there is UNRELOCATED GARBAGE (0xff25, 0x24ff2e00, ...).
The RUNTIME instruction at 0x2ac1e carries disp32 = 0x1e9eec — a GUEST-LINEAR
pointer table. Read from the save's runtime bytes (guest linear X lives at
mem[X+H], H = the BDA header shift — the same law scripts/tP9MUSICPORT_decode.py
uses): instrument scripts/tP9NOBUILD_decode.py, save 57.sav H=0x88 P0=0x1bf450.

    topic -> handler (payload-relative)
      0 -> 0x2ac25    9 -> 0x2af7e   18 -> 0x2ad76
      1 -> 0x2acfa   10 -> 0x2b11f   19 -> 0x2ae52
      2 -> 0x2b0c6   11 -> 0x2b17b   20 -> 0x2ae74
      3..7 -> 0x2ae74 (shared)  12 -> 0x2b17b  21 -> 0x2b2c0
      8 -> 0x2af7e   13 -> 0x2b1c4   22 -> 0x2ac80
                    14 -> 0x2b37a   23 -> 0x2b033
                    15 -> 0x2b271   24 -> 0x2b37a
                    16 -> 0x2adf2   25 -> 0x2b321

*** CORRECTION TO A BANKED LAW (narrow) ***: docs/re/_wip_t631POPUPART.md W2
titled its handler read "THE TOPIC-1 (event01) HANDLER 0x2ad76". The runtime
table says topic 1 -> 0x2acfa, and 0x2ad76 is the handler for TOPICS 17 AND
18 (W5's table in that file, derived by raw disasm, and W9 already carry the
CORRECT mapping — the stale part is W2's header and its "rec[+1] = FORMAT ID
0x1e" note: the 0x2ad76 handler writes 0x0E + player-race at +1, measured
below W6; the fixed 0x1e write is the topic-1 handler's, at 0x2ad3f). The
bytes W2 transcribed are correct; the TOPIC LABEL was wrong. Both handlers
exist and are near-twins (see W3), which is why the text W2 quoted still
matched event17's block. The port's event01 shape slots cite W9 (correct),
so no shipped code was built on the mislabel.

## W3 THE TWO HANDLERS, DIFFERENCED [verified runtime bytes]

Topic 1 -> 0x2acfa (event01 "Construction of %s is complete on %s."):
  edx = rec+2 = the PLANET record; %d = [planet+0x42]-[planet+0x4c] (free pop,
  computed UNCONDITIONALLY — confirms _wip_t631POPUPART W9 against W2's
  "line one only" vision note); %s x2 = planet name [planet+0x24]; the third
  %s = the ITEM NAME from the planitem name table 0x73e40 + 45*id + 0xa with
  id = BYTE[rec+6]; shape slot: records[1]+1 := 0x1e (planitem.shp),
  records[1]+3 := that item id (0x2ad3f/0x2ad4c); win+0xccc := 0x1d
  (planets.shp), win+0xcce := 5*[planet+0x16] + [planet+0x14] (terrain/size,
  the tSYS2-DETAIL law).

Topic 17/18 -> 0x2ad76 (event17 "Construction of ship \"%s\" is complete on
%s." / event18 "Refit of ship \"%s\" ..."):
    0x2ad76 ebx := [win+0xdaf]                 ; the ring record
    0x2ad7c edx := [ebx+6]                     ; ARG2 = BUILD PLANET
    0x2ad83 si = WORD[edx+0x42]                ; pop used
    0x2ad87 ax = WORD[edx+0x4c]                ; pop cap
    0x2ad8b sub esi,eax ; push esi             ; %d = free pop (same law)
    0x2ad8e lea eax,[edx+0x24] ; push eax      ; %s = PLANET NAME
    0x2ad92 ebx := [ebx+2] ; push eax          ; %s = PLANET NAME again
    0x2ad96 lea eax,[ebx+0x34] ; push eax      ; %s = SHIP NAME at ship+0x34
    0x2ad9a push DSL buffer; push dest; call 0x76c79 (sprintf-style: last
            pushed = first param, verified against the 0x2ab30
            sprintf(buf,"event%02d",topic) call shape)
    0x2adad al = BYTE ds:0x7458e (player race); eax += 0xe
    0x2adbc WORD[records[1]+1] := 0x0E + player_race   ; SHAPE LIB = the
                                                       ; RACE SHIP-ART LIB
    0x2adc0 movsx ax, BYTE[ebx+0xaa]           ; SHIP HULL KIND
    0x2adc8 WORD[records[1]+3] := hull kind    ; SHAPE RECORD = hull class
    0x2adcc WORD[win+0xccc] := 0x1d            ; planets.shp
    0x2add5 imul bx, WORD[edx+0x16], 5 ; ax = WORD[edx+0x14]; add
    0x2ade3 WORD[win+0xcce] := 5*terrain + size
  One handler serves BOTH topics because the text comes from help.txt by topic
  name (event17 vs event18); the handler is text-agnostic.

ARG ORDER CROSS-CHECK: pushes in reverse = format args in order, so event17
formats %s=ship name, %s=planet, %s=planet, %d=free pop — exactly the four
placeholders in help.txt event17 (text lines 2857-2858). event01's handler
pushes item-name, planet, planet, free-pop — exactly event01's four. The arg
count is the proof the arg order is right, not a guess.

## W6 SHAPE SLOTS FOR THE NOTICE (help.txt event17 `shape` lines) [measured]

The topic-17/18 handler 0x2ad76 writes the two help-block shape records:
  records[1]+1 := 0x0E + BYTE ds:0x7458e (PLAYER RACE index)  [0x2adad..0x2adbc]
  records[1]+3 := movsx BYTE [ship+0xaa]  (THE SHIP'S HULL CLASS) [0x2adc0..8]
  records[2]+1 := 0x1d (planets.shp); records[2]+3 := 5*[planet+0x16] +
                   [planet+0x14]  (terrain/size — the same planet-sprite law
                   event01's handler 0x2acfa uses) [0x2adcc..0x2ade3]
The painter remaps the lib selector through word[0x6fd44+2*lib] (0x34c14,
t631-POPUPART W3/W7). MEASURED (scripts run this iteration on save 58.sav,
runtime bytes, H=0x88): slots 0..44 are IDENTITY (word[0x6fd44+2i]==i), so the
remap is a no-op and slot 14+race IS lib id 14+race. Slot family 14+owner =
the owner's smship lib (tSYS2-SHIPART measured slot i = smship{roster[i]};
0x6fd60 = slot 14 is the family base there too). [inferred] for the popup
specifically: the vendor passes the PLAYER RACE index, not the owner index —
the notice only ever fires for player-owned ships (PREDICATE 1), so race index
== the player's roster entry and the lib is the player's own ship-art lib;
record index = hull class, consistent with "Every smship*.shp lib holds
EXACTLY 4 records" (tSYSSCR-9k, campaign.h:255). The port draws
smshipLibs[player owner].record(hullClass) — same lib under the roster law.

ARG ORDER (help.txt event17 lines 2857-2858): `Construction of ship "%s" is
complete on %s.` / `@@%s has %d free population for additional projects.` —
handler pushes (reverse order) = fmt args (ship name @ship+0x34, planet name
@planet+0x24, planet name again, free pop [planet+0x42]-[planet+0x4c]). The
ship NAME at +0x34 is the hull-class name string (0x49534 copies
DAT 0x78484+hull*0x14 = kHullClassNames into rec+0x34, pership-spec +0x34) —
so the vendor literally prints Construction of ship "Medium" is complete on X.
event18 (refit) = same handler, same shape writes, only the help text differs.

## W7 PORT PLAN (what ships this iteration)

Producer: campaign.cpp build-completion tail, inside the item-23 branch,
o == kPlayer gate (0x49c8c), pushes CampaignEvent{topic=17, star=build star,
text = event17 DSL with designName/planet/free-pop, shipClass=hullClass}.
The 0x39117 event01 skip already ships, so the pair becomes symmetric.
Presentation: ui.cpp popup shape block extends the topic==1 arm to 17 —
shape1 = smshipLibs[player].record(hullClass) at inset+(80,50), shape2 = the
planets.shp sprite at inset+(240,60) (both help.txt `shape` lines are the same
x/y as event01's). Buttons/goto need NO change: noticeButtons default =
"Go to Planet"+"OK" (help.txt event17 identical), noticeGoto default = 17 =
planet view (W5 arm 0x55bc7), and the goto already resolves front.star (the
build star = the build planet under the t406 one-world-per-star model).
REFIT (topic 18): same handler/text shape, but the port's Refit button is a
shared-leg no-op with no completion pipeline (ui.cpp:2585 named seam) — no
producer exists to port; named residue, topic 18 stays unposted.
MODE GATE 0x49c98 (drop the notice while the PLANET view is open): same
residue as event01/event15 already carry (the model layer has no screen id);
named, not invented.

## W4 help.txt BLOCKS (extracted/ascend00/help.txt, cp437)

event17 @2854: text 2857-2858 `Construction of ship "%s" is complete on %s.` /
  `@@%s has %d free population for additional projects.`; pos 10 120;
  shape "0 0 80 50" + "0 0 240 60"; buttons Go^to^Planet msg 1 (+ OK msg 0).
event18 @2875: same shape/button set, text `Refit of ship "%s" is complete on
  %s.` + the same @@ free-pop second paragraph.
(@@ = the second paragraph, the same free-pop piggyback event01 uses.)

## W5 THE PUMP'S GOTo ARM FOR THESE TOPICS (0x55ae8 dispatch) [corrected]

Record read 0x55cbc..0x55cdf: ecx = code, eax = p1, edx = p2. THE TREE
(0x55cec..0x55d69, re-read verbatim — an earlier draft of this file routed
17/18 through 0x55c17; that arm is codes {3..9, 0x14}, NOT 17/18):
    cmp ecx,9   jb 0x55d47 / jbe 0x55c17        ; 9 -> 0x55c17
    cmp ecx,0x14 jb 0x55d17 / jbe 0x55c17       ; 0x14 -> 0x55c17
    0x55d17: cmp ecx,0x10 jb 0x55d3c            ; 0x0a..0x0f -> 0x55d3c
             cmp ecx,0x12 jbe 0x55bc7           ; *** 0x10,0x11,0x12 -> 0x55bc7
             else 0x55d25: button==1 -> 0x55d30 (edi=0x10, DAT_43504:=p1)
    0x55bc7: mov edi,0x11 ; mov [0x43508],edx   ; *** edi=STATE 0x11 (PLANET
             view), DAT_0x43508 := p2 = THE BUILD PLANET
TWO DISTINCT GOTO GLOBALS: DAT_0x43504 = the SYSTEM-view goto target (arm
0x55c4d, codes {3..9,0x14,0x13+button1}); DAT_0x43508 = the PLANET-view goto
target (arm 0x55bb8 topic 1, arm 0x55bc7 topics 0x10/0x11/0x12). So
"Go^to^Planet" on the new-ship notice arms STATE 17 (planet view) with the
BUILD PLANET as its target — the button title and the arm agree, and this
matches the port's layout.h noticeGoto() default (return 17) for topics
1/2/15/16/17/18. Button 0 (OK) takes the null arm 0x55ba1/0x55ba9 = consume
only, no state switch (flowmap EP-5).

KIND-3 ASSERT: 0x55c1c (`cmp BYTE [p1+0x58],4` else assert 0x2a428(0x69d))
sits on the {3..9,0x14} arm, NOT on the 17/18 arm — so the kind-3 orbiter
state a new ship is in when the popup finally runs (the producer posts at
0x49cce and sets kind:=3 at 0x49cd6, and the popup only runs on the galaxy map
per flowmap P2) NEVER reaches that assert. No hazard to work around; the
17/18 arm reads no kind byte at all.

MODE GATE (PREDICATE 2, 0x49c98): ds:0x7e582>>16 is the current screen/state id
(t307 measured it == 1 in a galaxy-map save; the flowmap's [core+0x4226]>>16
histogram over 537 saves is {0:122,1:236,16:5,17:174}), so 0x11 = the PLANET
view: the vendor DROPS the new-ship notice entirely when the player is already
looking at the planet view. The same guard is on event01/event15
(_wip_tEVENTS S2.2 gate (2)), and the port already omits it there — the port's
model layer carries no screen id, and its queue only drains on the galaxy map
(flowmap P2 port equivalent eventPumpOpen). SAME RESIDUE as event01, named,
not invented.
