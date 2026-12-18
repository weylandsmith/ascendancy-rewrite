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
updated: 2026-12-18T01:55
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
NEXT tFLEETMAP BUILD docs/re/flowmap-fleetlist.md — THE FLEET SURFACE FLOW
    MAP, one row per player action, every cell an address or explicitly
    UNKNOWN (the D46 porting unit). ORDERING RATIONALE: tMSG45GESTURE (LANDED
    below) and tFLEETROWCLICK just named the whole INPUT half of this surface
    offline (the msg-4/5/0xc vocabulary, the fn_0x33320 hit-zone split, the
    kind dispatch, the msg-5 design-screen leg); that knowledge is freshest
    now, and a flow map is the cheapest way to enumerate what is STILL unknown
    before the next capture is worth spending. The remaining UNKNOWN cells are
    known-shaped and small: (a) THE msg-8 ROW-SELECTION ROAD — fn_0x32664
    routes msg 8 to fn_0x33058 (row hit-test fn_0x5e940 + the row callback
    [w+0x8fa], called at 0x330d6/0x33120 with ebx/edx = the row item pair and
    [w+0x8cd] the selection word; WHO installs [w+0x8fa] — the setter family
    at 0x33458/0x33460/0x33468 writes [w+0x8f6]/[+0x8fa]/[+0x8fe] — and who
    POSTS msg 8 (no fn_0x56b5c poster exists; msg 8 reaches STATSHIPLST via
    the window-message path, so trace the fn_0x56ca4/fn_0x56b5c callers with
    edx=8 and the fn_0x336b4 generic-button tree 0x30dbb..0x30fa9); (b) THE
    msg-0x1c02 SIBLING — fn_0x33320 posts 0x1c02 instead of 0x1c01 when
    [0x9f100] != 0 (0x33356/0x3338b): name what [0x9f100] is (its writer
    census) and what handler answers 0x1c02; (c) the fn_0x336b4 generic-button
    arm that msg 4/5/0xc fall through to OUTSIDE the list rect (tMSG45GESTURE
    F6 item 3 residue — the port's left-click buttons stand in for it).
    Deliverable: the map + a named list of which rows the port ALREADY covers
    (left-click kind dispatch tFLEETROWCLICK, right-press design open
    tMSG45GESTURE, pager arrows both buttons) vs which are UNKNOWN; any row
    whose TRIGGER->PREDICATE chain terminates offline AND whose gesture the
    port produces may be ported + pinned inside the same iteration (the
    tMSG45GESTURE precedent), otherwise the map is the deliverable.
    DO NOT: re-derive the msg-4/5 vocabulary (LANDED below — read docs/re/
    _wip_tMSG45GESTURE.md F1..F3 FIRST; the 0x484ac word is the INT 16h SHIFT
    latch, NOT a button latch, REFUTED-ROUTES tMSG45GESTURE block); re-run any
    msg-0xc capture shape WITHOUT holding shift (refuted); re-derive the kind
    dispatch (ships.md S78.1); re-run save scans for projected state
    (R-tSYSVIEWBANK1 blanket refutation).
    SIZE: ~25 probes. Pins only if a row ports; the map file is the floor.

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

(BLOCKED-ON-CAPTURE, do not spend an iteration on save scans)
    t631-SHIPLISTALIGN (Ship-row art/label x): law nearly closed — dest =
    rect.x0 + 40 + geo.L, but geo.L (the LOADED shape-lib geometry entry) is
    runtime state: the loaded-lib pointer table reads 0 for every library in
    all banked saves. ONE live capture with the planet build list OPEN settles
    geo.L + R2 pitch + the msg-51 install at once. Full state: docs/re/
    _wip_t631SHIPLISTALIGN.md F15..F19, ledger OQ-SHIPLISTALIGN. tFLEETROWCLICK
    2026-12-18 ADDS to the same capture's wish list: watch fn_0x33320's msg-4/
    5/0xc intake and DAT_00043508/DAT_00043504 to witness the FLEET-row click
    delivery live and to name msg 5 (OQ-019 residue; watchpoint-on-0x600058 is
    DEAD — see REFUTED-ROUTES R-tGATEOWNER). tMSG45GESTURE 2026-12-18 UPDATE:
    msg 5 IS NAMED (right-button press edge, _wip_tMSG45GESTURE F3) and the
    leg is PORTED — the capture wish shrinks to CONFIRMATION: leg at 0x54b36
    bank edx (expect 5) while holding RIGHT BUTTON on a SELECTED fleet row,
    plus fn_0x33320 entry; and the msg-0xc leg needs SHIFT HELD + left press
    (REFUTED-ROUTES tMSG45GESTURE: shift, not hold-duration).
(t631 batch — user playtest notes 2026-12-13, scratchpad/
    t631-build-notes.txt + 3 comparison screenshots; screenshots copied to
    work/r1/evidence/. USER-REPORTED DEFECTS OUTRANK everything below them.
    Every row: derive the fix from RE (windows.txt/help.txt/shape records/
    payload disasm), not approximation — popup-law standing order.)

CLOSED — DO NOT RE-RUN (flat index; detail lives in the named docs/re file
and the ledger row, git history holds the old prose): t631-ADVSPD
(_wip_t631ADVSPD.md — the vendor's continuous-advance pump 0x54b79..0x54ba3
has NO pace constant (zero wait instructions in main loop 0x20fd4..0x230d8);
its rate IS the main-loop pass rate, measured 29.25 +-0.5 passes/s (azimuth
integration, dbg-tngh-20261123-130254) and 34.8 turns/s peak (save-ring burst
windows, live-timeline.jsonl); port now pumps at kContAdvanceTickMs=32 ->
live witness 31.96 turns/s vs the old 4.0; do NOT re-derive the pump);
t631-SHIPINPROG-A2 (_wip_t631SHIPINPROG.md — design screen live while
building, ship costs its design); t631-SHIPBUILD2-R3
"missing bottom button row" (_wip_t631SHIPBUILD2R3.md F1-F7 + REFUTED-ROUTES
R-SHIPBUILD-R3 — the original's design-screen bottom band has NO buttons: zero
text px guest y445-470, no windows.txt record below y430 in the STATE '1 8'
tree, zero SCHEME/DISH/CLEAR/DONE label strings anywhere under a control-tested
search; the rewrite's grey strip there was its own retired vector rect, already
removed by sub-A); t631-SYSZOOM +
t631-SYSARTFLICKER half-2 (_wip_tSYSZOOM.md F1-F8 — the vendor field affine is
MEASURED and ported: czm = sin(30)*0.125*zoom + cos(30)*160*Yw + zoom, screen
x = 236 + f*Xw/czm, y = 239 + f*(cos(30)*0.125*zoom - 160*Zw)/czm, world unit
160/zoom, f = 726.2952271; the affine reproduces the t338 27-row ladder 27/27
with ZERO free parameters; items project at camera height (0x1c404 forces y=0),
plane height 0.125*zoom (0x1c780/0x1e068); do NOT re-derive), tEVENTBTN
(_wip_tEVENTBTN.md), tABILS1 (_wip_tABILS1.md), t631-POPUPQUEUE
(_wip_t631popupqueue.md + the surface's flow map
docs/re/flowmap-eventpopup.md rows EP-1..EP-8 — the three-predicate pump
gate 0x54b51/0x54b64/0x54b69, one-record-per-pass, consume-before-post,
ring cap 32, and the port's eventPumpOpen() are all MEASURED; the only
open residue is a live capture of the vendor holding a popup on a planet
screen, and EP-6's Escape input edge — do NOT re-derive the gate), tSYS2LANES-10
(_wip_tSYS2LANES10.md), tSYS2LANES-9 (_wip_tSYS2LANES9.md), tSYS2LANES-8
(_wip_tSYS2LANES8.md), tSHIPYARD-4c (_wip_tSHIPYARD4c.md), tORBIT-CELL-C
(_wip_tORBITCELLC.md), tORBIT-CELL-B / tORBIT-CELL (_wip_tORBITCELL.md),
tNEBRNG-2 / tNEBRNG-1 (_wip_tNEBRNG2.md / _wip_tNEBRNG1.md), tSYS2FOCAL-1..5
(_wip_tSYS2FOCAL*.md), tSYSVIEWBANK-1 (_wip_tSYSVIEWBANK1.md), tSYS2LANES-11
(_wip_tSYS2LANES11.md), tSYS2-SHIPART (_wip_tSYS2SHIPART.md), tFLEETROW-1
(_wip_tFLEETROW1.md), tFLEETROW-2-CLIP / tFLEETROW-2-WITNESS / tFLEETROW-2-ROW2
(_wip_tFLEETROW2.md F1-F11), tROSTERREADOUT (_wip_tROSTERREADOUT.md), plus
t631-GHOSTOUTLINE (_wip_t631GHOSTOUTLINE.md F1-F5 — the
surface loop's build arm 0x3bf34/0x3bf4c..0x3c08b, the value-bit-0x2 cell-less
census, and the 0x61770 clip census; do NOT re-derive), plus
every older task in docs/LANDED-ARCHIVE.md.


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

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

LANDED tMSG45GESTURE 2026-12-18 (THE PUMP'S msg-4/msg-5 GESTURE VOCABULARY IS
NAMED OFFLINE: msg 4 = LEFT BUTTON HELD, msg 5 = RIGHT BUTTON PRESS EDGE, msg
0xc = LEFT+SHIFT; THE msg-5 SHIPDESSCREEN LEG IS PORTED. THE t320
"0x484ac = BIOS BUTTON-HELD WORD" READING IS REFUTED AT THE MECHANISM LEVEL).
docs/re/_wip_tMSG45GESTURE.md F1..F7 + docs/re/ships.md S79 + REFUTED-ROUTES
tMSG45GESTURE block. MEASURED (offline, work/ascend_restored.bin): the pump's
gate words ARE THE MOUSE BUTTON STATE WORDS — driver sampler fn_0x650ec
0x65128..0x65198 samples the button byte at guest 0x4f0 (bit0 LEFT ->
[0xa20f8] -> [ds:0x484d0], bit1 RIGHT -> [0xa2120] -> [ds:0x484d4], bit2
middle -> [0xa20ec]) and fn_0x2a744 (via fn_0x64f6e's out-param order X,X,A,B)
maintains the per-pass CHANGED flags [0x484dc]/[0x484e0]; the event arm
fn_0x2a838 type-2 0x2a8a6 picks the button by record field +0xc (0=left,
else right) and stores record[+0x10] as the new state. THE VOCABULARY (pump
fn_0x54650): msg 4 = LEFT HELD, state test only, REPEATS per pass (t319's
27/27 edx=4 stops explained); msg 5 = RIGHT PRESS EDGE (changed-flag AND
state-down, 0x54acf/0x54af9; release refused, no repeat, no timer); msg 0xc =
LEFT HELD + SHIFT latch [core+0x24da4]==-1 (latched from [ds:0x484ac] at
0x54687..0x546af) + [core+0x489e]==0; ALT HELD DIVERTS to msg 0x3f1 posted to
the window under the cursor (0x54a3f/0x54a74, fn_0x5be9b hit-test) and NEVER
reaches 0xc; a left-press with the cursor IN A SCREEN CORNER ([core+0x24da8] =
the corner index, computed 0x54739..0x54792: 0/1/2/3 at the four corners,
else -1) POPS THE SCREEN (fn_0x57020 at 0x54a1c) and posts neither 4 nor 0xc.
THE t320 S2 REFUTATION: fn_0x2a5f0 is INT 16h AH=2 (KEYBOARD SHIFT FLAGS) —
bit0/1 SHIFT -> 0x484ac, bit2 CTRL -> 0x484a8, bit3 ALT -> 0x484a4, bits 4..7
locks -> 0x484b8/b4/b0/bc (0x2a611..0x2a6de, canonical BIOS order); no button
bit lives there, and the missing half of the msg-0xc road through t319/t320/
t321 was the SHIFT KEY, not hold duration. CENSUS: every cmp-dx-4/cmp-dx-5
handler pair in the payload is a JOINT arm (0x30f61, 0x328da, 0x3636f,
0x3b8f0, 0x52f65, 0x5ac82) EXCEPT SHIPDESSCREEN fn_0x4dd50, which SPLITS msg 4
(place, 0x4e3bb) from msg 5 (remove, 0x4e485 — the port's shipped tSHIPYARD-3
law) — corroborating left/right, not press/release. PORTED (pins
test_fleetrightpress_tmsg45gesture.cpp, MUTATION-CAUGHT 2/2; suite 1032/0):
the fleet-list RIGHT PRESS = msg 5 — gutter arrows page (fn_0x33320 0x333b4
pager branch precedes the 0x3334d selection gate, msg-family independent), row
body WITH a selection opens SHIPDESSCREEN bound to the SELECTED row (0x51f5d
fn_0x4da1c + ring code 1 param 8; port bind designShipStar = the row's star,
the tPLN2-5 star-binding seam), row body WITHOUT selection is INERT (0x3334d
returns before posting), OUTSIDE the list rect the t407 deselect stays as the
testimony-backed fallback (its witness was the system view — no
contradiction). fleetlist.h gains fleetRightPressAction/fleetRowDesignStar;
ui.cpp kScreenFleet right-press branch rewritten; tPLN2-5 wiring pin
shipbuilder_wiring_sites_t5 open-count 2->3. OQ-019 STAYS OPEN (strict-close):
the LIVE delivery of the msg-5 broadcast is still unwitnessed (the static
D46 chain TRIGGER->PREDICATE->RESOLVER is complete; a live leg at 0x54b36 +
fn_0x33320 intake stays on the t631-SHIPLISTALIGN capture wish list — update
that wish list: watch 0x54b36 edx==5 AND fn_0x33320 entry, hold RIGHT BUTTON
on a SELECTED row), and the msg-0xc SHIFT road + the 0x3f1 window-target
semantics ([0x21d92] window list, [win+0x39] flag) are named-but-unported
residues. NEXT: tFLEETMAP (flow-map the fleet surface; the msg-8 selection
road, the 0x1c02 sibling, and the fn_0x336b4 fall-through are the remaining
UNKNOWN cells).

LANDED tFLEETROWCLICK 2026-12-18 (CLICKING A FLEET ROW NOW OPENS THE VIEW
WHERE THE SHIP IS: THE KIND DISPATCH IS PORTED, AND RING STATE 3 IS POP-STATE,
NOT A SCREEN ID). docs/re/_wip_tFLEETROWCLICK.md F1..F6 + docs/re/ships.md S78.
MEASURED: the kind-5 resolver 0x52037 posts ring-A CODE 3 with no datum; the
ring-A consumer is fn_0x55df4 and ITS code jump table (jmp cs:[eax*4+disp32]
at 0x55e86) is RELOCATED IN RAM — the file bytes at 0x41220 are garbage and the
naive static+B save read yields the same garbage; the runtime operand is a
GUEST-LINEAR disp32 the loader rewrites (save 41 of t299-leg-20261104-195933:
0x55e86 bytes hold disp 0x215220, blob offset = operand - P0 + B), resolved by
scripts/tFLEETROWCLICK_ring3.py with the FLEETWND template cross-check passing
in the same save. Arms: code 1 -> 0x55e8e SET-STATE(param), 2 -> 0x55ebe
DAT_000660c clear, CODE 3 -> 0x55ead mov edx,-1; call 0x57020 = POP-STATE
(fn_0x57020: depth [core+0x4754]>>16==0 returns 0 at 0x5702f WITHOUT touching
state, else pops the 16-deep ring core+0x4736 and SET-STATEs the popped id).
SO A KIND-5 (IN-TRANSIT) ROW CLICK BACKS THE SCREEN OUT ONE LEVEL. CORRECTION
(t317 S2, inverted): fn_0x33320's strip gate 0x33342 jbe sends X >= 604 to the
PAGING branch (self-sends 0x191/0x192 by click half = the gutter arrows) — the
msg-0x1c01 EMIT road is X < 604, THE ROW BODY; t317's "emit iff X > 604" was
backwards and its own live observation (gutter clicks arrive as msg 8)
corroborates. CORRECTION (tGATEOWNER F7 framing): the handler's ecx is the
FORWARDED MESSAGE ID (fn_0x32664 0x32771 movsx ecx,di -> fn_0x56ca4 0x56cd7),
not a row — 0x51f54 cmp ecx,5 tests msg id 5, posted by pump fn_0x54650 at
0x54b23; the three 0x1c01 senders are 0x33374 (STATSHIPLST msg 4/5/0xc),
0x16168 (direct vtable, ecx unconstrained, no named sender), 0x35696 (xor
ecx,ecx = never 5). WHICH GESTURE msg 5 IS remains unmeasured -> TRIGGER:
UNKNOWN, SHIPDESSCREEN leg 0x51f5d NOT ported, OQ-019 stays open; residue
handed to the t631-SHIPLISTALIGN capture wish-list row (watch fn_0x33320 msg
intake + DAT_00043508/43504). PORTED: fleetRowKindAction/fleetRowDatumStar
(fleetlist.h/.cpp) + the kScreenFleet row arm in ui.cpp — orbiters_ row ->
planet view (state 17, datum = parent planet's star), fleet_ in-system row ->
system view (state 16, datum = its star), in-transit row -> pop one
ScreenStack level (no-op at the bottom, mirroring 0x5702f); the old seam
comment "the vendor row click JUMPS THE CAMERA" is replaced — it is a screen
switch. Pins test_fleetrowclick_tfleetrowclick.cpp x4, MUTATION-CAUGHT 3/3
(swap kind-3/4 arms -> 4 fails; kind-5 returns a datum -> 1 fail;
bottom-of-stack pop returns true -> 2 fails). Suite 1030/0, gate green.
NEXT: tMSG45GESTURE (name the pump's msg-4/msg-5 gesture vocabulary offline;
port 0x51f5d only if msg 5 names as a reproducible gesture).


LANDED tGATEOWNER 2026-12-17 (THE "GATE BYTE 0x600058" WAS A GARBAGE ADDRESS:
THE FLEETWND msg-0x1c01 GATE IS THE CLICKED ROW ITEM'S SHIP KIND BYTE, AND IT
READS 3/4/5 IN EVERY SAVED ROW — THE 212/212 ZERO WAS A MISSING +0x88).
tFIXUPAUDIT F5 flagged the t315 gate chain and left the owner unnamed; the
owner is now NAMED statically AND by measurement (docs/re/_wip_tGATEOWNER.md
F1-F7, docs/re/ships.md S77, REFUTED-ROUTES R-tGATEOWNER supersedes
R-tFIXUPAUDIT clauses 3/4 on this byte). CHAIN (disasm verbatim): fn 0x51cc4
msg-0x1c01 0x51f3b reads [FLEETWND_rec+0xab] — set by fn 0x51cc4's OWN msg-1
lazy-init 0x51d32..0x51d43 via the by-name registry lookup fn_0x56d1c
("STATSHIPLST", pool imm 0x2b16 = payload 0x856c6 measured) — so rec+0xab ==
registry slot 96's record BY DESIGN (F5's flag resolved, not a bug); accessor
fn_0x32fa4 0x32fd1 returns [rec+idx*8+0xc7] = a ROW-ITEM POINTER (writer
fn_0x32d1c 0x32e90, count word rec+0x8c7); PREDICATE 0x52059 byte [item+0x58]
in 1..5 -> INLINE jump template file 0x51cb0..0x51cc4 {0x51fb5 x3, 0x51ff6,
0x52037} (measured bytes; runtime relocated copy signature-scanned to member
0x211188 = t313's instance; the "table at file 0x3d100" label is DEAD).
MEASURED (scripts/tGATEOWNER_chain.py, 789 saves, tFIXUPAUDIT addressing):
[FLEETWND_rec+0xab]==STATSHIPLST rec 398/789 (0 elsewhere = lazy-init never
ran); 14 rows/save; kind byte over 5572 rows {3:1592, 4:679, 5:3301}, NEVER 0;
datum [item+0x59] content-verified (kind-3 datums hold planet names "Pulveran
II"/"Atropos I" at datum+0x18). THE ARTIFACT REPRODUCED: member 0xfe7ac0+0xc7
WITHOUT +0x88 = 0x600000 (t315's read), WITH +0x88 = 0x27d979 = row-0 ship
record (save 41.sav) — the gate was never zero, the address was never an
object, so the watchpoint-on-0x600058 live-leg design is DEAD. WRITER CENSUS
EXTENDS ships.md S76 W1.5 (which claimed exhaustive at kinds 3/4): kind-5
stores 0x22243 (fn 0x221c4 <- 0x28f8f order iterator; sets datum=destination,
transit-path copy fn_0x49aa8->ship+0x9e), 0x2228f (fn 0x2225c, no direct E8
caller), 0x49a74 (fn 0x49a34 <- 0x4a33d); kind-1 0x3fb3e/0x40e9c (order-time
create — corroborates t631-SHIPINPROG's kind:=1 at 0x40e9c), kind-2 0x3ca60.
RESOLVERS 0x51fb5/0x51ff6 = DAT_43508/43504 + ring states 17/16 = the
planet/system-screen split the port ALREADY ships for the STATUS screen by
measured geometry (statuslist.h:249) — kind-typing the FLEET-row click is now
a measured, cheap follow-up = NEXT tFLEETROW-CLICK. OQ-019 STAYS OPEN
(strict-close): the live msg-0xc delivery witness (t317 stands) and the
ecx==5 SHIPDESSCREEN subcode sender are unmeasured; the capture that would
cover both is co-fundable with t631-SHIPLISTALIGN (queue row updated with the
two watch legs). No port change this iteration; no gate-affecting code edit.
LANDED t631-RSSCROLL 2026-12-17 (RESEARCH SCROLL RAN AT HALF SPEED — THE
PUMP TIMER WAS BEING POLLED ON THE PAINT GRID, WHICH QUANTIZES IT UP; THE
VENDOR'S RATE IS ITS FIRE-LOOP PASS RATE, SO THE FIX IS CATCH-UP DELIVERY).
USER REPORT Research-3 "Up/down scroll speed is too slow" CONFIRMED AT
MEASUREMENT. The scroll LAW was already the vendor's (tPF-7/tRS-SC: hold
latch 0x47b44.., release 0x47d3b, pump msg 0x3a interval-0, step +-1.0 x
f32[0x9f108]=1.0 into win+0xe3 posY) — the suspected click-gated-stepping
defect class is REFUTED by code reading (the port already pumps while held).
MEASURED DEFECT (scripts/t631rss_rate.py, seed 5, Xvfb, clickdn-hold + 10 ms
sampling of the change-only "ui research center" line): MEDIAN PUMP GAP
50.5 ms = 19.8 pumps/s against the pinned 34.19 ms law. ROOT CAUSE: the pump
blocks (research kPumpMs, cosmos/system-view kFireLoopMs) sit INSIDE the
paint block (tPF6-CPU `if (!paintNow) continue`, 16 ms grid), so the
`now-last >= 34` threshold is only TESTED once per paint pass (~25 ms on the
research screen): 2x25 = 50 >= 34 fires every SECOND pass — the pinned
period quantizes UP to the grid. The vendor has no grid (fire loop 0x56608,
one caller 0x5481e inside pump fn 0x54650, t631-ADVSPD W4): one pass = one
tick, the rate IS the period (29.25 +-0.5 passes/s, 34.8/s floor). Same
quantization hit the cosmos/system-view dials (2 deg/pump t416 F2: 39.6
deg/s delivered vs the 58.5 deg/s measured law — the tPF7 witness floor
>=12/s passed while the screen still felt slow, which is why this class
survived tPF-7). INSTRUMENT LAW (banked, cost an iteration): COUNTING
change-only log lines over a timed HOLD measures the resClampPosY TRAVEL
BOUND (15 world units at seed 5 turn 0), NOT the rate —
t631rsscroll_witness.py's "4.77/s" is travel/range; sample line ARRIVAL
TIMESTAMPS over an unclamped leg (rotate) instead. TRAP: `gdb -p` on the
running port KILLS it (40/40 attaches ended in ui quit cause=sdl-window-
close; scripts/t631rss_prof.sh kept only as the trap evidence — profile via
/proc stat or timestamped witness lines). FIX (ui.h pumpTicks + 3 call
sites): catch-up delivery — n = floor(elapsed/period) ticks, CAP 2 (a stall
drops the backlog and resets the stamp: the vendor loses stalled motion
rather than fast-forwarding), stamp advanced by n*period so the remainder
CARRIES and the average rate equals the pinned period at any paint phase.
LAW CONSTANTS UNTOUCHED (kPumpMs 34, kFireLoopMs 34, kRotStepDeg,
kScrollStep). POST-FIX MEASURED: median gap 30.4 ms = 32.9 pumps/s, 2 s hold
average 28/s — inside the vendor band. POST-FIX tPF7 witness re-run PASS
(63 centre changes/4.76 s = 13.2/s logged-change floor; the old release-freeze
tolerance-1 leg was RACE-BOUND — the clickup round-trip alone logs 2-5
changes at the corrected rate — re-anchored in scripts/tPF7_witness.sh to
count centre lines AFTER the release leg's own "latch 0 0" line: law-bound,
non-vacuous, measured 1). PINS test_pumpcatchup_t631rsscroll.cpp x3
(arithmetic contract incl. stall cap + no-stamp-overshoot sweep; rate over a
virtual 25 ms grid within 5% of 1000/34 AND the broken baseline reproducing
the measured 19.8; wiring: 3 pumpTicks sites, zero bare `last = nowMs`
resets, sysview clamp per-tick inside the loop); test_campump_tpf7b count pin
2->4 (each gate names kFireLoopMs twice now); test_hoverselect_tpf10 pump
window widened 2000->3200 for the longer comment block. MUTATION 4/4 CAUGHT
(M1 neuter catch-up 7 fails; M2 cap removed 2; M3 research site reverted 3;
M4 sysview reading the cosmos stamp — the bug this edit itself introduced
mid-flight — 3). Suite 1026/0, gate green. EVIDENCE-ROLE: TRIGGER press msg
52/53 + hold latch; PREDICATE latch dat_764c4 pair != 0 (pump gate 0x47c88);
RESOLVER fadd into win+0xe3 (0x47cd0..0x47d12); the RATE is the fire-loop
pass rate measured live, not a constant — the port's timer form of "every
pass" was the seam. LEDGER: OQ-RSSCROLL CLOSED AT MEASUREMENT + PORTED.
RESIDUES (row honest): the vendor's absolute rate on 1995 hardware is
unrecoverable/machine-bound BY CONSTRUCTION (same residue as OQ-ADVSPD); the
research screen's ~25 ms paint pass (WHY the grid quantized) is a
rendering-cost residue, named not closed (tPF6-CPU's domain).

LANDED t631-ADVSPD 2026-12-17 (CONTINUOUS ADVANCE RUNS ~8x FASTER — THE
VENDOR'S TURN PUMP HAS NO PACE CONSTANT; ITS RATE IS THE MAIN-LOOP PASS RATE,
MEASURED TWICE).
USER REPORT General-5 "Continuous advance speed for turn advance is too slow"
(scratchpad/t631-build-notes.txt:10) CONFIRMED AND FIXED AT MEASUREMENT.
DEFECT: the port's contMode leg pumped at SDL_GetTicks()+250 (4 turns/s) — a
value whose own in-code comment admitted it came from the AUTOPLAY HARNESS,
never the vendor (a D46 invented seam: RESOLVER cadence substituted for a
measured rate; ui.cpp:488/3177-3193 pre-fix).
VENDOR (disassembly, re-verified raw from work/ascend_restored.bin this
session; docs/re/_wip_t631ADVSPD.md W3): frame-pump tail 0x54b79..0x54ba3 —
tests latch [esi+0x24d9c]==-1, ring-B count 0 (0x54b82), no modal (0x54b8f),
posts ring-A command 7 (0x54b98 mov edx,7 / 0x54ba3 call 0x56ad4). NO timer
read, counter, or delay anywhere in the leg; ZERO wait instructions
(hlt/int 0x1a/int 0x3da) in main loop 0x20fd4..0x230d8 (the 4 whole-image
int 0x1a hits are the DPMI stub table 0x75fdc+); fire loop 0x56608 has
exactly one caller 0x5481e inside the same pump fn 0x54650. So vendor
turns/s == main-loop pass rate, CPU-bound by design — there is NO constant to
copy, only a rate to measure.
RATE MEASURED TWICE DISJOINTLY (W4): (a) 29.25 +-0.5 passes/s — cosmos
azimuth integration 58.5 deg/s vs the pump's verbatim 2.0 deg step (tNG-S
S30-X5, run dbg-tngh-20261123-130254; same chain tPF7-P6 shipped kPumpMs=34
for); (b) 34.8 turns/s PEAK from the vendor's own save ring
work/r1/playcap/live-timeline.jsonl (watcher cadence 10 s constant => each
window a LOWER bound): 19 burst windows, top 346 turns in 9.9 s (t692->1038,
2026-10-21 23:35), 324/9.9 s, 322/10.0 s; manual-NEXTTURN population never
exceeds 5 turns/10 s outside bursts — CONT rates ARE readable from the save
ring, no rig needed. Honest negative: burst low-tail is window-edge
straddling, NOT a proven load-dependence; no decay law ported.
PORT: ui.h kContAdvanceTickMs = 32 (31.25/s, between (a) and (b); the pump
runs on the 16 ms paint grid so 32 is the achievable slot nearest the
measured 34.19 ms period); contMode leg uses it; AUTOPLAY KEEPS 250 ms
(harness instrument, pinned separately). Predicate side untouched (tHALT-1
already correct). EVIDENCE-ROLE: TRIGGER CONT button msg 8 -> ring-A case
0x55f93 toggle 0x55fc0 (tHALT-1 H4/L3b); PREDICATE 0x54b79..0x54b96
three-term gate, NO pace term; RESOLVER 0x54b98 post 7 -> case 0x55ecb ->
FUN_00024f24. The RATE rests on measurements (a)+(b), not the resolver.
WITNESS scripts/t631advspd_witness.py (new): real port under Xvfb, CONT click
(594,67), app's own "ui cont advance t" lines sampled 10 Hz -> PASS 16
advances/0.50 s = 31.96 turns/s (was 4.0). PINS test_timecontrols_tPF1.cpp
(leg names kContAdvanceTickMs, no "+ 250" in cont leg, autoplay keeps
"+ 250", rate window 28.75..34.8/s) — MUTATION-CAUGHT: constant 250 fails
(rate pin), restored md5 29f13b206834178fa5f92441d5d221ff, suite 1023/0.
Ledger OQ-ADVSPD CLOSED AT MEASUREMENT. CHANGELOG 2026-12-17 line added.
RESIDUAL (named): vendor pace on 1995 hardware is machine-dependent BY
CONSTRUCTION (no constant exists); if the user rules the feel still off, the
knob is one line (kContAdvanceTickMs) — ruling-page candidate only on feel,
not needed to close the defect.

LANDED t631-SHIPINPROG-A2 2026-12-17 (THE DESIGN GRID FILLS WHILE THE SHIP IS
STILL BUILDING — THE WINDOW'S SUBJECT IS THE ORDER-TIME RECORD, AND THE SHIP
NOW COSTS ITS DESIGN).
THE DEFECT (user t631 batch): the design grid was inert while a ship built,
because the port bound the window to the star's ORBITER (designOrbiterIdx),
which does not exist until completion. THE VENDOR'S SUBJECT IS THE RECORD THE
WINDOW BINDS: open path 0x3b837 get/create -> 0x3b860 0x39760(planet, cell) ->
0x4da32 stores the ORDER-TIME kind-1 record at [win+0xab]; place 0x49698
(ordinal>cap refuse / ==cap ADMITTED / same-id-in-slot refuse / filled++ iff
0xff, slot stride 7 byte +0xab), remove 0x496e4 (0xff refuse, dec [rec+0x15e]),
redesign 0x497a8 (cap refuse 0x497da + slot sweep 0x497ec + class-name re-copy
0x49838), recalc 0x49acc (sums gizmo stats over occupied slots), and the
BUILD PRICE 0x394fd's item-0x17 leg -> 0x4a41c on the SAME record: hull table
{70,170,240,410} (obj1 0x687c, 4141-save census) + gizmo Industry (+0x46) over
slots [0,cap) EXCLUSIVE (0x4a3ec). Completion 0x49c14 flips the SAME record
kind 1->3 (0x49cd6) — the design needs no hand-off because nothing moves.
PORT (the record springs into existence at completion, so the queue pair
carries it): PlanetState::pendingDesignSlots[25]/pendingDesignFilled, reset
per-order; placePendingGizmo/removePendingGizmo (0x49698/0x496e4 verbatim,
SHIP-gated — 0x40de0 makes a SHIP record, a queued Farm has no subject);
setPendingHullClass now runs the 0x497da refuse + 0x497ec sweep (S9's
filled=0 premise retired); pendingHullClassFor gates on pendingItem==Ship;
completion hand-off MOVES slots/filled onto ShipInTransit + designName =
class name (0x49838); pendingCostFor gains the Ship leg (hull table + module
Industry — the planitem's 20 is the LAUNCH cost, the vendor's build tick never
used it; MEASURED consequence: default Enormous queue prices 410, seed 2024
completes t410 at IND 1); planetview days estimate uses the same picker
(0x39558 calls 0x394d8 too); ui.cpp designHullClass/designSlotsView/
designNameView resolve orbiter-else-queue-pair and the place/remove/cost/
stat-bars/grid-paint arms all route through it.
TESTS: test_pendingdesign_t631shipinproga2 x5 (fresh-empty + Farm-no-subject;
place/remove law incl. phantom-slot-admitted + cross-slot duplicates +
overwrite-no-double-count; hull-cycle refuse + sweep {0,2,5}->{0,1,2};
hand-off incl. designName; price 70 -> 70+Industry -> phantom free -> Medium
re-sweep prices both). Suite 1023/0 (was 1018). MUTATION 2/2: hand-off line
removed -> only the hand-off test fails; cost leg disabled -> only the price
test fails. Wiring pins moved legitimately (annotated in place): designdays
cap pin, hullclass name-copy count 2->3, tsysscr14 cost-window + planetview
days pin; two ship-build fixtures pick Small (70) so the 400-turn budget
holds under the REAL price — they passed before only on the fake 20.
NAMED RESIDUES (OQ-019 stays open, strict-close): stride-7 per-slot stat
bytes + [rec+0xa8] gizmo-dword identity unmodelled (slot-id + filled only);
no design-RENAME UI (hand-off copies the class name per 0x49838, which is
what 40608/43304 census rows carry anyway); the AI 0x40358 ship-TYPE model
(seam W2(a)) untouched — the port's AI never queues item 23, so the cost leg
moves human queues only, matching the corpus. Law: docs/re/
_wip_t631SHIPINPROG.md S16/S17; ledger OQ-019 entry appended.

LANDED t631-SHIPBUILD2-R2 2026-12-17 (THE SHIP-DESIGN ICON PAD HAS NO DIM/GREY
STATE — THE FACE LAW IS A HOVER TEAL-WELL SWAP, AND THE PORT WAS DRAWING EVERY
TAB'S FACE OFF BY ONE RECORD).
THE USER'S "mostly wrong" icon pad was TWO bugs and one phantom. (1) OFF-BY-ONE:
the port blitted shipdesLib record t+1 for tab t; the vendor maps SHAPEFRAME n
-> record n (WEAPONS SF2->rec2 ... SPECIAL SF8->rec8). windows.txt geometry
forces it (the 70-wide rec3 IS the wide HULL rect 524..593; rec0/rec1 are the
hull-grid empty diamond 0x4e903 / hover frame 0x4e886 — WEAPONS was drawing the
hover diamond, SPECIAL was drawing ENERGY's art, rec8 was never drawn), and the
t253 native 640x480 corpus confirms it pixel-exact: 21/21 inactive tab states
match their SHAPEFRAME record (scripts/t631SHIPBUILD2R2_padcensus.py,
_facecensus.py, _exactmatch.py). (2) THE DIM/GREY PREMISE IS REFUTED: no dimmed
record exists in 8shipdes.shp (F1 census) and none of the 10 design-screen
captures shows one. The real face law: every tab face equals its record EXACTLY
except the tab UNDER THE MOUSE, which re-blits through the palette-TRANSLATION
blitter with slot [pal_base+0xf2]=0x96 — well 242 (12,32,48) renders as 150
(16,69,77) — pixel-exact 7/7 hovered-tab states, residual = the mouse arrow
only (_wellswap.py/_hoverscan.py/_activeidx.py). reopen_game.png (ENERGY
selected, mouse OFF the pad) is pixel-identical to the hovered shot's other
tabs: SELECTION paints NOTHING on the face; the discriminator is hover.
EVIDENCE-ROLE: TRIGGER mouse-over dispatch 0x317d4 (DAT_0007d35e == win+0x41),
hot-paint arm FUN_00031a30 remap blit 0x31a95..0x31ab2 (FUN_0005cf77/0x5cf96,
steady slot restore 0x31aa4), cold arm plain blit 0x31897/0x3189f in
FUN_000317bc; sibling slot 242->0x50 is the t425c TYPE-25 toggle-ON law.
PORT: ui.cpp design-tab leg faceRec = t+2, hover arm blitShapePalSwap(242->150)
when SDL_GetMouseState is in the tab rect, plain blit otherwise; the invented
SDL_RenderDrawRect selection box is REMOVED (no vendor counterpart on the
face). Constants + law in shipdesign.h (kTabWellIdx/kTabWellHoverIdx). Pins
test_tabface_t631shipbuild2r2 x3 (record geometry, game.pal well colours,
wiring), MUTATION-CAUGHT (faceRec t+2->t+1 fails 2 pins), suite 1018/0,
ascendancy builds. docs/re/_wip_t631SHIPBUILD2R2.md F1-F7. NAMED RESIDUE: no
port-side hover screenshot (needs the ~25-min R1W-style build drive; the vendor
law is measured, the port rides the same cached-blit path). OQ-SHIPBUILD2 is
now CLOSED pending user re-review on all four sub-parts (A/R1/R2/R3).

LANDED t631-SHIPBUILD2-R1W 2026-12-17 (THE DRYDOCK VIEWPORT IS WITNESSED ON
SCREEN, PIXEL-EXACT — AND THE WITNESS CAUGHT A PORT BUG: ORDERING A SHIP BY
TILE-CLICK NEVER OPENED THE DESIGN SCREEN).
scripts/t631SHIPBUILD2R1W_witness.py rides the CURRENT build from a new game
(--species 19, Amoroso) to the design screen through VENDOR AFFORDANCES ONLY
(research row clicks, planet popup Build bar, project-list row picks, HULL-tab
clicks — no debug state injection) and screenshots the viewport.
WITNESS RESULT (exit 0, /tmp/r1w_witness/{design-s0,s1,s2}.png + driver.log):
G1 viewport 7,114..321,336 non-empty (100-110 distinct sampled colours);
G2 EXACT — every written pixel equals the dkship19 record decode (record ==
hull class 3/0/1 across two HULL clicks), Python re-implementation of the
port's own shp.cpp decode law + game.pal 6->8: 0 of 70245 written px mismatch
in all three states; G3 selector moves the art (41553 / 27521 px differ);
G4 R3b closure on the CORRECTED window: panel-interior (y430..471,
kShipDesignPanel{7,114,476,472}) neutral-text px = 0 and the phantom grey
(112,112,113) vector-rect strip (y455..471, sub-A 76a62e2e removed it) longest
run = 0 px. The original G4 window (y430..479 x5..125) was INVALID: rows
472..479 are the bottom chrome, which carries ~96 text-ish px on EVERY screen
(fresh map/research/planet grabs all 96) — measuring it would have failed the
vendor's own screen. docs/re/_wip_t631SHIPBUILD2R1.md F11/F12.
PORT BUG FOUND + FIXED (ui.cpp tile-click project leg): shipBuilderArm's
availability argument re-called projectOrderable AFTER orderProject consumed
pendingItem, so the arm predicate was always FALSE on a successful order —
the design screen NEVER opened when you ordered a Ship by clicking the tile
(the row-pick path evaluated availability before ordering and opened fine;
that asymmetry hid the bug from every prior witness). Vendor order is
arm-first: w+0xb0 armed at 0x3b2f0 BEFORE writer 0x38840 lands occupancy at
0x38b1b, so pre-order evaluation is also the vendor-faithful reading. Fix:
armAvail computed before orderProject and reused. Suite 1015/0 after fix.
CHANGELOG line added (player terms). WITNESS PLUMBING (F14): the notice
dialog is kHelpDialogWin {80,120..415,375} filled (8,32,49); detector = rows
y350/358/366 x xs 90..402 step 13 ALL exact — validated 1 positive / 5
negatives (the old tFLEETROW2 EVENTWIN-edge detector misses it; tolerance 24
false-fires on the design screen's (16,16,24) band); multi-notice halts log
ONE "ui cont advance halt" line joined by "@@" (count = 1 + count("@@"));
Escape is the only dismissal and Escape with no modal quits the campaign, so
the detector gates every Escape. Ledger: OQ-SHIPBUILD2 R1 residue CLOSED AT
MEASUREMENT; the row stays OPEN for R2 (icon-pad FACE dim/grey), now NEXT.

LANDED t631-SHIPBUILD2-R1 2026-12-17 (THE SHIP-DESIGN DRYDOCK VIEWPORT IS NOT
A 3D RENDER — IT IS ONE 1:1 BLIT OF A PRE-RENDERED dkshipNN RECORD, AND THE
PORT NOW PAINTS IT. Ledger: OQ-SHIPBUILD2 R1 residue PORTED (on-screen
witness pending -> NEXT). Evidence docs/re/_wip_t631SHIPBUILD2R1.md F1..F9.
F1 THE dkship CODEC DESYNC (shp.md:581) IS VOID: all 21 dkshipNN.shp libs x
4 records walk clean under the existing S16 V/A law AND under the port's own
ShapeLibrary::parse+decode (scripts/t631SHIPBUILD2R1_dkship.py; dims 315x223
bbox-diff). The libs were ALREADY in the repo at extracted/ascend02/data/
(git-tracked since seed). F2 THE RECORDS ARE PRE-RENDERED DRYDOCK VIEWS: four
camera angles of the race hull on scaffolding, rendered offline by the vendor
and blitted — NOT a live 3D pipeline (vision-verified renders
/tmp/dkship00_rec0..3.png; the COSMOSWnd lead in the old NEXT row was a red
herring for this surface). F3 THE BOX IS THE RECORD: backdrop viewport box
7,114..0x141,0x150 (8shipdes.tmp rec0, sub-A F3) == record dims 315x223
inclusive — the record exactly fills the box, nothing clipped.
EVIDENCE-ROLE CHAIN (EVIDENCE-ROLE LAW applied): TRIGGER msg 1 (window open,
handler 0x4dd50 arm 0x4df31) and msg 0x32 (HULL button, arm 0x4de2e) both set
[win+0xc1]=-1; PREDICATE 0x4ea3f cmp [win+0xc1],0/je 0x4eae3; PRESENTATION
0x4ea4c..0x4ead9: clear rect {7,0x72,0x141,0x150} (FUN_0005e940), cache
0x9f10c slot WORD[0x6fd6e+2*owner] (roster-keyed slot law, tSYS2-SHIPART
family), SELECTOR BYTE[design+0xaa] = THE HULL CLASS (0x4eabd/0x4eac5:
mov eax,[design+0xa7]; sar 0x18 — 0xa7+3==0xaa, the very byte hullCycleNext
writes), blit FUN_0005caac dest = rect corner + record bbox, 1:1. The loader
FUN_00023388 sprintfs DATA\DKSHIP%02d.SHP from species row byte +7. F5 the
cycle gates are RESTREE ROWS 19/31 owner-mask bytes (0x74d1c/0x750a0 ==
row base 0x7478b + 75*19/75*31) — EXACTLY the port's hullCycleNext gates; the
earlier "races 3..6 mask" reading is VOID. PORT: ui.cpp loads dkshipLibs[7]
per owner (roster -> dkship%02d.shp, kShipShapeFile fallback) and the
kScreenShipDesign paint leg blits record min(hullClass,count-1) at
(7+rec.left,114+rec.top) AFTER the grid loop (vendor z-order: grid 0x4e7cd,
name strip 0x4e940, viewport 0x4ea3f); design = orbiter else pending build
queue (t631-SHIPINPROG S4/S9); no design -> no blit (vendor debug-aborts on
null design 0x4e717). TRIGGER NOTE: the port repaints wholesale per frame so
the one-shot dirty flag needs no port state. Pins
tests/test_drydock_t631shipbuild2r1.cpp x4 (container law 21x4x315x223
decode-clean, rect constants, selector clamp, record dims); suite 1015/0;
main binary builds. RESIDUES: (a) ON-SCREEN ride-along witness pending (NEXT);
(b) 0x497a8 extra gate word_hi(DAT_0006840+cand*2+2)>=design[+0x15e] NOT in
hullCycleNext — semantics unverified, NOT ported (strict-close; no witnessed
player-visible effect); (c) per-view NAME string (0x78484+view*0x14) lives in
a data-segment table absent from the restored image — named seam, needs a
live capture; (d) R2 icon-pad FACE dim/grey untouched.

LANDED t631-SHIPBUILD2-R3 2026-12-17 (THE SHIP-DESIGN SCREEN'S "MISSING
BOTTOM BUTTON ROW" IS A PHANTOM — THE ORIGINAL HAS NO SUCH ROW, AND THE STRIP
OUR SCREENSHOT SHOWED THERE WAS OUR OWN RETIRED VECTOR RECT. Ledger: OQ-
SHIPBUILD2 R3 CLOSED AS REFUTED AT MEASUREMENT; evidence docs/re/
_wip_t631SHIPBUILD2R3.md F1-F7; route recorded DEAD docs/REFUTED-ROUTES.md
R-SHIPBUILD-R3. NOTHING SHIPPED (no code change — the honest negative IS the
result; strict-close forbids building a row the vendor does not have).
THREE INDEPENDENT NEGATIVES, all measured this iteration:
(1) PIXELS (scripts/t631SHIPBUILD2R3_bandcensus.py row profile + _bandbmp.py
bitmap + _bandcmp.py colour census, on the user's own comparison screenshot,
calibration 821 img px / 640 guest = 1.284375 — the same calibration sub-A
fixed with the SHIPDESSCREEN manifest rect): the assignment's band guest y
445..470 in the ORIGINAL half holds ZERO TEXT PIXELS. The only marks in y434..
470 are the class-0 diamond at (43,453) (already identified by sub-A F1/F2)
and the backdrop FRAME band, which starts at guest y471 (93% of the band's
non-black px are the backdrop fill RGB(12,32,48); rows 472..478 are 640/640
non-black = the solid frame band sub-A decoded from 8shipdes.tmp rec0).
(2) WINDOW MANIFEST (scripts/t631SHIPBUILD2R3_wincensus.py, full 135-record
windows.txt parse): the STATE '1 8' tree is exactly 9 records — SHIPDESSCREEN
7,114..476,472 + GIZLIST 485,86..632,471 + the six rail buttons (WEAPONS/HULL/
DEFENSES/ENGINES/SENSORS/ENERGY/SPECIAL, all y7..76 or x>=485). NO design-
screen record falls below y430, and NO design record carries a TEXTITEM — the
file's 16 TEXTITEM buttons are title/rail/newgame/battle buttons, so the
design rail buttons are SHAPEFRAME art (frames 2..8), never text labels. The
sub-A hypothesis "the census keyed them under another STATE" is dead too: the
whole-file census lists every bottom-band record (SAVE/EXITTODOS STATE '1 0',
COSMOSWnd toggles '3 1 7 13', BatModeWnd '1 16', RESWIN '1 20') and none is in
the design tree.
(3) STRINGS (scripts/t631SHIPBUILD2R3_labelstrings.py + _coblabels.py +
_control_strings.py): SCHEME / DISH / CLEAR / 'LOAD ' / 'SAVE ' / DONE-label
have ZERO hits in game/ascend.exe (587,475 B), work/ascend_payload.bin and
work/ascend_restored.bin (576,643 B each), ascend01.cob (12,385,306 B),
ascend02.cob (60,787,718 B) and extracted/ascend00/static.txt (the vendor's
own 524-line static string table). CONTROL TEST proves the search is not
blind: SHIPDESSCREEN 4 hits (payload 0x83aae/0x84aa8/0x84afb/0x8571b), 'gizmo'
2 (0x850e8/0x859ba), 'load' 10, 'save' 1 — plaintext is readable in the image,
so the zeros are true negatives. ascend00.cob's 15 'Done' hits are all
special-ability confirmation prose in help.txt ("Done.  You have repaired all
your ships."), and its one 'BUILD' is the PLBUILD window NAME.
THE REWRITE-SIDE STRIP, EXPLAINED (scripts/t631SHIPBUILD2R3_rewritestrip.py):
the LEFT half's light strip is ONE contiguous RGB(112,112,113) run at img row
603 = guest x 7.0..474.2 at y ~469.5 — exactly the bottom edge of the tPLN2-5
vector stand-in rect 7,114..476,472 (ui.cpp SDL_RenderDrawRect bottom edge =
y1). The screenshot predates sub-A (png mtime Dec 14, commit 76a62e2e Dec 17),
so it captured the OLD build; current ui.cpp blits 8shipdes.tmp rec0 first and
draws the vector rect only in the count()==0 fallback, and decoded rec0 rows
465..472 are black across x0..470 with the frame band at 473..478 — matching
the original. So the only real defect in that band was already removed by
sub-A; a fresh screenshot under the current build is the remaining witness and
should ride along with R1's screenshot pass, not an iteration of its own.
EVIDENCE-ROLE LAW: no TRIGGER, no PREDICATE, no RESOLVER exists anywhere for
LOAD SCHEME / SAVE SCHEME / BUILD DISH / CLEAR GRID / DONE, so the seam may not
be filled with invented semantics. If the user re-reports a missing button
row, the answer is this measurement, not an implementation.
