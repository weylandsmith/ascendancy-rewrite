# tABIL-USE — D44 item 1: the "Use Ability" button while the ability is charging

USER REPORT (scratchpad/t575-build-notes.txt "General" item 1, authority
docs/DECISIONS.md D44): "The special ability screen shouldn't expose a 'use'
button while the ability is charging (IE, when it's not available to use)."

TASK: derive WHICH of {not drawn / drawn-but-inert / greyed variant} the
VENDOR does for the Use^Ability face while the ability is charging, from the
ability-dialog painter and its enable-state test. Do NOT invent a grey-out.

## Starting position (already banked before this iteration, docs/re/abilitylaw.h
## header + docs/re/ability-fire-tres23.md)
- ABILITYWIN message handler = 0x37b6c (class record at file 0x8893c).
- dx in [1,0x32] -> 0x37bab QUERY leg: edx=0, call 0x43b50 (probe leg; 0x43b93
  `cmp edx,1` fails -> returns readiness verdict -1/0, no effect, no counter).
  NOT ready -> 0x37bc5 rebuilds the panel's second text slot with the
  "%d day%s" line. READY -> 0x37bb9 sets window state byte +0xccb = 2 (its ONLY
  reference in the image) and repaints WITHOUT rebuilding.
- dx==50 && ebx==1 -> 0x37cad FIRE leg (edx=1, call 0x43b50; return value
  IGNORED — an unready fire shows the same "Done." panel and consumes nothing,
  0x43b82 returns before any write), then swaps the panel to abresNN.
- help.txt: the CHARGED ability blocks (14 of them, {5..14,16,17,19,20}) each
  carry the "%d day%s" line AND BOTH buttons `Use^Ability` msg 1 + `Cancel`
  msg 0; passive blocks carry `OK` msg 0 only. Chamachies = abil19,
  help.txt ln2421..2445 (extracted/ascend00/help.txt).
- NAMED SEAM S5 (the crux of this row): what the ready-state paint at 0x37bb9
  reads +0xccb==2 to draw is UNMAPPED; the field has no other reader found.

## Open question, sharpened
The button set is STATIC per help block, so "not drawn while charging" cannot
come from the block table. Either (a) the painter gates a button on the same
state byte the QUERY leg sets (+0xccb), or (b) the vendor DOES draw Use while
charging and the user's expectation is a design improvement, not a RE fact.
(b) is a real possibility and must be stated honestly, because the vendor's
FIRE leg ignores the readiness verdict — a vendor that hides the button would
have no reason to make an unready fire a silent no-op.

## W1 THE DIALOG RECORD ARRAY IS DECODED — seam S5's +0xccb IS records[2].TYPE
Measured from the restored image (work/ascend_restored.bin, Ghidra + raw
disassembly of 0x34148 the dialog-block loader and 0x33f40 the panel opener):
- The dialog object carries a 10-entry parsed-block record array at
  **obj+0xc95, stride 0x1b (27 bytes)**: loader 0x34148 sets `local_58 =
  local_24 + 0xc95` and advances it by 0x1b per record; the zero-init loop at
  0x34155..0x34168 zeroes `[obj+0xcac + 0x1b*k]` for k=0..9 (0x10e/0x1b == 10
  entries exactly), i.e. record field +0x17.
- Record layout (from the loader's own writes): +0 TYPE byte (loader writes 0
  for a `text` record at 0x346?? `*local_58 = 0`, and 1 for a `button` record),
  +1/+3 shorts (x,y), +5 text pointer, +9 short, +0xb style/pointer, +0xf flag
  bits (|=1, |=2, |=0x10, |=0x20 from the keyword table at
  PTR_LAB_00070003_1_00001acd), +0x13/+0x15 shorts, +0x17 dword (0x349ce writes
  -1 and bumps obj+0xdab).
- THEREFORE obj+0xccb == records[2] + 0 == **the TYPE byte of the THIRD block
  record**, and obj+0xcd0 == records[2] + 5 == **that record's text pointer**
  (0xc95 + 2*27 = 0xccb; +5 = 0xcd0 — arithmetic, both verified against the
  loader's writes and against 0x37b6c using obj+0xcd0 as the sprintf target).
- For a CHARGED ability block the third record IS the
  "It will take %d day%s to amass the energy needed to use your ability."
  text line (help.txt abil19 ln2434..2437 = the third `text` block; records 3
  and 4 are the Use^Ability / Cancel buttons).

## W2 WHAT THE READY PATH ACTUALLY DOES (0x37bb9) — Hides the charge LINE, not
## the button. Full dispatch re-read instruction by instruction (0x37b6c..0x37cf7):
- 0x37b90 CMP DX,1 / JC dismiss / JBE 0x37bab  -> msg 1 = QUERY
- 0x37b9c CMP DX,0x32 / JZ 0x37c9c -> CMP EBX,1 / JZ 0x37cad = FIRE, else fall
  through to the generic dismiss 0x33ff8. (Confirms the header law: msg 50 +
  param1 1 fires; the help-block `msg` field IS param1.)
- QUERY 0x37bab: `call 0x43b50` with edx=0 (probe). 0x43b50 reads
  WORD[0x6780 + 2*(raceRec+0x19a>>24)] vs [raceRec+0x19e] and returns -1 when
  charge >= cost; with edx!=1 it returns early WITHOUT touching the counter.
- EAX == -1 (NOT ready) -> 0x37bc5: rebuilds records[2]'s text from
  static.txt id 0x1c ("") / 0x1d ("s") + the day count (WORD[0x6780+2*ab] -
  [rec+0x19e]), sprintf into obj+0xcd0 (records[2].text) and copies it into the
  panel's third text slot `[[obj+0x67]+4]+0x20`, then repaints.
- EAX != -1 (READY) -> **0x37bb9 `MOV byte ptr [EBP+0xccb],2`** = sets
  records[2].TYPE = 2, then repaints (0x37c78 sets +0x35/+0x39 = -1 invalidation
  rects and calls [[obj+0xa7]+0xc]).
- RAW-BYTE PROOF the write is unique: byte-scan of the whole restored image for
  the disp32 `cb 0c 00 00` finds exactly ONE hit, offset 0x37bbb = this MOV.
So the ONLY readiness cue the vendor paints is the charge line: READY suppresses
it (type 2), NOT-READY shows it with the day count. **Nothing in this handler
touches the button records (3 and 4) at all.**

## W3 OPEN (the decisive question)
Does the dialog painter give record type 2 any meaning other than "draw as
text", and does it have ANY disabled/greyed-button path for `button` records?
That is the last thing separating "vendor hides/greys the Use button" from
"vendor always draws it". Next probes: readers of the record-array offsets
(0xc95/0xcac/0xdab) to find the painter, and the button flag bits' keyword
table at PTR_LAB_00070003_1_00001acd.

## W4 THE PAINTER'S RECORD-TYPE DISPATCH — CLOSED: type 2 = DRAW NOTHING, and
## the vendor NEVER gates the button on readiness. Paint fn FUN_00034a04
(0x34a04..0x34d18), loop head 0x34be9, record cursor `EBP = obj+0xc95 + 27*k`
(0x34bcd `ADD EBP,0xc95`, advance 0x34cec `ADD EBP,0x1b`, bound
obj+0xda3 = record count):
  0x34bfb  MOV AH, byte ptr [EBP]      ; AH = record TYPE (rec+0)
  0x34c00  TEST AH,AH / JNZ 0x34c48    ; type 0 -> TEXT draw path
  0x34c02..0x34c43  type 0: x=WORD[rec+0x13], y=WORD[rec+0x15], text ptr
                     [rec+5], font/table 0x6fd44 -> CALL 0x5caac (draw string)
  0x34c48  CMP AH,1 / JNZ 0x34cce      ; type 1 -> BUTTON draw path
  0x34c51..0x34ccc  type 1: reads rec+0xf (flag word; bit1 selects centring
                     x = (right-left) - (rec+0x11>>16)), rec+5 text, rec+9,
                     rec+0x11/+0x13 -> builds a 20-byte draw struct + CALL
                     0x2fb38. NO readiness/state operand anywhere in it.
  0x34cce  CMP AH,2 / JZ 0x34ce4       ; type 2 -> **SKIP: draws NOTHING** and
                     falls straight to the next record (0x34ce4 advance loop)
  0x34cd3  else CALL 0x2a438 with EDX=0x1afd = the parse-error trap (unknown
                     record type) -> 2 is a first-class, intended value.
COMBINED WITH W2 (0x37bb9 writes 2 into obj+0xccb == records[2].type when the
probe says READY, and 0x37bc5 rewrites records[2].text with the day-count line
when NOT ready), the vendor law is now COMPLETE and it is the OPPOSITE of what
D44 item 1 assumes:
  * The record the vendor suppresses is the CHARGE LINE, and it suppresses it
    when the ability IS READY (nothing left to explain), drawing it with the
    remaining-day count while CHARGING.
  * The Use^Ability / Cancel buttons are records 3 and 4, always type 1, and
    NOTHING in the image changes a button record's type or adds a disabled
    operand to the button draw. Byte-scan of the whole restored image for the
    disp32 `cb 0c 00 00` = ONE hit (0x37bbb); the button path takes no state
    flag. So the vendor DOES expose the Use button while charging — consistent
    with the FIRE leg ignoring the verdict (0x43b82 returns before any write).
  * Corollary already implemented in the port: omitting the charge line once
    ready (abilitylaw.h seam S5) is the vendor law, now MEASURED, not guessed.
CONSEQUENCE FOR D44 ITEM 1: hiding/greying the Use button is a DELIBERATE
DEVIATION from the vendor, not a RE lift. Implement it as an explicit,
cited deviation that REUSES THE VENDOR'S OWN SUPPRESSION MECHANISM (record
type 2 = not drawn), so the mechanism stays authentic; keep the measured
vendor behaviour (charge line shown while charging, hidden when ready)
untouched. Record-index identity is vendor-attested: 0x37b6c sprintf's the
charge string into obj+0xcd0 == records[2]+5 == the text pointer of the very
record whose type it flips.

## W5 THE CHARGE LINE IS BUILT AT OPEN TIME, NOT ON CLICK — the msg-1 leg is
## the window's INIT/paint message, not the Use button. Measured: the rail
## press 0x55ffb looks up "ABILITYWIN" (0x85975) via 0x56d1c and calls the
## opener 0x37b14 with NO readiness gate anywhere on that path (0x55fcb..0x55fdf
## gates a DIFFERENT branch, dwords [EBP+0x48a6]/[EBP+0x48aa]). The help.txt
## button `msg` fields are Use^Ability msg 1 / Cancel msg 0, and the FIRE arm
## of 0x37b6c is `msg 50 && param1 == 1` — so the parsed button's msg arrives
## as msg 50's PARAM1 (tRES23 F7 already pinned that dispatch), which is what
## makes Use=1 fire and Cancel=0 dismiss. The bare msg==1 arm at 0x37b9a is
## therefore NOT the button: it is the leg that primes the panel (builds the
## charge line, or hides record 2 when already ready), which is why the
## charge line is on screen the moment the dialog opens.
## CONSEQUENCE: there is no readiness gate anywhere in the vendor's ability
## path except the body's own 0x43b82, and the ONLY readiness cue in the UI is
## the charge line. The port reproduces the vendor bug exactly: ui.cpp:1140
## fires on msg==1 unconditionally, fireAbilityFor returns false, and the panel
## STILL swaps to abres19 "Done.  Your research will be complete in one day."
## — an unready click lies to the player and consumes nothing. THAT is the
## behaviour D44 item 1 reported, and it is now reproduced from code, not
## guessed.

## W6 THE PORT CHANGE (a CITED DEVIATION, using the vendor's own mechanism)
The vendor's suppression mechanism is record TYPE 2 = draw nothing (0x34cce).
The port applies that mechanism to the FIRE FACE while charging:
  ui::abilityIsReady(charge, cad) == !(cad > charge)   [0x43b7c inverted]
  ui::visibleAbilityButtons(panel, ready) = the verbatim parsed button list
      minus the msg==1 face while !ready.
Pure function used by BOTH the draw loop and the hit law so they cannot drift.
What is NOT invented: no greyed variant (no such thing exists in the vendor's
button draw path), no inert-but-visible face, no change to the parsed table
(panelForIndex still returns Use+Cancel verbatim), no change to the vendor's
own charge-line cue, and no new click semantics — a click on the now-absent
face falls through abilityButtonHit to -1, which is ALREADY the vendor's
ABILBUTTON0/1 msg-50-param1-0 full-rect dismiss (windows.txt ln2152-2185).
Net player-visible effect: while charging, the dialog shows the day-count line
and only Cancel; the misleading "Done." panel can no longer appear on an
ungated click. When ready, Use is drawn and fires exactly as tRES23 pinned.

## Status
MEASURED + IMPLEMENTED (W1..W6). Seam S5 in ui/abilitylaw.h is CLOSED by W4.

## W7 MUTATION PROOF of the six pins (md5-verified restore each time).
M1 abilityFaceVisible -> `return true` (never suppress): CAUGHT, 2 failures
(test 2 face-visibility + test 3 hit-on-hidden-face returns 1 not -1).
M2 abilityButtonHitReady skips a hidden face WITHOUT advancing its slot (the
neighbour-slide bug the vendor's record walk forbids — 0x34ce4 advances past a
type-2 record): CAUGHT, 4 failures (Cancel's own slot probes at faceX(1) and
faceX(1)+2 in both states).
M3 ungating the CALL SITE was initially MISSED — the first wiring pin grepped
the callee name `abilityButtonHitReady(`, which survives passing `true` as the
ready argument. That is a real pin gap, now closed: the pin greps the ARGUMENT
`shown->buttons, abilReady,` and counts BOTH live `abilityIsReady` call sites
(draw loop + hit law) == 2. Re-tested as M3b (`abilReady || true`, compiles
clean): CAUGHT by the tightened pin (test 6). Note the naive M3 (`true` alone)
does NOT compile — abilReady becomes unused under -Werror — so a mutation study
that only tries whole-expression replacement would wrongly conclude the pin was
strong. Lesson banked: a wiring pin must pin the ARGUMENT, not the callee name.
