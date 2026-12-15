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
updated: 2026-12-15T02:30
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
NEXT t631-SHIPINPROG-B2 (USER-REPORTED, t631 Planet note #5 sub-bug (b) + note
#2): SHIP THE ORBITAL BUILD-CELL PAINT LAW. The LAW IS FULLY MEASURED this
iteration — docs/re/_wip_t631SHIPINPROG.md S10..S14 is the complete spec (read
S14 FIRST — S13's first draft had the clip space wrong and S14 corrects it;
trust S14). Implement in rewrite/src/ui/planetview.{h,cpp} +
ui.cpp (+ vendortext.cpp/ui_internal.h for the flat-pen blitter):
 1. orbitalBlitAnchor(k) = orbitalSlotOrigin(k) + (35,35). The vendor passes
    the SLOT CENTRE as the blit anchor (x accumulator +0x35c seeded X+0x23 at
    0x3c3ad; y = Y-acc + 0x23 at 0x3c6d7/0x3c77c) and blitShapeScaleF already
    applies scale*(L,T) (vendortext.cpp:226-230 mirrors FUN_0005d5a1's corner
    map). The CURRENT ui.cpp:4476-4479 formula o+(70-w*0.5)/2 DOUBLE-CENTRES:
    the sprite centre lands at the slot LEFT EDGE, off by w_scaled/2 (~20 px
    class 0, ~39 px class 3 = the user's "drawn in the wrong place", worst for
    Enormous). FIX = pass (o.x+35, o.y+35) for the ship arm AND the ghost arm
    (ui.cpp 4504-4512); the planitem arm's top-left centring stays (pixel-
    identical to the anchor law for anchor-centred planitem bboxes, t254
    witness — do not touch it).
 2. orbitalBuildProgressPx(camp,star,k): -1 unless pendingCell==surfaceCells+k
    && pendingItem>=0 (vendor gate 0x3c649 WORD[PL+0x52]==cell); else
    p = buildAccFor(star)*70 / pendingCostFor(star) (idiv truncation, clamp
    0..70). 0x3c653 imul 0x46 / 0x3c67a idiv ebx.
 3. BUILD-CELL PAINT (p>=0): FIRST blit the GHOST = full sprite flat-pen at
    the anchor (pen 242, 150 when hovered — 0x3c687..0x3c694; implement as a
    blitShapeFlatPen sibling of blitShapePalRamp in vendortext.cpp: every
    non-transparent source px renders as chromePaletteArgb(pen); cache key
    mode 4 = pen); THEN the REAL sprite at the SAME anchor under
    SDL_RenderSetClipRect {o.x, o.y+70-p, 70, p}. Non-build cells: single
    blit at the anchor, no clip, no ghost. Applies to SHIP AND STRUCTURE
    alike (same code path 0x3c649; ghost scale = the same esi: 0x8000 ship,
    0x10000 structure) — this also closes t631 Planet note #2 (missing
    greyed-out outline for queued structures).
 4. PIN: new test file test_buildpaint_t631shipinprog.cpp — law-level asserts
    on orbitalBlitAnchor (centre for all 10 slots), orbitalBuildProgressPx
    (0 before acc, p=acc*70/cost mid-build, clamp at cost, -1 for non-build
    cells incl. completed ACTIVE cells), and the anchor/clip composition as
    pure arithmetic (no SDL needed). Mutation-check per the loop law.
DO NOT RE-DERIVE: the anchor law, the 0x394d8 (cost picker) / 0x76e30 (flat
pen-table fill) roles, the class law (tORBIT-CELL-C), the order-time cell law
(tORBIT-CELL-B F6/F6b), the popup gate (test_create_colony_t631 P9), the
mid-build class arm (shipped, test_pendinghull_t631shipinprog.cpp). Named seam
NOT ported (do not chase): hover-grey of the REAL sprite through table 21
(0x3c756 install; tSELGREY F12 partial-grey map). CHANGELOG line required
(player terms). Sized ~25 probes.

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
(t631-SHIPINPROG-A2) THE MID-BUILD DESIGN GRID (sub-bug (a)'s named residue,
    OQ-019-owned): the HULL button now sets the hull a queued ship is born
    with, but the design GRID still cannot be filled while a ship is under
    construction — designHullClass() (ui.cpp ~1054) resolves through the
    STAR'S ORBITER, which does not exist until completion, so it returns -1
    and hullGridPick is inert. The vendor binds the design window to the
    ORDER-TIME kind-1 record (0x3b837 get/create -> 0x3b860 0x39760(planet,
    cell) -> 0x4da32 stores it at [win+0xab]), so its grid is always live.
    Needs the per-ship design record OQ-019 owns (designSlots + gizmo
    inventory on the queue), not just the class byte. Cited chain: docs/re/
    _wip_t631SHIPINPROG.md S4/S9; docs/OPEN-QUESTIONS.md OQ-019
    t631-SHIPINPROG 2026-12-15 entry.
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

LANDED t631-SHIPINPROG-B-LAW 2026-12-15 (THE ORBITAL BUILD-CELL PAINT LAW IS
MEASURED — anchor, ghost, and progress-clip; the paint FIX is the next task).
Full evidence: docs/re/_wip_t631SHIPINPROG.md S10..S14; the OPEN-QUESTIONS
t631-SHIPINPROG row's anchor clause is CLOSED AT MEASUREMENT (row stays open
for its design-grid halves). WHAT WAS PROVEN, no live RAM needed: 0x394d8 =
COST PICKER (cell item byte -> cost table; item 0x17 -> 0x396cc record ->
0x4a41c design sum; geometry role NIL); 0x76e30 = 256-byte FLAT PEN TABLE FILL
installed into sticky ds:0x8308 by 0x5cf77 (tSELGREY F11 re-confirmed). ANCHOR
LAW (FUN_0003b96c loop 2 + FUN_0005d5a1 decompile): anchor = SLOT ORIGIN +
(35,35), dest = clipTop + param + scale*(L,T) with the clip origin added back
into the corners (clip-relative params, S14). BUILD-CELL LAW (gate 0x3c649
WORD[PL+0x52]==cell): blit #1 = full sprite through the flat pen table (242,
150 hovered) = SILHOUETTE at the anchor; blit #2 = the real sprite at the SAME
anchor through a surface copy with clip TOP patched to Y_slot+70-p, p =
WORD[PL+0x50]*70/cost — clip origin and p-term cancel, so the ship stays
centred and only the BOTTOM p PIXELS of the 70 px slot show; the ghost shows
the rest. THE PORT DEFECT: ui.cpp double-centres (passes o+(70-w*0.5)/2 to an
anchor-convention blitter -> centre lands at the slot LEFT EDGE, off by
w_scaled/2, worst for Enormous = the user's "wrong place") AND paints no
ghost/no progress clip (the same missing law = t631 Planet note #2, the
missing greyed-out structure outline; the ghost is full-scale for structures).
The user's t631 comparison screenshot confirms the vendor shows a grey ghost +
partial hull, not a full-colour ship. EVIDENCE-ROLE TAGS: TRIGGER paint loop +
PREDICATE 0x3c649 cited; the blits are PRESENTATION — no state mutation
ported. Named seam NOT ported: hover-grey through table 21 (0x3c756, tSELGREY
F12). No code shipped this iteration (budget); the fix spec is the NEXT ACTION
row, sized ~25 probes. Gate green, ledger audit OK.
LANDED t631-SHIPINPROG 2026-12-15 (A SHIP UNDER CONSTRUCTION NOW SHOWS THE
HULL YOU CHOSE, AND ITS POPUP OFFERS THE TWO BUTTONS THE ORIGINAL OFFERS —
sub-bugs (a) and (c) of the Planet-5 report shipped; sub-bug (b) is NEXT
ACTION). Full evidence: docs/re/_wip_t631SHIPINPROG.md sections S1..S9.
WHAT SHIPPED (rewrite/src, suite 957 tests / 0 failed, 3 mutants each killed
by exactly the pin that claims the behaviour):
(c) THE POPUP BRANCH GATE WAS ONE READ SHORT OF THE VENDOR'S. The vendor's
ship-cell branch tests TWO words of the slot: BYTE1 == 0x17 (the OCCUPANCY
byte the ORDER writes at 0x38b1b) at 0x3d3c5, THEN WORD[cell+0x2] bit0 (the
ACTIVE bit, set only at completion 0x3917a) at 0x3d3e7/0x3d3ee/0x3d3f5, and
`je 0x3d506` sends a NOT-ACTIVE cell to the shared tail. So a ship build still
UNDER CONSTRUCTION is offered NEITHER 55 Leave Orbit (0x3d49a) NOR 56 Refit
(0x3d4a5): it gets the tail's 53 Abandon (byte1 != 5) then 51 Cancel (0x3d591)
— THE VENDOR'S MID-BUILD SHIP POPUP IS EXACTLY [Abandon, Cancel]. The port
keyed the branch on cellItemOccupied (ACTIVE UNION the pending pair) alone, so
a queued ship cell offered Leave Orbit and Refit whose legs resolve the cell's
ship record through orbitalShipForCell — which is -1 mid-build, because the
port creates ShipInTransit only at completion — and both refused silently. The
ONE button that works there (Abandon -> abandonCell's INACTIVE leg 0x38a05
free-byte1 + 0x38a13/0x38a19/0x38a1f +0x52/+0x54 := 0xffff/0xff, already
ported at campaign.cpp:2473-2478) sat under two dead ones: that IS the user's
"unable to ship project in progress". TRIGGER IS CITED (button 53, msg-0x35
handler 0x3d84c) so no EVIDENCE-ROLE BLOCKED marker was needed. FIX:
popupButtonIds' branch is `cellItem == 0x17 && cellActive` (planetwin.h/.cpp,
new 4th arg defaulting true so every existing caller's answer is unchanged)
and the tail is now an unconditional else so a queued ship reaches 53/51 like
0x3d506; the ui.cpp call site passes cellItemAt(star,cell) >= 0 as bit0. PIN
test_create_colony_t631.cpp P9 queued_ship_cell_offers_only_abandon_and_cancel
(order a Ship into a ring cell -> byte1 view == Ship AND bit0 view < 0 -> the
popup is exactly [Abandon, Cancel], no Leave Orbit/Refit/Automate -> Abandon
CLEARS the queue pair -> control: the completed ACTIVE cell offers Leave Orbit
again). MUTATION: deleting `&& cellActive` fails EXACTLY 4 assertions
(525/526/527/529) and nothing else in the 957-test suite.
(a) THE MID-BUILD HULL CLASS IS NOW THE QUEUE'S, AND THE SHIP IS BORN WITH IT.
The vendor has no queue-pair-as-design: it CREATES THE SHIP RECORD AT ORDER
TIME (0x3f84b -> 0x40de0 get/create, kind BYTE[+0x58] := 1 at 0x40e9c, the
ring-slot marker stamped 0x3f87b -> 0x39760; 440/440 kind-1 records carry it)
and BINDS THE DESIGN WINDOW TO IT (open path 0x3b837 get/create -> 0x3b860
0x39760(planet, cell) -> 0x4da32 stores the record at [win+0xab]), so HULL
(msg 50 -> 0x4de1a -> 0x4e63c, gates class 2 restree row 19 ds:0x74d1c /
class 3 row 31 ds:0x750a0, domain assert 0x49540 `cmp dl,4`) -> 0x497a8 ->
0x4953a `mov [rec+0xaa],dl` mutates the MID-BUILD record and the orbital paint
arm 0x3c968 `movsx ax,BYTE [esi+0xaa]` reads that SAME byte off
0x396cc(cell): TRIGGER -> PREDICATE -> RESOLVER -> PRESENTATION on one kind-1
record, i.e. the vendor draws the class the PLAYER chose. The port's paint arm
carried the LITERAL 3 on the reasoning "the port's AI never queues item 23",
which tORBIT-CELL-C C3 already made stale for the human (human kind-1 records
span {1,2,3} = 5643/627/5445, so a constant is wrong for ~40% of them), and
designOrbiterIdx() returned -1 for a star with no orbiter yet, so the HULL
button did NOTHING for a ship still building. PORT (one state field, four
edits): PlanetState::pendingHullClass (campaign.h, default 3, reset to 3 by
orderProject so a class chosen for a CANCELLED project cannot leak forward);
Campaign::pendingHullClassFor/setPendingHullClass (domain-checked 0..3 per
0x49540, refuses with nothing queued); ui.cpp HULL button gains an else-if arm
that runs the SAME hullCycleNext gates over the queue's class when the star has
no orbiter (filled = 0: the 0x497da capacity refuse cannot fire on a record
that does not exist yet); the paint arm reads pendingHullClassFor instead of
3; the completion tail hands the queue's class to the new ShipInTransit (the
vendor needs no hand-off — 0x49c14 flips the SAME record's kind 1->3 at 0x49cd6
without touching +0xaa — so without this a Large the player chose would
silently become Enormous at completion). PINS test_pendinghull_t631shipinprog
.cpp x5 (order-time default 3; setter domain + refusal-with-no-queue +
hullCycleNext 1->2 through the row-19/31 gates; -1 with nothing queued; THE
HAND-OFF choose class 1 -> build to completion -> the born ship's hullClass ==
1; no leak into the next order after Abandon). MUTATIONS: completion tail back
to the literal 3 -> exactly 1 failure (test_pendinghull:203); orderProject's
reset removed -> exactly 1 failure (test_pendinghull:224).
UNVERIFIED RESIDUE, STATED NOT FILLED: the class the vendor STAMPS at human
ORDER time is unmeasured (C3 measured the OUTCOME distribution 534 class-3 /
20 class-1 of 554 kind-1 records, not the stamp); 3 is both the mode and the
port's pre-change completion value, so the order-time default changes nothing
observable and only the HULL button moves it — that leg is fully cited above.
The design GRID still cannot be filled mid-build (designHullClass resolves
through the star's orbiter; OQ-019's per-ship design record owns it) — queued
as t631-SHIPINPROG-A2.
SUB-BUG (b) IS OPEN AND IS THE NEXT ACTION: the measured asymmetry is in
_wip_t631SHIPINPROG.md S7 — every smship class bbox is ANCHOR-CENTRED (smship00
class0 L-39/T-20/81x51 .. class3 L-78/T-49/157x90, read with the repo's own
tA1 dims law), so the vendor's dest = anchor + scale*(L,T) lands all four
classes on ONE anchor while the port centres the SCALED bitmap in the 70 px
slot (a class-dependent ~19 px offset), and class 3 at the half scale 0x8000
(0x3c632) is 78 px WIDER THAN THE SLOT — the "apparently enormous" half of the
report. The vendor's ANCHOR expression in the paint producer 0x3c614..0x3c790
is NOT yet cited (0x394d8 with ecx = slot*70 / ebx = 0xff at 0x3c669, the
fixed-point 0x76e30 call at 0x3c6a1 with al = 0x96-vs-0xf2 selected at
0x3c687..0x3c694, and the 0x3c717 eax+0x46-edi recompute); the t254 centring
witness is a PLANITEM law and does NOT transfer to the ship arm.
LEDGER: OQ-019 touched, CLOSES NONE (strict-close) — the entry in
docs/OPEN-QUESTIONS.md names what is now cited and what stays open.

LANDED t631-COLONIZE-EXEC 2026-12-14 (COLONIZATION IS NOW A PLAYER COMMAND,
NOT AN ARRIVAL SIDE EFFECT — the D46 violation from commit d665f08f is closed
and the ship-cell popup exists). Full evidence:
docs/re/_wip_t631COLONIZE.md sections "THE COMMIT LEG FULLY DECODED", "PORT
IMPLEMENTATION PLAN", "EXECUTION", "MUTATION TESTING".
WHAT SHIPPED (rewrite/src, suite 951/0):
- Arrival LANDS ONLY. The human arrival auto-claim block (owner_ store +
  seedColonyBaseColony + "colonised" event) is DELETED from the ordered-arrival
  loop; arrival now binds orbitCell to the first FREE ring cell (0x39810
  landing law) and pushes the item-23 entry, claiming nothing. The AI AGGREGATE
  branch keeps its claim (chooser 0x4105c = launch-implied; D46 targets the
  human trigger only).
- createColony() = commit leg 0x3aff0 in the vendor's ORDER: colonizer lookup
  0x3b01a, consume ONE 0x47 gizmo 0x3b02c (leg 0x496e4) BEFORE the unowned
  guard 0x3b052 (so a refused commit still spends the colonizer — vendor order
  kept deliberately), owner store 0x3b09c, star visibility 0x3b0a3, pop := 2
  0x3b0a6, Colony Base at the CLICKED cell 0x3b0c3 (no drawCbCell RNG — that
  picker belongs to the AI arrival path), "colonised" event 0x3b0d6.
  Gizmo indices MEASURED from extracted/ascend00/gizmos.txt: Colonizer = 71 =
  0x47, Invasion Module = 73 = 0x49.
- SHIP-CELL POPUP BUILDER ported (planetwin.cpp cellItem == 0x17, vendor
  0x3d3e6..0x3d503) via a new ShipPopupFacts struct: 52 Create Colony iff
  colonizer aboard AND planet unowned; 57 Invade iff invasion module aboard
  AND owned by ANOTHER player; 55 Leave Orbit always; 56 Refit iff an ACTIVE
  Orbital Docks cell; shared tail 53 + 51; Automate NEVER on a ship cell
  (checker rule F 0x385a0).
- TRIGGER wired: Create Colony ARMS (planetPick = item 5, the vendor's arm-not-
  commit shape 0x3d828 -> 0x3b5cb) and the pick-tile leg routes item 5 to
  createColony BEFORE the generic orderProject leg. Leave Orbit + Refit share
  the 0x3d8b0 twin. Invade is an honest named-residue no-op (confirm-dialog
  resolution 0x3d93d unrecovered; NOT silently mapped onto the aggregate
  invasion chooser).
- input_surface_audit --bumped: DEAD AFFORDANCES 4 -> 0 (all four kPb* now
  derived AND emitted). UNACCOUNTED window records still 0.
THE DEFECT THE MUTATIONS EXPOSED (not in the plan, fixed): the aggregate claim
loop claimed for ANY unordered record in fleet_ including a HUMAN one, then
erased it. Nothing could previously put a human ship in fleet_ unordered (the
launch loop skips kPlayer at campaign.cpp:3017 and shipLeaveOrbit was only
reachable via issueShipOrder, which re-stamps orderTarget). The NEW Leave Orbit
button calls shipLeaveOrbit directly — so pressing it would have handed the
player a free COLONY at the star it orbited AND deleted the ship: the D46 bug
returning through a second door. Fixed with the HOLD law (FUN_00040178
0x401ae cmp owner,player / 0x401b0 jne chooser 0x402c4 / 0x401c4-0x401c8
order := 0 HOLD; autoplay flag ds:0x10ba4 == 0 in 317/317 saves) applied to
BOTH the claim and the erase.
STALE PIN CORRECTED: player_arrival_claim_still_works_t631
(test_freeplanet_t631.cpp P3) asserted "a player ship fed to fleet_ still
claims" — the SAME misreading as d665f08f, written in the t631-FREEPLANET
iteration and the reason mutation M2 initially survived. Now
player_ship_holds_and_never_claims_t631, pinning HOLD plus the AI's unchanged
aggregate claim.
MUTATION VERIFICATION, 5/5 killed by named tests, tree restored after each:
M1 gizmo consume removed -> 4 failures; M2 arrival auto-claim restored -> 3;
M3 HOLD guard removed -> player_ship_holds_and_never_claims_t631; M4 HOLD-ship
erase guard removed -> same test's fleet().size() pin; M5 Create Colony offered
unconditionally -> 14 failures.
LESSON (general, keep): mutation-testing the NEW laws re-tested an OLD
assumption in a neighbouring file and found a second route to the same bug
class. When a new affordance makes a previously-UNREACHABLE state reachable,
grep every consumer of that state for behaviour the old reachability was
silently protecting.
NOT CLOSED (strict-close): OQ-019 stays OPEN — this iteration cited the gizmo
INDEX (0x47/0x49) and the CONSUME site (0x3b02c) only; the per-ship gizmo
INVENTORY representation, the per-slot gizmo icon record, and the per-ship
select/destination widget residue are all untouched. Named seams left open in
this feature: the Invade confirm resolution 0x3d93d, Refit's designer-open
relay, and the +0x67 day stamp at 0x3b0b3 (Surface-Mega-Shield chain
unmodelled). Suite 951/0, gate green.

LANDED t631-COLONIZE-EVIDENCE 2026-12-14 (THE HUMAN COLONIZE CHAIN IS FULLY
MAPPED — the Create-Colony TRIGGER->PREDICATE->RESOLVER chain is now cited
end to end; the port fix itself is the NEXT ACTION above, so the D46
violation is NOT yet fixed). Proven this iteration (all objdump on
work/ascend_restored.bin, banked docs/re/_wip_t631COLONIZE.md):
* SHIP-POPUP BUILDER 0x3d3e6..0x3d503 decoded: cell byte1==0x17+word2&1 gate;
  52 Create Colony iff gizmo 0x47 aboard (0x49768 transport predicate) AND
  planet +0x57 == 0xff unowned; 57 Invade iff gizmo 0x49 aboard AND owner !=
  0xff AND owner != local player; 55 Leave Orbit unconditional in the ship
  branch; 56 Refit iff ACTIVE Orbital Docks (0x3958c(24) + word2&1 + owner);
  shared tail 53 (item!=5) + 51; Automate never on ship cells (rule F
  0x385a0). LeaveOrbit+Refit SHARE handler 0x3d8b0 (0x396cc resolve +
  0x39894 leave fn); Refit's designer relay unrecovered (named seam).
* COMMIT LEG 0x3aff0 decoded (TRIGGER: cell click while window +0xab == 5
  armed by button 52's parent msg 0x32 param 0xc, arm 0x3b5cb keeps the
  popup's ship cell at popup-widget +0xab — the two +0xab offsets are
  DIFFERENT records, the widget-union paradox is resolved): PREDICATE
  colonizer 0x3b01a -> RESOLVER consume gizmo 0x496e4 at 0x3b02c BEFORE
  anything -> unowned guard 0x3b052 -> owner store 0x3b09c -> visibility
  0x3b0a3 -> pop:=2 0x3b0a6 -> Colony Base at the CLICKED cell 0x3b0c3
  (activator 0x38840 mode 0; NO RNG picker — the picker is AI-arrival-only)
  -> Colony Report 0x3b0d6 (help.txt:3032).
* GIZMO INDICES MEASURED against the loaded file (nameNumRecords parse, 76
  records): Colonizer = 71 = 0x47, Invasion Module = 73 = 0x49 — the vendor
  popup immediates are exactly the loaded designSlots indices.
* DEAD AFFORDANCES re-measured at baseline 4 (kPbCreateColony/kPbInvade/
  kPbLeaveOrbit/kPbRefit) — all four now DERIVED; the EXEC iteration emits
  them and bumps the baseline to 0.
NO rewrite/src edits were made this iteration (budget); the tree carries
only the bank file. The t631-COLONIZE violation from commit d665f08f
(arrival auto-claim) SHIPS UNTIL t631-COLONIZE-EXEC lands.

LANDED t631-POPUPART 2026-12-14 (COMPLETION POPUPS NOW SHOW THEIR ART AND
THE FREE-POP LINE — the user's "popup shows only text" defect closed at
measurement + ported; law docs/re/_wip_t631POPUPART.md W1..W12). THE VENDOR
LAW: the EVENTWIN filler FUN_0002ab04 sprintf's help.txt eventNN into a
records block (loader 0x34148, records at win+0xc95 stride 0x1b: rec0 TYPE 1
text, rec1/rec2 TYPE 0 shape lines from help.txt `shape lib rec x y`), then a
26-entry TOPIC TABLE (file 0x2aa9c — the jumptable Ghidra truncates) picks a
handler that OVERWRITES the shape records' lib/rec fields and formats the
text. Topic 1 (event01, construction complete) handler 0x2acfa: text args
(planitem name [0x73e40+45*BYTE[rec+6]+0xa], planet name +0x24, planet name,
WORD[+0x42]-WORD[+0x4c] FREE POP — formatted UNCONDITIONALLY, the t245 "line
one only" vision note is REFUTED by the handler bytes); records[1] =
(0x1e=30 planitem.shp, item id) 0x2ad3f/0x2ad4c; records[2] = (0x1d=29
planets.shp, 5*WORD[p+0x16]+WORD[p+0x14]) 0x2adcc/0x2ade3 — the
tSYS2-DETAIL planet-selector law re-derived independently. The
win+0xccc/0xcce "mystery pair" IS records[2] (0xc95+0x36), no separate
reader needed. SLOT-ID LAW 3-ways: ds:0x6fd44+2i == i identity (save 58.sav
scan), slot 37 = help.shp live-RAM (tPF5-A), gwshare.txt .shp line order 0-
based (planets 29, planitem 30, restree 31). help.txt event01 shape lines
(80,50)/(240,60) are INSET-rect (win+10) offsets; painter 0x34a04 TYPE-0 arm
0x34c00 blits rect-origin + rec x/y + record bbox (0x5cb61). WITNESS
PIXEL-MEASURED (right half = original; frame guest y 120.5/422-426 matches
kHelpDialogWin; project-art blob centre guest (171,192) == inset+80,50;
planet right of it; both above the two text lines; capture layer-scale skew
named W12). PORT: CampaignEvent gains topic=1 + item fields
(campaign.h:336/343); campaign.cpp:1866 event01 text now carries the '@@'
second paragraph with free pop = pop-usedPopFor at push time (display-time
formatting residue NAMED W11b); ui.cpp notice modal blits planitem rec=item
at (nw.x0+90+L, nw.y0+60+T) and planets rec=5*terr+size at
(nw.x0+250+L, nw.y0+70+T) after the text (record order). planitem.shp
MEASURED: 40 records, rec index == item id (33x33, rec23 Ship 34x28).
PINS: events_completion_carries_topic_item_freepop_t631POPUPART (topic,
item, '@@' para, post-tick free-pop count); suite 943/0. NOT DONE (named):
the topic-0/17/18 handlers' art (restree tech art, smship hull art) ride the
same records[1] mechanism — future rows t631-POPUPTEXT/t631-RSART can reuse
it; the witness art-layer scale skew (~2x art vs 1.28x frame) is capture
skew, code law (native-scale 0x5caac blit) stands.

LANDED t631-SHIPORDER 2026-12-14 (HUMAN SHIPS NOW MOVE ON ORDERS — the port
had NO path that moved a human ship since t631-FREEPLANET removed the illegal
auto-launch; colonisation was impossible for the player. PORTED (docs/re/
_wip_t631SHIPORDER.md L1..L9 law set from ships.md S11/S16 + the vendor order
record [rec+0x5d]/[rec+0x5e]): ShipInTransit.orderTarget (final focus, -1 =
no order); Campaign::issueShipOrder(owner, fleetIdx, orbiterIdx, targetStar)
keyed on the fleetRows() pair — refusals for unknown row / foreign owner /
bad star / target==current / no lane path (labelled divergence: the vendor
asserts on unreachable, the port refuses); an orbiter FIRST leaves orbit via
the cited cell-keyed shipLeaveOrbit (0x22127 kind 3->4 + 0x49de0 free) then
joins the transit vector; NO range reject at issue (S11 scale status).
Campaign::laneHops/laneHopFrom(from,to,owner): BFS hop-count / strict-gradient
next-hop over the lane graph, SA_BlockStarLanes-filtered (port analog of the
DAT_00045beb grid + 0x41b03 gradient test). Campaign::shipOrderMarchPhase in
advance() between researchPhase and firstContactPhase: ONE lane hop per turn
toward the focus (S11 one-hop cadence + S16 T4 one-sub-turn-per-day);
arrival waits one boundary at the focus exactly like the aggregate model's
pinned shape, so firstContactPhase notifies the entered system the same turn
(vendor contact-at-endpoint FUN_0004a74c 0x4a8c2). expansionPhase gained the
ORDERED-ARRIVAL BLOCK ahead of the aggregate claim loop: unowned arrival +
shipCarriesColonizer (gizmo cidx 0x47 in designSlots — measured from
extracted/ascend00/gizmos.txt: records 76, Colonizer cidx 71=0x47, Invasion
Module 73=0x49) claims via the 0x41cf9 trio (owner store 0x41d64 +
seedColonyBaseColony 0x41d5e/0x41d7b) and LANDS into orbiters_; unowned
WITHOUT colonizer lands and claims NOTHING (user General-4 negative law);
owned lands without capture (FUN_00039a00 invasion out of scope, named
residue). The aggregate loop's fleet_.clear() became erase-if-unordered so
mid-march ordered ships survive the turn (M3 mutation: restoring clear()
fails P3). UI: fleet-row select + map star click issues the order (LABELLED
PORT CHOICE — the vendor click road is unreachable-by-capture, ships.md
S49/S51/S53; refusal falls through to the t410 system-view entry law); the
fleet-row LOCATION column shows the order FOCUS + ETA for ordered rows.
PINS test_shiporder_t631.cpp x6 (P1 colonizer marches+claims+lands; P2 no
colonizer lands-no-claim; P3 exactly one lane per turn; P4 refusals move
nothing; P5 orbiter order frees its build cell — also breaks the existing
orbitcell pin when the leg is cut; P6 aggregate AI leg untouched, no
aggregate ship ever carries an orderTarget); MUTATION-VERIFIED 4/4, md5
e83578c664650775073b0b0a16932125 restored identical after each (M1 gate
removed->P2 fails, M2 jump-to-focus->P3 fails, M3 mid-march clear->P3 fails,
M4 cell-free disabled->P5+orbitcell fail; a 5th crude mutation segfaulted —
crash-catch noted, not counted). SUITE 942/0 (933 baseline + 3 popupframe +
6 new). FIXTURE LAW LEARNED: Campaign construction assigns HOME STARS via
pickHomeStars (seed 4243 n=5 owners 0/-1/1/2/-1) — a march-target fixture
must force its target unowned AFTER construction or the claim correctly
refuses. NAMED RESIDUES (row stays open): vendor click road unrecovered
(port affordance is labelled); per-ship power budget (+0x88) unmodelled —
one hop/turn is the cadence ceiling, no fuel exhaustion; invasion of
inhabited worlds out of scope; vendor no-landing scatter RNG jitter has no
port analog; fleet-row ETA "1+remaining hops" is a labelled derivation
(vendor 0x50fd4 needs per-ship pos/speed the port lacks).

LANDED t631-POPUPFRAME 2026-12-14 (POPUPS NOW WEAR THEIR FRAMES — the vendor
frame-draw law for the three frameless popups DERIVED FROM BYTES and ported):
generic dialog paint slot 0x34a04 (EVENTWIN paint 0x2b3b4 = bare jmp 0x34a04;
ABILITYWIN 0x37cf8 calls it first) = FILL rect(win+4) palette 0xf2 (0x34a13
call 0x5e940) THEN frame blit gated word[win+0x18] != -1: lib = word[0x6fd44
+ 2*lo] (slot-37 remap is the IDENTITY: 0x6fd44+2*37 == 0x6fd8e == 37 ==
data\\help.shp, saves-verified), rec = hiword[win+0x1c] (composer 0x34148 sets
[+0x18]=37/[+0x1e]=0 before the rect write), 0x1fc34 join -> 0x5caac blit AT
the window origin offset (0,0). So EVENT/ABILITY/HELP dialogs all frame with
help.shp k0 (335x255 = the 80,120..415,375 runtime rect minus 1, tPF5-A
parity) — the tEVENTBTN witness frame lines 80.5/408.5 x 120.5/369.5 ARE
this blit's edges. THE PROJECT-POPUP CLASS IS DIFFERENT: PLANLIST is the
TYPE-10 listbox class (paint slot 0x32950, class table imm 0x5c70 read live
from save +0xa7) which draws NO shape — fill byte[win+0xc5] then FOUR 1-px
EDGE LINES colour byte[win+0xc4] fn 0x5bf71 at the rect edges; witness
measured: 2-tone bevel at EXACTLY windows.txt PLANLIST rect 120,120..520,420
(light (116,102,88) on-edge, dark (67,58,49) one px outside); byte 0x31 ->
game.pal (36,56,60) does NOT reproduce the tan (palette-bank residue NAMED,
port paints the measured witness colours). PORT (ui.cpp x3): notice dialog +
ability modal now fill 0xf2=(12,32,48) + blitShape(indPopupFrameLib,0) at the
runtime rect (fill-before-frame vendor order); project popup's invented
(150,130,110) stroke REPLACED by the measured 2-tone bevel at
kProjectListRect. Pins tests/test_popupframe_t631.cpp x3, MUTATION 3/3
CAUGHT, suite 933->936/0, gate green. SHAPEFRAME -1 on these windows means
"frame from the SLOT, not the file" (tPF5-A A7 re-confirmed); listbox.shp has
NO frame-sized record (4 recs 24x24/14x14) so PLANLIST SHAPEFRAME 7 is not a
paint-path shape index — TYPE-10 draws no shape at all. Law banked docs/re/
_wip_t631POPUPFRAME.md W1..W10. RESIDUES named: 0x31->tan palette-bank
mapping; PLANLIST interior shows planet through (vendor 0xf2 fill overpainted
by per-frame planet redraw; port keeps dim fill); ability race-art blits
0x37d04..0x37d65 out of scope (t631-POPUPART kin).

LANDED t631FREEPLANET 2026-12-14 (RESEARCH NO LONGER HANDS THE PLAYER FREE
PLANETS — THE VENDOR'S HUMAN-SHIP HOLD GATE 0x401b0/0x401be IS THE LAW; THE
PORT'S expansionPhase LAUNCH LOOP ITERATED kPlayer AND GRANTED ADJACENT
SYSTEMS TWO TURNS AFTER A DRIVE-TECH COMPLETION).
WHAT WAS ASKED: user defect General-4 (scratchpad/t631-build-notes.txt) — two
free planets adjacent to home right after Advanced Chemistry / Spacetime
Surfing completed; user law: ownership changes ONLY by colonizer arrival or
invasion, never by research.
ROOT CAUSE (port): the ONLY ownership writers are pickHomeStars (setup),
expansionPhase ARRIVAL claim (campaign.cpp:2682), and invasion capture
(campaign.cpp:3657) — researchPhase writes NONE (the orchestrator lead held;
suspect (c) restree grant-fields is DEAD: OQ-013 closed the record as
name/cost/prereq/child-slots, no effect field). The bug is the LAUNCH loop
campaign.cpp:2712 `for (o = 0; o < owners; ++o)` ITERATING kPlayer: completing
the tech that flips driveHopsFor(0) 0->1 (gizmos.txt "Ion^Banger" cat 2 level
4, resReq restree row 10 = Advanced^Chemistry; "Star^Lane^Drive" level 1 gated
by row 3 Spacetime^Surfing — BOTH techs the user named, matching both reports)
made the sim synthesise player coloniser launches from the player's shipyard
stars; the arrival claim granted them. REPRODUCED headless seed 7: [t343]
owner 4 researched Advanced Chemistry -> [t344]/[t345] colonised Bodkin +
Nougat (an AI owner there — the vendor auto-orders AI; the HUMAN leg is the
bug; the user's own pair followed the same techs as owner 0).
VENDOR LAW MEASURED (work/ascend_restored.bin via scripts/t442_disasm.py,
FUN_00040178 verbatim): the per-ship auto-order pass FORCES the local player's
idle ships to HOLD — owner word [rec+0x54]>>16 vs player race byte ds:0x7458e
(0x401ae cmp / 0x401b0 jne), autoplay/netplay flag ds:0x10ba4 (0x401bc/0x401be,
MEASURED 0 in 317/317 banked saves — abilities.md:35), then order byte
[rec+0x5d] := 0 + target [rec+0x5e] := 0 (0x401c4/0x401c8). The colonise
chooser FUN_0x4105c (ships.md §11 AUTO-ORDER LAW) is reachable ONLY for a
non-player owner or autoplay. Ownership changes ONLY at transport ARRIVAL
(owner store 0x41d64, tSYSSCR-17) or conquest — the user's law IS the vendor
law.
FIX: `if (o == kPlayer) continue;` at the launch loop head with the citation
(campaign.cpp:2743 region); AI leg untouched (auto-order is the vendor's own
for AI; BFS-vs-argmax divergence stays DIVERGENT BY DESIGN, ai-dossier #8);
arrival claim stays owner-agnostic (a future player ORDER path feeds it — the
port has NO human order path at all, queued as t631-SHIPORDER).
VERIFIED: pins test_freeplanet_t631.cpp x3 (P1 full-tech player + yard +
industry: hops gate provably OPEN yet zero player colonisation in 20 turns;
P2 AI leg still colonises; P3 player arrival-claim still works via
setFleetForTest). MUTATION 1/1 CAUGHT (gate line deleted: P1 fails 2 CHECKS;
md5 36fae217f34a1b107f52f54ac2ecc331 restored identical). Suite 933/0. Seed-7
420t post-fix: ZERO "owner 0 colonised" lines. BLAST RADIUS: gate 3l seed
2024 --player-war-at 50 still resolves, Extinct t404 (was t405 — one-turn
pacing drift, victory type unchanged); PLAYTHROUGH.md regenerated from fresh
runs. docs/re/_wip_t631FREEPLANET.md F1-F6.
LEDGER: no OQ row owns this defect (playtest-8 General-4 lives in the STATE
queue); open=[OQ-016, OQ-019] unchanged — honest negative per strict-close.
NEXT: t631-POPUPFRAME (promoted; the tEVENTBTN runtime-rect law 0x33f40
80,120-415,375 is banked and reusable for the frame-draw leg).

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
