# tP9-Q12b — PORT-side screen witness of the research "(N days)" line at rate>0

Assigned by docs/STATE.md NEXT ACTION 2026-12-22. The vendor side is CLOSED
(docs/re/_wip_tP9RSHOVERETA_Q12.md W1-W3: "(37 days)" read off the original at
0.00 mismatch/char). The open residual (ledger P9-RSHOVERETA, last paragraph)
is the PORT side: the port's fresh seed-5 state has RESsum 0, so the pane can
only ever draw "(No Progress)".

## STEERING CHECK (done before starting)
work/r1/playcap/live-timeline.jsonl grew (12,339,881,805 -> 12,339,905,506 B
between two stat samples, watcher pid 1037512 alive) BUT the turn is PINNED at
1086 across the last 400 MB (~3.5 h of wall clock, 15:13 -> 18:48) with an
IDENTICAL 26-ship signature (slot/owner/state/xyz tuple equal first-vs-last
row). That is the idle ring re-saving the same turn, not a new sitting, so
scripts/r1_t85g_sitting.py has nothing new to adjudicate and the assignment
stands.

## BLOCKER AND THE PROBE PLAN
Blocker: researchRateForDisplay(owner) = TRUNC((RESsum+1)^0.85) over the
owner's stored RES words (campaign.h:1589, vendor FUN_00046de0). A fresh
seed-5 campaign has NO res-producing items on the home star (planitem.txt
row 2 Laboratory res=1, row 8 Research Campus res=3, row 4 Metroplex res=1 —
the home star carries only Colony Base), so RESsum=0 -> rate 0 -> the
"(No Progress)" arm (ui.cpp:6356 researchDaysLine).

PLAN (witness-only hook, the --dbg-pending-build precedent, main.cpp ~778):
1. `--dbg-res-items N` adds item 2 (Laboratory, planitem res field 1) N times
   to the player's home star via the existing addItemForTest (campaign.h:811),
   then prints ONE witness line with the raw inputs the pane will use:
   home star, RESsum (sum storedResForTest over owner-0 stars), the port's
   researchRateForDisplay(0), the queued/hovered row, its runtimeCost, and
   techProgressFor(0). Witness print only — no law change, flag-gated so the
   seeded campaign is untouched without the flag.
2. Run under Xvfb: `--ui --resume --dbg-res-items N`, click the RESEARCH rail
   (553,223), warp-sweep for a hover hit over an UNOWNED node (the hover-true
   input is xsend `warp`, tP9-RSHOVERETA banked law), screenshot.
3. Decode the port's days band with scripts/tP9RSHOVERETA_readline.py (vendor
   bigfont DP tiling, 0.00 mismatch/char is the calibration bar) and compare
   against the value INDEPENDENTLY computed in python from the witness line:
   rate = TRUNC((RESsum+1)^0.85) (vendor 0x46e50 law), days =
   max(1,(cost-prog-1)//rate+1) (vendor 0x47010/0x47029).
4. DISCRIMINATION: two runs with different N (different rate -> different N
   days), so a decode that merely matched "some digits" cannot pass.

## RESULTS (both runs landed 2026-12-22, runs work/r1/tP9Q12B-6campuses-20261222-192809
## and work/r1/tP9Q12B-2campuses-20261222-192809; instrument
## scripts/tP9Q12b_port_witness.sh + the new --dbg-res-items hook in main.cpp)

W1 THE HOOK. `--dbg-res-items N` (main.cpp, the --dbg-pending-build precedent,
   flag-gated so the seeded campaign is bit-identical without it) injects N
   Research Campuses (planitem row 8, RES field 3) ACTIVE on the home star via
   addItemForTest and prints the arithmetic inputs:
   `dbg-res-items home=13 items=N RESSUM=<sum> RATE=<rate> queued_row=... prog=... cost=...`.
   The order gate CANNOT be used (a pending order is not an ACTIVE item — the
   vendor RES word is the active-item channel — and at turn 0 it refuses
   anyway: home pop 2 - Colony Base MPOP 2 = 0 free pop < UPOP 1).

W2 THE WITNESS (port side, the Q12b residual). Two runs, discrimination by N:
   N=6: RESSUM=19 RATE=12  -> pane band y168..176 decodes '(8 days)' 0.00
        mismatch/char (scripts/tP9RSHOVERETA_readline.py --face sm);
   N=2: RESSUM=7  RATE=5   -> decodes '(18 days)' 0.00 mismatch/char.
   INDEPENDENT arithmetic (python, from restree.txt row 6 Xenobiology file
   cost 90, row<=10 so runtime cost = file cost per the OQ-013 law):
   TRUNC((19+1)^0.85)=12, (90-1)//12+1 = 8; TRUNC((7+1)^0.85)=5,
   (90-1)//5+1 = 18. The pixels match the vendor law computed from the
   witness line BEFORE the screenshot, in both runs.
   DISCRIMINATION (scripts/tP9RSHOVERETA_glyphfit.py over the same band):
   run N=6: '(8 days)' cov=1.000 strays=0 vs '(18 days)' 0.842/6,
   '(7 days)' 0.941/11, '(9 days)' 0.989/1, '(No Progress)' 0.313/44.
   run N=2: '(18 days)' cov=1.000 strays=0 vs '(19 days)' 0.990/1,
   '(8 days)' 0.934/8, '(No Progress)' 0.320/53. The reading is unique in
   both directions (a 13-pixel band can only carry one exact tiling).

W3 THE GATE SIDE-WITNESS (port mirror of vendor W3): screenshot 03_hover
   (hover row 6 UNQUEUED, before the click) ALREADY shows "Xenobiology /
   (8 days)" with NO "Current Project:" header — the port's !paneOwned gate
   (ui.cpp, 0x488ec mirror) draws the days line on a hovered unowned row, and
   02_research_open (no hover, nothing queued) shows the pane fully BLANK —
   paneRow=-1 draws nothing, matching the t268 vendor blank.

W4 HONEST RESIDUALS: (a) the rate comes from INJECTED items, not from a
   campaign the player built — the law's INPUT path (storedResFor sum) is the
   same one the pinned unit tests exercise, but no naturally-played port
   campaign was photographed (the fresh seed-5 state cannot produce RESsum>0
   in the first turns without play; the vendor witness W1-W3 covers the
   natural-state side on the original); (b) RESSUM=19 for 6x3=18 item field
   means one campus landed on a class-4 cell and took the +1 class bonus
   (channelAccFor T35 law) — consistent, but it means the witness line, not
   the item count, is the arithmetic source; (c) the port pane is smfont —
   the vendor research pane at turn-1086 was bigfont (Q12 W2) — the FONT
   choice of the port pane is NOT what this row witnesses (the string and its
   gate are), and is not newly claimed here.

## HARNESS NOTES
- scripts/tP9Q12b_port_witness.sh shot() geometry parse: winpos prints
  "X Y W H title" — the tPF-5 template's rest-slicing must chain rest2=${rest#* }
  (a mis-slice there silently failed every shot with "geometry 0 0 640 480 ..."
  until fixed; same trap shape as tPF-5's own note).
- readline.py --face big on a smfont pane decodes garbage at ~3-5 mismatch/char
  (the band heights y168..176 = 8 rows already said smfont h=8); the
  0.00-mismatch selftest passes for big on the vendor refcap — face choice is
  per-screenshot, check band height first.
