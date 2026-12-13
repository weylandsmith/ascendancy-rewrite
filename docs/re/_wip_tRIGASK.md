# tRIGASK — WIP (2026-12-13)

## W0 — assignment and the stale premise
STATE.md NEXT tRIGASK: put the capture-rig decision (D41) + two open rulings
(D40 save writer, readout race-name-prefix roster model) on ONE ruling page.
PREMISE CHECK THIS ITERATION: D41 is NOT unanswered. DECISIONS.md:1346
(## D42, USER 2026-12-04, verbatim) answers it: "if the loop is unable to
stand the vendor rig up itself, let's get that going so the loop can keep
working" -> recorded ruling "D41 ANSWERED = REVIVE-RIG (standing)": the loop
may keep the production capture session up and restart it per the BLOCKED.md
runbook WITHOUT a fresh ask. Re-asking D41 on the page would re-ask an
answered question.

## W1 — rig state at iteration start (measured 2026-12-13 08:44 EST)
- scripts/r1_game_health.py -> UNHEALTHY | G:DEATH(pid 3394411 gone, zero
  harness dosbox-x in /proc); F:FEED-STALE(newest slot 51.sav 333261s old).
- work/r1/vnc/dosbox.pid = 3394411, DEAD. newest ring save 51.sav
  2026-12-09 12:10 (mtime) -> death signature = TL expiry again
  (start ~Dec 7 12:10 per dosbox.pid mtime + 48h TL = Dec 9 12:10, exact).
- Xvfb :9 (pid 2836748) and x11vnc :5910 (pid 2836758) STILL ALIVE (survived
  the dosbox death, as designed).
- No established VNC clients on any 59xx port (ss -tnp: none) -> runbook
  no-human-client precondition PASS.

## W2 — RIG REVIVED 2026-12-13 08:55 EST under the D42 STANDING ORDER
Runbook executed IN ORDER: (1) ring banked work/r1/playcap/save-bank-20261213
(20 slots, 18 MB); (2) no human VNC clients — `ss -tnp` shows ZERO established
connections on any 59xx port; (3) recorded pid work/r1/vnc/dosbox.pid =
3394411 already DEAD (TL expiry ~2026-12-09 12:10 = Dec-7 start + 172800 s,
the documented t277 signature) — nothing to TERM; (4) `r1_playcap_vnc.sh
start`; (5) health check: HEALTHY | game pid 3906220; TL expiry
2026-12-15 08:55:39; watcher 3906236; ring 44.sav age 4s. Xvfb :9 (2836748)
and x11vnc :5910 (2836758) survived the dosbox death and were reused.
CONSEQUENCE: every STATE/BLOCKED/OPEN-QUESTIONS line asserting "D41
unanswered / rig dead / wake-check cannot fire" is STALE as of this iteration;
the loop's new-play-sitting wake-check can fire again. The D41 question that
remains OPEN is NOT revive-vs-stay-down (answered 2026-12-04) but WHO DRIVES
the three named witnesses on the revived rig — that is what the ruling page
asks this iteration.

## W3 WITNESS (a) CLOSED OFFLINE — the ability modal IS pixel-verified, and
## the user's own screenshot was the missing artifact all along.
scratchpad/Chamachies-special-ability-ready.png (USER-SUPPLIED 2026-12-12,
936x685 with the DOSBox-X menu bar = the VENDOR running on this box; tEVENTBTN
W11's census searched work/r1 ONLY and missed scratchpad entirely). Modal UP
with BOTH bars ("Use Ability" left, "Cancel" right). Calibration: content box
img x 9..924 / y 19..674 = guest 0..640/0..480 (sx 1.4313, sy 1.3667); frame
lines measured img 119.5/599.5 x 184/530.5 -> GUEST x 77.9..412.6, y
120.7..374.3. CODE-WRITTEN RECT (80,120,415,375) CONFIRMED within ~2 px on an
absolute-scale vendor grab; the windows.txt row (60,100,395,355) is REFUTED by
PIXEL now, not code alone (x0 off 18 px, y0 off 21 px). BUTTON BAND LAW
pixel-verified on ABILITYWIN (previously EVENTWIN only): label ink "Use
Ability" spans guest 140..195 (centre 167.5 vs predicted equal-column centre
167.75), "Cancel" spans 314..346 (centre 330 vs predicted 327.25) — split at
bandX0+half = 247.5; the static EVENTBUTTON0/1 rects predict a first-label
centre at 125 (off 42 px). Navy button band guest x 83.8..409.4 (predicted
88..407), y 341..372 (band 337..367 + bevel fill). W11's seam ("an
absolute-scale vendor grab ... would upgrade this to [verified-pixel]") is
CLOSED by this file; the port's kHelpDialogWin (layout.h:146) is CONFIRMED,
no port change needed.

## W4 WITNESS (b) CLOSED OFFLINE — the X0=152 (non-map) branch of the 0x33f40
## mode switch HAS a pixel witness, also from the user's Nov-24 screenshots.
scratchpad/original-planet-screen-popup-after-clicking-non-adjacent-square.png
(512x398, DOSBox-X chrome = vendor; content box img x 5..505 / y 17..397,
sx 0.7828, sy 0.79375): the "Blue Square / Blue squares increase the
effectiveness of research-producer structures. / OK" popup on the PLANET
screen. Dialog frame vlines img 123/385.5 -> GUEST x 150.7..486.1; width
335.4 == X0+0x14f law; X0 = 150.7 ~= 0x98 = 152 (delta 1.3 px) — the MAP
witness measures 80 (tEVENTBTN W10), the PLANET-screen witness measures 152:
the [0x7e582]>>16 mode switch at 0x33fa6..0x33fef takes its DEFAULT branch on
the planet screen. Dialog hlines img 110.5/309 -> guest y 117.8..373.5 ~=
Y0 120 / Y1 375 (bevel deltas match the EVENTWIN witness's 0.5/-5.5
signature). Single-OK button: label centre img 255 -> guest 319.4 vs the
one-armed-child whole-band centre (160+487)/2 = 323.5 (delta 4 px, one glyph
advance). Companion file original-planet-screen-click-on-square-adjacent-
to-structure.png shows the SAME dialog geometry (vlines 123/385-386, hlines
110-111/308-310). The zero-writers fact for [0x7e582] inside
0x14bb0..0x82bb0 stands (re-verified this iteration: 55 dword-reference
sites in work/ascend_restored.bin, ZERO `mov [0x7e582],r32` / `mov r32,imm`
writer opcodes among them) — the mode is written OUTSIDE the payload module;
the witness constrains BEHAVIOUR (map-opened dialogs draw at x0=80,
planet-screen-opened dialogs at x0=152), which is what the port needs.
[W7 BELOW CORRECTS AN EARLIER READING OF THIS PARAGRAPH: the claimed "port
draws every help dialog at x0=80" defect does NOT exist — the port already
passes Rect{152,120,487,375} on the planet path, ui.cpp:2274.]
Scan pitfall hit this iteration: rel32 is at s+1, NOT s+5 — a call-census
that unpacks at s+5 finds ZERO callers of ANY address. Re-verified callers
of 0x33f40 the right way: 0x1beeb 0x27c10 0x2ab4f 0x37b5e 0x37cdd 0x3b196
0x3d9a5 0x548ea 0x560a6 0x560cf 0x56112 0x561fd 0x56305 0x59a82 (the
0x3b1xx/0x3d9xx pair are in the planet-screen code region, consistent with
the popup opening through the same generic opener).

## W5 WITNESS (c) — fleet-row y-clip BITE — STILL OPEN after re-measure.
scratchpad/tFLEETROW-Large-Shot-C.png and -Enormous-Shot-C.png (936x685,
vendor): ink top per fleet row measured at guest y 49/162/271/379 (bands
47+106i), i.e. 2-3 px BELOW each band top — no bite, same species-19
geometry as F11's Shot-A/B. A bite witness still needs species 3/9/16/18/20
art in vendor row >= 1 (tFLEETROW2 F11 census: those libs have art-top ABOVE
band top: y-clipped class counts 0/1/2/5). The species is picked at NEW GAME,
so this needs a scripted new-game-with-species-N capture (tNGB_species_shot.sh
pattern) — a LOOP-DRIVABLE scratch-session task, not necessarily a user
sitting. Queue it as offline-doable.

## W6 THE ROSTER ROW IS UNBLOCKED — the "Campaign carries no species roster"
## blocker comment is STALE. ui.cpp:6089 still says "Campaign carries no
## species roster (campaign.cpp:2809)" but Campaign::speciesRoster() EXISTS
## since tSYSSCR-21 (commit 6e63d579 2026-12-04, campaign.h:481, the vendor
## 0x22ce4-tail rejection draw). tSHIPYARD6 F5 already resolved what arg1
## NEEDS: "the readout's FIRST %s IS THE PLAYER'S RACE NAME, reached through
## the diplomacy row rather than a race-index array" (79/79 combos resolve to
## a real name; modal row resolves slot 0 -> "Chamachies" = R0 = player).
## With the roster in the port, arg1 = speciesName(speciesRoster()[0]) is the
## vendor-law port — NO USER DECISION NEEDED. (arg3's suffix fragments stay
## unresolved, so the full sprintf('%s "%s"%s') readout still cannot ship;
## the prefix CAN. Queue as port work, drop the ruling row.)

## W7 X0=152 IS ALREADY THE PORT'S PLANET RECT — NO DEFECT (self-correction).
## W4's first reading claimed the port draws every help dialog at
## kHelpDialogWin x0=80 and that planet-screen popups therefore sit 72 px too
## far left. WRONG. Checked the port's planet path: ui.cpp:2274-2275 opens the
## planet-square indicator popup with
##     planetPopupRect = indicatorPopupRect(Rect{152, 120, 487, 375});
## — x0 152, x1 487, y 120..375 — EXACTLY the W4 measured frame (guest
## 150.7..486.1 x 117.8..373.5, bevel deltas -1.3/-0.7/+1.1/-1.5). So the two
## rects are two DIFFERENT vendor dialogs and the port already carries both:
##   * planet-square indicator popup -> Rect{152,120,487,375} (ui.cpp:2274),
##     confirmed by the W4 pixel witness;
##   * event/notice modal on the map screen -> kHelpDialogWin {80,120,415,375}
##     (layout.h:146, used at ui.cpp:6496), confirmed by the W3 pixel witness.
## The 0x33f40 mode switch therefore explains WHY one opener draws two rects;
## the port sidesteps the mode word entirely by passing the rect per call
## site, which is behaviourally equivalent for the two witnessed classes.
## Other screens remain UNWITNESSED (the mode word [0x7e582] has zero payload
## writers — set outside the exe module), so nothing is queued: no code change
## is justified by this finding. Callers of 0x33f40 (14):
## 0x1beeb 0x27c10 0x2ab4f 0x37b5e 0x37cdd 0x3b196 0x3d9a5 0x548ea 0x560a6
## 0x560cf 0x56112 0x561fd 0x56305 0x59a82 — 0x3b196/0x3d9a5 sit in the
## planet-screen code region (0x3b-0x3d, cf. planet paint 0x3bf2f, planet box
## 0x3d143), consistent with the Blue-Square popup taking the default branch.
## Witness (c) (fleet y-clip BITE, species 3/9/16/18/20 in vendor row >= 1)
## is LOOP-DRIVABLE on a scratch session (tNGB_species_shot.sh new-game
## pattern + tFLEETROW2 witness driver) — it does NOT need the user's play;
## the re-measured Shot-C pair (species 19) shows no bite (ink tops 49/162/
## 271/379 vs band tops 47/153/259/365), consistent with F11.

## W8 WHAT THE PAGE MUST ACTUALLY ASK (the assignment's premise, corrected):
## D41 revive-vs-stay-down is ANSWERED (D42, 2026-12-04) and EXECUTED this
## iteration (W2). Witness (a) CLOSED offline (W3), (b) CLOSED offline (W4),
## (c) is loop-drivable (W7). The roster ruling is UNBLOCKED port work (W6).
## LIVE ASKS: D40 save writer (accept-refusal vs commission); a NEW consent
## question the revived rig raises (scripted scratch-session captures vs
## user-invited play only); D3 loop lifetime (still unanswered since
## 2026-11-09); D39 growth cadence KEEP/SOFTEN (asked 2026-11-30, never
## answered); a Playtest-8 nudge (last playtest D44 2026-12-07; many fixes
## shipped since). D2's residual (aggregate-oracle removal) is an internal
## queue decision, not a user ask — dropped from the page.

## W9 ITERATION CLOSE 2026-12-13.
DELIVERED: (1) rig revived under the D42 standing order (W2) — HEALTHY, TL
expiry 2026-12-15 08:55:39, ring banking; (2) ruling page REBUILT and served
at http://192.168.8.11:8613/ (generator scripts/tRIGASK_ruling_page.py ->
work/r1/d1page/index.html, prior page preserved as index-prev-20261212.html):
asks D40 save writer, D39 cadence, D3 loop lifetime, OQ-019/OQ-016
disposition, Playtest-8 nudge — D41 NOT re-asked (answered D42), witnesses
(a)/(b) NOT asked (closed offline W3/W4), witness (c) NOT asked (loop-drivable
W5/W7); (3) ledger seam updates: the OQ-RESEARCH named seam "[0x7e582]
X0=152 class unported and unwitnessed" CLOSED BY WITNESS (W4 pixel + the
port already passes Rect{152,120,487,375} at ui.cpp:2274 — W7); the
BLOCKED-ON-DECISION roster row is UNBLOCKED (W6, speciesRoster exists) but
stays open on arg3's suffix fragments; (4) STATE queue BLOCKED-ON-RIG row
rewritten: witnesses (a),(b) closed, (c) loop-drivable on the live rig.
NOT DONE (next iteration): witness (c) fleet-row y-clip BITE capture —
species 3/9/16/18/20 in vendor fleet row >= 1 via the tFLEETROW2 fleet
witness driver on a scratch session (tNGB_species_shot.sh new-game pattern,
scripts/tFLEETROW2_fleet_witness.py drives the player clicks; species is
picked at NEW GAME so the scratch session must start as one of those
species; bands tile at y 47+106i, x clip 8..603, bite = art top above band
top cut flush — F11 y-clipped class counts 0/1/2/5 libs for species
3/9/16/18/20).
