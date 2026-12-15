# t631-POPUPTEXT (2026-12-15) — the event popup's speaker is the RACE NAME

TASK (STATE.md NEXT ACTION t631-POPUPTEXT, user-reported): the research-complete
popup says "player Science Report: ..." — the vendor template's first `%s`
(work/r1/game/help.txt:2517) is NOT the literal "player". Four port sites
(campaign.cpp 2806 event00, 1135 event22, 1170 event21, 1835 event25) hard-code
the word. Derive the vendor argument before substituting (D46).

## F1 THE SPEAKER ARGUMENT IS THE RACE NAME — HANDLER 0x2ac25 (TOPIC 0) MEASURED
## [verified bytes, work/ascend_payload.bin via scripts/tMSGPARAM1_dis.py]

Dispatcher 0x2ab04 (EVENTWIN filler, W1 of _wip_t631POPUPART) precomputes for
EVERY topic before the jump:

    0x2abde cmp ax,0x19 / ja 0x2b37a        ; topic table bound
    0x2abe8 and eax,0xffff; shl eax,2       ; edi = topic*4  (saved ebp-0x18)
    0x2abf3 lea eax,[edx+0x24] -> [ebp-0x8] ; NAME of the rec+2 record
    0x2abf9 lea eax,[esi+0x24] -> [ebp-0xc] ; NAME of the rec+6 record
    0x2ac02..0x2ac14 eax = edx*5*16 - edx = 75*edx   (edx = rec+2 as an INDEX)
    0x2ac19 add eax,0x74746                 ; = restree record NAME pointer
    0x2ac1e jmp dword cs:[edi+0x15eec]      ; topic table at LINEAR 0x15eec ==
                                            ; FILE 0x2aa9c (data-segment linear
                                            ; = file - 0x14bb0: entry 0 holds
                                            ; 0x16075, +0x14bb0 = handler file
                                            ; offset 0x2ac25 — 26-entry map
                                            ; re-verified this iteration,
                                            ; agrees with _wip_t631POPUPART W5)

0x74746 + 75*row is the RESTREE TECH NAME pointer (docs/re/_wip_tSYSSCR11.md:12
"base ds:0x74744, name at base+2 => row i = 0x74746 + 0x4b*i"; docs/re/
_wip_tPLB2.md:82 "+0x5a = tech-name ptr 0x74746+75*dx"; docs/re/_wip_tPF8.md:69
bytes at 0x74746 = 'Orbital Structures' = row 0's name). So eax at handler
entry = THE TECH NAME of the event record's rec+2 row.

TOPIC-0 HANDLER 0x2ac25 (help.txt event00, TWO %s) — push order (cdecl,
reverse = arg order; the same fmt/buf convention as topic 1, W9):

    0x2ac2d push eax                  ; arg4 = TECH NAME (dispatcher value)
    0x2ac27 mov  bl,[0x7458e]         ; the player's DIP-ROW index
    0x2ac2e..0x2ac39 eax = 247*bl     ; (shl5-sub, shl3-sub)
    0x2ac3c mov  bl,[eax*2+0x12e17]   ; == byte[0x12e16 + 0x1ee*row + 1] = the
                                      ; row's SPECNUM (income-law S-TSYSSCR20/21,
                                      ; writer 0x3e6bc; tROSTERREADOUT F2)
    0x2ac43..0x2ac4c eax = 20*bl
    0x2ac4f add  eax,0x74590          ; THE RACE NAME TABLE (stride 20)
    0x2ac54 push eax                  ; arg3 = RACE NAME  <-- THE FIRST %s
    0x2ac55 lea eax,[ebp-0x290]; push ; arg2 = text buffer
    0x2ac5c mov eax,[ebp-0x10]; mov edi,[eax+5]; push ; arg1 = records[0] DSL text
    0x2ac63 call 0x76c79              ; the DSL sprintf
    0x2ac6b records[1]+1 = 0x1f (restree.shp slot 31); +3 = dx = the tech row
                                      ; (dx survives untouched from the dispatcher)

=> help.txt:2517 "%s Science Report: Our researchers have discovered %s."
   formats as (RACE NAME, TECH NAME). The speaker is the player's RACE NAME
   from the 20-byte-stride table at DAT 0x74590 indexed by the player's
   SPECNUM — byte +1 of the player's diplomacy row. NO human special case
   exists anywhere in the handler (the vendor has no species-less game;
   tROSTERREADOUT F1(c): 81/81 corpus combos resolve to a real race name).

## F2 THE SAME CHAIN IN THE THREE OTHER "%s Scien*ist Report" HANDLERS
## [verified bytes, same disasm range 0x2ac25..0x2b380]

`mov bl/dl,[0x7458e]` occurs at EXACTLY 0x2ac27 and 0x2ac82 in the handler
range; `add eax,0x74590` at 0x2ac4f, 0x2acae, 0x2af33, 0x2afdd, 0x2b0ee,
0x2b140, 0x2b201, 0x2b2e9, 0x2b34a (census this iteration).

* TOPIC 22 handler 0x2ac80 (event22 ruins, THREE %s): pushes eax (tech name,
  dispatcher) at 0x2ac88, then edi=[ebp-0xc] (the rec+6 record's name = the
  dig PLANET name) at 0x2acad, then the race name (same 0x7458e -> 247r ->
  byte[0x12e17] -> 20*n -> 0x74590 chain, 0x2ac82..0x2acae) — arg order
  (RACE, PLANET, TECH), exactly the help.txt:2536 order.
* TOPIC 21 handler 0x2b2c0 (event21 first-ship, ONE %s): pushes ONLY the race
  name (0x2b2e9 add eax,0x74590; 0x2b2ee push eax) — no tech arg (the handler
  zeroes edx first, discarding the dispatcher value). help.txt:2936 has one %s.
* TOPIC 25 handler 0x2b321 (event25 laboratory, ONE %s): identical shape —
  race name only (0x2b34a/0x2b34f). help.txt:2996 has one %s.
  NOTE these two also write records[1]+3 = 0 and records[1]+1 = byte[0x7458e]
  (0x2b307/0x2b315, 0x2b36d/0x2b376) — the shape slot gets the player's dip-row
  index as the record id (art slot, not text; t631-POPUPART owns art).

D46 ROLES: TRIGGER = the event-ring pump that opens EVENTWIN (already ported —
events_ push sites mirror 0x55a60 and the player-only gate 0x46c70); PREDICATE
= the same player-only gate (AI completions post NOTHING); RESOLVER/PRESENTATION
= handler 0x2ab04 + topic handler formatting. This change corrects the ARGUMENT
SOURCE of an already-ported presentation; it introduces no new trigger.

## F3 THE NAME TABLE AND THE PORT'S INDEX

kRaceNames[21] (campaign.h:187, tROSTERREADOUT F1: DAT 0x74590 == static.txt
101..121, Minions..Nimbuloids, byte-exact in saves). Index law = the handler
chain above = the player's SPECNUM = speciesRoster()[0] (campaign.h:544,
tSYSSCR-21 "Index 0 = playerSpecies"). Precedent for the same chain in the
port: ui.cpp:6502..6509 (design readout arg1, tROSTERREADOUT F3) —
pspec = roster.empty() ? playerSpecies() : roster[0]; out-of-domain -> "".
playerSpecies == -1 (human, port-only; the vendor has no species-less game)
falls to that same named seam: NO name exists for it in the vendor table, so
the popup keeps the template with an EMPTY speaker (no invented "Humanity").

## F4 PORT

campaign.h gains `playerRaceName()` (the 0x7458e->0x12e17->0x74590 chain
compressed to specOf_[0] -> kRaceNames, "" out of domain — same rule as
ui.cpp:6509). The four event-text sites use it as arg1 verbatim-template:
"%s Science Report: ..." with the race name substituted. Tech name arg is
ALREADY correct (tq.name == the restree row name the dispatcher's eax points
at — the port's tech names load from restree.txt).
