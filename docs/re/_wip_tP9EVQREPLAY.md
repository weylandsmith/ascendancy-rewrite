# tP9-EVQREPLAY — does the vendor's EVENT-POPUP ring survive a title return?

Task: playtest-9 Q3. The port re-queues the WHOLE event history every time the
player returns to the title, because the notice watermark `noticeSeen` is a
LOCAL of runCampaignUi (rewrite/src/ui/ui.cpp:331, drained at ui.cpp:1239-1259)
while `camp.events_` survives the title eject (main.cpp:790-800) and round-trips
saves (camsave.cpp:317/537). The vendor-fact question from STATE NEXT ACTION:
is the vendor's notice ring DRAINED/CLEARED at eject/title-entry, or does it
SURVIVE?

All addresses payload-relative in work/ascend_restored.bin (base-0), capstone
5.0.7 via scripts/t399_disasm.py under /home/hrethric/tools/revenv/bin/python.
Census tool: scripts/tEVQESCAPE_xref3.py (aligned-displacement xref, anchors =
Ghidra fn starts + direct call/jmp targets, range 0x14bb0..0x82bb0).

## F1 — THE RING'S FIELD LAYOUT (measured this iteration, refines
## _wip_t309.md / flowmap-eventpopup.md)

The ring lives on the global game object 0x7a35c (aicode.md:1136,
planets-ui.md:810). Fields (offsets relative to the object):

  word +0x4758  SCREEN-history ring top-after-pop (NOT part of the event
                ring; see F3 — the two rings interleave in one dword)
  word +0x475a  EVENT RING WRITE CURSOR (== count, since it never wraps;
                the "full" test compares it to 0x20)
  word +0x475c  EVENT RING READ CURSOR
  records       10 bytes each, base +0x475a: type word at +0x475e,
                u32 param at +0x4760, u32 param2 at +0x4764
                (0x55a92 / 0x55aac / 0x55ac5 write stride 10 off the
                write cursor; 0x55cbc..0x55cdf reads the same stride off
                the read cursor — 0x55cd3 loads the record dword at +0x475c
                then 0x55ce5 `sar ecx,0x10` = the type word at +0x475e)

Proof the two cursors are distinct words, not one counter:
  post fn 0x55a60: 0x55a76 `edx=[eax+0x4758]>>16` (= word +0x475a) full-check
    `cmp edx,0x20` 0x55a7f; record written at cursor; 0x55acc/0x55ad9 INC word
    +0x475a ONLY (the read cursor is untouched).
  consume/advance 0x55d6f (inside the EVENTWIN pump fn 0x55ae8, size 0x723):
    dx = word[+0x475c] (read cursor), ++dx, store to +0x475c (0x55d7e);
    bx = word[+0x475a] (write cursor); IF dx==bx THEN 0x55d8a
    `mov word[+0x475c],0` AND 0x55d93 `mov word[+0x475a],0` — the ONLY
    zeroing sites for either cursor in the entire payload (F2).
  pump gates read the WRITE cursor: 0x54b51 `cmp word[+0x475a],0` (P1) and
    0x55b00 `[eax+0x4758]>>16` (P5) — so "ring empty" == "nothing posted since
    the last drain-to-equal", consistent with the 0x55d8a/0x55d93 pair reset.

## F2 — EXHAUSTIVE WRITE CENSUS: NO DRAIN SITE EXISTS (the answer)

Aligned-displacement census over the whole payload (0x14bb0..0x82bb0, anchors
1949) for the two cursor words:

  [+0x475a] 7 refs: 0x54b51 (pump P1 READ), 0x55acc/0x55ad9 (post-fn INC),
            0x55b46 (consumer READ idx), 0x55cbc (consumer READ idx),
            0x55d77 (advance READ), 0x55d93 (RESET to 0 — consume path)
  [+0x475c] 4 refs: 0x55cd3 (record type READ), 0x55d6f/0x55d7e (advance
            READ/INC-store), 0x55d8a (RESET to 0 — consume path)
  [+0x475e]/[+0x4760]/[+0x4764] 2 refs each: the post-fn store (0x55a92/
            0x55aac/0x55ac5) and the consumer read (0x55b58 lea / 0x55cd9 /
            0x55cdf). No third writer, no clearing loop.

So: EVERY store to the event-ring cursors lives inside the post fn 0x55a60 or
inside the consume/advance tail 0x55d6f..0x55d93 of the EVENTWIN pump 0x55ae8.
There is NO eject-side, title-side, or mode-side clear of the ring. A
`rep stos`/memset-style sweep was also checked: the only 0x304b4/0x303e8
(memset-like) call sites in the payload target 0x484f8 (0x100 bytes) and a
couple of stack/scratch buffers — never the 0x7a35c object. An imm32 scan for
any dword pointing INSIDE the ring byte range (0x7ea92..0x7eb1a) finds only
0x24db9, 0x35748, 0x35752, 0x3575e, 0x7d5e8, 0x7d628 — none a bulk clear of
the ring (0x357xx sites address the SCREEN ring 0x4736..0x4755 sub-range, see
F3; the 0x7d5xx/0x7d6xx hits are data-region pointers, not stores).

VERDICT: the ring SURVIVES. The vendor's ring state is campaign-object state,
cleared ONLY by being consumed (read cursor catching write cursor). EVIDENCE
ROLE: this is a TRIGGER-side/lifetime fact — there is no eject edge that
clears it, so no drain may be ported.

## F3 — THE INTERLEAVED SCREEN-HISTORY RING (why +0x4758 refs are NOT drains)

The dword at +0x4758 is shared with the 16-deep SCREEN HISTORY ring
(_wip_tESC1.md:71-72: screen stack WORD array @obj+0x4736 stride 2, DEPTH =
HIWORD +0x4756, TOP-AFTER-POP = +0x4758). The three other stores near the
event ring belong to that ring, in the state-setter / state-pop pair:
  0x56e10 (SET-STATE, callers 0x21733 boot/main-loop, 0x54d92, 0x54dba,
    0x55ea3, 0x57089): 0x56f27 reads word[+0x4758], 0x56f32 stores it +1,
    0x56f40 pushes the outgoing state id into the history ring
    [esi+edx*2+0x4736], 0x56f56 wraps the ring top to 0 when depth hits 0x10,
    0x56f5f INC depth word[+0x4756].
  0x57020 (POP-STATE, callers 0x54a1c, 0x54ebe, 0x55eb4): 0x5705b
    `mov word[eax+0x4758],dx` sets the popped id as the new top, 0x5706b
    tombstones the popped slot 0xffff, 0x5707c decrements depth, 0x57089
    re-SET-STATEs the popped id.
None of these touches +0x475a/+0x475c. The screen ring is a SEPARATE queue and
it, too, is never bulk-cleared.

## F4 — CONSEQUENCE FOR THE PORT (what to fix, and what NOT to)

Vendor law as measured: the notice queue's lifetime == the game object's
lifetime; entries leave it only by being displayed (0x55d6f advance,
0x55d8a/0x55d93 reset-on-empty). There is NO "clear on leaving the map" and NO
"clear on mode change" — records WAIT (that is EP-2's hold, 0x54b64).

The port's bug is therefore NOT "missing drain": it is that the port's
stand-in for the ring cursors (noticeSeen) has the lifetime of the SCREEN LOOP
instead of the campaign. The faithful fix is the SURVIVES branch of the task:
the watermark becomes campaign-scoped state (and travels with the save, since
in the vendor the ring is object state that a save/load carries around), not a
local that resets to 0 on every title return.

## F5 — SAVE-SIDE MEASUREMENT: the ring is EMPTY in every save (100/100)

Measured this iteration over ALL banked vendor saves (save-bank-20261219 +
live ring, n=100, base vote >=5, convention A member = B + 0x82bb0 + 0x7a35c
per tFIXUPAUDIT_registry.py):
  word +0x475a (write cursor) == 0 in 100/100
  word +0x475c (read cursor)  == 0 in 100/100
  depth +0x4756 == 0 and top +0x4758 == 0 in 100/100
  history ring +0x4736..+0x4755 == all-0xffff init canary in 100/100
(canary positive control: the 0xffff fill at 0x4736 is the init value named in
_wip_tFLEETLISTR8.md:232, so the addressing is right and these are true
zeros, not mis-addressed reads.)

LAW: a vendor save carries NO pending event notices and NO screen-history
entries. Whatever the serialisation mechanism, the MEASURED contract is:
after a load, nothing is queued. The port must match: on load, notice queue
EMPTY and the watermark at events_.size() (all history already shown).

## F6 — CONSEQUENCE, REFINED (supersedes the UNMEASURED note)

Vendor law (F2+F5): ring entries live on the game object and leave ONLY by
being displayed (0x55d6f advance; 0x55d8a/0x55d93 reset when read catches
write); NO eject/title/mode clear exists; a save/load round-trip carries an
EMPTY ring. The port bug is watermark lifetime: noticeSeen is a runCampaignUi
LOCAL (ui.cpp:331) so every title re-entry re-derives the whole events_
history into the queue (ui.cpp:1239). Fix = the watermark (and, for exact
vendor behaviour, the pending queue) survives the eject with the campaign;
on LOAD the queue starts empty and the watermark = events_.size() (F5).
EVIDENCE-ROLE: F2 is the TRIGGER-side lifetime fact (no drain edge exists ->
do NOT port a drain-on-eject); F5 licenses the load-time empty-queue init.
