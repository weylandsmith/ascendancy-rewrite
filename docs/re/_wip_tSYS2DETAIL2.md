# tSYS2-DETAIL-2 WIP — detail-row item ART + 0x39b6c grey-state + row pitch
# (2026-12-10 iteration; parent doc docs/re/_wip_tSYS2DETAIL.md F1..F14)

Assignment (STATE.md NEXT tSYS2-DETAIL): (1) detail-panel item ART lib+record
law; (2) grey-state 0x39b6c semantics; (3) detail list ROW PITCH; (4) ship
k11 witness only if banked material answers it. Static-only, no capture.

## F0 — SITTING CHECK
live-timeline.jsonl mtime 2026-12-09 12:10, size 11,349,156,304; today
2026-12-10 10:33 — no newer sitting evidence than the last iteration's check
(STATE.md updated 2026-12-09T16:40 says ring banked max turn 1086). No new
sitting -> r1_t85g_sitting.py NOT owed; assignment stands.

## F1 — 0x39b6c IS A PURE 4-CASE ITEM SWITCH (recursive-descent disasm,
## scripts/tSHIPYARD2_disasm.py RANGE 0x39b00..0x3a600 start 0x39b6c, this
## session; work/ascend_restored.bin linear==file):
Signature: eax=rec (planet record), dl=BYTE slot item id, ebx=&OUT_a,
ecx=&OUT_b, edi=&OUT_c (null-validated at 0x39b7c..0x39b84 -> assert 0x2a428
(0x4a4,"0x8496d") on null). ret 4.
  item==0x1c (28 Orbital Missile Base): [ebx]=0x2d [ecx]=7 [edi]=1
  item==0x1d (29 SR Whopper):           [ebx]=0x2d [ecx]=7 [edi]=3
  item==0x1e (30 LR Whopper):           [ebx]=0x5a [ecx]=8 [edi]=3
  item==0x11 (17 Tractor Beam):         [ebx]=0xc8 [ecx]=0 [edi]=2
  any other item:                       OUTS UNWRITTEN (fall-through 0x39c08)
=> 0x39b6c is NOT availability/buildability: it is the ORBITAL-SPECIAL
PROGRESS-PARAMETER function — (a=range, b, c=kind) per special item. The four
items are EXACTLY the file-flag-4 set (F8 of the parent doc). For every item
outside the four, OUT_a keeps the caller's initialiser.
CALLER 0x16bcb..0x16bf6 (detail-list builder): OUT_a local [esp+0x368] is NOT
initialised on the fast path (stack reuse) — the grey decision
`a!=0 && slot_word>>8==0` therefore keys on the SPECIAL-item range field only
for items 28/29/30/17 (a=45/45/90/200, always !=0 -> GREY iff slot high byte
== 0), and on STACK GARBAGE for all other items — but the include gate
0x16b7c admits ONLY flag-4 items, so the reachable set is exactly the four
specials. GREY LAW (reachable): row greyed iff the slot word high byte == 0
(i.e. NOT (slot_word & 0xff00)); for the four specials a!=0 is always true.
Vega witness slot word 0x101 -> high byte 1 -> NORMAL — matches the witness
(green normal row). SEMANTIC of the high byte (progress seed): tPLN26
0x38b54 seeds WORD[cell+2] |= progress<<8 at build start -> high byte != 0 ==
BUILD IN PROGRESS; high byte 0 + occupied -> NOT YET STARTED -> greyed. [the
0x38b29 FLAG&4 progress-seed path in _wip_tPLN26.md:127 corroborates]

## F2 — ROW-MODE STORAGE (0x32ee0 disasm this session): list rows are 8-byte
{data@+0xc7+8i, mode@+0xcb+8i}; 0x32ee0 bounds idx u16<0x100 (assert
0x66b/0x18b8), writes [list+0xcb+8*idx]=ebx. The detail builder 0x16c0d passes
ebx=1 greyed / 0 normal. PAINTER DISPATCH 0x33058 (the listbox paint loop):
per row calls [list+0x8fa](eax=list+0x8d1, ebx=[+0xcb+8i] MODE, edx=[+0xc7+
8i] data, ecx, push byte [list+0xc5]) — tSYS2A's live witness ebx=0x80000001
edx=0x2701d4 (Crell II) => the high bit of the mode word is the SELECTED flag
(0x80000000) and bits 0..15 the grey mode — CONFIRM the flag decode from the
painter body (F3).

## F3 — THE ROW PAINTER = [list+0x8fa] virtual: vtable slot init NOT yet
found (searching 0x7a35c-family vtable in data seg). NEXT.
