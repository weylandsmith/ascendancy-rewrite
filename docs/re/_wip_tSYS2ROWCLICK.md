# tSYS2-ROWCLICK (D44 item 6) — row click blanks ALL right-rail button art

USER DEFECT: "clicking a planet ROW in the system view navigates nowhere AND
blanks ALL right-hand button art."

## F1 — REPRODUCED live on the port (scripts/tSYS2ROWCLICK_witness.sh,
## run 2026-12-09, /tmp/trowclick): RESUME -> home star Amoroso -> system
view -> row-0 click (543,180, band 0 of kBatListWnd). The port logs
"ui sysview row 0 select planet (marker)" (selection WORKS), and the rail
before->after diff is 28359 px spanning y1..472 — the bottom console rows
DIE: y403..433 loses 3844 px, y442..472 loses 3131 px, all to the (16,16,24)
backdrop colour (sampled px (570,418): (105,219,255)->(16,16,24)).

## F2 — THE VENDOR DOES NOT BLANK THE BOTTOM ROWS (banked CRELL witness pair
## work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png ->
## 81_row_after.png, same per-band diff method):

    band                    vendor before->after changed px | port changed
    hdr 0-49                      6146 | 5357   (detail header repaint - correct)
    row1 55-85                    5194 | 5220   (faces gone - correct, F11 law)
    row2 103-133                  4885 | 4881   (k19 chrome replaces faces - correct)
    list 142-394                 16286 | 1605   (build-slot list swap)
    gap 395-402                      0 |    0
    row4 403-433                     0 | 3844   *** PORT BLANKS, VENDOR DOES NOT
    row5 442-472                     0 | 3131   *** PORT BLANKS, VENDOR DOES NOT

  Vendor after-frame bottom rows carry the FULL face art (sampled
  (570,418)=(105,219,255), (500,450)=(12,32,48)-face-well, (610,455)=
  (150,239,255) identical before/after). Non-bg count y395..473: vendor
  13572 before == 13572 after; port 13572 before -> 6597 after.

## F3 — ROOT CAUSE (code, rewrite/src/ui/ui.cpp:5137): the button-face loop
## is gated `for (i = 0; !sysDetail && i < kSysCtlCount; i++)` — detail mode
## suppresses EVERY control including the eight BOTTOM-console controls
## (RotateLeft/Right, ZoomIn/Out y403-433; TogGrid 557,403-587,433;
## TogElevation + Recenter 596,403/442-...; Abandon 479,442-548,472 per the
## windows.txt table in sysview.h). The tSYS2-DETAIL F11 law (faces gone,
## row2 = k19 chrome 5394/5394, row1 = black + disc bleed) was measured on
## the UPPER bands ONLY (y55..133) and the fix over-applied it to the whole
## rail. The vendor detail repaint fn 0x16420's body rect is
## {466,0,639,[child+0x8c9]+8 = 94} + the k19 frame record (174x141 ->
## y0..141) — it STRUCTURALLY CANNOT touch y>=403 (docs/re/_wip_tSYS2DETAIL
## .md F6 BODY RECT); the 0-px measured diff above confirms it.

## F4 — FIX: gate the suppression on the CONTROL'S BAND, not the whole rail:
## detail mode skips faces whose rect is inside the frame band (rect.y1 <
## 200: the row1 y55..85 + row2 y103..133 controls), and keeps painting the
## y>=403 console faces in BOTH modes. k19 still covers row2 exactly
## (5394/5394 law unchanged — the skip there is what lets k19 show through).

## F5 — "NAVIGATES NOWHERE" HALF: the vendor row-click law is SELECT +
## detail-mode repaint, NOT navigation — the tSYS2A F4b witness pairs show
## the field "unchanged blob-for-blob except the [selection] box". The port
## already implements that (sysRowHit -> sysSelRow/sysSelDot + marker +
## detail panel, all fired in F1's log). The user-perceived "navigates
## nowhere" is consistent with the blanked console: rotate/zoom/recenter
## buttons become invisible after the first row click. Interactivity itself
## was never broken (sysCtlFor is evaluated before sysRowHit and is not
## gated by sysSelRow) — witnessed in F6.

## F6 — POST-FIX WITNESS (same script, after the ui.cpp gate fix):
## (a) bottom rows y395..473 non-bg px after a row click: EXPECTED vendor
##     value 13746 (= the whole band x466..639 y395..473 is non-background
##     BEFORE and AFTER on the vendor pair; the F1/F2 note above quotes
##     13572 for the y395..472 range — same measurement, one row narrower:
##     13746 - 3844 - 3131 = 6771 is the port's PRE-FIX after-value, and
##     13572 - 3844 - 3131 = 6597 over the narrower range. Both re-measured
##     this iteration on /tmp/trowclick: vendor 13746 -> 13746 with 0 changed
##     px in both console bands; port 13746 -> 6771 with 3844 + 3131 changed).
## (b) row1/row2 laws unchanged (row2 = 5394 k19 chrome; row1 = black +
##     disc slice only).
## (c) rotate still works AFTER a row click: click RotateLeft after the row
##     click -> the app must log the yaw change ("ui sysview cam yaw").

## F6 RESULT — PASS (scripts/tSYS2ROWCLICK_witness.sh, run 2026-12-09,
## /tmp/trowclick4, port build WITH the parent-based gate):

    band             port changed   vendor changed   non-bg before -> after
    hdr  0-49                5357            6146     8700 ->  8700
    row1 55-85               5220            5194     5394 ->  5394
    row2 103-133             4881            4885     5394 ->  5394
    list 142-394             1605           16286    43202 -> 43202
    gap  395-402                0               0     1392 ->  1392
    row4 403-433                0               0     5394 ->  5394
    row5 442-472                0               0     5394 ->  5394

  assert(1) bottom console rows survive the row click: PASS (0 changed px in
    BOTH console bands and face px 5394 -> 5394 each — the vendor's exact
    numbers, reproduced).
  assert(2) the UPPER-rail detail laws still fire: PASS (row1 5220 vs vendor
    5194; row2 4881 vs vendor 4885 — the faces still go and k19 chrome still
    replaces them, so the fix did NOT re-expose the suppressed faces).
  assert(3) the console is still LIVE after the row click: PASS — clicking
    BATROTLEFT (486,418) after the row click moves the camera
    ("ui sysview cam yaw 0.00" -> "0.03"). Before the fix the buttons were
    invisible there (the user's "navigates nowhere").

## F5b — THE DISCRIMINATOR IS THE windows.txt PARENT, NOT A y THRESHOLD
## (this replaces F4's "rect.y1 < 200" heuristic, which was right by
## coincidence). Re-reading extracted/ascend00/windows.txt ln 1193..1420
## record-by-record, the 17 state-16 console records split EXACTLY along the
## measured boundary by PARENT window:
    PARENT BatModeWnd  (the FIELD window, rect 7,7-465,472):
      TOGGRID 557,403-587,433 | BATROTLEFT 479,403-493,433 |
      BATROTRIGHT 494,403-509,433 | BATZOOMIN 518,403-548,418 |
      BATZOOMOUT 518,419-548,433 | TOGELEV 596,403-626,433 |
      RECENTER 596,442-626,472 | ABANDON 479,442-548,472      -> 8 records
    PARENT BatControlWnd (the rail window whose FRAME the detail repaint
      replaces; its own rect is 0,0-0,0 parent-only):
      Pass 479,55-522,85 | Repeat 531,55-574,85 | Auto 583,55-626,85 |
      My^Items 479,103-548,133 | Other^Items 557,103-626,133 |
      W 479,103-509,133 | S 518,103-548,133 | Z 557,103-587,133 |
      I 596,103-626,133                                        -> 9 records
  Every BatModeWnd record has y0 >= 403 and every BatControlWnd record has
  y1 <= 133, so the parent partition and the y=395/403 measured boundary
  coincide EXACTLY — but the parent is the CAUSE: fn 0x16420's mode!=0 arm
  repaints the BatControlWnd frame region (body rect {466,0,639,94} + the k19
  frame record 174x141 at (466,0), docs/re/_wip_tSYS2DETAIL.md F6/F13) and
  BatModeWnd is a different window it never touches. The port now encodes the
  CAUSE: SysCtlControl gains a `parent` field carrying the windows.txt PARENT
  verbatim, and sysCtlSuppressedInDetail(parent) (ui/sysview.h) is the gate.

## F7 — PORT CHANGE + PINS. ui/sysview.h: `SysCtlParent` enum + the `parent`
## field + sysCtlSuppressedInDetail() carrying the law and its measurements;
## ui/sysview.cpp kSysCtl[] carries the 17 verbatim PARENT values; ui.cpp's
## button-face loop gates on the PARENT predicate instead of the whole-rail
## `!sysDetail` loop condition (the defect). PINS
## rewrite/tests/test_rowclick_tsys2rowclick.cpp x4: the table's parent field
## vs a hand table; the partition law (BatModeWnd never suppressed + always
## y0>=403, BatControlWnd always suppressed + always y1<=133, 8/9 census);
## a VENDOR-DATA pin that parses windows.txt itself and confirms, for each of
## the 17 records, that a record with that NAME + that PARENT + that rect
## exists (recurrence-tolerant: NAME W also appears under WMGRDEBUG); and a
## wiring pin (the parent predicate is in ui.cpp AND the whole-rail loop gate
## is gone). MUTATION PROOF 2/2 CAUGHT: (M1) sysCtlSuppressedInDetail ->
## `return true` (the whole-rail defect) = 17 failed checks across 3 tests;
## (M2) the original `for (i = 0; !sysDetail && ...)` loop gate restored = the
## wiring pin fails on BOTH its arms. Suite 861/0 (was 857/0), zero warnings.

## F8 — NAMED RESIDUE, NOT CLOSED BY THIS ITERATION (do not count F6 as
## closing it): the port's detail-mode UPPER rail is sparser than the vendor's
## in the header band. Non-black px y0..49 port 2912 vs vendor 5654; y55..85
## port 835 vs vendor 3071 (same bboxes x466..639). The CHANGED-pixel counts
## match closely (5357 vs 6146; 5220 vs 5194) because both sides remove the
## faces, but what the vendor PAINTS BACK into the header after the row click
## (the detail body disc + emblem + object name) is roughly double the port's.
## This is the pre-existing tSYS2-DETAIL named seam set (detail-row item ART,
## 0x39b6c grey-state, the emblem-box owner ramp, detail row pitch) — see
## docs/re/_wip_tSYS2DETAIL.md F13/F14 named seams. The list band shows the
## same shape (port 1605 changed px vs vendor 16286): the port has no
## build-slot row ART yet, so its detail list is emptier. OUT OF SCOPE for
## D44 item 6 (which is the blanked console), and it is NOT a regression this
## iteration introduced — the same numbers hold pre-fix.
