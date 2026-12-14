# STATE — machine-readable working memory for the closeout loop (v2)
# A fresh session must be able to resume from THIS file alone.
# Patch discipline: ONE patch per region, read_file verify after. t347
# specifics: the patch tool DROPS the trailing newline of old_string when
# old_string ends with one — never end old_string at a bare newline; for
# multi-line insertions use execute_code's patch() with explicit \n.
# HISTORY (ROTATED 2026-12-07): every LANDED block older than the 10 most
# recent lives in docs/LANDED-ARCHIVE.md (append-only, newest-first, verbatim —
# rotate with scripts/rotate_landed.py --keep 10, verify with
# scripts/verify_rotation.py; gate FAILS if this file exceeds 250 KB so it
# cannot silently re-grow). Earlier archives: every LANDED block t1..t292, the
# full per-iteration narrative, and the pre-slim copy of this file live in
# archive/state-v2-full/2026-11-03/STATE.md (md5 a2faccfb648418045b2647be66364f10);
# v1: archive/ralph-v1/STATE.md. A LANDED block is written once per iteration and
# is working memory only AFTER its task closes — the durable laws were distilled
# into docs/re/*.md at landing time, which is why the archive copy costs nothing.
# USER-FACING asks live in docs/DECISIONS.md (read it; do not answer FOR the user).

phase: P7-closeout
milestone: 6  # keep 6: gate.sh keys build/test/boot stages off milestone >= 3; lowering it silently guts the gate
updated: 2026-12-14T01:15
policy: strict-close  # FINAL-DEFAULT never closes an OQ; only cited measurement does (docs/GOAL.txt)
## LEDGER (statuses mirror docs/OPEN-QUESTIONS.md — that file is the record;
## this is the fast index. RE-DERIVE via scripts/ledger_index_check.py, never
## hand-edit; gate 3t runs both audits every gate.)
ledger:
  closed:
    - "OQ-021 end-ctrl threshold CLOSED 2026-11-03 t292 (live presenter
      witness): comparator V >= floor(2T/3)+1 MEASURED — scratch poke session
      work/r1/t290-poke-a40-20261103-165405 (scripts/r290_poke_session.py
      --mode poke 40, freeze-free): sentinel BPLM 0028A2FB mid-pass stop file
      0x24274, drain 0x243b3/0x243f4/0x24372 V 40->56, evaluator FUN_00024a34
      fired: ring t1087 20/20 sel 0->5 (DAT_00043510 @0x24d9f) + rank
      65535->42 (DAT_0004350c @0x24dab) + end-ctrl.txt text verbatim on screen
      ('Your score is 42%', 'Interstellar Subjugator'); law distilled
      docs/re/score.md S20; rewrite arm campaign.cpp:2157 upgraded t291 to the
      cited law (pins test_control_t291.cpp x4 mutation-verified)."
    - "OQ-027 intro TUNEID index base + per-button vendor SFX id CLOSED
      2026-11-20 t440 ((b) t437 + (a) t440). (a) MEASURED ZERO-BASE: DIGITALMUSIC
      dispatch 0x2ee3b calls FUN_0004f86c on static audio obj (save fixup
      runtime linear 0x2ba638); index law 0x4f929..0x4f945 obj+0x37a+tuneid*28
      NO bias, bound WORD[+0x6fa]==29; table 29/29 music.txt order in 20/20
      banked saves (scripts/t440_music_table.py PASS) -> TUNEID 6=intro00,
      7=intro01; 'heap-relative/not statically decidable' REFUTED (audio.md
      S6.1/S6.3a); port outcome already correct, comments cited, pin
      audio_tuneid_zero_based_t440 mutation-verified. (b) windows.txt
      SOUNDCHANNEL -> record +0x59 == 0 on 2400/2400 x 20 saves: vendor plays
      manifest[0] 'button' on file-declared presses, nothing on map
      (audio.md S6.9); sfxForPress upgraded + pin sfx_press_buttons_button_t437"
    - "OQ-026 visibility layer CLOSED 2026-10-29 t195 (implement+pin, the
      row's own closure bar set t194): rewrite campaign.{h,cpp} models
      laneVis_ (rec+0x20) + starLaneVis_/starSelVis_ (obj +0x16/+0x17 twins,
      kept separate per differing t193 censuses); viewerMaskFor == FUN_00021a84
      verbatim; filter == 0x2914e AND; stars unconditional (L9 honest negative);
      shareLaneVision == FUN_00046354 shape (N=rand%(3|6)+1, OR-only; BIDIR at
      alliance formation 0x45778 wired, RECEIVE-only first-contact one-shot
      per cited shape 0x55f6e); SA_KnowStarLanes/SA_KnowHomeWorlds wired at
      scenario init, LEFT the FILED NO-OP set (kNotes 4->2). Pin
      campaign_visibility_law_oq026_t195, 111 tests 0 fail; ships.md S23 L10;
      residues documented in the ledger row."
    - "OQ-001 .cob offsets = N not N+1"
    - "OQ-002 FLIC codec (both vendor videos, golden-pinned)"
    - "OQ-023 relation-state enum semantics CLOSED 2026-10-29 t189b — state-3
      ALLIANCE event OBSERVED (cell0i=celli0=3 @t1335 wall 23:47:43, att
      +10/+10, 68 sustained raw rows, scripts/r1_t188_state3_arbiter.py RC=0
      re-run); flip comparator atti0=631 > Orfa ACCEPT_ALLIANCE 570 = the t180
      static law (0x4562f/0x45641) corroborated end-to-end; identity
      2=WAR(t85b)/1=PEACE(t187)/3=ALLIANCE(this); docs/re/diplomacy.md §13+§16;
      rewrite unchanged diplomacy.cpp:227/:244; engine-build residual ->
      docs/PLAN.md A7"
    - "OQ-022 music span-vs-check contradiction CLOSED 2026-10-07 t8 — player
      FUN_00059c70's 0x1d4d0 span check never sees theme00 (guard @0x59984
      precedes the checked call; DS:0xa200c all-zeros 10/10 saves,
      DAT_00010ba0==0); engine INACTIVE in captured states, audio.md §3.4,
      no rewrite dependency; menu-music server explicitly unmapped (non-claim
      banked)"
    - "OQ-024 planet GOVERNOR assignment law CLOSED t45 — @0x38df0 branch of
      FUN_00038ba4 pinned verbatim (item 33 -> PROS+=IND>>2, item 34 ->
      RES+=IND>>2); [0x743b9]>>0x18 == item-table UPOP(35), 32/32 saves;
      writer census r1_0x54_writer_sweep.py, activator @0x38b26 sole trigger,
      0/2810 corpus records hold 33/34/35; rewrite PlanetState::governor +
      storedProsFor/storedResFor (campaign.cpp/.h), pin
      campaign_governor_law_t45"
    - "OQ-007 text encodings CP437"
    - "OQ-008 loader model usable for control flow (imagebase 0)"
    - "OQ-009 AI data side (21 raceNN.dip parameter sets)"
    - "OQ-011 POINTER LAW: runtime_u32 = P0 + payload_file_offset(target); P0 = B - H per-run; guest linear == physical; obj0 code [0x14bb0,0x82bb0)@0x1d4000, obj1 data [0x82bb0,0x8cc83)@0x242000 (battery scripts/r1_pointer_law.py 12/12 slots, gate 3q)"
    - "OQ-017 vendor .fnt codec + wired into UI"
    - "OQ-013 RESTREE LIVE TABLE LAW: in play = 66 main rows only (loader
      FUN_00046870 row loop bounded by count line 66; variants 0/40 in 27 slots
      x 13 captures); record = stride 75 (count u16@+0, name 60B@+2 ^->space,
      runtime cost u16@+62, prereq bytes@+64 (0FF term, <=5), child slots@+69..72
      (second pass, 66/66 exact), field0 u8@+76); MEASURED COST LAW runtime =
      file_cost x (2row-20) for row>10 clamp 65000 (instructions 0x4691d..0x46a15,
      reproduced 66/66; row65 300->33000); resume.gam block byte-identical to
      fresh RAM (static data); rewrite upgraded (Tech::runtimeCost,
      includeVariants default false) + 2 pinned tests; docs/re/research.md 6"
    - "OQ-014 PLANITEM LAWS: loader FUN_00037fc0 + checker FUN_0003830c +
      init FUN_00037d80 (restored image; strings verified payload
      0x8488d..0x848d6); record stride 0x28 IND@0 RES@+1 PROS@+2 MPOP@+3
      UPOP@+4 REQUIRES@+5 FLAGS u16@+6 COST u16@+8 name30@+10, 39/39
      byte-exact vs file (2 captures, table phys 0x2b5f50). REQUIRES law:
      avail iff req==0xFF || (req<66 && owned) -> 254 DEAD (rewrite
      requiresAvailable, gatedBy deleted). Count triple: 22=SURFACE
      (RAM 0x73e3c==22 4/4) XOR placement law idx<=30 specials-exempt;
      9=ORBITAL rows 22..30. Grid C row sums = size-class surface cells
      {7,11,23,45,73}: live +0x18 2650/2650 x 17 captures, cap==cells+10
      zero violations. MPOP=upkeep-demolition, UPOP=start-gate. FLAG bits
      consumer-mapped (bit4 set by no shipped row, bit7 no consumer); RAM
      census == file 39/39. Spec docs/re/economy.md §4; 3 pin tests (89
      tests 0 fail); gate green incl seed-2024 Control t145. Per-cell
      terrain/nuke laws documented, rewrite wiring PARKED (no cell model)"
    - "OQ-004 TABLE LOADING + .COB GRAMMAR: pool-relative immediate law (imm =
      str_off-0x82BB0 -> relocated P0+str_off; 337 RAM-verified sites; census
      docs/re/datafiles.md — every pool name has a referrer, refuting 06r .shp
      false-zero); ascend02 .bin/.tsv opened via RAM name table @0x250c1c
      (3/3 captures) from .cob TOC, zero exe literals; .cob = u32 N + N x 50B
      names + N x u32 blob offsets, ascend00 54/54 md5 round-trip; gate
      scripts/cob_probe.py (3i2); NO rewrite delta — rewrite reads the
      extracted dir directly, nothing TOC-side to upgrade (datafiles.md S5)"
    - "OQ-018 soundfx.txt header pairs, VOC u16@25, theme selection mapping
      — CLOSED 2026-10-07 (STATE index was stale, moved 2026-10-08 t28):
      header pairs = voices/size-band law (voiceBand() +
      test_audio_voice_band_law_oq018, 327/328 spans == disk sizes); VOC
      field map 15/15 (u16@25==0x0911 constant, audio.md §2.1, voc.cpp
      pins); race->theme map REFUTED (DAT_00010ba0 single writer 0x21309)"
    - "OQ-010 combat application law CLOSED t89 (static law S2d..S2h
      instruction-verified t85g..t88a + rewrite UPGRADE S2j): firing order =
      stored gizmo-slot order every cat-0 engages (0x4a5c1); damage =
      design[+0x52] guns / [+0x4a] specials, NO hit roll (measured-negative);
      two-layer clamped absorb shield-then-hull + death 0x49d2c; commit law
      mode==1 only 0x25560/0x25570. Code sites: rewrite/src/game/
      campaign.cpp attackScore (volley = SUM researched cat-0 Levels,
      replaces MAX), defenseScore (hull layer only), combatPhase (noise draws
      REMOVED per cited determinism; capture iff volley - MIN(volley,
      shieldChargesFor) > hull), shieldChargesFor/setAllTechs + campaign.h
      absorbSplit; pin TEST(campaign_combat_law_oq010) (file sums 49/16,
      volley delta 49 full-vs-none tech, split edges, determinism). 109 tests
      0 failed; timelines regenerated: 2024 Control t777 / 42 Extinct t581 /
      13 Extinct t503 / 1 Control t842 / 2 Control t677, all FINITE <1200;
      PLAYTHROUGH.md regenerated. AGGREGATE model caveats S2i (no per-ship
      slots/same-system/range gates; per-ship = OQ-019)"
    - "OQ-006 headerless sample rate CLOSED 2026-10-07: DEVICE rate = 22050
      MEASURED — open chain PUSH 0x5622 @0x4f690/@0x4f90b -> CALL 0x68816 ->
      unique edge 0x68882 -> rate setter 0x6e000 stores [obj+0x3c]; constructor
      default 11025 @0x6df3e always overwritten; audio.md 3.1; pin
      audio_open_rate_measured_oq006 (channels: no vendor field, mono by
      convention)"
    - "OQ-012 mapgen CLOSED t78: (a) size options measured 2026-10-12 (density
      cycle 50/75/100/15/25, wraps; rewrite --stars knob), (b) closed 06o (pps
      U{1..5}), (c) closed 06p/06q (shell position law; rewrite upgraded +
      tested), (d) closed 06k (sphere extent, refined by (c))"
    - "OQ-015 DA_ template selection order + full %token table CLOSED
      2026-10-08 (t12-t14): chooser FUN_00044a44 return == ACTIONS pool idx;
      DIPVALUES field map via FUN_00044290; trade gates/cadence rekeyed into
      OQ-023 as BUILD work (law in hand, engine unwired); %token census 22/22
      files == {%m,%y,%s,%t}; pins dip_action_chooser_law_oq015_t12 +
      dip_strict_threshold_oq015_t13 + dip_trade_predicate_bytes_oq015_t14"
    - "OQ-020 ability charge days CLOSED t100: cadence word
      WORD[0x6780+2*ability] (live 60.sav == FILE 0x89330, zero writers;
      5:60 6:100 7:62 8:77 9:90 10:150 11:70 12:63 13:66 14:72 16:92 17:100
      19:89 20:68, zeros == passive set) wired as kCad[21] in species.cpp
      abilityChargeTurns + abilityPhase COUNT-UP law; pins + verify tool
      r1_t100_cad_verify.py both legs"
    - "OQ-025 mapgen non-default-density POSITION law CLOSED t79: shell radii
      fixed at every size, populations = halving law (T//2+1 then halve);
      reproduces the T=50 battery table exactly; rewrite shellRadiiFor()
      replaces the wrong i%50 wrap; ladder test extended"
    - "OQ-003 .gam packed-entropy residue CLOSED t181 by MEASURED DISCLAIM
      (the row's own decision option): three-class diff
      scripts/r1_t181_banddiff.py at located RAM addresses — band boot-vs-
      played 432/2048 (21.1%) vs header/S-table/pool/block11200 87-100%;
      baseline member 0x2e7a0e = 0/16 nonzero; not compressed (0/2316 blocks
      >=6.8 b/B); game runs without it x3 (golden resume.gam band span 133
      nonzero bytes boots; RESUME-014 EOF 0x12753). Writer-side copied
      session memory, not a format field set; scratch identity stays
      UNNAMED non-claim. docs/re/savegame.md §t181; rewrite unchanged
      (fresh-start-only)"
    - "OQ-005 .shp pixel codec CLOSED 2026-11-09 t367 (D1 USER RULING, the
      row's own named closer; docs/DECISIONS.md USER block 2026-11-09 12:45
      verbatim: mouse k5/k6/k7 keep, batch-41 accepted, A6-A8 keep, no B-row
      misID). t367 code+pin: corner-anchor gate fallback in
      rewrite/src/formats/shp.cpp decode() decodes k5/k6/k7 at signed-bbox
      78x47 (planes byte-identical md5 b2d049bbf5b5..., census 543287,
      TEST shp_corner_anchor_fallback_t367 admits EXACTLY these 3 corpus-
      wide; cos_star/1starmap/sg50expl stay vendor-gate-rejected); Python
      validator unchanged by design (two-consumer law); docs/re/shp.md S28."
  open:
    - "OQ-016 campaign per-turn constants — scope NARROWED t29: income,
      growth, cadence, build order, AI SELECTOR LAW (S9) and POP-CAP SEED LAW
      (S10) closed (income-law.md S6..S10). STILL OPEN: per-cell
      terrain/nuke wiring, home-placement verification, +2 residual minutiae
      (0.4% samples). (scenario-template preset source CLOSED t294 — file
      table planitem.txt, income-law t294 block) (t326 preflight census
      2026-11-07: known-tech mask field LOCATED ds:0x7478e+0x4b*i; Phase
      Bomb tech ALREADY owned by races 0+2; launch-msg post hunt narrowed to
      the fn(0x17c54)/fn(0x16147) walk — income-law.md S-T326.)"
    - "OQ-019 ship design model (hull+gizmo inventory, cost hack, Orbital
      Docks); per-ship combat application = OQ-010 aggregate caveats S2i"

## WHAT IS IN HAND (tools + laws — start here, not from scratch)
Full pre-slim text + all measurement provenance: archive copy above + docs/re/.
- DEBUGGER LIVE: master-built dosbox-x with C_DEBUG+C_HEAVY_DEBUG (BPLM/BPPM/
  RUNWATCH/mcp_server verified in binary; source work/r1/dbx-build/dosbox-x-master,
  autotools env work/r1/localprefix/autotools.env.sh). Operating rules + build
  recipe: docs/re/dosbox-debugger.md. It CLOSED OQ-021 (t290/t292). NEVER
  replaces /usr/bin/dosbox-x; scratch sessions only.
- POINTER LAW (OQ-011 CLOSED): runtime_u32 = P0 + payload_file_offset; P0 = B - H;
  guest linear == physical. Save-ZIP member index for Ghidra address X of
  runtime data = B + 0x82BB0 + X; member byte -> physical = member - 0x88.
  H=136 for dfsg 2025.02.01 (re-derive per build). OFF-BY-H DISCIPLINE (t286b):
  anything found BY A MEMBER SCAN is a member index — convert before BPLM or any
  linear consumer. B via scripts/r1_sav_scan.py, NEVER hard-coded. POINTER-VALUE
  LAW (t298, ships.md S26 c.1, BINDING): u32 values STORED in RAM are guest-
  PHYSICAL — read the target at member index value+0x88; scan patterns must be
  (member-0x88), never the member value (t297-B false zero-refuted by this).
- V LAW (OQ-021 CLOSED): V = DAT_000482fb controlled-systems count, producer
  FUN_00024274 replayable via scripts/r284_vreplay.py [dir...]; victory
  comparator V >= floor(2T/3)+1 (FUN_00024a34; docs/re/score.md S18-S20).
- CAPTURE: scripts/r1_savestate.sh + r1_deepcapture.sh + r1_playcap_vnc.sh
  (production session, TL default 172800) + r1_playcap_watch.py (ring writer) +
  r1_game_health.py (self-heal) + r1_t261_drive.py (drive class, t289/t285 laws
  implemented) + r287_title_nav/r287_vncinput (title recovery) + r290_poke_session.py
  (debugger poke skeleton) + r1_wp_session.py (watchpoint sessions).
- TURN COUNTER u16 guest-phys 0x254e10; day == turn (t249b). STAR TABLE stride 96
  name-anchored (battery r1_star_table.py, gate 3s); planet records NAME+0x33 ==
  owner race, star+0x14&0x7f == OR(1<<owner) (t248), star+0x5a = colonized count;
  PLANETALLOC header = screen-open snapshot u16[list+0x8c7] (t249) — ring
  planets_mine counts STARS, header counts PLANETS (t247 law: 102 = 100 sole + 2
  co-owned). Full tables: docs/re/r1-savestate.md + docs/re/selfplay.md.
- RESTORED IMAGE for Ghidra: work/ascend_restored.bin (r1_restore_sites.py);
  ghp5 1,144 functions (work/functions_full.tsv); module attribution
  scripts/attribution_scan.py + gate 3r. Static trust boundary: rel32 edges +
  rewritten-site immediates ONLY; t212/t213 verdict: offline static EXHAUSTED.
- Gate: bash scripts/gate.sh is the single verification command (~2-3 min); R1
  attempts are NEVER gate stages. Ledger: python3 scripts/ledger_audit.py AND
  scripts/ledger_index_check.py must print OK (both in gate 3t).

## NEXT ACTION (exactly one)
NEXT t631-FREEPLANET (USER-REPORTED RULES VIOLATION — HIGHEST PRIORITY; no
capture needed to start): the user got TWO FREE PLANETS in systems adjacent to
his home after completing Advanced Chemistry or Spacetime Surfing. VENDOR LAW
(user, scratchpad/t631-build-notes.txt General-4): a planet changes owner ONLY
by a ship with a colonizer module visiting an empty planet, or an invasion
force overcoming surface defences (Minions: one invasion module suffices
regardless). NO technology completion may confer ownership. ROOT-CAUSE LEAD
(orchestrator grep 2026-12-14): no colonize/grantPlanet/setOwner call site
hangs off researchPhase (campaign.cpp:2560 body has no owner/planet mutator;
campaign.cpp:3008 `owner = i+1` is diplomacyPhase bookkeeping). Suspects: (a)
visibility/explore marking line-of-sight planets owned, (b) home-system
seeding assigning adjacent-system planets an owner when a tech flips a flag,
(c) restree.txt trailing fields misread as grant effects — Advanced Chemistry
is restree.txt row `Advanced^Chemistry 0 100 5 255`; verify what the port does
with field 3+ at completion and find the vendor tech-complete effect law in
the payload disasm (restree consumer) BEFORE changing behaviour. WITNESS:
protected saves ~/ascendancy-saves-protected/ 04.SAV (day 1254) and 02.SAV
(day 1253) contain the post-research ownership state — READ ONLY, never
overwrite (protected-saves law). DONE = research completion never changes
planet ownership + a pin test proves a tech completion leaves unowned planets
unowned.

## QUEUE (flat — one row per task; the row under NEXT ACTION is the assignment)
## Standing rule: user-reported defects outrank offline census work. Superseded
## queue rows are DELETED, never nested below the live one — git history is the
## archive (nesting is what grew STATE.md to 925 KB). Finished-work history:
## docs/LANDED-ARCHIVE.md — grep it there, not in STATE.md.
(BLOCKED-ON-USER, do not spend an iteration on it) the ruling page at
    http://192.168.8.11:8613/ (tRIGASK 2026-12-13): D40 save writer
    accept-refusal vs commission; D39 growth cadence KEEP/SOFTEN; D3 loop
    lifetime; OQ-019/OQ-016 disposition; Playtest-8. Answers arrive as USER:
    blocks in docs/DECISIONS.md — process them the iteration they land.
(BLOCKED-ON-USER, do not spend an iteration on it) design persistence: the
    rest of tSHIPYARD-5 needs the D40 writer ruling above.
(BLOCKED-ON-CAPTURE, do not spend an iteration on save scans) BG2-B/C
    residues (named seams on the nebula ring, no user report). tSYSVIEWBANK-1
    2026-12-11 CLOSED THE SAVE-SCAN ROUTE FOR GOOD (docs/re/
    _wip_tSYSVIEWBANK1.md F9, docs/REFUTED-ROUTES.md 2026-12-11): the projected
    kind-4 item array is resident in ZERO of the 786 readable save blobs over
    403 dirs — no save bank can yield the per-capture camera yaw (BG2-B), and
    the kind-4 draw gate is 0xffffffff in 786/786 saves so OFF has never been
    witnessed (BG2-C, needs a live capture with the option toggled). BG2-A and
    its seed-source residue are CLOSED (tNEBRNG-1/tNEBRNG-2, LANDED 2026-12-11
    — the seed is cosmos.txt's SEED field with a clock fallback, not saved).
(BLOCKED-ON-CAPTURE, do not spend an iteration on save scans) PER-PLANET
    FIELD-POSITION LAW (D44 named seam): the orbit pair orbits the galactic
    origin (r1-savestate law), the system-view planet placement is unresolved
    (orbit-pair hypothesis REFUTED, _wip_tSYS2SUN probe6). Same blocker: the
    projected item state is in no save, so this needs a LIVE capture of the

(t631 batch — user playtest notes 2026-12-13, scratchpad/
    t631-build-notes.txt + 3 comparison screenshots; screenshots copied to
    work/r1/evidence/. USER-REPORTED DEFECTS OUTRANK everything below them.
    Every row: derive the fix from RE (windows.txt/help.txt/shape records/
    payload disasm), not approximation — popup-law standing order.)
(t631-POPUPFRAME) MISSING WINDOW FRAMES on popups: special-ability dialog,
    event popups, and the orbital project-selection popup all draw frameless
    in the rewrite; the original draws the cyan beveled panel frame. Vendor
    records exist: work/r1/game/windows.txt per-window SHAPEFRAME field (e.g.
    PLBUILD at windows.txt:1604 SHAPEFRAME -1 — its frame comes from the
    PARENT chain; find which frame id the popups actually paint). Witness:
    t631-ship-project-selection-rewrite-vs-original.png (original left has
    full cyan frame incl. scroll-arrow boxes; rewrite right has none).
(t631-POPUPART) PROJECT-COMPLETION POPUP CONTENT: rewrite shows text-only on
    starfield; original shows (a) system art strip at top, (b) PLANET sprite
    left, (c) the completed PROJECT's structure art right, (d) the line
    "[planet] has [n] free population for additional projects." — vendor
    string exists: work/r1/game/help.txt:2557 and :2858/:2879
    `@@%s has %d free population for additional projects.` Witness:
    t631-project-completion-popup-rewrite-vs-original.png (right side =
    rewrite, text-only, wrong background).
(t631-POPUPTEXT) EVENT POPUP SPEAKER NAME: research event says "player
    Science Report: ..." — the vendor template's first %s is the SPECIES name:
    work/r1/game/help.txt:2517 `%s Science Report: Our researchers have
    discovered %s.` Substitute the player's species name (race name from the
    species/save), not the literal "player".
(t631-POPUPQUEUE) EVENT POPUP SEQUENCING: when several events land the same
    day, show ONE popup; the NEXT popup must not appear until the player has
    RETURNED TO THE GALAXY SCREEN. Specifically: planet-project popup ->
    clicking "Go to Planet" goes to the planet and the research popup waits
    until the player exits the planet screen. Current rewrite shows the
    research popup ON TOP of the planet screen. Note: the 2026-11 continuous-
    advance halt-on-event law already defers between turns; this is deferral
    WITHIN one turn's event queue vs. screen navigation.
(t631-ABILCHARGE) ABILITY DIALOG WHILE CHARGING shows only OK. USER LAW
    (t631 notes General-3, second report + prior screenshot
    chamachies-special-ability-charging.png): while charging, NO "Use
    Ability" bar — one centered OK only; the Use->OK progression is correct
    when CHARGED. This CORRECTS LANDED tABIL-USE-2's conclusion (opening
    while charging shows BOTH bars, collapse only on press): the disasm
    showed the open path 0x37b14 never probes readiness, so the collapse
    decision must live in the CALLER that opens ABILITYWIN or in the paint
    path — find it (handler 0x37b6c, readiness probe 0x37bab, not-ready leg
    0x37bc5 hides child[0] via WM 0x56ca4 mode 2 and strcpy's static id 0x1e
    "OK" into child[1]+0x20 per _wip_tABILUSE2.md W1..W6). A user-reported
    visible defect outranks the offline inference: make OPEN-WHILE-CHARGING
    show the collapsed OK state; keep Use Ability + Cancel when ready.
(t631-ADVSPD) CONTINUOUS ADVANCE too slow (notes General-5). Tune the
    turn-advance cadence toward the original's pace; witness = side-by-side
    original capture or user ruling on the ruling page if RE can't pin the
    tick rate.
(t631-RSHOVER) RESEARCH SCREEN HOVER PREVIEW: hovering a tech circle shows
    that tech's info in the right-hand pane WITHOUT selecting it (notes
    Research-1). Momentary; selection unchanged. Derive hover behaviour from
    the research-window handler disasm if available; else implement per user
    law and pin with a test.
(t631-RSART) RESEARCH RIGHT-PANE ART MISSING: technology art and the art of
    newly-unlocked project items must show in the tech info pane (notes
    Research-2). Art sources: tech/shape records in the extracted data (see
    tROSTERREADOUT/tSYS2SHIPART shape-file plumbing already in the port).
(t631-RSSCROLL) RESEARCH LIST SCROLL too slow (notes Research-3). Match
    vendor scroll rate if RE-pinnable; else user-ruling candidate.
(t631-PRODBOXPOPUP) PLANET production-box popup: (a) MISSING OK BUTTON, (b)
    clicking the empty area closes the popup but SELECTS THROUGH to the planet
    screen underneath (input must be captured by the modal popup, not
    forwarded), (c) popup must be SCREEN-CENTERED — current rewrite anchors it
    to the clicked production box (notes Planet-1). Vendor popup record:
    windows.txt PLPOP region (HELPINDEX plpop at windows.txt:1602) — read its
    rect; centering law from the record, not guesswork.
(t631-GHOSTOUTLINE) GREYED STRUCTURE OUTLINE missing for queued projects on
    the planet grid (notes Planet-2; user suspects the cancel-project path
    leaves no ghost or drops it). Reproduce: queue a project, check ghost;
    cancel, re-queue, check ghost.
(t631-RUINART) XENO-ARCHAEOLOGICAL RUINS draw NO structure art on the planet
    (notes Planet-3). Find the ruins item's shape/frame record and draw it.
(t631-SHIPLISTALIGN) ORBITAL BUILD-LIST SHIP ROW MISALIGNED: in the original
    the Ship row's art sits at the row's left with the label right of the art,
    same as every other row; the rewrite centers the art and floats the label
    mid-row (witness t631-ship-project-selection-rewrite-vs-original.png:
    original left Ship row art x~same column as Shipyard art; rewrite right
    art indented ~2x, label detached). Align to the row's art column law
    already used by Shipyard/Orbital Docks/Orbital Cloaker rows.
(t631-SHIPINPROG) SHIP-IN-PROGRESS ON THE GRID (notes Planet-5, three bugs):
    (a) wrong art — apparently ALWAYS the enormous hull; must be the designed
    ship's ACTUAL hull class (suspect a hardcoded hull class in the in-
    progress draw path; find it — the fleet list already draws per-class hulls
    per tFLEETROW law); (b) drawn in the WRONG LOCATION on the planet screen;
    (c) the ship project in progress CANNOT BE CANCELLED — vendor allows
    cancelling (user law); find the cancel affordance (right-click/OK-menu) in
    the planet window handler and wire it.
(t631-SYSARTFLICKER) SYSTEM VIEW planet art intermittently stops drawing
    (notes System-1: present at game start, vanished mid-game, returned
    later). Smells like a state-dependent draw gate (visibility? zoom?
    selected-system flag?). Bisect the system-view planet draw gate against
    game state; add a pin that art draws in every state combination reachable
    in a fresh game.
(t631-SYSZOOM) SYSTEM VIEW camera law (notes System-2): the GRID rotates with
    the system; zoom-in focal point = THE SUN at max zoom (currently wrong
    focal point); max zoom-out limited to just larger than all objects in the
    system (currently unbounded). Derive from tSYS2FOCAL* landed work +
    vendor zoom handler if disasm available.
(t631-PLANETCOUNT) SYSTEMS ALL HAVE ONE PLANET (notes System-3): the original
    has 1-5 planets per system. Seed law lead: cosmos.txt header `STARS 50
    RACES 5 SEED -1` + row `18 4 5 8 9` (values per race? per region?) —
    RE the vendor star/planet seeding from the cosmos consumer in the payload
    before changing mapgen. Pin: generated systems span 1..5 planets with a
    deterministic seed law.
(t631-SHIPBUILD2) SHIPBUILDER SCREEN "still just mostly wrong" (notes
    Shipbuilder-1 + t631-shipbuilder-screen-rewrite-vs-original.png). Known
    deltas from the comparison: hull-grid cell rendering (original draws the
    hull silhouette as a connected shape with beveled cells; rewrite draws
    flat dark tiles), left/right rail button styling, the stat bars
    (original: yellow/green bars top-right with tick segments), name field
    framing, and the bottom button row (original: LOAD SCHEME / SAVE SCHEME /
    BUILD DISH / CLEAR GRID / DONE with icon+label frames). Break into RE
    subtasks from SHIPYARD/ship-designer window records in windows.txt before
    painting. Largest row in this batch — likely splits.
(tGATEOWNER) (was NEXT 2026-12-14; DEFERRED behind the t631 user batch, not
    superseded) RE-DERIVE THE OWNER OF THE FLEETWND GATE BYTE 0x600058:
    tFIXUPAUDIT proved the t315 gate-chain derivation broken (FLEETWND rec+0xab
    = registry slot 96 STATSHIPLST, not a FLEETWND instance) while the gate
    byte reads 0 in 120/120 saves under BOTH addressings. Full prior text:
    `git show HEAD~1:docs/STATE.md` NEXT block of 2026-12-14 (fn 0x51cc4
    0x1c01 path, fn 0x32fa4 [win+0xc7+idx*8], gate read 0x52059 rec[+0x58],
    re-census at member = guest + 0x88, use scripts/tFIXUPAUDIT_registry.py
    addressing; r316_registry_dump/probe and r339_rec_census DEPRECATED).

CLOSED — DO NOT RE-RUN (flat index; detail lives in the named docs/re file
and the ledger row, git history holds the old prose): tEVENTBTN
(_wip_tEVENTBTN.md), tABILS1 (_wip_tABILS1.md), tSYS2LANES-10
(_wip_tSYS2LANES10.md), tSYS2LANES-9 (_wip_tSYS2LANES9.md), tSYS2LANES-8
(_wip_tSYS2LANES8.md), tSHIPYARD-4c (_wip_tSHIPYARD4c.md), tORBIT-CELL-C
(_wip_tORBITCELLC.md), tORBIT-CELL-B / tORBIT-CELL (_wip_tORBITCELL.md),
tNEBRNG-2 / tNEBRNG-1 (_wip_tNEBRNG2.md / _wip_tNEBRNG1.md), tSYS2FOCAL-1..5
(_wip_tSYS2FOCAL*.md), tSYSVIEWBANK-1 (_wip_tSYSVIEWBANK1.md), tSYS2LANES-11
(_wip_tSYS2LANES11.md), tSYS2-SHIPART (_wip_tSYS2SHIPART.md), tFLEETROW-1
(_wip_tFLEETROW1.md), tFLEETROW-2-CLIP / tFLEETROW-2-WITNESS / tFLEETROW-2-ROW2
(_wip_tFLEETROW2.md F1-F11), tROSTERREADOUT (_wip_tROSTERREADOUT.md), plus
every older task in docs/LANDED-ARCHIVE.md.


# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

LANDED tFIXUPAUDIT 2026-12-13 (THE SAVE-MAP ADDRESSING AUDIT: TWO BINDING
"SAVES ARE BLIND" NEGATIVES WERE ADDRESSING ARTIFACTS AND ARE REVOKED; THE
WINDOW REGISTRY IS PERSISTED AND READABLE, SLOT 95 = FLEETWND, 789/789 SAVES).
ASSIGNMENT was the STATE row "apply the tSTYLEBLOCK fixup law to every prior
'reads zero in every banked save' claim". RESULT (docs/re/_wip_tFIXUPAUDIT.md
F0-F6, binding amendments REFUTED-ROUTES R-tFIXUPAUDIT, law banked docs/re/
r1-savestate.md S-SAVEMAP):
F0 CALIBRATION (scripts/tFIXUPAUDIT_calib.py, positive controls turn=1086/
race=4/stars=50 on save-bank-20261213 41+58, unanimous 6/6 base vote):
member(static obj1 X) = B+0x82bb0+X; member(pointer read FROM memory) =
value+0x88; a .sav is a ZIP — zipfile.read("Memory") always (raw open() sees
compressed noise). Naive B+X reads garbage; (B-136)+0x82bb0+X reads a
PLAUSIBLE ZERO — the dangerous failure mode.
F3 REFUTED (was: REFUTED-ROUTES t316 clause 1, "the window registry CANNOT be
witnessed from a save; rebuilt in-session"): at the correct base
B+0x82bb0+0x7a35c the registry holds count=124, 123 NAMED entries in 789/789
saves (full roster banked F3: INTRO..EVENTBUTTON0, slot 0 empty), slot 95 =
FLEETWND and 96 = STATSHIPLST 789/789 (independent corroboration of the slot-
id law), mode4226 in {0x12,0x10012,0x110012,0x100012} — fn 0x56ca4's bail
test (>>16 < 0) NEVER fires. Count field is a WORD (0x56d3b cmp si,WORD PTR
[edi+0x3000]; inc/dec WORD siblings 0x5716c/0x57523 — t316 S1's u32 reading
was wrong too). The 685/685 zeros came from r316_registry_dump.py reading
B+0x7a35c (DOS low) and r316_registry_probe.py indexing with the guest value
0x2bc35c (0x88 low, zeroed BSS). Both scripts DEPRECATED in place. 97047/97047
entry pointers' magic recs sit at member V+0x88, zero at V — the skew proof.
F4 REFUTED (was: REFUTED-ROUTES t339 clause 3 + ships.md S58(7), "window
records are NOT in the save image AT ALL"): r339_rec_census.py used open() on
the .sav — a ZIP; the Memory member holds 126 magic recs + all family names
in 20/20 of the exact cited saves. Script deprecated; ships.md S58(7) revoked
in place. Window-field save censuses are VIABLE again at member = guest+0x88.
F5 GATE BYTE SURVIVES, CHAIN FLAGGED: guest 0x600058 == 0 datum 0 in 120/120
frozen saves under BOTH spellings (scripts/tFIXUPAUDIT_gate.py), so the t315
negative stands — but FLEETWND rec+0xab = 0xfe7ac0 (398/769) IS registry slot
96's record (STATSHIPLST), not an instance block, so the derivation of
"0x600000 = the gate record" reads the wrong object. NEXT = tGATEOWNER.
F1 CORRECTION TO tSTYLEBLOCK F6 (same 0x88 class): the fixed-up 0x248978 was
read AS a member offset; correct member 0x248a00 reads ZERO — the state-name
pool sits at obj1+~0x68f0. "The readout block IS the name pool" REFUTED;
F7(c) residue re-opens; the shipped readout anchor UNAFFECTED (static draw-
site disasm + pixel witness). F6 verdict table audits ALL 71 zero-claims:
t205/t437/tSYSSCR9i/t402/tPF8/tRES21 STAND (correct base or content-anchored);
tSTYLEBLOCK F6 + t316 + t339 fall. Ledger corrections landed in
OPEN-QUESTIONS (OQ-019 note, tSTYLEBLOCK note), _wip_t316.md S6, ships.md
S58(7), _wip_tSTYLEBLOCK.md F9. No rewrite delta (audit iteration); no OQ row
flips (strict-close: the registry was never the closer, the live witness is).
SESSION NOTE: the live playcap ring kept mutating mid-run (41.sav changed
between probes) — frozen corpora (t299-leg-* + save-banks) are the census
body; /tmp corpus list was work/r1/t299-leg-*/save/*.sav + playcap/save
(789 saves).

LANDED tSTYLEBLOCK 2026-12-13 (THE READOUT'S DRAW POSITION IS STATIC —
THE "NEEDS LIVE RAM" PREMISE WAS AN ADDRESSING BUG; THE FIXUP LAW IS MEASURED
AND THE READOUT NOW DRAWS AT THE VENDOR'S SPOT).
ASSIGNMENT was the STATE row "the design readout's DRAW POSITION (OQ-019
residue): decide statically whether the pixel anchor is derivable from a
file table; the writer chain FUN_00020e28/FUN_00020f74 was the untested
premise". RESULT: the anchor ships. F1 the named writer chain is a BOOT-ONCE
5-name/500-BYTE NAME-LIST LOADER on the static object at 0xa0f8 (sole caller
0x2073f behind the [0xa0f4] guard; 0x20e28 caps at 5 names, 500-byte pool,
[ctx+0x6978] is its FILL COUNTER, not the readout's block). F2 absolute 0x6978
has EXACTLY ONE referrer (0x4eb46) and ZERO writers image-wide (byte-sweep +
capstone sweep, scripts/tSTYLEBLOCK_probe.py). F3 THE FIXUP LAW, MEASURED
(scripts/tSTYLEBLOCK_fixup.py, saves 41/55/60, B=0x1bf4d8 unanimous 6/6):
the runtime immediate at 0x4eb46 is 0x248978 = P0+0x82bb0+0x6978; 8 more sites
in the same repaint carry the same +0x242000 obj1-base rewrite, and a code ref
0x620b6 carries +0x1d4000 — OQ-011's law for CODE-SIDE immediates. Guest-
linear 0x6978 = DOS low memory: every older "all-zero in every save" that read
a raw immediate as a guest address measured NOTHING (R-tSTYLEBLOCK banked;
NEXT row audits the corpus of such claims). F4 the fixed-up target holds the
orbiter STATE-NAME strings (InVoid/InShipyard/InShipdock/InOrbit/InSystem/
InStarLane/BOGUS), not a style template; the 50-byte copy feeds the 0x76c79
sprintf chain only. F5 THE ANCHOR IS LITERAL: draw struct 0x4eb0c..0x4eb1c =
box {7,7,0x130,0x66} (black-filled by 0x5e940), draw 0x4ec51..0x4ec7f via
0x2fb38 flags-2 CENTRE (tPOPUPLAYOUT law), ink 0x13+4*T18[race] (race-0 census
-> pal 0x13), big face. PIXEL WITNESS design2_defenses_game.png
(scripts/tSTYLEBLOCK_witness.py): ink x 85..226 CENTRE 155.5 == 7+297/2
EXACTLY, rows 10..20 h=11 = bigfont, ink (0,170,82) == pal 0x13 scaled.
PORT: ui.cpp readout draw dp.x+8/dp.y+6 small-white -> 7+(297-w)/2, y=10, big
face, pal-0x13 green; pin test_readoutanchor_tstyleblock (mutation reverting
the draw CAUGHT 2 CHECKs); suite 930/0; CHANGELOG line added. RESIDUES
(row STAYS OPEN): the +-1 px centre rounding at 0x2fd01 (single witness,
85 vs 84.5), the stat-row LABEL origin [ebp+0xe] (caller local, sole ref
0x4ed24 — bars stay pinned screen-absolute tSHIPYARD-6b), slot stride bytes
1..6, designSlots serialisation, rec0 empty-cell header, campaign writer.
docs/re/_wip_tSTYLEBLOCK.md F1-F9; OQ-019 note appended.

LANDED tROSTERREADOUT 2026-12-13 (THE DESIGN READOUT NOW NAMES YOUR RACE —
arg1 OF THE `%s "%s"%s` READOUT IS CLOSED AT MEASUREMENT AND SHIPPED).
ASSIGNMENT was the queue row "ship the readout race-name PREFIX". The prefix
shipped WHOLE with the suffix (the queue row's "arg3 fragments stay
unresolved" premise was STALE — tSHIPYARD-6 closed arg3 already). MEASURED
(scripts/tROSTERREADOUT_names.py, RC=0, 81 distinct (race byte, index row,
name table) combos over the banked save corpus): DAT 0x74590 slots 0..20 are
BYTE-CONSTANT across every combo AND equal static.txt's race block (lines
302-323, pool 101..121, Minions..Nimbuloids) — so the readout's table is the
21-race SPECNUM table, not a per-scenario permutation. The combo tSHIPYARD-6
F5 filed "out-of-table at index 20" is Nimbuloids, the 21st race (race20.dip;
readable verbatim at 0x74590+20*20 in bank-t273-tutorial645/save/41.sav) —
79/79 becomes 81/81, ZERO player-slot failures. The index law re-verified
instruction-exact (0x4ebf7..0x4ec1f): byte[0x12e16+0x1ee*r+1] is the dip row's
SPECNUM (writer 0x3e6bc, income-law S-TSYSSCR20/21), which the port already
models as speciesRoster()[0] — the "Campaign carries no species roster"
blocker was STALE (accessor exists since tSYSSCR-21). PORT: campaign.h
kRaceNames[21] (measured table; NOT the raceNN.dip header spellings —
"SNOVEMDOMAS" vs measured "Snovemdomas"); shipdesign.h designReadout(race,
name, days) = the pool-0x281e format verbatim (format push 0x4ec25 re-read
this iteration); ui.cpp paint site feeds kRaceNames[speciesRoster()[0]].
PINS test_readoutrace_trosterreadout x3 (mutations: quote-stripped format
CAUGHT 5, hardcoded kRaceNames[0] CAUGHT 2); designdays_wired pin re-aimed at
designReadout( (suffix call moved inside). Suite 929/0, gate green. Ledger:
OQ-019's "arg1 race-name roster" residue CLOSED AT MEASUREMENT (row stays
open on draw position/D41, slot stride 1..6, designSlots serialisation, rec0
header, campaign writer). CHANGELOG line added. NEW LEAVE-FOR-NEXT (fed the
NEXT row): Ghidra xrefs to DAT 0x6978 (the readout's style-template source,
"needs live RAM" per tSHIPYARD-6 F6b) are EXACTLY 6 — five of them are DATA
refs inside FUN_00020e28 (0x20ec1..0x20f59), a capped-at-500 registration
routine with ctx-relative offsets (sole caller FUN_00020f74). The static
writer was never examined; "all-zero in saves" does not refute it.

LANDED tPUSH7 2026-12-13 (DONE BY THE ORCHESTRATOR, NOT A LOOP ITERATION: the
token that expired after tPUSH5 was refreshed by the user and the push was
executed by hand under the tPUSH6 handoff procedure). PUBLIC main
84af3ef -> 16f5fda, 89 commits, 34 touching rewrite/src. VERIFIED per the push
procedure: export built by scripts/publish_public.sh from a fresh clone;
merge-base --is-ancestor 84af3ef HEAD true IN THE EXPORT (fast-forward, no
history rewrite of published commits); zero vendor paths in git ls-files (no
game/, extracted/, work/, scratchpad/, docs/assets/, archive/user-saves/, no
ascend_restored.bin / functions_full.tsv, no save files); author identity
uniform Weyland Smith <weylandsmith@users.noreply.github.com>; FRESH CLONE of
the pushed tip builds rc=0 and its data-less suite is 926 tests / 471 skipped /
0 failed. Lease read LIVE via ls-remote and passed as
--force-with-lease=refs/heads/main:<live-sha>. askpass helper answered the
Username prompt with the USERNAME and only the Password prompt with the token
(the tPUSH6 P4b pitfall), then was deleted. 12 -Wmaybe-uninitialized warnings
appear in a -DCMAKE_BUILD_TYPE=Release build of test_hoverselect_tpf10.cpp and
are absent at the default build type: pre-existing, not introduced by the
export. CHANGELOG.md shipped current through 2026-12-13. NOTE: commits after
this block (incl. tROSTERREADOUT) are again unpushed; next push is a
fast-forward of 16f5fda.

LANDED tFLEETROW-BITE 2026-12-13 (THE VENDOR'S PER-ROW FLEET CLIP BAND IS
CLOSED BY CODE READING — THE LAST RIG-ONLY WITNESS IS NO LONGER OWED).
ASSIGNMENT was to capture the vendor fleet-row y-clip BITE (species 3/9/16/18/
20 art in vendor row >= 1) on a scratch rig session. PREMISE DEFECT FOUND
BEFORE SPENDING THE RUN (docs/re/_wip_tFLEETROW2.md F12): the named driver
scripts/tFLEETROW2_fleet_witness.py drives THE PORT (rewrite/build/
ascendancy --ui --species N), not dosbox-x — running it as species 3 would
re-measure the port's row-1 clip (already measured F10), never the vendor's.
ROUTE CHANGE: GOAL.txt accepts a cited Ghidra address as closure evidence, so
the vendor's per-row clip ARITHMETIC was read from the code that writes it.
MEASURED (ascend_restored.bin, Ghidra; FUN_00050d10 + FUN_00032a00 created
this session): the fleet widget writes its OWN row pitch 106 at widget+0x8c9
(0x51d72 mov word [widget+0x8c9],0x6a) and registers the t434b-live-witnessed
row-art blit 0x50d10 as its row callback (0x51d86 -> FUN_00033458, sole writer
of slot +0x8fa); the generic list row-loop FUN_00032a00 builds the blit clip
rect ON THE STACK per row (0x32a1b pixptr=[w+4], 0x32a0b x0=[w+8]+1=8,
0x32a13 y0=[w+0xc]+1=47, 0x32a21 x1=[w+0x10]-1=603), clamps y1 to
widget bottom-1 (0x32a6e), passes it via EAX=ESP at 0x32a9a/CALL [ESI+0x8fa]
0x32a9c, and AFTER each row advances y0 = y1+1 (0x32aa2) i.e. y0 += pitch.
THE BANKED t434b LIVE DUMP MEM_ARTSSHIPS#1_002E8974.BIN [0x28a4f8,8,47,603,
152,625] IS ROW 0 OF EXACTLY THIS STACK FRAME (0x2e8974-base 0x1bf4d8 =
0x12949c > payload size — never file-backed; that is why F1 read it as a
constant). LAW (vendor, cited): row i art clip = x [8,603] y [47+106i,
min(152+106i, widgetBottom-1)] INCLUSIVE; the band top DOES cut art on rows
>= 1, so the assignment's falsifier ("vendor row-1 top lands at the art top")
resolves the OTHER WAY: the port's fleetRowArtClip (fleetlist.h:237) IS the
vendor law — NO PORT CHANGE. Dynamic-pitch escape shut: widget+0x8f6 has one
writer in the payload, a store of ZERO (0x32620); its setter FUN_00033460 has
ZERO call sites — the pitch is always the static word. NAMED NON-DEFECT: the
vendor's last-row bottom clamp never bites in a 4-row page (max y1 470 < 471 =
STATSHIPLST Y1 472-1, windows.txt 1740-1747). LEDGER: the OQ-PLNSCR R1b
residue "vendor y-clip BITE unwitnessed, needs an R1 dosbox capture" is
CLOSED AT MEASUREMENT; the rig capture is DROPPED (a pixel witness would only
re-measure one species' outcome of a law now pinned by cited addresses).
SESSION NOTES: t85g_sitting re-run first (assignment rule) — latest trusted
turn 1086, no new sitting (the live-timeline growth is the production watcher
stream, not a sitting); push token re-checked 401 (D45 stands); the queue's
next task tROSTERREADOUT is the only row needing neither ruling nor capture.
NEXT: tROSTERREADOUT (or the push if the token lives).

LANDED tPUSH6 2026-12-13 (THE PUBLIC PUSH IS STAGED AND GATE-GREEN; THE
GITHUB TOKEN IS DEAD — D45). THE USER ASKED FOR THE PUSH (2026-12-13).
PRE-FLIGHT: gate ALL CHECK PASS at head; with-data suite 926/0; ledger_audit
OK (rows=20 closed=18 open=[OQ-016, OQ-019]); CHANGELOG current through
2026-12-13. SITTING CHECK: live-timeline.jsonl advances continuously from the
tRIGASK W2 watcher (turn 1086 at 10:59) — a live recording stream is NOT a
sitting; assignment stood.
LINEAGE LAW LEARNED (MEASURED, bank _wip_tPUSH6 P1): the working repo has NO
merge-base with public tip 84af3ef (filter-branch rewrote every sha; 84af3ef
survives only as an unfetched-by-ref object) — measure push deltas INSIDE the
export clone, where the filter re-derives 84af3ef byte-identically and
merge-base --is-ancestor says FAST-FORWARD (87 commits ahead at export tip
2fd4392b; rev-list 84af3ef..HEAD in the WORKING repo counts all 1039 and is
MEANINGLESS).
THE DATA-LESS CENSUS EARNED ITS KEEP AGAIN (6th occurrence of the class):
first pass on the fresh export caught SEVEN new tests added since tPUSH5 that
die without extracted/ — 3 SIGABRT via makeCampaignSized
(hullgrid_place_laws/hullgrid_redesign_compacts_tshipyard3,
redesign_renames_the_design_tshipyard5) and 4 fail-not-skip where CHECK(ok)
fires BEFORE the `if (!ok) return` early-out (detailart_tsys2detail2 x2,
lanesprite_tsys2lanes4 x2). Fixed with REQUIRE_DATA() first-statement
(commit d0c256af); census re-run: 0 non-skip non-pass; data-less suite 926
tests / 471 skipped / 0 FAILED exit 0 == with-data total 926. Census NAMES-
FILE PITFALL: grep 'TEST(\s*\K[A-Za-z0-9_]+' over tests/ also matches the
harness '#define TEST(name)' line and the substring filter then matches every
test containing "name" — exclude harness.h.
TWO COMPILE WARNINGS AT HEAD FIXED (commit 8de20606): ui.cpp:5243 compared
count() (int, shp.h:95) against unsigned(laneRec) — the CAST created the
-Wsign-compare; faceX() dead since the tEVENTBTN rewrite — deleted. Export
build now ZERO warnings. CHANGELOG DUTY AUDIT over the whole push range
(33 rewrite/src commits vs changelog word-coverage): only 2c60b690 (hull slot
count inclusive of capacity) and 79fb19ac (planets draw planets.shp sprites)
shipped without a changelog line — backfilled under their commit dates; the
other 3 flagged commits' effects were covered by later entries (verified).
THE BLOCKER (D45): push auth fails — the fine-grained PAT at
~/.config/gh-pub-token (file Nov 12) returns HTTP 401 "Bad credentials" from
api.github.com/rate_limit while the unauthenticated control returns 200: the
token EXPIRED (same file pushed 2026-12-07). SSH dead from this box (22 and
ssh.github.com:443 both time out). ASKPASS PITFALL: a helper answering the
Username prompt WITH THE TOKEN produces the same 401 as a dead token —
disambiguate via the rate_limit probe. The askpass plumbing itself was
PROVEN good (dbg probe logged both prompts served).
STAGED STATE: export /tmp/pubpush-tpush6c tip 2fd4392b (1041 commits,
vendor-free 0 paths, identity uniform, 0-warning build, data-less suite
green) fast-forwards 84af3ef by 87; the one-command completion + live-lease
law is in _wip_tPUSH6.md P4b + BLOCKED.md 2026-12-13 + DECISIONS.md D45.
Askpass helpers deleted, verified absent; token never in argv/URL/config.
NO OQ ROW MOVED (strict-close: a push ships code, it measures nothing);
open=[OQ-016, OQ-019] unchanged.

LANDED tRIGASK 2026-12-13 (THE RIG IS REVIVED UNDER THE D42 STANDING ORDER,
AND TWO OF ITS THREE NAMED WITNESSES WERE SITTING IN scratchpad/ ALL ALONG)
WHAT WAS ASKED: put the capture-rig decision (D41) and two open rulings on
one ruling page. PREMISE CHECK FIRST: D41 is ANSWERED (DECISIONS.md D42,
USER 2026-12-04: revive-rig, standing, no fresh ask needed), so the rig was
REVIVED instead of re-asked — runbook executed in order: ring banked
(save-bank-20261213, 20 slots), zero human VNC clients, recorded pid 3394411
already dead (TL expiry Dec 9 12:10 = Dec 7 start + 172800 s, the documented
t277 signature), r1_playcap_vnc.sh start, health HEALTHY pid 3906220, TL
expiry 2026-12-15 08:55:39, ring banking live.
WITNESS (a) CLOSED OFFLINE: scratchpad/Chamachies-special-ability-ready.png
(user-supplied 2026-12-12, DOSBox chrome = vendor absolute scale; tEVENTBTN
W11's census searched work/r1 ONLY and missed it). Ability modal frame guest
77.9..412.6 x 120.7..374.3 == kHelpDialogWin 80,120-415,375 within ~2 px;
band label centroids 167.5/330 vs predicted 167.75/327.25 — the band law is
pixel-confirmed on ABILITYWIN, windows.txt row refuted by pixel.
WITNESS (b) CLOSED OFFLINE: scratchpad/original-planet-screen-popup-after-
clicking-non-adjacent-square.png measures the X0=152 branch frame at guest
150.7..486.1 (width 335.4 == X0+0x14f law) — the non-map class of the
0x33f40 mode switch is WITNESSED, and the port ALREADY passes
Rect{152,120,487,375} on the planet path (ui.cpp:2274), so NO port defect
(an earlier reading this iteration claimed one and was corrected in-place,
_wip_tRIGASK.md W7). Scan pitfall banked: rel32 is at s+1 not s+5 — a
call-census unpacking at s+5 finds ZERO callers of ANY address; correct
census of 0x33f40 callers: 0x1beeb 0x27c10 0x2ab4f 0x37b5e 0x37cdd 0x3b196
0x3d9a5 0x548ea 0x560a6 0x560cf 0x56112 0x561fd 0x56305 0x59a82.
WITNESS (c) fleet-row y-clip BITE stays open and is LOOP-DRIVABLE on the
live rig (species 3/9/16/18/20 at new game; Shot-C pair re-measured: species
19 shows no bite, ink tops 49/162/271/379 vs band tops 47/153/259/365) —
it is the new NEXT ACTION.
ROSTER ROW UNBLOCKED: ui.cpp:6089's "Campaign carries no species roster"
comment is STALE — Campaign::speciesRoster() exists (campaign.h:481, added
tSYS2SHIPART); the readout race-name prefix needs no user ruling (arg1 =
speciesName(speciesRoster()[0]) per tSHIPYARD6 F5); arg3 suffix fragments
keep the full readout open.
DELIVERED: ruling page REBUILT (scripts/tRIGASK_ruling_page.py ->
work/r1/d1page/index.html, served at http://192.168.8.11:8613/, prior page
kept as index-prev-20261212.html) asking ONLY live questions: D40 save
writer, D39 cadence KEEP/SOFTEN, D3 loop lifetime, OQ-019/OQ-016
disposition, Playtest-8 nudge. Ledger: the OQ-RESEARCH [0x7e582] named seam
CLOSED AT MEASUREMENT (witnesses a+b); docs/re/_wip_tRIGASK.md W0..W9.

LANDED tEVENTBTN 2026-12-13 (THE EVENT-NOTICE AND ABILITY DIALOGS SHARE ONE
PAINT-TIME BUTTON LAW, AND THE WINDOW RECT BOTH OF THEM USE IS ONE THE CODE
WRITES AT OPEN TIME, NOT THE ONE windows.txt PRINTS)
WHAT WAS ASKED: does the EVENTWIN notice dialog lay its buttons by the
tABILS1 paint-time band law, and are the port's static windows.txt rects
(EVENTBUTTON0 70,320-180,345 / EVENTBUTTON1 275,320-385,345) wrong?
VERDICT: YES the band law, and YES the static rects are wrong, and a THIRD
defect was found underneath both — the window RECT itself is a placeholder.
(a) EVENTWIN's paint slot is a bare `jmp 0x34a04`, the same layout pass
    tABILS1 measured for ABILITYWIN, reached via EVENTWIN's paint proc; the
    help-block loader 0x34148 arms each `button` record's child with msg 14
    (0x34489 -> 0x56ca4 -> 0x33ff8 -> 0x336b4 `cmp dx,0xe / jbe 0x30dbb`), and
    the pass gives every ARMED child an EQUAL COLUMN of the band
    (0x34aad..0x34b1d: cursor [win+8]+8, stop [win+8]+0x147, top [win+0xc]+0xd9,
    bottom [win+0xc]+0xf7, split by the signed idiv at 0x34b02).
(b) THE RECT IS WRITTEN, NOT READ: the generic help-dialog opener 0x33f40 —
    which the EVENTWIN notifier 0x2ab04 calls at 0x2ab4f AND the ABILITYWIN
    opener 0x37b14 calls at 0x37b5e — OVERWRITES [win+8/+0xc/+0x10/+0x14]
    UNCONDITIONALLY at 0x33fa6..0x33fef from a switch on [0x7e582]>>16:
    X0 = 0x50 for modes {0,1,7,8,0x10,0x14} else 0x98, Y0 = 0x78,
    X1 = X0+0x14f, Y1 = Y0+0xff, i.e. the map-screen dialog is 80,120-415,375,
    NOT the windows.txt row 60,100-395,355. Nothing rewrites those four fields
    before either dialog paints (measured 0 writes in 0x37b5e..0x37cf8).
(c) PIXEL PROOF on the scale-1.0 vendor EVENTWIN grab
    work/r1/t298-run2-swallowed-popup/_raw_11_popup.png (content box img
    80..719 x 100..579 = guest 640x480 1:1; scripts/tEVENTBTN_pixlaw.py +
    tEVENTBTN_pixbar.py + tEVENTBTN_pixtext.py): frame lines at guest x
    80.5/408.5 y 120.5/369.5 (runtime rect 0.5 px out, table row 20 px out);
    button bar ONE continuous dark run guest x 87..407 on rows 337..367
    (predicted band 88..407 / 337..367 — the static rects' predicted 95-px
    gap at x 180..275 is ABSENT from the witness); label ink centroids 167.0
    and 327.0 vs the predicted equal-half centres 167.5 / 327.0 (the static
    rects predict 125 / 330, 42 px out on button 1); body-text left ink at
    guest x 101 = win.x0+0xf (95) + the 6 px glyph inset, while the table row
    would put the draw box at 75 and nothing measures left of 101.
(d) WHY tABILS1 COULD NOT SEE THIS, stated as algebra so nobody re-derives it:
    fitting a scaled witness's frame lines to an assumed X0=H gives
    ox = fL - H*sx, so a feature at guest x lands at img ox + (H+x)*sx =
    fL + x*sx — H CANCELS. The scaled witnesses can prove the SPLIT (and do:
    predicted img 245.7/474.0 vs measured 245.0/477.0) and can NEVER prove the
    ANCHOR. Only an absolute-scale grab can. An earlier draft of this finding
    quoted 1.25/1.15 px deltas from a bad row detector; WITHDRAWN, the honest
    numbers are the ones in (c). scripts/tEVENTBTN_pixabil.py is kept as the
    demonstration of the trap, not as evidence.
(e) THE ONE-BUTTON CASE the task asked for: one `button` record arms one child,
    the idiv divisor is 1, so the OK takes the WHOLE band 88..407 (centre
    247.5). The port's static OK rect centred at 330 — ~83 px right of where
    the vendor draws it, and its hit rect was wrong the same way.
PORTED (suite 926/0): layout.h gains kHelpDialogWin {80,120,415,375} +
bandX0/X1/Y0/Y1(Rect) + buttonBandEdges(Rect,armed) (the idiv split, trunc
toward 0) and noticeButtons(topic) now returns BAND COLUMNS (2-button 88..247 /
247..407 at y 337..367; 1-button the whole 88..407); abilitylaw.h/.cpp move
kAbilityWin to the runtime rect 80,120-415,375 and the band helpers delegate to
layout.h so both dialogs share ONE law in ONE place; ui.cpp's notice hit rects
now come from the SAME noticeButtons() call the painter uses (paint and hit can
no longer disagree — the old code drew band columns and hit-tested the dead
static rects) and the notice body anchor is window-relative `nw.y0 + 120`
(was the hard-coded 220 = 100+120 off the dead row). Pins retargeted in
test_speciesmenu_t409, test_researchnotice_tres21, test_abilityfire_tres23,
test_abilitygate_tabiluse. CHANGELOG line added.
STILL OPEN, HONESTLY: ABILITYWIN's own ANCHOR is code-verified only — no
absolute-scale vendor grab of that modal exists (the 640x480 ability PNGs in
work/r1 are OUR port's renders: work/r1/loop/ability-open.png and its
t413_grading_page.py:95 copy t414-ability-full.png, which is why they read
60,100-395,355 — the PORT's rect, not evidence about the vendor's), and the
non-map-screen X0=152 branch is unwitnessed because [0x7e582] has 28 readers
and ZERO writers inside 0x14bb0..0x82bb0. Both are named in the queue as
one-sitting rig asks. docs/re/_wip_tEVENTBTN.md W1..W12 holds the full chain.


LANDED tABILS1 2026-12-13 (THE ABILITY DIALOG'S BUTTON SPLIT IS A PAINT-TIME
LAYOUT PASS, MEASURED END TO END AND PIXEL-CONFIRMED; THE PORT NOW SPLITS
EQUAL COLUMNS AND A HIDDEN BUTTON TAKES NO COLUMN)
The seam (OQ-RESEARCH residue S1): windows.txt gives ABILBUTTON0/1 the SAME
rect 60,100-395,355 + SENDMESSAGE 50, so the TABLE cannot split the two faces;
tMSGPARAM1 W8 concluded "must be PAINTER-side". HALF RIGHT — it is a CHILD-RECT
property written AT PAINT TIME. THE SITE: layout pass 0x34a04 (loop
0x34a7d..0x34b1d, equal-column idiv 0x34b02), sole caller image-wide 0x37cff =
the FIRST call of ABILITYWIN's paint proc 0x37cf8 = class vtable +0xc at
restored 0x88940 (u32 scan of work/ascend_restored.bin; the generic dialog
vtable 0x888a4/0x888a8 pairs msg proc 0x33ff8 with this same paint proc, so
ABILITYWIN paint CHAINS into generic dialog paint). THE CHAIN (W9): each help
`button` record becomes a child window (loader 0x3443a) armed with msg 14 at
0x34489 -> generic msg proc arm 0x336b4 -> 0x30dbb `mov [child+0x35],-1` (the
"no column yet" marker the layout filters at 0x34a95) -> 0x34a04 writes the
child's X0/Y0/X1/Y1 (+8/+0xc/+0x10/+0x14, audio.md S6.9 field order) as an
EQUAL COLUMN of band x [X0+8, X0+327] y [Y0+217, Y0+247] -> the click router
0x30e0e hit-tests THOSE EXACT FIELDS and posts that record's own SENDMESSAGE
+0x45 / SENDPARAM1 +0x47. HIDING A CHILD (WM 0x56ca4 mode 2 -> 0x30d63 `mov
[w+0x35],0`) DISARMS ITS SLOT: the survivor takes the WHOLE BAND — this
CORRECTS tABIL-USE-2's "slot reserved, survivor does not slide". BPOS/BL/BR
loader positioning is REFUTED for this dialog (help.txt uses BPOS zero times).
PIXEL-CONFIRMED on both user witnesses (scripts/tABILS1_pixlaw.py; sx/ox fit
from the dialog's own frame lines so label centres are PURE predictions):
READY label centres measure guest 147.0 / 309.1 vs predicted equal-column
147.5 / 307.0 (-0.52 / +2.07 px); CHARGING (child[0] hidden) measures 228.3 vs
the whole-band prediction 227.5 (+0.80) — refuting the reserved-slot reading by
~80 image px and the port's old text-width left-packing by ~50. PORT: ability
law.h abilityButtonBandX0/X1/Y0/Y1 + equal-column splitter (hidden children
consume no column), ui.cpp draw loop uses the same band; pins updated in
test_abilitygate_tabiluse.cpp + test_abilityfire_tres23.cpp; MUTATION 2/2
CAUGHT (scripts/tABILS1_mutate.py: M1 band inset +1, M2 reserved-slot
regression), suite 926/0 zero warnings. CHANGELOG line added 2026-12-13.
LAW docs/re/_wip_tABILS1.md W1..W10. NEXT: tEVENTBTN (does the EVENTWIN notice
modal lay its buttons by this same band — the port hits static rects on the
SAME 60,100-395,355 window, and one-button notices would sit ~100 px off).

LANDED tMSGPARAM1 2026-12-13 (THE WINDOW LIBRARY'S MSG->PARAM1 FORWARDING
SITE IS MEASURED END TO END, AND THE RECORD FIELD MAP IT IMPLIES CORRECTS A
ONE-SLOT ERROR IN docs/re/audio.md)
docs/re/_wip_tMSGPARAM1.md W1..W8; scripts/tMSGPARAM1_dis.py (file-offset
capstone disasm), tMSGPARAM1_scan.py (RESYNCING scan — TOOLING LAW: capstone's
disasm() generator STOPS at the first undecodable byte, so a naive
whole-segment scan silently covers only the first KB and returned ZERO hits for
disp 0x45 while `mov word [eax+0x45],0` at 0x30bc7 is in range; scan() resumes
one byte past each failure and any whole-segment census MUST use it),
tMSGPARAM1_parserstores.py, tMSGPARAM1_posters.py. All static, zero capture.
THE FORWARDING SITE (the named residue): the generic router's msg 4/5 arm
0x30e0e rect-tests then loads the widget record's SENDMESSAGE WORD [w+0x45]
(0x30e35), SENDPARAM1 DWORD [w+0x47] (0x30e32) and SENDPARAM2 DWORD [w+0x4b]
(0x30e3f), applies the 999 (0x3e7) "substitute the live click coordinate"
sentinel per field (0x30e42/0x30e4b/0x30e5a), then either posts to the PARENT
window NOW at 0x30ecb (0x56ca4: edx=[w+0x63] parent slot, ebx=msg, ecx=param1,
stack param2) or queues it at 0x30e8d (0x56ad4: edx=msg, ebx=param1, ecx=param2
-> 10-byte queue record msg WORD [reg+0x422c+i*10] / param1 DWORD +0x422e /
param2 +0x4232, head [reg+0x44aa], count word [reg+0x44ac], drained by the
drainer 0x55e02..0x55e5a which memcpy's 0x140 bytes and zeroes the count).
DELIVERY CONVENTION, measured at BOTH legs: the window proc is vtable
[w+0xa7] slot +8 called as eax=window, edx=MSG, ebx=PARAM1, ecx=param2 (direct
0x56cd7 `movsx edx,di; call [esi+8]`; queue drain 0x56c60..0x56c74
`mov edx,[esp+6]; sar edx,0x10 / mov ecx,[esp+4] / mov ebx,[esp]`). That ebx is
what ABILITYWIN's 0x37c9c `cmp ebx,1` FIRE test reads, and what PLANETALLOC
spills to [ebp-0x14] at 0x3aa1a and tests `cmp dword [ebp-0x14],1` at 0x3b707
-> `mov word [eax+0xae],0xffff` (the tPF6-b PLBUILD-opens-UNARMED law, now
re-derived from the register side).
FIELD MAP (the assignment's answer): SENDMESSAGE WORD +0x45 / SENDPARAM1 DWORD
+0x47 / SENDPARAM2 DWORD +0x4b / HELPINDEX +0x4f / WINITEMS +0x6d, pinned by
the windows.txt parser's OWN scan order (fn 0x575e4: 0x57e7e -> +0x45, 0x57e98
-> +0x47, 0x57eb2 -> +0x4b, 0x57ecc -> +0x4f, 0x57f06 -> +0x6d, anchored on
t437's SOUNDCHANNEL store 0x57e7a -> +0x59) and CORROBORATED BY FORMAT STRINGS:
the four numeric fields scan with pool '%s %d' (0x30e9/0x30ef/0x30f5/0x3101 ->
file 0x85c99/9f/a5/cb1) while HELPINDEX alone scans '%s %s' (0x30fb -> 0x85cab)
because it takes a NAME ("plbuild"). Ctor initialises exactly this trio+HELPINDEX
at 0x30bc7/0x30bcd/0x30bd4/0x30bdb. NEGATIVE (do not re-hunt): the keyword
strings SENDMESSAGE/SENDPARAM1/HELPINDEX are NOT in the payload at all
(case-insensitive count 0) — the parser matches POSITIONALLY, so windows.txt
field ORDER is the mapping.
CORRECTION LANDED: docs/re/audio.md S6.9 step 1 listed the order as
SENDMESSAGE (+0x45) -> SENDPARAM1 (+0x4b) -> SENDPARAM2 (+0x4f) — it skipped
+0x47 and shifted both fields one slot high. Corrected in place with the cited
sites; t437's own SOUNDCHANNEL +0x59 conclusion is UNAFFECTED (store 0x57e7a
and read 0x30e65 re-confirmed verbatim). Third independent corroboration of
+0x47: the paint-key selector 0x3cc15 `mov eax,[eax+0x47]` + the 4->3 and
msg==51->4 remaps (planets-ui.md S2, pinned by test_planetwin_t276), and the
second poster pair 0x2f320/0x2f4ed (ecx=[w+0x4b], edx=[w+0x43]>>16,
ebx=[w+0x47] -> the same 0x56ad4).
HELP-BLOCK CHILD SIDE: the loader's `MSG` arm (tag 0x1a13 = file 0x845c3)
stores the block's `msg N` at 0x3450f `mov [edx+0x47],eax` — the ONLY store to
+0x47 in the code segment outside the ctor, and the loader NEVER touches +0x45,
so a help-block button's param1 comes ONLY from its `msg` line and its dispatch
msg ONLY from windows.txt. That closes tRES23's "msg 50 with SENDPARAM1 = the
button's declared msg" end-to-end instead of by table agreement.
HONEST NEGATIVE (S1 stays open): the help-block-geometry explanation for the
ABILBUTTON0/1 shared-rect split is REFUTED — `help abil19` (help.txt
2421-2444 verbatim) gives `pos` lines to its three text blocks only, both
`button` records have none, and the loader zeroes the child rect words
(0x343ac..0x343c1) before the SHAPE arm (0x343d7 `'%s %d %d %d %d'` ->
[child+1]/[+3]/[+0x13]/[+0x15]). With both ABILBUTTONs also sharing windows.txt
rect 60,100-395,355 and SENDMESSAGE 50, the split cannot be a child-rect
property: it is PAINTER-side. NEXT = tABILS1.
NO PORT DELTA: rewrite/src already reads SENDPARAM1 as the widget command id
(ui/boot.h `int param1`, ui/planetwin.h paintKey from +0x47 with the two
remaps), so no rewrite/src change and no CHANGELOG line this iteration.
