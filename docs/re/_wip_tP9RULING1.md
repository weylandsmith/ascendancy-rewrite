# tP9RULING-20261220 — playtest-9 defect triage (one row per complaint)

Task: STATE.md NEXT ACTION tP9RULING-20261220 (TRIAGE only). Ruling text:
docs/DECISIONS.md "USER RULING 2026-12-20 00:58:23" (line 1698). Witnesses:
scratchpad/t688-white-discs-over-objects-wrong-depth-and-ship-not-drawn-in-system-{1,2,3}.png,
scratchpad/t688-orbit-build-ship-art-and-text-still-misaligned.png,
scratchpad/t688-shipbuilder-rewrite-vs-original.png.
Method per row: reproduce-or-not against current HEAD, existing OQ row or new
row, code site. No fixes this iteration (fixes follow in later iterations by
priority). Priority groups are the ruling's own grouping.

Sitting check this iteration: live-timeline.jsonl last 400 KB = turn 1086
only (idle production loop, wall 01:49-01:52 same turn) — NO new sitting,
r1_t85g_sitting.py not owed. Assignment stands.

## GROUP 1 — System view (ruling's priority 1)

### S1 "Now it draws strange white circles over everything — first the sun, then the planets"
- Reproduce: NOT YET (needs a port run; screenshots exist — see S2 row).
- Existing row: NONE (new). OQ-SYSARTFLICKER (OPEN-QUESTIONS:4922) is CLOSED
  (zoom clamp + projection law) and is about art VANISHING, not white discs —
  different symptom; do not reopen it blindly.
- Candidate sites (unverified): rewrite/src/ui/sysview.cpp planet/sun painter
  (the S2 sun-disc tSYSSCR-7c and S3 list-row sphere ports live there);
  nebula ring sysview.cpp ~:541 (nebring); a glow/halo primitive drawing
  white where the vendor draws nothing.
- Ledger: OPEN NEW ROW OQ-P9-SYSWITE.

### S2 "Objects don't correctly occlude other objects behind them" (planet-behind-planet and art-over-lines)
- Reproduce: screenshots t688-...-system-{1,2,3}.png are the witness.
- Existing row: NONE. OQ-SYSSCR's painter rows ported per-body drawing but no
  depth-sort law was ever measured for body-vs-body; grep found no
  depth-ordering claim in the port (sysview draws in fixed order).
- Candidate site: sysview.cpp paint order (star pass -> nebula -> planets ->
  lanes; the vendor's display-list order law 0x1d85d/0x1d893/0x1e698 is cited
  in OQ-SYSSCR only for nebula-vs-stars).
- Ledger: OPEN NEW ROW OQ-P9-SYSDEPTH (S1+S2 may share a cause: white discs =
  the occluder drawn as a flat disc; occlusion = missing depth sort).

### S3 "After ship has left orbit, it's not drawn as an object in the system. If I click the ship in the pane on the right, I can't do anything with it or move it anywhere."
- Existing rows: OQ-019 residue "(per-ship select + destination widget)
  UNTOUCHED, row stays" (OPEN-QUESTIONS:1006) covers the destination-widget
  half. sysview.cpp:827 comment: "orbiting records live in Campaign::orbiters()"
  — in-transit ship painting in the system view needs checking.
- fleetlist.cpp:128 FleetRowAction::PopScreen exists for orderTarget>=0 —
  the click path exists but the user reports nothing happens: needs a port-run
  reproduction before assigning.
- Ledger: OPEN NEW ROW OQ-P9-SHIPGONE for the draw+command half, cross-ref
  OQ-019 (fund-capture disposition applies to the per-ship model half).

## GROUP 2 — Event popups (ruling's priority 2)

### G5 "On returning to a game from the title screen, it apparently plays back all the event popups that have ever occurred in that game."
- Existing row: OQ-EVQ "EVENT POPUP SEQUENCING" OPEN (OPEN-QUESTIONS:4445).
- Mechanism hypothesis (unverified): ui.cpp noticeQueue (ui.cpp:330) drains
  model events by watermark (ui.cpp:1228 "drain NEW model events (watermark)");
  on title-return the port rebuilds the UI so the watermark resets to 0 while
  the model event log persists -> full replay. VERIFY the watermark's
  lifetime vs the title round-trip.
- Ledger: fold into OQ-EVQ (add P9-G5 sub-row).

### G6 "Popups have strange single-pixel outlines around buttons. Text not centered vertically."
- Existing rows: OQ-POPTEXT CLOSED (text layout law); tEVENTBTN ported the
  button BAND geometry (OQ-RESEARCH row, OPEN-QUESTIONS:3904). The outline
  and vertical centring are CHROME details neither row closed.
- Candidate site: the notice dialog painter in ui.cpp (noticeButtons() call
  site — band geometry ported; the well/outline draw is the suspect).
- Ledger: OPEN NEW ROW OQ-P9-POPUPCHROME.

### G1 "There was no event popup when my first ship build was completed."
- Existing row: OQ-EVQ (sequencing) is adjacent; the completion-notice for
  item 23 specifically is NOT covered — tPLN2-5 closed Ship->design screen,
  not the notice. campaign.cpp:1619-1636 completionNotice latch: check whether
  item 23 reaches the notice emitter at all (tORBITCELL measured the vendor
  completion block gates item-23's marker write at 0x3927a/0x3928b — the
  NOTICE leg is a different branch of the same block).
- Ledger: OPEN NEW ROW OQ-P9-NOBUILDPOPUP.

## GROUP 3 — Planet screen (ruling's priority 3)

### P1 "Ship picture and text still mis-aligned in orbital build slot" (screenshot witness)
- Existing row: OQ-SHIPLISTALIGN (OPEN-QUESTIONS:4663) — exactly this defect.
  tSHIPLIST-CAP1/CAP2 measured everything except the item-23 swapped-lib geo +
  label column (research-gated out of the scratch campaign's list). QUEUE-2
  tSHIPLIST-CAP3 is the capture that closes it. The screenshot is a WITNESS
  ADDITION to that row (the misalignment persists in the user's build), not a
  new row.
- Ledger: OQ-SHIPLISTALIGN stays open; append the t688 witness note.

### P2 "When ship is current project, the planet current-project rectangle in the upper right shows 'orbital missile base' art."
- Existing row: NONE new; candidate: ui/projbox.cpp (the current-project
  rectangle painter) — art index for item 23 likely falls through to a wrong
  record (28 = Orbital Missile Base is item 28; an index mix-up class).
  Cross-ref OQ-SHIPLISTALIGN (same item-23 art-index family, different site).
- Ledger: OPEN NEW ROW OQ-P9-PROJART.

## GROUP 4 — Shipbuilder (ruling's priority 4; ruling itself: "terrific progress ... small things off")

### B1 "Defaults to enormous hull, before it's been researched. Should default to small."
- Candidate site: ui/shipdesign.cpp hullCycleNext (:42) gates LARGE/ENORMOUS
  by unlock, but the INITIAL hull selection default is the suspect (default 3
  = enormous per hullClass default noted in tORBIT-CELL-C: "both creation
  sites left hullClass at the struct default 3").
- Existing row: OQ-SHIPBUILD2 OPEN (OPEN-QUESTIONS:4996) — add B1 as sub-row.

### B2 "The currently-selected device should be shown (text and art) in the middle top box"
- Existing row: OQ-SHIPBUILD2 — add B2 as sub-row (design-screen info panel).

### B3 "Top-left box and hull-cells box should have black background; race art missing from top-left box"
- Existing row: OQ-SHIPBUILD2 sub-A closed the backdrop once (2026-12-17) —
  the user says it is STILL wrong in specific boxes; reopen as B3 sub-row
  with the t688-shipbuilder-rewrite-vs-original.png witness.

## GROUP 5 — Save screen / music (ruling's priority 5, "lower")

### G2 "Save should work from title screen"
- title.cpp:1500 tTITLE-SAVE exists (BootState::Save wired to the writer per
  tSHIPYARD-5-SAVE). User says it does NOT work from title with a game in
  progress. Needs a port-run repro of title->Save with a live campaign.
- Ledger: OPEN NEW ROW OQ-P9-SAVETITLE.

### G3 "Original UI (mineral frame etc) missing in save and load screens"
- Same surface as G2 (runLoadScreen, ui.cpp:1479/1510). Chrome = the vendor
  LOADSCREEN/SAVE window records in windows.txt (frame art). Fold with G2 as
  sub-row: OQ-P9-SAVETITLE covers function; chrome = OQ-P9-SAVECHROME.

### G4 "Does the rewrite ever play more than one song? Original cycled songs while I played."
- Port: title theme00 (title.cpp:383, audio.md §3.3/§6.6); in-game music
  cycling NOT ported (ui.cpp:8180 cue table is MOVIE-only: intro00/intro01).
  OQ-022 CLOSED says the vendor's span-vs-check engine is INACTIVE in captured
  states — but the user's recollection of in-game cycling is a NEW witness
  that the vendor cycles tunes somewhere else (menu/in-game). Needs RE of the
  vendor's tune-cycling driver before porting.
- Ledger: OPEN NEW ROW OQ-P9-MUSICCYCLE.

## fund-capture disposition (OQ-019 + OQ-016)
Ruling re-confirms fund-capture; DECISIONS.md standing rule: describe in
plain language on the next ruling page (already recorded). No ledger change
beyond noting the re-confirmation; OQ-019's per-ship-model capture wish rides
the FLEET-LIST capture queue row (STATE.md QUEUE).

## PRIORITY ORDER for follow-up iterations (ruling's own grouping)
1. S1+S2 (OQ-P9-SYSWITE/OQ-P9-SYSDEPTH — likely one cause), S3 (OQ-P9-SHIPGONE)
2. G5 (OQ-EVQ), G6 (OQ-P9-POPUPCHROME)
3. P1 (OQ-SHIPLISTALIGN + CAP3 capture = QUEUE-2), P2 (OQ-P9-PROJART)
4. B1/B2/B3 (OQ-SHIPBUILD2 sub-rows)
5. G2+G3 (OQ-P9-SAVETITLE/SAVECHROME), G4 (OQ-P9-MUSICCYCLE)

## CODE-SITE FINDINGS (triage probes, this iteration)

### G5 REPLAY ROOT CAUSE FOUND (static, cited)
ui/ui.cpp:331 `size_t noticeSeen = 0;` is a runCampaignUi LOCAL (function at
ui.cpp:136), while the event log camp.events_ is a Campaign MEMBER
(campaign.h:1992) that SURVIVES the title round-trip (main.cpp:790-800 eject
law: "ejects to the TITLE menu with the campaign ALIVE in RAM"; the for(;;)
loop re-enters runCampaignUi with the SAME Campaign object). So every re-entry
resets the watermark to 0 and the drain loop ui.cpp:1244
`while (noticeSeen < allEv.size())` re-queues the ENTIRE history — exactly the
user's "plays back all the event popups that have ever occurred". The port
persists events_ through camsave too (camsave.cpp:317/537), so a LOAD replays
everything as well. FIX DIRECTION (next iteration, needs vendor RE first): the
vendor's ring is runtime state posted by 0x55a60 — is the ring SURVIVING a
vendor title return, or does the vendor drain it before eject / clear it on
entry? Measure the ring lifetime (0x55a60 writer census + the eject path)
before choosing: drain-before-eject vs persist watermark with the campaign.
Row: OQ-EVQ (open) gains sub-row P9-G5 with this cited mechanism.

### S1/S2 WHITE DISCS — mechanism located (static; pixel witness pending)
ui.cpp:6693/6705 filledCircle in the system-field planet pass. Two arms draw a
FLAT FILLED DISC at the body's projected point: (a) the owner-colour overlay
gated on pendingItemFor(selected)>=0 (the tSYSSCR build-marker, colour
kOwnerRgb[owner%7] — layout.cpp:61 index 0 = {255,255,255} PURE WHITE for the
PLAYER); (b) the no-art fallback arm. kNeutralRgb is dark (40,40,40), so the
white discs are PLAYER-owned bodies: owner 0's marker/fallback disc IS white.
Pixel witness (scratchpad screenshot 1, PIL cluster scan): near-white clusters
(255,255,255 / 232,232,234) at img (227,227) n=89 bbox 222..232 (~11px),
(247,197) n=26, (143,213) n=26, (201,267) n=26 = 4 small white discs on stalks
+ (188,191) n=7 near the sun — consistent with white owner-discs at several
bodies, NOT just the one build-marker. Hypothesis (unverified): artRec<0
fallback firing on bodies that SHOULD have art (orbitArtRecord domain check
campaign.h:719 returns -1 out of domain), or the build-marker firing on more
than one body. The big blue planet in the screenshots draws with no white disc
(art OK there). Occlusion (S2): the planet pass draws in `dots` order with
stalk-first/body-next and NO depth-keyed sort beyond row order — a body drawn
later always overpaints an earlier one regardless of projected depth; the
vendor's display-list order law (0x1d85d draw order) is cited in OQ-SYSSCR only
for nebula-vs-stars, never body-vs-body. Both S1 and S2 live in the SAME paint
pass (ui.cpp ~6595-6710) — fix together, one row OQ-P9-SYSWITE.

### S3 SHIP-AFTER-ORBIT — mechanism located (static)
sysview.cpp:827 comment + systemRowList: orbiters() is deliberately NOT
iterated (vendor clip builder 0x1d6bb admits ONLY kind-4 in-system ships —
that part is cited law). But the user reports the ship is missing AFTER
LEAVING orbit (kind 3->4 via shipLeaveOrbit -> fleet_ with from==star) AND the
fleet-pane click does nothing. fleetlist.cpp:128 maps orderTarget>=0 ->
PopScreen; the HOLD case (orderTarget<0) path and the system-view DRAW of a
kind-4 ship as an OBJECT (not just a list row) both need port-side
reproduction first. Candidate gap: systemRowList admits ships with from==star
into the LIST, but the object pass (dots) has no ship entries — check whether
the vendor draws kind-4 ships as system-field objects at all (OQ-SYSSCR S3 list
law covers the LIST; the object-draw arm 0x1a6d8 kind arms were only cited for
lanes/planets). Row OQ-P9-SHIPGONE; cross-refs OQ-019 residue (per-ship
destination widget, OPEN-QUESTIONS:1006) — fund-capture disposition applies.

### G1 NO BUILD-COMPLETE POPUP FOR SHIP — BY-DESIGN GAP, vendor event unread
campaign.cpp:1858-1863 (tSHIP-ORBIT comment): the vendor's 0x39117 gate skips
event01 for item 23, and the ship's OWN notice 0x49c9d/0x49cc2 (ships.md:3547
notices 0x11/0x12 via 0x55a60) is "not modelled — named seam W2(b)". So the
port is FAITHFUL to the skip but never ported the replacement notice: the user
gets NO popup where the vendor shows the new-ship event. FIX needs the
0x49c9d/0x49cc2 handler RE (text DSL + shape slots) — static RE, no capture
needed. Row OQ-P9-NOBUILDPOPUP.

### G4 MUSIC CYCLE — port fact confirmed
audio.h:77 playMusic() = playTune(0) theme00 loop, the ONLY in-game music call
(ui.cpp cue table 8180-8186 is MOVIE-only: intro00/intro01). The user's
recollection of in-game cycling has no port analogue; OQ-022 closed the
span-vs-check engine as INACTIVE but never enumerated what DOES cycle tunes in
the vendor (DIGITALMUSIC dispatch 0x2ee3b is the movie cue path per OQ-027).
Needs vendor RE of any tune-advance driver (the music pump near 0x4f9bc /
0x78638+0x22b mute word noted OQ-ALTCHORD:4633). Row OQ-P9-MUSICCYCLE.

### G2 SAVE-FROM-TITLE — refusal is deliberate, user rejects it
title.cpp:1500-1520: the Save button opens runLoadScreen(saveMode=true) but
"the TITLE screen has no live campaign to serialise, so its picks stay REFUSED
with the named reason" — the named residue. The user's ruling overturns the
premise: the campaign IS alive in RAM across the eject (main.cpp:790 comment
says exactly that) — the title loop just doesn't plumb camp.get() into the
save path (it IS passed to runTitleScreen as camp.get() for the New Game
preview, main.cpp:~818!). FIX IS PORT-SIDE ONLY: hand the live campaign to
camsave on a title-screen save pick; no vendor RE needed beyond help savescr
(already cited). G3 (mineral frame chrome) rides the same screen: the vendor
LOADSCREEN/SAVE window records in windows.txt carry the frame art;
runLoadScreen draws port chrome. Rows OQ-P9-SAVETITLE (function) +
OQ-P9-SAVECHROME (chrome).

### P2 PROJECT-BOX ART — code site located
ui.cpp:4741-4746: the current-project thumbnail blits
planitemLib.record(sp.projectItem) — the record INDEX == item id. For item 23
(Ship) planitem.shp record 23 is evidently NOT ship art (user sees the Orbital
Missile Base art). The vendor's project-box art arm must map item 23 to a
different lib/record (cf. the build-list 0x3a954 item-23 exception + F4
swapped-lib path 0x3c88e..0x3c8a6 in OQ-SHIPLISTALIGN — SAME item-23 art-index
family, different site). Needs static RE of the project-box paint arm's item-23
branch (draw1 body 0x3cbb1..0x3d120 region). Row OQ-P9-PROJART; the CAP3
capture (QUEUE-2) witnesses the build-list half; this row's half is static RE
of 0x3cbb1..0x3d120 + the ship thumb (smship lib? planetwin 0x3c936 law
record==hull class).

### P1 SHIP ART/TEXT MISALIGNMENT — unchanged status
OQ-SHIPLISTALIGN stays open exactly as written; the t688 screenshot confirms
the defect persists in the shipped build (user witness added). tSHIPLIST-CAP3
(QUEUE-2) is the closing capture.

### RESEARCH HOVER ETA — new sub-row under OQ-RESPANE (closed row) or new row
researchview.cpp:89 researchDaysLine EXISTS and ui.cpp:6276 draws it centred —
but at a FIXED panel position (line 6276 region), while the user's complaint is
"Time to research not given when HOVERING over circles". t631-build-notes
Research note 1 ("hovering displays info in right-hand frame without
selecting") was CLOSED by t631-RSHOVER as the hover->info-pane law; the ETA-on-
hover complaint is either a regression of that law or a different hover target
(the tree CIRCLES vs the row list). Needs a port-run repro before assigning.
Row OQ-P9-RSHOVERETA.

### SHIPBUILDER B1/B2/B3 — OQ-SHIPBUILD2 sub-rows
B1 default hull: campaign.h:250 ShipInTransit hullClass default 3 (Enormous)
+ campaign.h:323 design default matches 3; the design window binds
[win+0xab] with the design's current class (shipdesign.h:190) — so a FRESH
design starts at class 3 and the window shows Enormous before research. The
vendor's fresh-design initial class is UNMEASURED (needs the 0x4da32 bind-path
RE or the design-window open handler's init). Candidate fix: default the
NEW-design class to the largest RESEARCHED class (research gates at
0x4e694/0x4e69x per shipdesign.h:212 census) — but that is a plausible
default, NOT closing evidence: needs RE of the vendor's new-design init.
B2 selected-device display: design-screen middle-top box shows nothing —
find the box painter in shiplist/shipdesign.cpp; vendor law unread.
B3 black backgrounds + race art top-left box: t631-SHIPBUILD2-A closed ONE
backdrop; the top-left box + hull-cell box backgrounds and the race-art slot
are new sub-seams with the t688-shipbuilder-rewrite-vs-original.png witness.
