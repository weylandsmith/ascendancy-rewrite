# UI runtime — layout anchors and the P5a scope [anchors verified; rest stated]

Implementation: `rewrite/src/ui/ui.{h,cpp}` (SDL2 + SDL2_ttf), driven from
`main.cpp` by `--ui [--campaign N] [--seed S] [--autoplay]`. Gate 4c boots it
under Xvfb. This file separates the geometry taken verbatim from
`extracted/ascend00/windows.txt` from the documented defaults the P5a pass
needs to be functional. Line numbers below are on the CRSTRIPped file
(`tr -d '\r'`) — re-check with that filter before citing.

## 1. Verified anchors (windows.txt line numbers, cr-stripped)

- `COSMOSWnd` (line 200): TYPE 2, PARENT NONE, rect X0 7 Y0 7 **X1 465
  Y1 472**; keys STAR_SHAPES `DATA\COS_STAR.SHP`, SHIP_SHAPES
  `DATA\COS_SHIP.SHP`, NUM_STARS 100, NUM_LANES 100, BACKGRNDCOLOR 0;
  HELPINDEX `coswnd`. The 100x100 pair is the cosmos window's display
  capacity (docs/re/ui.md), NOT a map-size option (corrected in STATE).
- `NEXTTURN` (line 540): PARENT NONE, rect **474,52 — 548,82**,
  MOUSEFOCUS 1, SENDMESSAGE 7, HELPINDEX `1next1`. It lives OUTSIDE the
  COSMOSWnd rect — the original HUD is a right-hand rail beside the map.
- Child controls under COSMOSWnd (PARENT COSMOSWnd at lines 225,242,...):
  ROTRIGHT/ROTLEFT/ROTUP/ROTDOWN, ZOOMIN/ZOOMOUT, TOGLANES/TOGEMPIRE/
  TOGSHIPS/TOGCOLONIES — the cosmos map supports pan, zoom, and four layer
  toggles. P5a implements none of them (recorded below), so pan/zoom are not
  silently half-faked.
- Global display keys: cX0 7 cY0 7 cX1 327 cY1 274 (one-off control rect),
  FONTS 300, SMALLFONT/LARGEFONT point at `DATA\SMFONT.FNT`/`BIGFONT.FNT`.

## 2. Display mode

The original ran 640x480x8 (FLIC intro measured, docs/re/media.md). The
rewrite opens a 640x480 window and maps star coordinates (generator grid
1024x1024, mapgen.md §4) into the COSMOSWnd rect; scaling that way is a
[documented default]. NO original .shp sprites are drawn: the pixel codec is
OQ-005 and fabricating lookalike sprites is banned (STATE rule). Stars are
filled circles (r=4 owner fill, r=6 white ring when selected-free), lanes are
lines — shape vocabulary is a placeholder until OQ-005.

### 2a. Planet-panel selection LAWS are landed (t199)

While the SPRITES stay blocked, the cited level->record selection math from
docs/re/planets-ui.md S3/S4 is implemented and pinned as pure no-SDL code:
`ui::gaugeSelector` (clamp0..20(round(L^0.75)), IND/RES words +0x44/+0x46),
`ui::prosSelector` (identity clamp, +0x48) and
`game::Campaign::popBands/popBandsFor` (SEL(i)=1+[i>=used]+[i>=pop] over
i<cap, ten per row) — tests `layout_planet_gauge_selector_law_t199` and
`campaign_pop_band_law_t199`. When OQ-005 unblocks drawing, the planet panel
feeds these selectors to ShapeLibrary record indices directly; no law work
remains on that screen.

### 2b. Pop-panel LANDED as code (t263, 2026-11-02)

The population panel's full visualization law now lives in
`src/ui/poppanel.{h,cpp}` (no SDL; pinned by 4 tests `poppanel_*_t263`, 141
total 0 fail): selector->record is IDENTITY on 17np.shp (t254 selector table
9/9), the pitch grid is (i%10)*10 x (i/10)*10 from a widget-local origin
(asm 0x3ceed/0x3cef6, PLPOP rect windows.txt:1587 = 100x100 px = exactly 10
rows x 10 slots x 10 px — and `storedCapFor`'s clamp to 100 equals that
capacity, so the paint cannot overflow the panel), rows = ceil(cap/10), and
`popSlotLibraryConforms` gates the library on the t254 census (9 records;
k1 9x9 busy sideways-red + blue tool, k2 7x9 free front-yellow zero-blue,
k3 8x8 hollow ring — the icon<->role pixel binding is pinned, and swapping
k1/k2 measurably fails the suite). gwshare slot law pinned too: cache slot ==
0-based index among NON-BLANK lines (entry #44 = 17np, #41 = 14intel control).
Working log docs/re/_wip_t263.md. Drawing itself stays OQ-005-scoped.

### 2c. HUD rail + ship-design tabs LANDED as code (t264, 2026-11-02)

The t252/t253 measurements (§6a/§6c) plus a fresh primary-source re-parse
of windows.txt/gizmos.txt (docs/re/_wip_t264.md S1/S2) are now code + pins
in `src/ui/hudlayout.{h,cpp}` (pure, no SDL; 146 tests 0 fail, +5
`hud_*_t264`; CMake wires it into ascend_ui AND run_tests):

- `kRail[6]` — the six x-band-474 controls with verbatim rect +
  (SENDMESSAGE, SENDPARAM1): STATUS 474,130-632,160 (1,10), FLEET
  474,169-632,199 (1,18), RESEARCH 474,208-632,238 (1,20), SPECIALAB
  474,247-632,277 (5,0), RACES 474,286-632,316 (1,7), Intelligence
  474,303-632,333 (1,14). `railButtonFor(Pt)` is the inclusive hit map; the
  14 px RACES/Intelligence overlap resolves to Intelligence ([inferred]
  z-order — the file gives no draw order; pinned as law). NEW fact beyond
  the dossier: SENDPARAM1 == target STATE number holds for all four
  window-openers (10/18/20/14 = STATUSWND/FLEETWND/RESWIN/INTELSCREEN).
- `sidebarIcon()` — the SHAPEITEM law: 1starmap.shp frames 3=Research
  4=Ships 5=Planets 7=Special; RACES (WINITEMS 1) and Intelligence
  (WINITEMS 0) return nullopt — buttons WITHOUT icons are representable.
  Drawing the shapes stays OQ-005-scoped (ui-runtime.md §2 unchanged).
- `gizmoCatForShipTab()` — THE TABLE, 6/6 (51->0 52->1 54->2 53->3 55->4
  57->5; HULL 50 -> -1; msg 56 -> -1) with `shipTabForGizmoCat()` inverse
  and `gizmoListForTab()` == `game::gizmosByCategory` (file-order law,
  gizmos.txt categories contiguous 0..5, counts 10/6/5/6/5/44 of 76).
  Non-derivability is pinned combinatorially: the naive rule cat==msg-51
  holds ONLY for 51/52/55 — deviations EXACTLY {53,54,57} (t253's swapped
  pair plus the msg-56 gap at SPECIAL; a stronger witness than the
  dossier's prose). Mutation probe this session: flipping 53->2 in the
  module fails 11 checks across 3 tests, then reverting restores green.

Honest scope: no OQ closed (strict-close — wiring cited law; 005/016/019/
021 stay open); no sprite is drawn anywhere (ui.cpp untouched); the
overlap-z-order and the SENDPARAM1-law generalization carry [inferred].

## 3. Text

Vendor faces are LIVE since 2026-10-05f: the UI renders with the game's own
`DATA\SMFONT.FNT` / `DATA\BIGFONT.FNT` (windows.txt:30-32 mapping) decoded per
docs/re/fnt.md — 1 byte per pixel, 0xFF background, solid 0xF3 ink, advance ==
width. `VendorText` in ui.cpp packs each face into one white-with-alpha atlas
tinted per draw call (`SDL_SetTextureColorMod`); sm/big ink is binary
[verified corpus-wide] so no intensity ramp is invented. Face load failure is
a hard error (broken data tree), never a silent fallback. SDL2_ttf and the
LiberationSans substitute are removed from the build. The earlier state of
this section ("vendor faces NOT decodable") described pre-OQ-017 reality and
is kept only here as history.

## 4. Colour

BACKGRNDCOLOR 0 [verified key] references palette index 0 of the .haz tables
(docs/re/ui.md §2 lists the 23); the .haz->semantic mapping is undocumented,
so P5a ships a documented substitute: background rgb(16,16,24), lanes
rgb(120,120,120), event text white, seven owner colours + neutral from
`ui/layout.cpp` (`kOwnerRgb`). User constraint: never encode meaning in
colour alone. Implementation (searched, not hand-picked; min hue spread
45 deg):

- Owner pairs: perceived (deuteranopia-SIMULATED) luminance gap >= 32, OR
  simulated chroma distance >= 90 with perceived gap >= 12.
- Neutral rgb(40,40,40) also draws at radius 2 vs 4 — ownership is coded by
  SIZE redundantly, so its rule accepts chroma-only separation.
- LESSON (2026-10-04, caught by its own unit test): a ladder built on RAW
  luminance still collided under simulation (raw-blue vs raw-cyan perceived
  gap 1.6). All separability math must run on the simulated colours;
  `simulateDeuteranopia()` is shared between layout.cpp and the test so they
  cannot drift.
- VERIFIED ON RENDERED PIXELS (screenshot of a live Xvfb run, pixel clusters
  read back): 0/42 owner-pair checks fail under BOTH deuteranopia and
  protanopia transforms (the first palette was deuteranopia-only: a
  protanopia transform clashed on 4 pairs, so the set was re-searched to
  pass both, min hue spread 45 deg).

## 5. Input model

- Mouse click inside the NEXTTURN rect (verified, §1) or Enter/Space advances
  one turn (the original SENDMESSAGE 7 semantics are exe-side; "next turn"
  is the documented meaning of the vendor NAME itself).
- Left-click on an owned/neutral star selects it and the status line shows
  name + planets + owner — read-only inspection.
- ESC or window close quits. `--autoplay` advances every 250 ms for
  recording/screenshots; `--ui --campaign N` exits 0 printing `ui ok: turn N`
  after N turns (gate 4c).
- Every accepted action prints one line (`ui click next-turn`,
  `ui click map (x,y) -> Star`, `ui key next`) so automation can verify real
  input WITHOUT reading pixels.
- Synthetic-input facts [verified 2026-10-04 on this host]: no xdotool /
  libXtst-dev / python-xlib exist, so gate 4c-b uses `tools/xsend` (raw
  libX11). SDL2 DOES accept XSendEvent Button events, but re-reads the
  pointer position for them — synthetic coords alone arrived as (320,240);
  XWarpPointer + XSync before the send makes coordinates exact
  (`ui click map (140,160) -> Burphee`). WM-less Xvfb: SDL_CreateWindow's
  WM_NAME is set and findable via XQueryTree + XFetchName.

## 6a. LIVE SCREEN SWEEP 1 dossier (t252, 2026-11-01, display :9 turn 1255)

Harness: scripts/r1_t252_screen.py (click/key + root screenshot + 640x480 crop
at root offset (80,100) + pixel-diff vs previous step + ring turn check; run
with the hermes venv python — PIL is only there). Screens:
work/screens/t252/. Baseline verified healthy galaxy screen, ring turn 1255,
zero turn drift across every step of this sweep (NEXTTURN never clicked).

Sidebar geometry CONFIRMED from windows.txt (game coords == window-rel, t245
law) and matched by live clicks at rect CENTERS:
- STATUS "Planets" 474,130-632,160; FLEET "Ships" 474,169-632,199;
  RESEARCH 474,208-632,238; SPECIALAB "Special Ability" 474,247-632,277;
  Intelligence 474,303-632,333 (STATE '1 7' — hidden until Species menu?);
  RACES 474,286-632,316 "Species" (help 1races: "access the Species menu,
  where you can contact other species or access the Intelligence Screen").
- Each button is WINITEMS 2: TEXTITEM 0 + SHAPEITEM 1 from data\1starmap.shp
  (icon frames 3=Research, 4=Ships, 5=Planets, 7=Special) — the sidebar icons
  are 1starmap.shp records, a concrete lead for OQ-005 identification.
- [t388 CORRECTION] the RACES/Intelligence 14-px overlap does NOT need a
  z-order rule: the STATE field is an id-LIST ("<count> <id>..." — the count
  equals the number of ids in 123/123 records) and Intelligence's list is
  "1 7" — active in the species menu ONLY, never on the map. t264's
  [inferred] last-hit z-order reading is superseded by ui/statuslaw.h.

RESEARCH SCREEN (RESWIN TYPE 9, rect 7,46-476,472, help reswin; children
RESROTLEFT 524,442-539,472 msg 50, RESROTRIGHT 540,442-554,472 msg 51,
RESMOVEUP 563,442-593,457 msg 52, RESMOVEDOWN 563,458-593,472 msg 53):
- Click RESEARCH center (553,223) opened it, 93688 px diff vs galaxy, ring
  unmoved. Header renders "Chamachies Knowledge" (race name + " Knowledge").
- LAYOUT IS A NODE GRAPH, not a list: tech nodes = circles connected by lines
  on black; discovered node renders blue-outlined, current project gold/brown.
  Right info panel: "Current Project:" + tech icon + name ("Accel Energy
  Replenishment") + "(15 days)" + "Allows" + unlock name ("Lush Growth Bomb")
  + its icon. => the original shows ETA in DAYS and the unlock list per tech
  — same two-number law as the t244 gauge popup, now on RESWIN.
- Pan widgets CONFIRMED BY PIXEL-DIFF: click (570,455) (RESMOVEUP/DOWN column
  center) changed 472 px confined to bbox x 552-593 y 222-469 — i.e. the MINIMAP
  column, not the main field; second click changed 0 px (viewport already at
  the map edge / same position). The pan buttons themselves draw as minimap
  insets with red-white double arrows (vision, z_research_arrows.png).
- NEGSCREEN (320,0-639,479) + ALIENDIP (336,215-632,316) + PLAYERDIP
  (336,325-632,472): NOT reachable from the galaxy sidebar directly — help
  1races routes diplomacy through the Species menu (RACES button). See 6b.

## 6b. Species menu, NEGSCREEN negotiation, INTELLIGENCE (t252 cont.)

PATH MAP (measured, ring turn 1255 held through every step, zero drift):
- RACES "Species" (553,301) from galaxy -> SPECIES MENU: right sidebar renders
  "3 of 3 Species Known" + race rows (Orfa/Ungooma/Extinct, race-colored
  names + flag icons) + home-nebula viewport + "Intelligence" item; the
  galaxy map stays visible and four large race portraits overlay the map
  (vision). Escape returns to galaxy (back2 vs baseline diff = 161 px, just
  cursor/star blink noise).
- Clicking a race row (Orfa row at y~93) opens NEGSCREEN: right half of the
  screen replaces the sidebar. [t287 CORRECTION: row y's are campaign-state
  dependent — fresh t1086 campaign rows measured y 61/100/139 (pitch ~39);
  ALWAYS re-measure bands per sitting. The third row prints "Extinct"
  (= eliminated race, help.txt:775 contact-refused; clicking it only
  highlights, never opens NEGSCREEN — diplomacy.md §21.3). Menu clicks MUST
  go through scripts/r287_vncinput.py (XTEST motion; xsend warped clicks
  fire the stale hovered row — diplomacy.md §21.5).] Layout VERIFIED against windows.txt rects by
  pixel-band analysis (bright-text row detection, z_dip_full.png):
  ALIENDIP 336,215-632,316 = alien portrait band + ONE text line (bright band
  y 252-262); PLAYERDIP 336,325-632,472 = player option list (three option
  bands measured at y 329-339, 358-367, 387-396 — ~29 px row pitch); the
  region ABOVE ALIENDIP (y 40-206) is image content (the Third Party / cosdip
  miniature-galaxy region per help tinyrace/cosdip).
- Option set rendered at war-adjacent posture: "Goodbye. I trust we'll speak
  again." / "We declare war on you. Prepare to die." / "We propose an alliance
  between our peoples." — the emitter menu is posture-dependent (the Ungooma
  greeting "How can we little %m help you?" is DR_NoDipResponse in
  race11.dip:173 verbatim, i.e. dialogue lines come from the raceNN.dip
  DR_* sections with %m/%y species-name substitution [verified file match]).
- SAFETY: clicked option #1 (Goodbye) at (480,334) — first row center computed
  from the measured band. Negotiation CLOSED, returned to the species menu,
  zero turn drift, no war declared, no proposal sent. NEVER click option rows
  2/3 (declare-war/alliance) without explicit user sign-off.
- "Intelligence" item (553,311) opens INTELSCREEN (7,7-632,34 header) +
  INTELLIST (7,46-632,472): header "Chamachies Intelligence"; rows = every
  known species incl. SELF; columns Fleet/Colonies/Discoveries rendered as
  RELATIVE symbol counts (triangles/squares-or-circles/diamonds, race-colored)
  — help intscr verbatim: "symbols represent relative magnitude rather than
  specific sizes"; relation flags at row right (help: "species flags ...
  indicate the diplomatic relations"). Observed: Chamachies 10/12/6, Orfa
  8/8/4, Ungooma 6/6/5 [vision-read, unverified counts — R13 pitfall: trust
  generated numbers, and none exist here; treat as posture, not data].
- OQ-005 LEAD (not a closure): sidebar buttons embed SHAPEITEM records from
  data\1starmap.shp (frames 3=Research 4=Ships 5=Planets 7=Special), NEGSCREEN
  window-class art = DATA\13NEGOT.SHP, RESWIN era art = DATA\20RES.SHP, ship
  design = DATA\8SHIPDES.SHP, opening = DATA\0OPENING.SHP, race select =
  DATA\7RACESEL.SHP (windows.txt SHAPEFILE keys, 9 total). Identification of
  specific records against these live screens is the sanctioned W3 eyeball
  route once the codec exists; the codec itself stays blocked (R2).

## 6c. LIVE SCREEN SWEEP 2 dossier: FLEETWND + ship design (t253, 2026-11-01, :9 turn 1255)

Harness scripts/r1_t253_screen.py (t252 primitive, OUT -> work/screens/t253/;
run with ~/.hermes/hermes-agent/venv/bin/python — PIL lives only there). Ring
turn HELD 1255 through all 20 steps; NEXTTURN never clicked; no war, no
proposal, nothing sold or dismissed. Working notes docs/re/_wip_t253.md.

FLEETWND (TYPE 17, STATE "1 18", rect 7,7-632,472, help fleetwin) opened by
sidebar FLEET "Ships" 474,169-632,199 (SENDMESSAGE 1 / SENDPARAM1 18 — the
param IS the target window's STATE number, same shape as RESEARCH p1 20 ==
RESWIN STATE 1 20; measured click at rect centre, 116404 px diff).
- Header renders `<owner> (<N> Ships, <M> more allowed)` — vision read
  "Chamachies (25 Ships, 12 more allowed)". The allowance is shown as
  HEADROOM, the live form of help shipdes' "number of ships you can maintain
  is proportional to the number of star systems you control".
- STATSHIPLST (child, rect 7,46-632,472) pages 4 rows for 25 ships via the
  right-rail scroll pair, MEASURED by blue-pixel detection at centres
  (620,63) and (620,453) (bands y 59-68 / 450-457, x 606-635).
- Row columns: ship render | NAME (green) | gizmo/cargo icons | chevron chain |
  column of blue spheres | LOCATION (cyan). Location forms observed:
  "Orbiting <Planet>" and "In Starlane to <System> System ETA - <N> Days" —
  ETA in DAYS, the third screen with that unit law (RESWIN t252, t244 gauges).
- BEHAVIOUR LAWS CONFIRMED end-to-end (help fleetwin verbatim): LEFT-CLICK a
  row (200,93) JUMPED to that ship's location (orbital view, red shield sphere,
  109479 px, ring unmoved) and Escape returned to the LIST; RIGHT-CLICK a row
  (tools/xsend `click3`) opened the ship contents display.
- Escape unwinds ONE level (fleet list <- design screen; galaxy <- fleet list).
  Parked back on the galaxy screen: 3471 px vs baseline == t252's 3452 blink
  noise floor.

THE SHIP CONTENTS DISPLAY IS THE SHIPDESSCREEN WINDOW CLASS (geometric
identification): measured panel edges x 6/7, 307-330, 477-484, 633-634 and y
2/4, 96-111, 283, 337-342, 473-477; the tab grid occupies x 478-639 y 0-81,
i.e. windows.txt's tab rects 485,7-632,76 + GIZLIST from y 86. Panels: ship
identity `Chamachies "Sparrowhawk"` + 3 spheres + 3 bars | selected-item detail
(name + large render) | tab grid (3 tiles row 1, 4 tiles row 2) | equipped-slot
column | cargo band | GIZLIST (name + icon rows, scroll arrows for 44-item cat).

TAB -> GIZMO-CATEGORY MAP, MEASURED 6/6 EXACT against gizmos.txt (cr-stripped)
category field and FILE ORDER (one tab per step; each category-tab press
redrew 17.8k-185k px incl. the GIZLIST):
  WEAPONS(msg 51)=cat0 weapons (Mass Barrage Gun, Fourier Missiles, Quantum
  Singularity Launcher, Molecular Disassociator, Electromagnetic Pulser,
  Plasmatron...); DEFENSES(52)=cat1 shields (Ion Wrap, Concussion Shield, Wave
  Scatterer, Deactotron, Hyperwave Nullifier, Nanoshell); ENGINES(54)=cat2
  drives (Tonklin Motor, Ion Banger, Graviton Projector, Inertia Negator,
  Nanowave Space Bender); SENSORS(53)=cat3 scanners (Tonklin Frequency
  Analyzer, Subspace Phase Array, Aural Cloud Constructor, Hyperwave Tympanum,
  Murgatroyd's Knower, Nanowave Decoupling Net); ENERGY(55)=cat4 generators
  (Proton Shaver, Subatomic Scoop, Quark Express, Van Crees Hypersplicer,
  Nanotwirler); SPECIAL(57)=cat5 specials (Lane Blocker, Molecular Tie Down,
  Intellect Scrambler, Brunswik Dissipator, Recaller, Disarmer, +scroll).
- THE MAP IS NOT THE MESSAGE ORDER: ENGINES(msg 54)=cat2 while
  SENSORS(msg 53)=cat3 — the middle pair is swapped, msg 56 belongs to no tab.
  A rewrite that derives category from message number or tab index is WRONG;
  it must carry this table. Independently corroborates ships.md §6's category
  dispatch (cat4 generator -> +0x66 = POWER) without Ghidra.
- HULL (msg 50, SHAPEFRAME 3) is NOT a gizmo category: pressing it changed
  1973 px confined to bbox x 524-632 y 7-76 (tab rows only; GIZLIST starts
  y 86, changed 0 px, selected name stayed "Lane Blocker"). Every tab press
  repaints the grid so the pressed tile draws darker. Consistent with help
  hull ("select a different hull size... larger hulls provide more space,
  are more durable, take longer to build"); STATE "1 8" has no other child
  window, so where the size choices render is UNPROVEN (noted, not claimed).
  windows.txt has SEVEN tabs, not eight — the "8" in 8SHIPDES.SHP is the
  library's name-table index prefix.
- gizmos.txt IS the vendor gizmo table: my parse = 76 records (cat 0:10, 1:6,
  2:5, 3:6, 4:5, 5:44), matching combat.md S2's runtime census (76 rows at
  0x7650c stride 0x6a, names Mass Barrage Gun..Hyperfuel).
- OQ-005 ANCHOR (annotation, row STAYS OPEN): SHAPEFRAME pins the tab tiles to
  8SHIPDES.SHP frames 2=WEAPONS 3=HULL 4=DEFENSES 5=ENGINES 6=SENSORS 7=ENERGY
  8=SPECIAL (GIZLIST frame 7, SHIPDESSCREEN frame 0), and the live art in grid
  order is explosion / ship silhouette / blue orb | green crystal / magenta
  vortex / gold cylinder / pink beam-with-green-tip — seven frames with pinned
  semantic roles for the W3 eyeball route. Codec itself stays R2-blocked.
- SPELLING DISCIPLINE: live renders read "Van Crees"/"Brunswick" where
  gizmos.txt says "Van^Creeg"/"Brunswik" (vision is the noisiest instrument —
  R13). The FILE is the data authority; do not edit files toward a projector
  read.

HAZARD (control-plane, banked in _wip_t253.md): an ORPHANED
`xmessage -buttons Yes:1,No:0 -default Yes` "Quit DOSBox-X warning" (PID
461872, PPID 1, started Oct 31 19:40 — 14 h before the current dosbox PID
479968) sat MAPPED on :9 with Yes as default. `xwininfo -root -tree | grep -i
warning` is the pre-sweep check; xsend's "REFUSING blocker window" line warns
about a DIFFERENT window and still sends to the game window. Killed the orphan
by PID only.

## 6d. LIVE SCREEN SWEEP 3 dossier: NEGSCREEN flow, INTELLIGENCE depth, RESWIN dossiers (t268, 2026-11-02, :9 turn 1236)

Harness scripts/r1_t268_screen.py (t253 primitive, OUT -> work/screens/t268/).
Pre-flight r1_game_health.py RC=0 (game 535172, watcher 535187, ring fresh);
no warning windows. Ring turn HELD 1236 through all 15 steps; NEXTTURN never
clicked. NOTE the relaunched production campaign plays at t1236 (lower turn
than t252/t253's 1255 — different campaign state, so re-measurement of the
option list was mandatory, not redundant).

NEGSCREEN (Orfa, opened from species-menu race TEXT line (553,73); clicking
between rows at (553,173) did NOTHING — hit target is the text line, ~10 px
tall, rows at game y ~73/~140/~207):
- Option list rendered FIVE rows (t252 rendered THREE — posture/campaign
  dependent list CONFIRMED across campaigns). PLAYERDIP bright-text bands
  MEASURED y 329-339 / 361-367 / 390-396 / 416-425 / 446-454 (~29 px pitch);
  ALIENDIP single text band 252-261.
- DIALOGUE PROVENANCE EXACT [verified file match]: alien line "Uh oh.  What's
  wrong now?" == race02.dip:172 DR_NoDipResponse (file header "Diplomacy text
  for Orfa"); player rows verbatim player.dip ACTIONS strings — DA_NoDipAction
  (Goodbye, :67), DA_DeclareWar (:31), DA_ProposeAlliance (:34),
  DA_TradeStarlanes (:37), DA_TradeStars (:40). Rendered order == file order
  MINUS filtered rows, EXCEPT Goodbye is HOISTED to row 1 (file-last).
  Not rendered at this posture: DA_TradeResearch, DA_OfferPeace,
  DA_BreakAlliance, every %t third-party action.
- player.dip base DIPVALUES captured verbatim: DECLARE_WAR 70 ACCEPT_PEACE 100
  PROPOSE_PEACE 150 BREAK_ALLIANCE 170 ACCEPT_ALLIANCE 200 PROPOSE_ALLIANCE
  250 START_ATTITUDE 100 SHIP_PATIENCE 100 — base table; race files override
  (Orfa ACCEPT_ALLIANCE 570 live, diplomacy.md), so the rewrite must load
  per-race values, never this table alone.
- Third-party region (y 40-206 above ALIENDIP) renders race art (Orfa
  creature/volcanic scene) — 13NEGOT.SHP lead stands; no readout there.
- Goodbye row click (480,334, band-measured) CLOSED the negotiation directly
  to the species menu (202 px blink), no alien-reply screen. DA_NoDipAction
  terminates the flow.

INTELLIGENCE (from species menu (553,311)):
- Header "Chamachies Intelligence"; columns Fleet/Colonies/Discoveries as
  RELATIVE symbols (help intscr); self row included; relation-flag icons at
  row right. This campaign vision-read Chamachies 10/12/4, Ungooma 10/6/4,
  Orfa 8/6/4 [UNVERIFIED counts, R13 pitfall — posture not data].
- NEGATIVE (measured): race-row click (230,370) changed 204 px == blink floor
  -> rows are NOT clickable; NO intel detail view exists. Manifest-level IS
  the terminal intel depth; no buttons/tabs on the screen (vision). Escape
  unwinds intel -> species menu.

RESWIN dossier-level (open state: panel EMPTY, no gold ring — this campaign
had NO current project at t1236; t252 opened with one, so the panel is
state-driven, not layout-driven):
- CLICK LAWS = help reswin verbatim, confirmed end-to-end: clicking an EMPTY
  disk (72,327) SETS it as current topic — panel became "Repulsion Beam Tech
  / (33 days) / Allows: Fleet Disperser", 900 px change CONFINED to the
  clicked disk bbox (41-100 x 299-358; other nodes 0 px), NO confirm popup.
  STATE CHANGE MADE (honest): the :9 game's study topic is now Repulsion Beam
  Tech (was none); no in-game cancel control exists to revert — autoplay
  campaign only, ring banks unaffected.
- DISCOVERED/filled disk = dossier read, no state change: (213,88) -> "Energy
  Focusing / Allows Myrmidonic Carbonizer, Accutron"; red-ringed node
  (362,462) -> "Megagraph Theory / Allows / Internet". The "(N days)" line
  renders ONLY for the in-progress topic.
- ALLOWS LAW PROVEN 3/3 [verified]: restree.txt row N -> tech idx N-3; Allows
  list = REVERSE JOIN {gizmo + planitem records whose tech field == idx}.
  Energy^Focusing row 42 = idx 39 -> gizmos.txt:230 Myrmidonic^Carbonizer
  field 39 + :260 Accutron field 39 (exactly the two rows rendered);
  Repulsion^Beam^Tech row 45 = idx 42 -> gizmos.txt:209 Fleet^Disperser field
  42; Megagraph row 62 = idx 59 -> planitem.txt:100 Internet field 59.
  restree's own trailing numbers are PREREQS (research.md), not Allows.
- DAYS DATA POINT (not a law): cost 110 -> "(33 days)" here vs cost 120 ->
  "(15 days)" (t252) — days not a function of cost alone (rate-dependent);
  n=2, do not derive.

SAFETY: 15 steps, zero turn drift, no PROPOSE/DECLARE/ABANDON/END-TURN click;
the Goodbye row was clicked only from a per-sweep MEASURED band. Game parked
on the galaxy screen: final vs baseline 242 px (blink noise floor).

## 6. Explicitly NOT in P5a (no fakery)

pan/zoom/layer toggles (children exist in windows.txt but their exe
behaviour is unverified), the 132-window chrome (SHAPEFRAME frames need
OQ-005), audio mixing of headerless rates (OQ-006), save/load (OQ-003).
Vendor fonts were on this list until OQ-017 closed (§3). Each remaining item
is a listed open question, not a silent omission.

## 7. t388 CAMPAIGN SCREEN LAW LANDED (2026-11-14)

The campaign loop (ui.cpp) is now a set of vendor SCREENS keyed by the
windows.txt STATE ids, with the rail as the switch. Pure law module:
`rewrite/src/ui/statuslaw.{h,cpp}` (no SDL; 8 pins
`statuslaw_*_t388`, 289 tests 0 fail). Full working log + the 10status.shp
census: docs/re/_wip_t388.md. Distilled facts:

- STATE IS AN ID-LIST [verified 123/123]: "STATE 1 10" = active in state 10
  only. Rail "1 1" = map only; Intelligence "1 7" = species menu only;
  COSMOSWnd "4 1 3 7 13" = the map stays visible under the species menu
  (t252 vision corroborates); STATUSWND "1 10" only — an independent
  full-screen screen, NOT a bottom bar (the t388 task prose "bottom bar" is
  refuted by the rect 7,7-632,472 + the STATE lists).
- SWITCH LAW: msg 1 + param1 (a known screen id) switches; msg 5/7/8 and
  unknown ids (13 NEGSCREEN, 17 PLANETALLOC) are NO-OPS — never a clamp.
- ESCAPE: inside a screen -> map (t252 live); on the map -> EJECT TO TITLE
  with the campaign alive in RAM (tESC-1 2026-11-27: the old "quit
  (standing)" label was a PORT default, never a vendor citation — the ESC
  arm fn 0x54d18@0x54e96 calls ONLY pop FUN_00057020(obj,-1), no exit path
  exists in the chain, and t285's live witness shows the ejection landing
  on the title menu while autosave kept writing; citations
  docs/re/_wip_tESC1.md P1-P5, witness scripts/tESC1_eject_witness.sh).
- SINGLE WINDOW ACROSS THE EJECT (tWIN-1 2026-11-27, D32 third leg): the
  eject handoff is only law if main.cpp FEEDS IT BACK — runTitleScreen's
  windowIn is the LAST (12th) parameter (ui.h:34-55), and the re-entry call
  omitting it made title.cpp take the winOwned branch and
  SDL_CreateWindow a SECOND window while the handed-back campaign window
  survived alive-but-renderer-less (ui.cpp destroys the renderer BEFORE
  the handOff check) — the user's "opens a new window ... elements don't
  get drawn" verbatim. MEASURED pre-fix (scripts/tWIN1_window_witness.sh):
  2 "Ascendancy*" X windows after the first Escape (xwininfo -root -tree,
  ids 0x200008 + 0x200012); post-fix 1 window, SAME id 0x200008, at all
  four checkpoints (map / title-after-eject / campaign-after-resume /
  second eject). The tESC-1 log-line witness was blind to this class —
  SDL dispatches events for ALL of a process's windows and the title loop
  does not filter by window id, so every leg passed with two windows.
  WINDOW-COUNT CHECKPOINTS are now part of the eject law: pins
  tests/test_windowcount_tWIN1.cpp x2, mutations M1-M3 scripts/
  tWIN1_mutate.sh ALL CAUGHT. Hover-corner-art leaking into the other
  window (D32 verbatim) is BANKED UNRESOLVED in _wip_tWIN1.md W2 per the
  count-first ordering; the zombie-window repaint starvation (no renderer
  services its Expose events) plausibly covers the visible bleed, no
  mechanism claimed.
- 10status.shp [measured t388, scripts/r388_status_census.py]: 2 records,
  k0 639x479 V FULLY OPAQUE (306081 painted px = W*H, zero skip rows) —
  the full-backdrop class (same as 4loadgam/2savegam k0); k1 32x31. The
  backdrop is blitted full-frame via the two-buffer prefill-diff mask;
  palette stays the named luminance-ramp seam (title-art.md §4).
- Screens landed with chrome: map(1), species(7, race-row frames over the
  map), Planets(10), Intelligence(14), Ships(18), Research(20) — the last
  five FRAME + TITLE only; content is a named seam per screen.
- HONEST NEGATIVES [verified over all 132 windows.txt records]: no button
  named Galaxy/Production/Design exists anywhere; SAVE/LOAD exist ONLY in
  state 0 (title). Campaign Alt-L (opens the t387 load window) / Alt-S
  (prints the no-writer seam) are LABELLED PORT ADDITIONS.
- LIVE WITNESS (Xvfb :81, xsend): map->Planets->map->Species->Intelligence
  ->map->NEXTTURN turn 1, every step logged; wired as gate 4c-d.

## t391 PRESENTATION SWEEP — every screen art-backed-or-honestly-vector (2026-11-14)

Task: audit the campaign screens for vector chrome where the vendor has ART.
Verdict table below; instruments scripts/t391_screen_shot.sh (one-window Xvfb
tour, shot per screen, app-log names the screens) + scripts/t391_screen_mass.py
(mechanical class census: per-shot dominant colour = bg; mass >50k art,
<5k vector, between = vector-content) + scripts/t391_registration.py (t386
conflict-count law re-applied to the .shp backdrops through OUR luminance-ramp
blit). Witness shots work/r1/loop/t391-{title,load,map,status,fleet,research,
species,intel}.png; census VERDICT PASS 8/8.

- STATUS state 10 ART-BACKED [measured]: 10status k0 639x479 blits at (0,0);
  registration shift(+0,+0) 295,063 ramp-matching px / 0 map-conflicts, and
  mass 53,438 over the dominant grey. The t388 FULL-BACKDROP test stands
  (k0 IS the backdrop, not a strip — task question (a) answered).
- LOAD state 4 ART-BACKED [SUPERSEDED tTITLE 2026-11-30 — read this way]: the
  numbers below (4loadgam k0 shift(0,0) 50,296 px / 0 conflicts, mass 59,803)
  were a registration of OUR port's own blit against OUR port's screenshot
  (work/r1/loop/t391-load.png), i.e. "our screen paints the record faithfully"
  — NOT vendor evidence that the vendor paints it. docs/re/boot.md tTITLE LAW 3
  shows no cited load path for state 2/4 art (no TYPE-100 block; the winmgr lib
  table payload 0x863a2..0x86450 omits 2savegam/4loadgam), so the port no
  longer blits the lib: the state-4 backdrop is a NAMED SEAM. Do not re-cite
  this row as vendor art.
- MAP state 1 honestly-vector [verified]: 1starmap k0 158x75 element art;
  NO backdrop record; rail icons ARE cited art (SHAPEITEM law below).
- FLEET state 18 honestly-vector [verified, decisive]: FLEETWND SHAPEFRAME 0
  (ln1722) but NO 18*.SHP exists among the 165 data .shp files and no
  SHAPEFILE names one — the vendor has no fleet backdrop art to skip.
- INTEL state 14 honestly-vector [verified]: 14intel.shp 10 records max
  28x28 (element art only, unused = named seam).
- RESEARCH state 20 honestly-vector backdrop [verified]: 20res 6 records
  15x30-ish = the RESROT/RESMOVE arrow faces (rect 524,442-539,472 = 15x30
  exact); restree.shp = tech-tree content art (named seam, not chrome).
- NEWGAME state 3 frame honestly-vector + wheel faces cited art [verified]:
  TYPE-18 census = EXACTLY ONE record (NEWGAMEWND ln579); 3cfgnew 13 records
  max 88x80, no backdrop-size record for the 154x352 window.
- SPECIES state 7 named seam [inferred only]: RACE_1..7 + Intelligence all
  carry SHAPEFRAME -1 (no table citation), yet 7racesel.shp k0..k7 are EIGHT
  records of EXACTLY the 158x30 row size — size-match witness, NOT cited;
  do NOT blit without a stronger witness (palette seam compounds).
- SAVE state 15 art-in-hand seam [SUPERSEDED tTITLE 2026-11-30]: 2savegam k0
  exists but has no cited load path (boot.md tTITLE LAW 3), and the port's
  SAVE button now OPENS the state-2 save screen (same LOADSCREEN/LOADLIST
  window) with every pick refused "no campaign writer t382" — the seam moved
  from "no screen" to "no writer". DECISIONS.md D40 asks which way to close it.
- STATE 17 (PLANETALLOC, not implemented): 17np.shp k0 639x479 + k4 625x357
  are the backdrop-per-prefix candidates — banked for whoever implements it.

STRUCTURAL LAW [verified ln34..1756]: the eight TYPE-100 blocks sit at the
HEAD of their state's window section (0 title, 1 star map, 3 cfgnew, 7 race
menu, 8 ship design, 13 negotiation, 16 battle, 20 research). FIVE screen
sections have NO TYPE-100 header (states 2/4/15 load-save, 10 status, 14
intel, 17 planet-alloc, 18 fleet): windows.txt CANNOT name their backdrop;
 (10status/
4loadgam/2savegam/14intel/17np exist on disk; 18 does NOT). The port's
screenShapeLib naming law is therefore the correct instrument for the four
headerless screens that have art, and no other screen is missing art.
SHAPEITEM census [verified 7/7]: rail buttons -> 1starmap k3/k4/k5/k7;
NEWGAME child buttons -> 3cfgnew k0 — the port implements every cited
SHAPEITEM; item-level art gaps: NONE.
HONEST NEGATIVE: no engine change landed (the sweep found ZERO screens where
the vendor has backdrop art and the port paints vector — nothing to fix);
the 7racesel strip role stays a named seam; chrome COLOUR stays the
luminance-ramp palette seam (title-art.md §4) — geometry is what registers.

## t394 GALAXY-MAP SIDEBAR CHROME LANDED (2026-11-15)

D10 "galaxy map still wonky... all the buttons off the galaxy map are wonky
too". Full working log + pixel measurements: docs/re/_wip_t394.md. Law
module rewrite/src/ui/mapchrome.{h,cpp} (no SDL; 5 pins
tests/test_mapchrome_t394.cpp; suite 313/0).

- DIAGNOSIS (task's first job) [verified]: the user's shot IS the map
  screen, where NO backdrop exists by law (1starmap k0 = 158x75 element;
  10status blits in state 10 only) — blit "absence" was correct behaviour.
  The WONKINESS = the WM rescaled the window 640x480 -> 512x384 (0.8x):
  our shot has 408 colours and nearest-upscaling to 640x480 adds ZERO new
  colours (clean resample); our code requests 640x480 and our Xvfb witness
  measures 640x480. Hit-maps use windows.txt LOGICAL rects, so under WM
  scaling every click lands 1.25x off -> "all the buttons wonky". SDL
  2.32.4 has no window-scale hint (SDL_hints.h census); THE FIX is
  SDL_RenderSetLogicalSize(640,480) on every renderer we create — header
  doc verbatim (SDL_render.h): "mouse and touch events in the window will
  be filtered and scaled so they seem to arrive within the logical
  resolution" (letterbox default, SDL_hints.h:1942). Applied in
  runCampaignUi (ui.cpp applyLogicalSize) + runTitleScreen (title.cpp).
- CAPTURE MAPPING CORRECTION [verified]: on the t394 galaxy-map original
  (642x481) the mapping is IDENTITY (bevel lines y=130/169/208/248/286 vs
  table 130/169/208/247/286); t393's "minus 1" was capture-tool chrome and
  does NOT generalise. Re-anchor future measurements per-capture.
- MAP SCREEN REBUILD (ui.cpp state-1 draw block): string dump REMOVED per
  D10 (vendor has none). Now drawn, every rect verbatim windows.txt:
  TURNCOUNT panel 474,7-632,43 + FIVE green ovals MEASURED at x
  482/513/544/575/606 pitch 31 (turn digits inside via port text face —
  DIGITFRAMES 55 -> k55..k64 digit faces plausible, digit->frame mapping
  NAMED SEAM); NEXTTURN k65 + NEXTTURNCONT k66 faces (74x30/75x30 EXACT
  dims match); spin/zoom/toggle cluster SHAPEFRAMEs 8..18 (dims census:
  every record WxH == rect inclusive-minus-1 — DIMS PARITY LAW, pinned
  against the real 1starmap.shp); RACECONTROLS k19 strip 158x30 + seven
  16x16 species squares at 479+22i,449 (MEASURED slot-1 green square
  exact; CVD-safe kOwnerRgb fills, vendor palette stays the named seam).
  Click law: cluster/race-strip/continue hits print NAMED SEAM lines
  (pan/zoom behaviour unmodelled — never a fake scroll); TURNCOUNT
  MOUSEFOCUS 0 inert by table.
- WITNESS: scripts/t394_map_witness.sh (Xvfb RESUME->map, seam clicks,
  NEXT TURN advance) + scripts/t394_map_mass.py CENSUS PASS (green oval
  mass 350, dump band white px 0, 11 cluster rects non-flat, 7 slot
  dominants distinct); shots work/r1/loop/t394-map.png (map-turn1.png is
  post-quit, --campaign 1 exits after the advance — use map.png for
  grading). NO ledger row moved (strict-close; queue work).

## t405 STATUS HIT-MAP + RAIL-STATEMENT LAW (2026-11-16)

Full working log: docs/re/_wip_t405.md F1-F10. Durable laws:
- SCREENS SWAP, RAIL IS MAP-ONLY (re-affirmed by measurement, now pinned
  statusnav_rail_is_map_only_vendor_law_t405): rail buttons STATE "1 1";
  the state-10 backdrop 10status k0 is full-width and paints standings
  art + a scrollbar over the rail column (decoded, native-vision-graded;
  t3 live capture agrees). "Esc: return to galaxy" is a PORT AFFORDANCE,
  not vendor data (zero hits in every extracted file + exe strings).
- STATUS HIT-MAP (rewrite/src/ui/statuslist.{h,cpp} statusHitFor):
  precedence arrow boxes -> scrollbar column (INERT) -> rows. Arrow rects
  MEASURED on the backdrop pixel plane: up {619,48,638,94}, down
  {620,425,638,476}; rows own x 7..618 only. The old 566-wide PORT rects
  + unbounded row test were the D13 "rail clicks scroll the list" defect.
  Row-frame PAINT also stops at 618 (vendor scrollbar shows through).
- Pins test_statusnav_t405.cpp x4; witness scripts/t405_statusnav_witness.sh
  PASS; mutation 5 named CAUGHT + M2c (old-code shape) CAUGHT, M2/M3
  single-guard mutants banked as VACUOUS (guards mutually redundant).

## t409 SPECIAL ABILITY DIALOG + SPECIES MENU CONTENT (2026-11-16)

- THE SPECIAL ABILITY BUTTON IS WIRED IN THE VENDOR [verified disassembly,
  restored image base-0]: winmgr site 0x55ffb `MOV EDX,0x85975`("ABILITYWIN")
  + CALL 0x56d1c (window-by-name) -> CALL 0x37b14 (opener) which reads the
  player specnum [0x7458e], indexes the race table (base 0x12e16, stride 494)
  word +0x19a >>24 = ability index, sprintf's "abil%02d" (pool 0x84848
  "help.txt"), CALL 0x33f40 (topic panel), then WAITS (0x56015 wait-check +
  0x5526c cleanup). The rewrite's msg-5 NO-OP was the D13 "special ability
  button doesn't even do anything" defect.
- ABILITYWIN = windows.txt ln2136 TYPE 22, STATE "0" (the code-drawn modal
  pool: HELPWINDOW TYPE 20 / EVENTWIN TYPE 23 / ABILITYWIN TYPE 22), rect
  60,100-395,355, SHAPEFRAME -1 (CODE-DRAWN, no art cited). ABILBUTTON0/1
  ln2152-2185 BOTH cover the FULL rect, msg 50 = the dialog dismiss family.
  Port modal law: inside-click dismisses, outside inert, Esc dismisses, all
  other keys/chords swallowed (the vendor waits).
- abilNN BLOCK FORMAT [verified 21 blocks]: title pos 10 50 / body pos 10
  125 / charged line pos 10 160 ("It will take %d day%s to amass...") +
  buttons "Use Ability"(msg 1)+"Cancel"(msg 0) charged, "OK"(msg 0) passive;
  passive set {0,1,2,3,4,15,18} == the gate-3m split. Parser: ui/abilitylaw
  .{h,cpp} (refuses unless 21 blocks, indices 0..20 contiguous).
  SEAMS: S1 per-button split of the full-rect hit law unmapped; S2 body
  wrap width = port rendering choice (bytes verbatim); the Use-Ability
  msg-1 fire path (dispatcher 0x37b6a DX==1 -> CALL 0x43b50 edx=1) is NOT
  wired — the sim model stays auto-fire (abilities.md §3); click-to-use
  would move the seed-regression md5s and needs its own sim row.
- SPECIES MENU (state 7) CONTENT [verified static.txt + t252 live]: header
  static #11 "%d of %d Species Known" (t252 rendered "3 of 3"); rows =
  CONTACTED owners in owner order — dip-header name in the owner colour +
  raceflag.shp face (frame==specnum, t400 §2); eliminated owner reads
  static #12 "Extinct" (t252 third row; help.txt:775: clicking it only
  highlights). Row slots: static #11 header in kRaceRows[0], rows from
  kRaceRows[1] (pitch 39 matches both the table and the t287 drawn bands;
  absolute top sitting-dependent [unverified]). Four large portraits over
  the map (t252 vision) = NAMED SEAM (art source unmapped, lgraceNN class).
  Row click msg 1 p1 13 (NEGSCREEN) stays honest-inert (no state-13 chrome
  in the port) but LOGS the press.
- Campaign read-only surface (display-only, zero rng, pinned
  readonly_accessors_no_state_delta_t409): ownerCount(), playerKnows(owner)
  (contacted_ row), ownerName(owner).
- Pins test_speciesmenu_t409.cpp x7; witness scripts/t409_species_witness.sh
  VERDICT PASS (open abil00 / inside-dismiss / modal swallowed 2 of 10
  Returns / species-row log / zero laser01) + native vision grade (dialog
  legible inside bounds, "1 of 6 Species Known" + FLUDENTRI row w/ flag).

## t435 RESEARCH PAN-FACE + PLAQUE LAWS (2026-11-20, docs/re/_wip_t435.md)
- SHAPEFRAME n == 20res.shp RECORD n [measured]: k0 15x30 LEFT arrow /
  k1 14x30 RIGHT / k2 30x15 UP pair / k3 30x14 DOWN; the four windows.txt
  child rects match the record dims HALF-OPEN (539-524==15 etc); faces carry
  their own (12,32,48) panel background (plurality index, 220..243 px).
  k4/k5 (30x15/30x14) exist with NO windows.txt consumer — not blitted.
- PLAYER PLAQUE (10,10) frame idx19 15x25 + raceflag k<species> is on EVERY
  vendor screen [census 38/38 *_game.png, crest green bbox x10..24 y10..34;
  the single 0-px shot is modal-covered]. Port paints it on research now
  (t426 map law reused); pins test_resface_t435.

## t436 SPECIES SCREEN (STATE 7) LAYER LAW (2026-11-20, docs/re/_wip_t436.md F1-F9)
MEASUREMENT iteration (no code delta; a first speciesmenu.h pass was reverted
on budget). Authority: work/screens/t252/species_menu_game.png (1:1 640x480)
vs its own map baseline_game.png, plus tools/shp_pngdump decodes.
- CHROME LIB: windows.txt TYPE-100 STATENUMBER 7 binds DATA\7RACESEL.SHP
  (ln720-723; the eight TYPE-100 blocks are states 0/1/3/7/8/13/16/20).
  7racesel.shp content [measured]: k0..k6 decode BYTE-IDENTICAL, 158x30,
  100% idx 242 (flat navy); k7 = the RACECONTROLS-strip face (rect
  474,442-632,472 == 158x30 exact). t393's "row-face size match" is REFUTED
  as row ART — the faces are solid panels — and (12,32,48) occurs ZERO
  times in both t252 captures ((8,32,49) is the DOSBox-displayed navy), so
  the flat faces are not the panel source on this capture either.
- LAYER LAW [measured]: right column = CHROME mottle (t422 textureColourAt
  family) everywhere; the header slot + EMPTY row slots = DARK SPECKLE
  (t424b family; slot5 maps game.pal 200:62.6% 0:25.5% 196:9.0% zero far
  px; lag-1 |lum| 2.96/2.99 correlated, same-adjacent 0.74); POPULATED rows
  + the Intelligence button = FLAT navy idx242 (93.8/94%). The dial/toggle
  cluster zone y360..472 is 99.85% identical to the map screen — the species
  overlay never repaints it. PORT DEFECT root cause: flat (16,16,24) column
  + grey 1px outlines + left-aligned names (vendor: names CENTRED, bbox
  centre 553 == (474+632)/2 for all three rows; flag at row-local (14,3),
  native 14x24).
- PORTRAITS [measured]: FOUR ringed portraits centred on star positions
  (baseline carries a star marker under each); content disc r~48, THREE-TONE
  owner-colour ring r50..55, black beyond r56 == smrace 49x49 x2 + racering
  53x53 x2 (the t423c2 ring-index law: ring rec index == colour index;
  racering palettes decode green/purple/gold/orange/grey exactly matching
  the four measured rings). The player home star has NO portrait; ring
  COUNT vs known-row count is seam T436-A (4 vs 3 in the capture).
- ABILITY LEG: unchanged, wired+witnessed since t409 (open/dismiss/swallow);
  the Use-Ability fire stays the sim-model seam (seed-md5 law).
- FULL BRIEF for the implementation iteration (t436b): _wip_t436.md F9.

## t436b SPECIES SCREEN (STATE 7) IMPLEMENTATION LANDED (2026-11-20)
Executed the _wip_t436.md F9 brief end-to-end (measurement leg t436 above;
implementation evidence G1/G2 in the same file). Landed in rewrite/:
- ui.cpp: frameTex (chrome mottle) now draws on state 7 as well as the map
  (cluster zone measured 99.85% identical to the map screen); speciesWellTex
  (dark-speckle wells over the seven kRaceRows rects) drawn on state 7;
  populated rows flat navy kStatusWellNavy with the grey 1px outline DELETED
  and names CENTRED (bbox centre 553 law), Extinct white, flag at row-local
  (14,3); portraits per KNOWN AI owner at projectStar(homeStarFor(o)) =
  smrace<specnum> rec0 scale2 clipR49 + racering k<owner%7> scale2 drawn
  ring-last; raceVisibleMask filters portraits; witness log
  "ui species portrait owner N at x,y".
- mapchrome.{h,cpp}: speciesWellAt (chain 45% copy-left + 35% repeat-up,
  census pal {200:625, 0:257, 196:90}, distinct salt; G1 fit on measured
  mean run 3.88, iid floor 1.92).
- speciesmenu.h: kSpeciesRowFlagDx/Dy, kSpeciesPortraitScale/ClipR,
  kSpeciesRingHalf law constants; seam T436-A (portrait COUNT: vendor
  capture 4 rings vs 3 known rows; port paints known owners only) and
  T436-B (owner->racering index = owner%7 reading) stay OPEN, named.
- PINS tests/test_speciesmenu_t436.cpp x6; suite 466/0.
- WITNESS scripts/t409_species_witness.sh VERDICT PASS + new census leg
  scripts/t436b_witness_census.py (venv python): navy 90.4% populated row,
  100.0% well-family empty slots, ink centre 553 exact, 0 grey-outline px,
  disc+ring at the logged centre — VERDICT PASS on
  /tmp/t436b_shots2/species-menu.png (seed 5, --species 0).

## t441 SPECIES-SCREEN PORTRAIT LAW CLOSED — seams T436-A + T436-B (2026-11-20)
Full working log: docs/re/_wip_t441.md (T1..T6). This block SUPERSEDES
_wip_t436.md F5's "portraits are centred on the AI species HOME STARS" and
t436b's SEAM notes above (count source, position, filter, ring index).
- CAMPAIGN FINGERPRINT [measured]: the t252 capture session ==
  work/r1/bank-t251-live1255 (turn 1255, n=word[STATE+0xd88]=4): rows
  Chamachies(colour 0, PLAYER)/Orfa(1)/Ungooma(6)/Minions(2, eliminated,
  ships=0) via the production watcher name law. Save base facts re-verified
  there: STATE = DS+0x12e10, race rows STATE+0x1ee*r (+7 specnum, +8 colour,
  +0xd home-star pointer), 50/50 star records decoded.
- STAR RECORD CORRECTION [measured]: base = STATE+0xd8d+0x60*j, NOT t295's
  STATE+0xdb5 (that is the record's +0x28 field; the stored row+0xd pointer
  lands at base). Fields: +0x2c sequential index, +0x30/+0x34 float x/y,
  +0x3c bit7-marker|race, +0x3e owner bitset, +0x44 name. scripts/
  t441_race_table_census.py implements it (50/50 on every bank tried).
- COUNT (T436-A) [measured, t252 pair x2 captures]: ONE ringed portrait per
  RACE TABLE ROW, PLAYER INCLUDED (row 0 = top slot), contact/elimination
  state IRRELEVANT (the "Extinct" Minions row still wears its gold ring — the
  rows list and the rings use different filters). t436's "player home carries
  NO portrait" is REFUTED: the baseline r50..55 band under every slot is 90%
  pure black and the white star markers are 64-105 px from three of the four
  slots; the rings are ADDED by the species screen over empty space.
- POSITION [measured]: NOT a projection. Fixed slots: cosmos-field centre
  (measured (234.2,238.0) ~ kCosmosWnd centre (236,239)), radius 170
  (169.0..170.3), slot k at angle 90+90k for rows 0..3 (89.7/180.3/269.9/0.0
  = top/left/bottom/right). Home-star y-signs make the old reading impossible
  (Orfa +214.7 and Ungooma -234.4 map to the SAME screen row 238). n>4 is
  UNMEASURED (no 5+-race capture exists): port uses 90+360/n (keeps the 7
  vendor rows' slots distinct; a fixed 90 pitch overlaps rows 4..6 on 0..2) —
  NAMED, mutation-pinned as the unmeasured tail.
- RING INDEX (T436-B) [measured]: racering k<colour byte row+8>, NOT owner%7.
  Discriminator: Ungooma is row 2 with colour 6 — the capture's ORANGE ring
  (k6) sits at ITS slot while GOLD (k2 = Minions' colour) sits at row 3's;
  owner%7 predicts gold for Ungooma and is wrong. Second witness: row name/
  flag ink follows the same byte (t436 F7). Port: speciesPortraitSlot +
  assignRaceColours (the title's vendor-default call, chip 0 seed 0x12e10;
  mid-session chip clicks reaching the campaign stays the pre-existing
  t423c3 seam).
- CODE: ui/speciesmenu.{h,cpp} (speciesSpecnumOfOwner, speciesPortraitSlot,
  kSpeciesRingRadius=170), ui.cpp state-7 draw block (owners 0..min(count,7)).
- PINS tests/test_speciesportrait_t441.cpp x4; suite 471/0 (was 467; +4).
  Mutation-verified: fixed-90 pitch CAUGHT (3 fails), radius 160 CAUGHT (4),
  y-sign flip CAUGHT (7), nslots ignored CAUGHT (17).
- WITNESS scripts/t409_species_witness.sh VERDICT PASS + t436b census; log
  law unchanged ("ui species portrait owner N at x,y"), now 7 owners at 7
  distinct slots (seed 5 default campaign).

## t442 STATE-7 PORTRAIT PAINTER HUNT — PARTIAL (2026-11-20, _wip_t442.md)
Region located + indirection law; the n>4 angle question NOT yet settled.
- PAINTER REGION = UNINDEXED GAP 0x2b3d2..0x2cf04 (no functions_full.tsv row;
  Ghidra auto-analysis reproduces the tsv (1143 fns) so GAP bodies need capstone
  (scripts/t442_disasm.py)). Caller dispatch: one GAP fn ~0x2b3d2..0x2bf90
  jumptable 0x2bf90 indexed by byte[0x43510] (display state) with arms landing
  at 0x2c034/0x2c04d/... and internal calls 0x2b774->0x2c034, 0x2ba35->0x2c4f5,
  0x2bb09->0x2c2c9.
- SHAPE-SLOT INDIRECT LAW [verified disasm]: the painter never names a shape
  file. A 9-byte-entry boot table at 0x32f1 {u16 val, u16 0x1007, u32 dst}
  (0x32f1..0x3478, 42 entries; decoder notes in _wip_t442 P3) pre-seeds WORD
  slots: 0x6fd44 (per-ROW race shape ids, read word[0x6fd44+2*k]), 0x6fd52
  (per-PLAYER shape id, read word[0x6fd52+2*DAT_0007458e] at 0x2c764/0x2bc84/
  0x26ef7), 0x6fd96 (RING shape id, read at 0x2c7e0/0x2c894), 0x6fd9a (shape id
  read at 0x2c556), plus cache/draw-list capacities (0x9f10c, 0x4850c, 0x48c44,
  0x13b96). Fetch = FUN_0001fc34(cache=0x9f10c, id=word[slot]). Static image
  values at those slots are PRE-PATCH (runtime loader FUN_00023388's name
  registrations re-assign ids) — static decode of the id VALUES needs the
  boot-table + loader join, NEXT iteration's job.
- SPECIES OVERLAY LOOP 0x2c823..0x2c90a [verified disasm]: bound =
  (dword[0x13b96]>>16) = race-count mirror; per row k: fetch word[0x6fd44+2k]
  -> blit via 0x5d5a1 (0x2c883), fetch word[0x6fd96] (ring) -> 0x53e58 rect +
  0x53dd8 blit (0x2c8ae..0x2c8cc); relation gate dl = byte[0x12e16 + k +
  player*0x1ee + 0x1c0], cmp 3 -> ebx=8 else (cmp dl,2 -> ebx=8 / else -1 skip)
  at 0x2c7c7..0x2c7d1; positions esi += 0x3e (pitch 62), k==4 special
  esi=0x15b edi=0x85. [INTERPRETATION UNRESOLVED: strip painter (right-column
  race list) vs the r=170 ring painter — pitch 62 does NOT match the measured
  r=170 cardinals, so t441's IMAGE law is NOT contradicted, but the r=170 code
  path is not yet found either. NO float-170 constant exists anywhere (P2) =>
  expect an integer/lookup construction.]
- Ruled out by decompile this session (full list + reasons in _wip_t442 P2):
  0x2635c spread metric, 0x2547c known-list, 0x41260 fleet AI, 0x196c8/0x19e94
  ship anim, 0x284bc label sprites, 0x2925c view save/load, 0x3aa0a COSMOSWnd
  dispatcher, 0x156d4 state-setter (msg 0x320 sets byte obj+0xab=STATE, maps
  obj+0xb9, vtable+0xc repaint), 0x28fc0 draw-list builder (stars/anomalies/
  colonies, NO race portraits), 0x53fe8 (save/load screen: builds 3 seven-word
  arrays from byte[0x12e17]/[0x12e18]=specnum/colour + word[0x12fd3+o*0x1ee]
  (relation to player) then calls 0x25604).
- FUN_0001fc34 shape-cache law [verified decompile]: cache obj 0x9f10c; name
  table obj+0x7cd+id*0x32 (200 ids max); item ptrs obj+id*4; LRU words
  obj+0x63e/0x640.
- Trig: FUN_00077514 fsin wrapper, 0x77556 sin wrapper, 0x5324c rotate
  (sin+cos pair from 0x7754a/0x77556). Only 5 fsin sites total in the image.

## tA1 BLIT-SCALE / BBOX-DIFF DIMS LAW LANDED (2026-11-21, _wip_tA1.md)
THE bug family behind D19's "top left quadrant of a 4x-size render": the
port read .shp record dims from the WRONG header words (u32@rec+0 k0 /
u32@rec+0x10 k>=1 — actually the canvas pair or the bbox's R,B corner),
then compensated with fake 2x scales. TRUE LAW [verified FUN_00061058 +
FUN_0006108c + FUN_0005d5a1 decompiles + exact-span census 1413/1436]:
dims = (R-L+1, B-T+1) of the signed bbox quad at stream-0x10; placement
dest = caller anchor + (L,T); content dims == measured vendor drawn size
1:1 (suns k1 130x127 vs drawn 130x126; racering 109 vs band r50..55;
smrace 100x100 vs art 94..101; planets k1 38 vs zone 37). All named art
sites now NATIVE blits (no scale); format Record carries left/top. The
affine blitter's internal 16.16 scale semantics stay a NAMED SEAM (not
needed: 1:1 reproduces every measured witness). Dims-law pins re-cited
suite-wide; ctest 100%. tA1 CLOSE (diff harness + 1:1 renders) owed.

## tPF6-CPU HOVER-REPAINT ECONOMY LANDED (2026-11-28, _wip_tPF6CPU.md P1-P7)

D34 "Orbital squares still smash the CPU to hover or interact with" CLOSED
REPRO+FIX. MEASURED mechanism (post-tPL-V1g baselines — stale pre-deletion
numbers must never be reused): hover floods add NO draw calls (blit volume
flat ~800->870/s) — they add FULL repaints (every queued motion event woke
the loop and repainted), and every shape blit re-ran THREE full RLE walks
(the t411 transparent-skip probe decodes twice more) + per-pixel ARGB
composition + CreateTexture/UpdateTexture/DestroyTexture churn: idle 51.2%
CPU at 32 fps (15.9 ms/frame), flood 83.8% at 41 fps (20.4 ms/frame).
LAWS SHIPPED:
1. BLIT TEXTURE CACHE (vendortext.cpp, faithful direction — the vendor
   keeps the whole .cob pool resident, OQ-004): composed ARGB texture cached
   per (lib, rec, mode+params, palette-ready); key carries SCALE on the
   circular path (clip maths + texture dims track it). File-wide rule:
   SDL_DestroyTexture(tex) is GONE from the four composition paths — the
   texture outlives the call.
2. RENDERER OWNERSHIP: textures die with their renderer and the tESC-1
   eject loop RECREATES renderers, so releaseBlitCache() precedes EVERY
   SDL_DestroyRenderer site in ui.cpp/title.cpp (no-op-safe sites included;
   the pin refuses per-site exceptions) and blitCacheGet re-verifies the
   owner renderer as backstop.
3. EVENT COALESCING + PAINT SLOT: the campaign loop drains every queued
   event per pass (`have = SDL_PollEvent(&ev) != 0` chain — a drain never
   discards; the banked trap was a PollEvent that CONSUMED one unprocessed),
   waits bounded by the next ~16 ms paint slot (an unbounded wait-return-
   instantly pass free-runs at fire-loop rate, tPF-12 lesson), and paints
   once per slot (`if (!paintNow) continue;`).
POST-FIX MEASURED: idle 37.4 / slow 34.4 / flood 37.6 / after 37.2; 62 fps
both legs; 6.0/6.1 ms per frame; ceiling witness
(scripts/tPF6cpu_ceiling_witness.sh) PASS — storm <= idle + 10, i.e. hover
adds NO CPU class. Idle floor dropped 51->37 (the cache removes per-frame
churn even at rest; matches tPF-6's original 37-42 band). Pins
test_hovercpu_tpf6cpu x3; mutations M1-M5 all caught; tESC-1 eject witness
and tPF3b planet pixel witness re-run green on the shipped binary.

## POPUP TEXT LAYOUT LAW — tPOPUPLAYOUT-1 (2026-11-29, _wip_tPOPUPLAYOUT.md)

D37 item 4 (USER, verbatim): "the text should be center-justified, the second
line should wrap, and the text should be spaced out in the box more in
general. The text placement observation holds for all of the popups in
general, though it doesn't run out of the box in all of them." The vendor law
is a SHARED LAYOUT ENGINE, and the user's law matches it at bytes AND pixels.

- ENGINE FUN_0002fb38 (eax = 5-dword draw struct: +0 font-lib handle,
  +8/+0xc/+0x10/+0x14 = box x0,y0,x1,y1; ebx=x edx=y ecx=colour; pushes
  flags, ink(-1 -> 0xf3 default 0x2fb8f), screen, text):
  - WRAP [verified 0x2fbd4..0x2fc35]: text CLONED (0x788ab), scanned
    byte-wise; an explicit '\n' breaks a line (0x2fbf8); otherwise the
    running INK WIDTH is compared to the box width (0x2fc0e) and the break
    lands at the LAST SPACE tracked at 0x2fc2b — greedy WORD wrap, a word
    wider than the box is never split.
  - JUSTIFICATION FLAGS [verified 0x2fc53..0x2fcf1 + 0x2fd01..0x2fd83]:
    bit0 right-align at box.x1; bit1 CENTRE x = boxX0 + (boxW - w)/2;
    bit2 centre-at-point; bit3 per-line draw flags; bit4 block right-align;
    bit7 font-restore tail. CENSUS OF ALL 103 CALL SITES: flags 0 x51
    (list/status left text), 2 x27 = THE POPUP FAMILY (fn 0x3cb00 planet
    popups, fn 0x3db80 msg-50 indicator popups x11, fn 0x4709c reswin x9,
    intro body 0x2be74), 3 x6, 1 x3, singletons. POPUP TEXT IS CENTRED.
  - PITCH [verified 0x2fc42 `add eax,2`]: line pitch = face height + 2.
    The popup family draws through a .shp FONT RECORD
    (0x1fc34(0x9f10c, lib 7, rec WORD[0x6fd52+race*2]) — undecoded face);
    the MEASURED popup pitch is 12 logical px (refcap body line1->line2 =
    10 capture rows on the 398-tall frame = 12.06 at 480).
- DSL TRANSFORM [verified 0x2bbcc..0x2bc0d + 0x2bc33..0x2bc71]: '@' ->
  '\n', '_' -> ' ' over the help.txt block text BEFORE layout (the '@@'
  paragraph mark; re-witnessed from the banked t412 law).
- PIXEL WITNESS [measured, scripts/tPOPUPLAYOUT_census.py on
  scratchpad/original-planet-screen-popup-after-clicking-non-adjacent-
  square.png, 512x398 refcap]: THREE ink bands (title 133..141, body
  171..189, 192..200), every band's ink centre == popup centre 255.0
  (OFFSET +0.0), no ink past the frame, body pitch 10 rows. The user's
  report law is the vendor law.
- EVENTWIN BOX [verified 0x5592b..0x55956]: box.x0 = win.x0+0xf, box.x1 =
  win.x1-0xf (the 15-px inset); the help blocks' `pos` anchors the bands
  window-relative (eventNN `pos 10 120`; ability title `pos 10 50` body
  `pos 10 125`; plitemNN title `pos 150 60` body `pos 10 120`).
- PORT SHIPPED: pure helpers layout.{h,cpp} popupDslTransform / popupWrap /
  popupCentreX / kPopupLinePitch=12; routed paint sites ui.cpp — EVENTWIN
  notice modal (was fixed x=70 + 42-CHAR wrap + pitch 14 — the D37 defect),
  the planet square/indicator popup draw block (was x0+8 left + pitch 14),
  the ability dialog (was wrapBody 44 chars left), and the tPF-2d button
  labels (7px/char approximation -> real VendorText::width). The status-row
  and list texts are the flags-0 family and stay left-aligned.
  Pins test_poplayout_tPOPUPLAYOUT x4; mutation sweep
  scripts/tPOPUPLAYOUT_mutate.sh (see LANDED block for the verdict).
- RESIDUES (named): the popup .shp font record is undecoded — the port
  draws sm glyphs at the measured 12-px pitch (faceH+2 law; glyph HEIGHT
  seam); the square-popup title band offset (+34 from the content rect) is
  the refcap-measured title band, its per-block `pos` word (150 60) is
  window-relative and the port's content rect == the builder's widget+10,
  reconciled by the pixel census, not by a derived arithmetic law.
