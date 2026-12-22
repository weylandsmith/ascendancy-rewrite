# tP9-RSHOVERETA-Q12 — mid-game VENDOR witness of the "(N days)" branch

Assigned by docs/STATE.md NEXT ACTION 2026-12-22 (Q12, promoted out of the
queue by tRIG-1). The law is CLOSED (docs/re/_wip_tP9RSHOVERETA.md F1-F12,
OQ-P9RSHOVERETA); what was missing was the visual witness on the ORIGINAL at a
state where RESsum > 0 — a fresh game can only ever show "(No Progress)".

## RESULT: THE WITNESS LANDED — the vendor renders "(37 days)" exactly as the
## closed law predicted from the save bytes, computed BEFORE the screenshot.

WITNESS RUN work/r1/tP9RSHOVERETA-Q12-20261222-033004 (instrument
scripts/tP9RSHOVERETA_Q12_session.py, witness run/q12_witness.json, screenshots
shots/04_research_nohover.png + 05_research_hover_node.png):

W1 THE STATE WAS PINNED, NOT ASSUMED. The autosave taken 4.1 s after the
   screenshot (slot 43.sav, mtime gap recorded in the witness JSON) decodes
   turn=1086 in_game=True, and the law chain (F5/F6/F7) applied to THAT
   snapshot's own bytes gives: RESsum=520 (80 owner-0 planets, word[rec+0x46]),
   rate = TRUNC((520+1)^0.85) = 203, prog word[0x2b84a0] = 4279, studied row
   word[0x2b8492] = 59, cost word[59*75+0x2b6782] = 11760, owned byte 0 ->
   days = max(1,(11760-4279-1)//203+1) = 37 -> "(37 days)". Row 59's name read
   out of the same snapshot at record base row*75+0x2b6744, name 60 B @+2
   ^->space (OQ-013 law) = "Megagraph Theory".

W2 THE PIXELS SAY THE SAME THING, READ MECHANICALLY (vision is not evidence,
   tRIG-1 law). scripts/tP9RSHOVERETA_readline.py DP-tile-decodes a screen band
   against the vendor .fnt atlas (fnt.md law: advance == glyph width, 0xFF bg)
   and reports mismatch-pixels/char. On the screenshot, bigfont, band y232..243:
     "(37 days)"  mismatch 0.00/char
   Discrimination (scripts/tP9RSHOVERETA_glyphfit.py template fit over the same
   band): "(37 days)" cov=1.000 strays=0; "(36 days)" 0.857/8; "(38 days)"
   0.851/8; "(37 day)" 0.929/6; "(No Progress)" 0.318/67. The reading is
   unique — the digit is a 7, not a 6 or 8, and the plural 's' is present.
   The full pane decoded at 0.00 mismatch, matching the human read of the same
   PNG: "Current Project" y134, art, "Megagraph Theory" y219, "(37 days)" y232,
   "Allows" y266, "Internet" y289 (root coords; the header reads "Chanmachies
   Knowledge" — race 0 of this campaign, and the rate prediction was made for
   race 0, so the header independently confirms the race index the law used).

W3 THE GATE WITNESS: the pane showed the days line with NO HOVER AT ALL — the
   cursor was parked at x=553 (rail column, x > RESWIN right edge 476 per
   windows.txt), so the hover word stayed 0xffff, pane row = studied row
   (selector 0x4862b..0x4866e), and the days line drew because row 59 is
   UNOWNED (gate 0x488ec = the row's owned bit, owned byte read 0 in W1).
   This is F4's prediction witnessed on the original: the days line is NOT
   gated on pane==studied-vs-queued. The hover leg (cursor 120,330) produced an
   IDENTICAL pane decode — HONEST SCOPE: no hover-driven pane-row change was
   witnessed here (the warp did not move the hover word; that leg stays
   un-witnessed and is NOT what Q12 asked).

## HARNESS LAWS THIS ITERATION ESTABLISHED (these are why the run took 3 tries)

H1 THE tRIG-1 PHASE-B ZIP ROUTE DOES NOT RESTORE THE UI (correction to
   _wip_tRIG1.md WITNESS B's closing claim). Run
   work/r1/tP9RSHOVERETA-Q12-20261222-025235: the dfsg GUI loaded
   save-bank-20261221/60.sav ('Loaded. (Slot 60)', post-load autosave 42
   decodes turn=1086 in_game=True — the RAM law holds exactly as WITNESS B
   recorded) and the SCREENSHOT 10 s later is STILL THE TITLE MENU (orange
   frac 0.30, menu rows visible). The ZIP restores CPU+RAM as they were, and
   the ring's autosave ZIPs are taken while the production game sits IDLE AT
   ITS TITLE, so resuming execution resumes the title loop. t260's mid-campaign
   resume worked because ITS ZIP was captured inside a campaign. => For a
   mid-game UI, the route is the GAME'S OWN Return-to-Current-Game on a mount
   that INCLUDES work/r1/game/RESUME.GAM; the ZIP route serves RAM-only probes.

H2 THE RESUME BUTTON IS AT WINDOW-REL (318,333) IN THE CANVAS, NOT ROOT. The
   dfsg GUI adds a menubar: measured canvas origin root (80,117) vs window
   origin (80,100) -> game coords = window coords + (0,17). t250's
   RETURN_TO_GAME=(318,333) is GAME coords; the tRIG-1 phase-B menu clicks
   (315,8)/(350,197) are WINDOW coords including the bar. Mixing them clicks
   the wrong widget. Compute the offset from the measured canvas top
   (first orange row) — done in the session script.

H3 Escape AFTER Resume OPENS THE GAME MENU (run -032440: three Escape presses
   "to drain popups" put the title menu back and the rail click hit nothing).
   The rail rect (windows.txt NAME RESEARCH 474,208..632,238 -> centre 553,223
   GAME coords) is outside the centred popup column, so the rail click itself
   dismisses a popup; drain nothing, click the rail.

H4 THE DECODER'S OWN LAWS (scripts/tP9RSHOVERETA_readline.py, calibrated on
   docs/assets/refcap/original-species-research.png): (a) the research-screen
   text is BIGFONT (h=11) at scale 1 — 'Minions Knowledge' fits cov=1.000
   strays=0 at (191,55), smfont tops out at 0.469; (b) greedy glyph decoding
   FAILS (tiny glyphs like '.'/'::' win the symmetric-difference score inside a
   wide glyph's ink) — use DP tiling over exact column partitions; (c) vendor
   glyph templates have BLANK LEADING COLUMNS (bigfont 'M' col 0 empty), so a
   band decode must start ~2 columns left of the first ink or the first glyph
   can never match. With those three, the refcap header decodes at 0.00
   mismatch/char, which is the calibration bar for any future screen read.

H5 work/r1/game/RESUME.GAM md5 is 453c75f0 (the LIVE production campaign), not
   the Oct-29 backup 5b382afb that _wip_tRIG1.md quotes for work/r1/game-wp.
   The two scratch dirs now hold different campaigns; do not assume they
   match. The Q12 mount is a COPY of work/r1/game (gate 3n2 guards game/; the
   pristine dir was never mounted).

## WHAT THIS CLOSES
OQ-P9RSHOVERETA's stated RESIDUAL ("the rate>0 '(N days)' branch has unit +
live-RAM witnesses but no port-SCREEN witness ... a mid-game screen witness
rides the next rig run") is now CLOSED ON THE VENDOR SIDE: the vendor renders
"(37 days)" for exactly the state the closed law describes, read mechanically
at 0.00 mismatch with candidate discrimination. THE PORT SIDE of the same
residual (a PORT screenshot of the (N days) branch at rate>0) is a different
witness and is NOT covered by this run — the port's law is pinned by
researchview_days_line_t408 + researchview_rate_law_tP9rshovereta (suite 1092/0,
mutation-caught), and the port renders the same string from the same formula.
