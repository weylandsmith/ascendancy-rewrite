# FLOW MAP — the RACE-CONTROL FILTER STRIP (RACECONTROLS, the 7 race buttons)

Created tP19f 2026-12-28. The EVIDENCE-ROLE LAW (D46, 2026-12-14) makes the FLOW
the porting unit for an interactive surface, not the address: input event ->
handler fn @addr -> predicate chain -> effect fn -> presentation, one row per
player action, every cell an address or explicitly UNKNOWN. Cite a row id (RC-<n>)
in any commit that touches this surface.

Every address below is a code offset in the save's runtime code span (payload
file offset; runtime_u32 = P0 + offset, P0 = 0x1bf450 on the production lineage,
H = 0x88 — derive per save with the vtable anchor, never hard-code). All reads
come from the save's own runtime bytes through capstone
(`/home/hrethric/tools/revenv/bin/python scripts/tP19e_dump.py START END`), never
from `work/ascend_restored.bin` (pitfall tNOTATION-1). Data addresses are
member-relative DS offsets unless a `P0+` prefix says otherwise.

## THE SURFACE IN ONE PARAGRAPH

RACECONTROLS (windows.txt ln 415-435, TYPE 3, PARENT COSMOSWnd, rect
474,442..632,472) is seven 17x17 buttons, one per race slot. It owns a control
table of eight stride-14 records EMBEDDED in its window record at +0xb8, whose
per-record word +0xa is a three-bit state: bit0 PRESENT (this race was dealt into
the game), bit1 CURRENT (the pointer is on it), bit2 SHOWN (this race is drawn on
the map). The strip painter reads ONLY that word to pick the button's face and
never reads the map's race-visibility mask; the mask lives on the PARENT
COSMOSWnd at +0xd8 and is toggled by a message the strip sends on click. So the
button face and the map filter are TWO QUANTITIES that a click keeps in step, and
greying a button means "no such race in this game", never "you filtered it out".
Full derivation: `_wip_tP18RACECTRL.md` F12..F21 and `_wip_tP19FCLICK.md` F1..F7.

## THE CONTROL WORD, FROM ITS WRITERS

| bit | meaning | writer | reader |
|---|---|---|---|
| 0 | PRESENT — slot < the setup race count | loader loop 0x58ae6..0x58b3e calls fn 0x31d58(id = 1<<k, val 1) for k < word[state+0xd88] | 0x320a2 (click aborts if clear), 0x31fa1, painter via the jumptable |
| 1 | CURRENT — pointer on this slot | fn 0x31f30 (`or byte [eax+0xa],2` at 0x31fab / `and ... 0xfd` at 0x31f7b), called from the hit-test arm 0x321f2/0x3221b | the painter jumptable |
| 2 | SHOWN on the map | fn 0x32048 (`and byte[eax+0xa],0xfb` 0x320bf / `or byte[eax+0xa],4` 0x320c5), sole caller 0x32224 | the painter jumptable |

word[state+0xd88] is the SETUP race count, read off the save stream at 0x26122;
the loader then restores exactly that many 0x1ee-byte race records (0x2612e..),
so nothing decrements it when a race dies (`_wip_tP18RACECTRL.md` F20).

## THE FACE JUMPTABLE (PRESENTATION)

Painter fn 0x322f4: `mov ax,[rec+0xa]` (0x3237d) -> `cmp ax,7` (0x32381) ->
`jmp cs:[eax*4+0x1f1744]` (0x32390); frame = shapeframe + selector.

| +0xa | selector | face | meaning |
|---|---|---|---|
| 0 | +4 | grey idx0/idx6, family-INVARIANT | race not in this game |
| 1 | +0 | family dark tone, NO ring | dealt, hidden from the map |
| 3 | +1 | family bright tone, NO ring | dealt, hidden, pointer on it |
| 5 | +2 | family dark tone + 72 px idx103 ring | dealt, shown |
| 7 | +3 | family bright tone + ring | dealt, shown, pointer on it |
| 2,4,6 | — | error reporter 0x2a438 #0x48a | unreachable |

Face family = 20 + 5*race-colour-byte (fn 0x32000, byte +2 of the race record);
member pixels measured with the port's own decoder: +0 17x17 {idx(16+4f):191,
idx(19+4f):98}, +1 same with the bright index, +2/+3 19x19 L=T=-1 adding
idx103:72, +4 17x17 {idx0:191, idx6:98} (`_wip_tP19FCLICK.md` F6).

## THE ROWS

### RC-1 hover a race button
- INPUT: mouse-move inside a RACEnCONTROL rect (rects = windows.txt ln 429-435).
- HANDLER: RACECONTROLS msg switch 0x3210a (`dec eax; cmp ax,8; ja 0x322d8;
  jmp cs:[eax*4+0x1f1524]`), arms [3] and [4] (msg ids 4 and 5) both at 0x321ca.
- PREDICATE: rect-contains on the window rect (0x321ca..0x321e8), then the hit
  test fn 0x31e74 over the control table (returns -1 off-slot, 0x321fa).
- EFFECT: fn 0x31f30 sets bit1 on the hit slot and clears it on the previous one
  (gated on bit0 ONLY — a hidden slot still lights), then repaint virtual
  `[class+0xc]` = 0x32314 at 0x321bc / 0x32235.
- PRESENTATION: jumptable arm 3 or 7 -> the family's +1/+3 bright member.
- PORT: ui.cpp strip leg `hot = i < raceSlotCount && inRect(...)`,
  mapchrome.h raceSlotFace. Pins test_racehothover_tp18racectrl P0/P0b/P3.
  tP18 measured this live on the vendor (motion only): +2 idx16 -> +3 idx18 etc.

### RC-2 click a race button (the map filter)
- INPUT: click inside a RACEnCONTROL rect — same handler arm as RC-1 (0x321ca),
  which is why hover and click share an entry point.
- PREDICATE: fn 0x32048 returns 0 (no send) when bit0 is CLEAR (0x320a2 ->
  0x320a9); otherwise it toggles bit2 and returns -1 on BOTH edges — the clear
  branch 0x320bf jumps to 0x320c9 and the set branch falls through to it, so the
  send is NOT edge-gated (this refutes the earlier "set edge only" reading).
- EFFECT A (the button): bit2 flips -> the painter picks +0/+1 instead of +2/+3,
  i.e. the button LOSES ITS WHITE RING and keeps its race colour.
- EFFECT B (the map): 0x32238 `cmp ebx,-1` passes, 0x3223d requires the window's
  child index [esi+0x63] (measured 9), then 0x32245/0x32255 index the control
  table by slot*14 and `movsx ecx,[edx+eax*2]` loads the slot's BIT ID
  (measured 1,2,4,8,16,32,64), and 0x32266 `mov eax,0x2bc35c; mov edx,[esi+0x63];
  call 0x56ca4` sends the message. The MESSAGE ID is DATA, not an immediate:
  windows.txt ln424 `SENDMESSAGE 62` = 0x3e, stored at record +0x43 HIGH WORD
  (measured 0x003e0000; census: RACECONTROLS is the ONLY record in every save of
  the lineage whose +0x43 high word is 0x3e). Zero code sites load 0x3e into
  dx/edx anywhere in the code span.
  TRIGGER: msg 0x3e -> the PARENT's handler. COSMOSWnd's class vtable
  (record member 0xfd2398, class 0x247a4c) slot +8 = 0x26b34, and that handler's
  binary search reaches the toggle ONLY on `cmp dx,0x3e / jb 0x27cce /
  jbe 0x27824` (0x26b6b/0x26b75) — 0x3b..0x3d go elsewhere, 0x3f..0x41 elsewhere.
  The parameter arrives in the SENDER's ebx (0x56ca4 0x56ca8 `mov edi,ebx` ->
  0x56cda `movsx edx,di` for the ID) which the handler spills to [esp+0x10] at
  0x26b41 — the same slot its `mov dl,[esp+0x10]` at 0x27828 reads.
- RESOLVER: 0x27828..0x27846 toggles the bits of [COSMOSWnd+0xd8] named by that
  byte (set if clear, clear if set — one shot per click), then 0x2784c
  `call [class+0xc]` repaints the map; returns -1 (claims the message).
- PRESENTATION: the star paint leg 0x29976 `mov cl,[eax+0xd8]` / 0x2997c
  `test edx,ecx; je skip` gates the per-race colour ramp at 0x29980.
  THE STRIP PAINTER IS NOT ON THIS PATH (zero +0xd8 reads in 0x322f4).
- PORT: ui.cpp `raceVisibleMask ^= (1u << *slot)` on click, consumed by the star
  tint / system rows / ship rows (ui.cpp:5335/5360/5486) AND by raceSlotFace,
  which is correct because bit2 and the mask toggle in the same click arm and
  both start set (saves carry flags 5 and mask 0xff). Witness
  scripts/tP19f_CLICKpwitness.py: click keeps (0,85,40)x191 and drops the ring
  72->0, hover gives the bright (0,142,69), second click restores ring 72.
  Row status: PORTED 2026-12-28 (tP19f).

### RC-3 the button face of a race NOT in this game
- INPUT: none. STATE: the windows.txt loader loop 0x58ae6..0x58b3e leaves bit0
  clear for k >= word[state+0xd88], and NOTHING clears bit0 afterwards (writer
  census over 140190 decoded instructions: bit0 is written whole by fn 0x31d58
  only, bit1 at 0x31f7b/0x31fab, bit2 at 0x320bf/0x320c5).
- PRESENTATION: jumptable arm 0 -> the family-invariant grey +4; no hover face,
  and RC-1/RC-2 both abort on the bit0 predicate.
- PORT: `i >= raceSlotCount -> kRaceSlotFrameHidden`, with raceSlotCount =
  Campaign::ownerCount() (main.cpp aiWant = min(7, owners)-1). UNWITNESSED on the
  port: the port has never been run with ownerCount < 7, so the grey arm is
  code+pin only. Witness rig when wanted: drive the Begin wheel to species=4 and
  photograph the strip (tNG-B B4 already plumbs species -> owners).

## NAMED SEAMS ON THIS SURFACE (open, do not re-measure)

- The two +0/+1 faces are MEASURED ART but an INFERRED STATE: no capture has ever
  shown flags 1/3 (140/140 saves carry flags 5 or 0, and the mask reads 0xff in
  all 140), because taking the screenshot and clicking are mutually exclusive on
  the live session. The port's filtered face rests on the jumptable arms plus the
  face census, not on a vendor screenshot.
- fn 0x31d58's caller 0x32284 passes the hit INDEX where the callee matches its
  edx against the record's BIT id at rec+0, which cannot match for slot > 0 —
  either that call site is unreachable or the id/index duality is real. Read it
  before porting any other leg that calls 0x31d58.
- The queued sender fn 0x56ad4 (used by 0x2f32c/0x2f4f9 with the same +0x43-high
  id, drained by the pump fn 0x56b5c, 9 callers in the main loop) is a SECOND
  route to the same handler. RACECONTROLS SENDPARAM1/2 are both 0 in windows.txt,
  so the queued path would toggle ZERO bits; the per-slot bit comes from the
  direct 0x56ca4 send. Not ported (the port has no message queue).
- The port has no message queue and no control-word: it models bit2 and the mask
  with the single `raceVisibleMask`. That is faithful ONLY while both toggle in
  the same click; if a future port feature ever hides a race without a strip
  click (an AI event, a diplomacy change), the button must keep its ring and the
  map must still hide — that needs the two quantities split.
