# t631-PLANETNAME — "Advanced Chemistry shows Fertilization Plant" (2026-12-18)

USER REPORT (scratchpad/t631-build-notes.txt, Planet Screen note 7, playtest
build 2026-12-13): "After I researched Advanced Chemistry, the available
structures list when selecting a project incorrectly displays 'Fertilization
Plant', where it should be 'Artificial Hydroponifer'."

## Verdict (honest negative — the substitution is NOT reproducible and no code
## path can produce it on HEAD; row kept OPEN pending a fresh witness)

The reported substitution requires the port to conflate item 13's gate
(REQUIRES 52) with Advanced Chemistry (restree row 10). Every layer that could
carry such a conflation was measured this iteration and every one is
byte-identical to the vendor. The name-index-offset hypothesis class is DEAD.

## Measurements (all this iteration)

M1 — VENDOR LIVE ITEM TABLE (save-bank-20261213/41.sav, Memory member; item
record base for item 0 = 0x2b5ec8, stride 0x28, name field at record+0x0a,
REQUIRES byte at record+0x05):
  item  0 "Factory"                 req=255  OK
  item  7 "Artificial Hydroponifer" req=10   OK
  item 13 "Fertilization Plant"     req=52   OK
  item 24 "Orbital Docks"           req=16   OK
The port's loadPlanItems parse (economy.cpp) reproduces all 39 rows + the
terminator byte-for-byte (probe rewrite/tests/probe_t631planname.cpp dumps
name+req+flags+cost per row; every row matched the live vendor table).

M2 — VENDOR LIVE RESEARCH TABLE (same save; restree row name field at
record+0x0a, stride 0x4b; row 10 name found at 0x2b6abc):
  row  0 "Orbital Structures"       OK
  row  9 "Power Conversion"         OK
  row 10 "Advanced Chemistry"       OK   <- the tech the user researched
  row 52 "Ecosphere Phase Control"  OK   <- what item 13's REQUIRES 52 gates on
So in the ORIGINAL game, researching Advanced Chemistry can only ever unlock
item 7 "Artificial Hydroponifer" — the item the user says SHOULD appear. The
user's "should be" and the vendor's law agree; the port agrees with both.

M3 — VENDOR CHECKER REQUIRES LEG (work/ascend_restored.bin, 0x38340..0x383ad;
roles: PREDICATE inside the offer checker called from the list-fill loop at
0x3b786):
  0x3834d  mov al, byte [eax*8 + 0x73e45]   ; req = REQUIRES byte, item*0x28
  0x3835d  cmp eax, 0xff / je pass          ; 255 = ungated
  0x3836a  mov ax, word [0x74744]           ; tech count word
  0x38370  cmp eax, ecx / jle reject        ; pass only if count > req
  0x3837c..0x38392 eax = req*0x4b + 0x7478b ; research record base
  0x38398  sar eax, 0x18                    ; byte +0x18 = seen/race mask
  0x383a1..0x383ad 1<<race tested against it; je reject
The req indexes the RESEARCH table (stride 0x4b) and the item index indexes the
ITEM table (stride 0x28) — two different strides, no shared index variable. The
port's requiresAvailable() (ui/planetview.h / economy) is the same predicate.
There is no seam where item 13 could read row 10's flag or vice versa.

M4 — PORT LIST MEMBERSHIP (projectOptionsFor == the 0x3b6f3 fill loop, which
skips item 5 at 0x3b76a and calls the checker at 0x38386 per item): with restree
row 10 granted via the vendor completion pair hook (dbgSetSeenTech =
owned+seen, 0x46c4d+0x46c5d), the list gains item 7 "Artificial Hydroponifer"
and NOT item 13. Pinned as rewrite/tests/test_planame_t631.cpp
(t631planetname, 3 tests, all pass; mutation-checked — renaming the item-7
record to "Fertilization Plant" in economy.cpp's parse kills P1/P2, revert
verified clean).

M5 — BISECTION DEAD-END (recorded so no one re-walks it): git show 084b6dc4
(the ~2026-12-13 build) vs HEAD shows NO diff in economy.cpp's loadPlanItems
or in the projectOptionsFor name source, so the report cannot be a regression
introduced after the played build either. The remaining explanations are (a)
the played build predated 084b6dc4, or (b) the user saw item 13 legitimately
appear later in the same list (Fertilization unlocks on Ecosphere Phase
Control, which auto-research can reach) and read it against the wrong row, or
(c) a stale binary. None is reproducible offline.

## What this kills
- "name-index offset between planitem and restree tables" — DEAD (M1/M2).
- "port parse drifts from the vendor live table" — DEAD (M1, 39/39 rows).
- "checker conflates item index with req index" — DEAD (M3, distinct strides).
- "regression after 084b6dc4" — DEAD (M5).

## What would close it
A live witness: a port build where the user researches Advanced Chemistry and
the list genuinely shows Fertilization Plant — with the ui.cpp planlist debug
line (paint site logs "ui planlist opts n=... [...]") captured. No such log
exists in work/r1/playcap (grep "planlist opts" over work/ = 0 hits).
