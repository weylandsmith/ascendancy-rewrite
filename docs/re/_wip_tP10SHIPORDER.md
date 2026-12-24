# tP10-SHIPORDER — the vendor's ship SELECT->ORDER chain, read off the payload

Task: STATE.md NEXT ACTION tP10-SHIPORDER (user directive 2026-12-24: "ships
must be selectable and take orders"). Fresh disassembly this iteration over
`work/ascend_payload.bin` (capstone, /home/hrethric/tools/revenv/bin/python;
addresses == payload file offsets == image addresses, identity verified
t296 pre-flight). Method note: the file-offset-identity disasm used by t296
(`work/t91_code_disasm.txt` / objdump -D) gives the same bytes; capstone was
run directly here because the objdump dump predates the session.

## F1 — THE TRIGGER IS THE BatModeWnd MSG-4 (LEFT CLICK) HANDLER, BOUNDS-CHECKED
`0x1b070` (reached from the BatModeWnd msg dispatch `0x1aef8`, msg 4 arm):
```
1b085 cmp ebx,[ebp+0x8]  / 1b08e cmp ebx,[ebp+0x10]     ; X within [win+8..0x10]
1b097 cmp ecx,[ebp+0xc]  / 1b0a0 cmp edi,[ebp+0x14]     ; Y within [win+0xc..0x14]
1b0b5 mov esi,[ebp+0xaf]                                ; [win+0xaf] = SELECTED CLIP
1b0bb test esi,esi ; je 0x1b0d6                          ; nothing selected -> other arms
1b0bf mov ecx,1 ; 0x1b0cc call 0x1b91c                   ; THE SELECTED-OBJECT DISPATCHER
```
So TRIGGER = a left click inside the BatModeWnd client rect (7,7..465,472,
windows.txt ln1178) and the [win+0xaf] selected-clip state. (Capture caveat,
unchanged and binding: REFUTED-ROUTES t306/t322 — BatModeWnd is
composition-shielded in every captured session, so this chain has NEVER been
witnessed live. It is cited STATICALLY, byte-for-byte, which is what D46 asks
for; the live witness stays an open residue, named in F5.)

## F2 — THE CLIP KINDS (the hit-test domain), 0x1d39c clip rebuild
One clip array (stride 0x35, count [win+0x1d32]), four kinds stamped into
byte 0 of each entry:
```
0x1d3d8  byte[esi] = 6      the sun/slot entry ([esi+5] = 0xffff)
0x1d3fb  byte[esi] = 0xff   filler
0x1d417  byte[esi] = 0      the STAR clip   ([esi+1] = ds:0x43504)
0x1d4c9  byte[esi] = 1      the PLANET clip ([esi+1] = [ds:0x43504+i*4+0x46])
0x1d60c  byte[esi] = 3      the LANE  clip  ([esi+1] = [ds:0x43504+i*4+0x2c])
0x1d6e6  byte[esi] = 2      the SHIP  clip  ([esi+1] = the ship record)
```
Ship clips exist ONLY for kind-4 ships: `0x1d6bb cmp byte[ebp+0x58],4 / jne
0x1d6a9` — no clip at all for orbiting (1/2/3) or lane-transit (5) ships
(t296 S8 + tP9-SHIPGONE-3's live 13/13 + 1-absent witness agree).
SELECTION HIGHLIGHT: `0x1d662 or byte[esi+0x33],1` fires iff the clip's record
== `ds:0x43504` (the SELECTED OBJECT global) — i.e. the highlight is
KIND-AGNOSTIC: whichever object is selected gets the marked clip, ship
included. The measured marker geometry is the 25x24 1-px white hollow rect
(tSYS2-A, witnesses t9G-CRELL 79->81 / t9E-VEGA 11->13).

## F3 — THE SELECT PREDICATE (0x1b9f6..0x1ba39, verbatim)
```
1b9ee mov eax,[esi+0xaf]      ; the clicked clip
1b9f4 mov dl,[eax]            ; clip KIND
1b9f6 cmp dl,2 ; jne 0x1ba45  ; *** SHIP clip only ***
1b9fb cmp byte[esi+0xb7],0 ; jne 0x1bb1f   ; only from mode 0 (nothing armed)
1ba08 mov [esi+0xb3],eax      ; hovered/selected clip := this clip
1ba0e mov eax,[eax+1]         ; THE SHIP RECORD
1ba13 xor edx,edx ; mov ecx,[eax+0x54] ; mov dl,BYTE ds:0x7458e ; sar ecx,0x10
1ba24 cmp ecx,edx ; jne 0x1bb1f        ; *** NOT MY SHIP -> NO SELECTION ***
1ba2c cmp dword[eax+0x88],0 ; jle 0x1bb1f  ; *** MOVES <= 0 -> NO SELECTION ***
1ba39 mov byte[esi+0xb7],2    ; MODE := 2 (SELECTED)
```
DESELECT: `0x1b93d test ecx,ecx ; jne` -> `0x1ca38` (the deselect helper) when
the click resolved to NO clip; and a kind-1/3 click while mode==2 clears mode
to 0 (0x1ba5e / 0x1ba59+0x1ba8c paths).

## F4 — THE ORDER ISSUE: TWO ARMS, AND THE PLAIN-CLICK ARM IS NOT THE SHIP'S
The dispatcher fn 0x1b91c (reached from msg 4 via 0x1b070 only when
[win+0xaf] != 0, i.e. an object is already selected) branches on the CLICKED
clip's kind byte (`0x1b9f4 mov dl,[eax]`) and the MODE byte [win+0xb7]:
- kind 2 (SHIP clip, 0x1b9f6..0x1ba39): mode must be 0; owner+MOVES gates;
  `[win+0xb7] := 2` (SELECTED), `[win+0xb3] := the clip` (0x1ba08).
- kind 1 (PLANET clip, 0x1ba45): mode 2/3 -> 0x1ba5e mode:=0 + relay msg 0x326
  ecx=2 (DESELECT); mode 0 -> 0x1ba8c: `cmp eax,[win+0xb3]` — if the clicked
  clip is NOT the hovered one, just re-hover (0x1bacb); if it IS and mode==0,
  `0x1baa7 mov [ds:0x43508],[clip+1]` PUBLISHES THE DESTINATION and
  `0x1bab9 call 0x56ad4` queues COMMAND 0x11 param 1, clearing [win+0xaf].
  NOTE HONESTLY: that arm publishes `[ebx+1]` = the record of the clicked
  ==hovered clip, and it requires MODE 0 — the state a ship SELECT (mode:=2)
  leaves is NOT mode 0, so a plain ship-click-then-planet-click does NOT take
  this arm (the second click hits 0x1ba5e's mode-2 deselect instead). The
  armed path is mode 1 (set by msg 0x51 at 0x1b7dd, t296 S5): with mode 1,
  ANY clip click relays msg 0x322 with the action byte kind-mapped
  (2->3, 1->2, 3->4, 0x1b96a..0x1b984) to COSMOSWnd 0x7a35c (0x1b99e), and
  the COSMOSWnd class-0x5850 handler consumes 0x322 at 0x162ac — its
  action-3 arm (0x16326 `cmp cl,3`) writes the ship's ORDER-STATE byte
  `[ship+0x5d] := 0` (0x1636a) and the action-5 arm writes `[+0x5d]:=7,
  [+0x5e]:=0` (0x163ce/0x163d8) — the same +0x5d/+0x5e order-state pair the
  t631 S11 issuer (0x41adf..0x41b60) consumes.
- mode 1's ARM MSG (0x51) has no sender outside fn 0x1aef8 itself
  (REFUTED-ROUTES t321(2)/t322: msg 0x50/0x51 arming is unreachable by any
  captured click; the batcon buttons that would post them are unreachable,
  windows.txt SENDMESSAGE census has no 77..81). So the vendor's FULL
  two-click order via the armed mode is UNREACHABLE-BY-CAPTURE territory;
  what IS statically reachable by a plain click pair is the kind-1 mode-0
  publish arm above.
Command-ring consumer (the executor t107 banked): `0x3ca60 mov byte[edx+0x58],2`
/ `0x3ca6a mov [edx+0x59],eax` with `eax = ds:0x43508` and `edx = [esi+0xab]`
(the ship the command carries) — ORDER KIND := 2 (MOVE), ORDER TARGET := the
published destination; then `0x3ca6d mov word[edi+0xb0],0xffff` clears the
command slot. THE ONE-HOP-PER-TURN travel and the at-destination claim are the
already-cited S11 issuer (0x41adf..0x41b60) and the claim branch (0x41cf9 /
0x41d5e pop:=2 / 0x41d64 owner / 0x41d7b Colony-Base picker) — both already
ported as Campaign::issueShipOrder / shipOrderMarchPhase.

WHAT THE PORT SHIPS AGAINST THIS (F6): the SELECT leg is fully cited (F1/F3)
and ported. The ISSUE leg the port fires (map-star click with a selected
ship -> issueShipOrder, the S11 issuer) remains the LABELLED PORT CHOICE it
already was — the vendor's own issue arms (0x1baa7 mode-0 same-clip publish;
the mode-1 msg-0x322 relay) bind the destination to a clip in the SAME system
view and the armed mode is unreachable-by-capture. The ship identity for the
command comes from `[esi+0xab]` (the window's bound ship), which is the
port-side equivalent of "the selected ship".

## F5 — HONEST LIMITS (what this does NOT close)
1. NO LIVE WITNESS of F1/F3/F4. t306/t322 (REFUTED-ROUTES, binding): no
   captured session ever delivered a message to BatModeWnd, so the whole
   batmode click road is static-only. The D46 TRIGGER here is the window
   MESSAGE HANDLER at a cited address, which is what the law demands; it is
   not a witnessed trigger. Do not re-run a click battery hoping to witness
   it — that route is refuted.
2. THE CLIP HIT GEOMETRY is still uncited (t296 S6 honest negative: the
   engine's hit-slot array producer was never traced). The port's hit test is
   a labelled APPROXIMATION (nearest clip centre within the tSYS2-HOVER
   fallback radius 9 px, kSysHoverFallbackRadius), NOT a measured rect.
3. THE MOVES GATE `[ship+0x88] > 0` (0x1ba2c) has NO port field — the port's
   ShipInTransit carries no movement-points field. The port's predicate is
   therefore owner + kind-4 only, and that omission is a NAMED seam, not a
   claim of equivalence.
4. THE DESTINATION CLIP in this chain is a clip in the SAME system view
   (planet kind 1 / lane kind 3 / star kind 0). The vendor's INTERSTELLAR
   order road (the cosmos-map star click sets ds:0x43504 at 0x28ec2 under the
   viewer-mask gate; the command-issue leg on the map is unrecovered) is NOT
   what F4 cites. The port's map-click order path remains the labelled PORT
   CHOICE it already is (ui.cpp t631-SHIPORDER block).
5. The msg 0x322/0x326 relays the dispatcher posts to COSMOSWnd (0x1b99e /
   0x1b9c7 / 0x1ba71 / 0x1bb0a, with the action byte kind-mapped 2->3, 1->2,
   3->4 at 0x1b96a..0x1b984) are NOT decoded this iteration — the 0x326
   consumer in COSMOSWnd is the residue for a later iteration.

## F6 — PORT (this iteration)
- `sysview.h sysShipHit(objs, p, radius)`: nearest admitted ship within the
  fallback radius — the labelled approximation of the clip hit test (F5.2).
- `sysview.h sysShipSelectable(ship, playerOwner)`: F3's predicate minus the
  unmodelled MOVES gate (F5.3), i.e. kind-4 analog (orbitStar<0 &&
  orderTarget<0) AND owner == the local race.
- ui.cpp system-view click chain: a field click that resolves to a selectable
  ship SELECTS it (sets sysSelShip + the shared fleet-row selection the map
  order path consumes) and clicking anything else clears it (F3 deselect
  arms); the marker is the tSYS2-A 25x24 white hollow rect at the ship's
  projected position, painted UNDER the sprite exactly as the planet marker
  is (the vendor highlight is kind-agnostic, F2).
- No new affordance on the map: the existing labelled map-order path is
  unchanged; selecting a ship in the field now makes it reachable from it.
