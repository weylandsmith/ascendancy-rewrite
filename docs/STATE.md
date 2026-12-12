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
updated: 2026-12-11T20:30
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
  NEXT tORBIT-CELL-B — PORT THE ORDER-TIME SHIP-SLOT MARKER (the timing half of
  the seam tORBIT-CELL closed the keying half of). THE LAW IS ALREADY MEASURED,
  so this is a port-plus-pin task, not a research task: the vendor stamps the
  planet slot's ship marker when the ship is ORDERED (0x3f82e -> 0x38818
  allocates the item-23 ring cell -> 0x40de0 get/create the record -> 0x3f87b
  call 0x39760 stamps word2 = (recIdx<<8)|active), and its orbital draw arm
  0x3c8b0 reads ONLY the slot's item byte (0x3c8f6 `mov dl,BYTE[eax+1]`) and
  never tests word2 bit0, so THE VENDOR DRAWS THE ORDERED SHIP'S HULL WHILE IT
  IS STILL BEING BUILT. Measured corroboration: kind-1 (under-construction)
  records already carry the marker in 440/440 samples, kind-3 in 1360/1360, and
  ZERO of 1720 item-23 slots lack a marker (scripts/tORBITCELL1_vendor_binding
  .py, 240 saves). The port has NO item-23 cell entry until build completion
  (campaign.cpp appends items/itemCells at the completion tail ~:1696/:1785),
  so during construction its ring cell reads EMPTY and the planet view paints
  NOTHING where the vendor paints the hull.
  Ordering rationale: it is the only open named seam left that is measurable
  offline; every other queue row below is BLOCKED-ON-USER / RIG / CAPTURE /
  DECISION. Full working log: docs/re/_wip_tORBITCELL.md (F1 vendor binding +
  the three writers, F2/F2b the 240-save census, F3 the draw-arm law, F4 the
  cell-keyed release, F5 the landed keying fix + mutation proof).
    DO THIS, IN ORDER (static + pins; NO capture, NO save scans):
    (1) READ THE ALLOCATION SEQUENCE VERBATIM before touching code: 0x3f82e..
        0x3f87b (allocate cell -> get/create record -> stamp marker), the
        completion tail 0x391fe/0x3920d (item 23 sets slot bit1 ONLY; the
        constant-marker write 0x3927a/0x3928b is gated OFF for ships because
        item 23's runtime FLAGS word is 0x0000 — measured, see F2), and
        0x49c14's kind 1 -> 3 transition. Confirm which port state stands for
        "ordered but unfinished" today (pendingItem + pendingCell) and what the
        ring cell must show for it.
    (2) DECIDE AND RECORD the port's mid-build representation BEFORE coding:
        either (a) push the item-23 entry into ps.items/ps.itemCells at ORDER
        time and stamp orbitCell then (vendor-faithful, but touches the
        completion chain, the income recalc's ACTIVE-slot accounting, and the
        abandon/queue-cancel legs), or (b) keep completion-time cells and have
        the PAINT arm consult pendingItem/pendingCell for item 23 only (local,
        but a second source of truth). (a) is the vendor law; (b) is cheaper.
        Write the choice and its blast radius into _wip_tORBITCELL.md F6 BEFORE
        editing, so a compaction cannot lose it.
    (3) IMPLEMENT + PIN: pin the mid-build paint (a queued Ship on ring cell k
        draws the hull arm, not planitem record 23, and not nothing), pin that
        completion does NOT double-add the cell, and pin that abandon/queue-
        cancel still cancel a queued ship (0x38a13 keys the queue by CELL —
        abandonCell already models that at campaign.cpp ~:2406). Mutation-test
        each pin; run scripts/tORBITCELL_mutate.sh too (it must stay 3/3).
    DO NOT: touch game/; run a capture; re-open the tSYS2-SHIPART owner-key law
        (CLOSED 2026-12-09, owner not species, 642 saves); re-derive the
        cell<->ship binding or the cell-keyed release (both CLOSED this
        iteration — F1/F4, and the "arrival route leaves orbitCell == -1"
        hypothesis is REFUTED: orbiters_ has exactly ONE producer,
        campaign.cpp:1893, so the port has no arrival route at all).
  CONCURRENT-WRITER HAZARD (measured 2026-12-08, still live): a second hermes
  session clobbered STATE.md at 14:47:59. Write STATE.md and COMMIT IN THE
  SAME BREATH, then verify with
  `git show HEAD:docs/STATE.md | grep tORBIT-CELL-B` — if gone, re-apply and commit
  again. See docs/BLOCKED.md.
## QUEUE (flat — one row per task; the row under NEXT ACTION is the assignment)
## Standing rule: user-reported defects outrank offline census work. Superseded
## queue rows are DELETED, never nested below the live one — git history is the
## archive (nesting is what grew STATE.md to 925 KB). Finished-work history:
## docs/LANDED-ARCHIVE.md — grep it there, not in STATE.md.
(BLOCKED-ON-USER, do not spend an iteration on it) design persistence / the
    campaign save writer: D40 asks accept-refusal vs commission (DECISIONS.md
    :1163); tSHIPYARD-5 closed everything MEASURABLE about it and the rest
    needs the writer, which needs that ruling.
(BLOCKED-ON-RIG, do not spend an iteration on it) the rail selection bar's
    POSITIVE witness (0x96 + full-row extent are static-law only; needs a
    post-click capture), the hull-grid GHOST positive witness (same rig need),
    and the readout's DRAW POSITION (DAT 0x6978 is all-zero in every banked
    save) — all need D41 (DECISIONS.md:1175).
(BLOCKED-ON-DECISION, do not spend an iteration on it) the readout's race-name
    prefix: index law measured (byte +1 of the player's diplomacy row
    0x12e16+0x1ee*r+1 -> DAT 0x74590, 79/79 combos) but Campaign has no
    species roster (campaign.cpp:2809) — needs a roster-model decision.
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
    (orbit-pair hypothesis REFUTED, _wip_tSYS2SUN probe6). Same blocker as (1):
    tSYSVIEWBANK-1 measured that the projected item state is in no save, so
    this needs a LIVE capture of the system view, not another save scan.
CLOSED — DO NOT RE-RUN: tSYS2LANES-10 (group/connector pass 0x2446c CLOSED AT
MEASUREMENT + PORTED — LANDED block at TOP + docs/re/_wip_tSYS2LANES10.md
F1-F7: the caller 0x234a4 re-runs the pass until ONE component and the loop
counter is the group-count WORD itself (0x30701+0x26d0==0x32dd1, memset by the
builder at 0x2402f; the caller's =2 at 0x234cd only forces entry — the
'0x32dcf>>16 pass counter' reading is REFUTED); ONE pass emits n_groups lanes
including i=0 so the tail MUST carry cycle-closers (adjacency matrix
game+0x32ddb is memset only by the head generator); source = max-slack member
0x24590, hub group = argmin trunc(sqrt(|pos(source)-centroid(j)|^2)) 0x245ff,
target = nearest non-adjacent non-zero-slack hub member in member order
0x246e4/0x2479c, [ecx+0x190] = the hub group's MEMBER COUNT (not a threshold);
scripts/tSYS2LANES10_sim.py reproduces BOTH vendor tails edge-for-edge AND in
creation order (campaign 8/8 over 2 passes, tutorial 6/6 over 1, K emergent);
mutation battery 5/10 variants break reproduction, 4 clauses UNWITNESSED on 14
edges -> tSYS2LANES-11; port replaces the merge-only Kruskal tail (tail mean
4.92->6.54, mean degree 2.187->2.252, 0 dup lanes, 0 disconnected, 200 seeds),
pins lane_connector_tail_carries_cycle_closers_tsys2lanes10 (mutation-verified:
skip cycle-closers -> 0 closers -> FAIL) +
lane_connector_pass_is_deterministic_tsys2lanes10, tsys2lanes7 check (2)
re-anchored off the refuted merge-only invariant, suite 904/0);
tSYS2LANES-9 (head generator CLOSED AT MEASUREMENT +
PORTED — LANDED block + docs/re/_wip_tSYS2LANES9.md F1-F4: 0x23e00 called once
from 0x234a4 = one global nearest-neighbour pass NOT a distance-sorted MST,
acceptance metric is TRUNCATED 3D distance (x87 cw 0x1f RC=11, helper 0x76e0a)
with lowest-index tie-break — 100/100 head edges on BOTH vendor maps; head law
is head <= n_stars not == n; the tSYS2LANES6 "tail is the merge set, 0/N
redundant" claim is REFUTED by direct flag-byte read (campaign tail 8 edges =
5 merges + 3 cycle-closers, tutorial 6 = 5 + 1); port head pass transcribed,
test_laneconn_tsys2lanes9.cpp pins it, mutation 4/4, suite 902/0);
tSYS2LANES-8 (per-star lane-cap table CLOSED AT
MEASUREMENT + PORTED — LANDED block at TOP + docs/re/_wip_tSYS2LANES8.md
F1-F6b: 0x88f76==0x63c6 ONE table {6,6,6,6,4x6,3,3,3}, index=star rec+0x00
domain 0..12, cap binds EVERYWHERE incl. the group pass (bypass premise
REFUTED), [star+0x44]==degree 0/32150 under corrected key record=endpoint+H
(tSYS2LANES6 phantom-slot story = key bug, RESOLVED), head law head==n_stars,
port laneClassCap + cap-gated passes, pins lane_class_cap_*_tsys2lanes8,
mutation 4/4, suite 900/0); tSHIPYARD-4c (hull-grid per-slot icon + ghost —
LANDED block + docs/re/_wip_tSHIPYARD4c.md F1..F8: four legs one blit, ghost =
selected gizmo full opacity, hover-no-selection = 8shipdes rec1 frame ([win+
0x18] = window SHAPEFILE slot, writer 0x57cdc), occupied = gizmos.shp rec ==
gizmo id, empty = 8shipdes rec0 with loader-synthesised header (NAMED seam,
witness says black so port draws nothing); suite 893/0);
tSHIPYARD-6b (five stat bars — LANDED block + docs/re/_wip_tSHIPYARD6b.md:
caller-locals theory REFUTED, clip d1/d2 = constant 7 so bars are
SCREEN-absolute (47+14j, 27+14i), 15 cells/bar, clip x1 = 46+(stat*14)>>2 =>
cell j visible iff stat >= 4j+1, art = shipicon.shp recs 7..11 (slot [0x6fd8a]
census 35 in 4141/4141 saves), stat sums Level cols +0x52/56/5e/62 per
category + Power +0x66 over generators, hull drive base [rec+0x14] = 0 in
70791/70791 rows, witness t253 fits incl. the clipped drives cell (x1=67 =>
stat 6); ported designStatBarCells + ui.cpp paint, suite 890/0);
tSHIPYARD-4b (module-chooser chrome — LANDED block + docs/re/
_wip_tSHIPYARD4b.md F0..F4: row painter 0x4d6c4, pitch 64, first row top 87,
icon gizmos.shp rec == gizmo id at anchor+bbox, name pen 0xf3 centred x=549,
0x96 bar is a LIST-CURSOR [win+0x8cf] paint);
tSHIPYARD-6 (cost/stat readout — LANDED block + _wip_tSHIPYARD6.md: cost
{70,170,240,410}+Industry col, days = statusDays, pool = static.txt quoted
records; race-name prefix stays open, no species roster);
tSHIPYARD-5 / tSHIPYARD-3 / tSHIPYARD-2 / tSHIPYARD-1 (design record, hull
grid, hull selector, window map — LANDED blocks + docs/re/
_wip_tSHIPYARD{1,2,3,5}.md; tSHIPYARD-2 REFUTES tSHIPYARD-1's window-class
attribution, do not re-walk 0x26b34);
tSYS2-BG2 / tSYS2-SHIPART / tSYS2-ROWCLICK / tSYS2-PLANETART /
tSYS2LANES-7 (seam L1 connector flag + lane colour law — LANDED block +
docs/re/_wip_tSYS2LANES7.md) / tSYS2LANES-4 / tSYS2LANES-3 / tADJ-AI-ONSET /
tABIL-EVENT / tWARN-PUSH5 (see the LANDED
blocks below and docs/LANDED-ARCHIVE.md).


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

LANDED tORBIT-CELL 2026-12-11 (THE CELL<->SHIP BINDING IS THE PLANET SLOT'S
OWN FIELD AND EVERY RELEASE IS CELL-KEYED — OQ-PLNSCR's orbitCell KEYING
RESIDUE CLOSED AT MEASUREMENT + PORTED; THE SEAM AS HYPOTHESISED IS REFUTED).
docs/re/_wip_tORBITCELL.md F1..F5, scripts/tORBITCELL1_vendor_binding.py,
scripts/tORBITCELL_mutate.sh, pins test_orbitcell_torbitcell.cpp P1/P2/P3,
suite 913/0 (was 910).
F1 THE BINDING IS NOT A SHIP FIELD. Slot u32 = {byte0 class, byte1 item id,
word2}; for an item-23 (Ship) slot word2 = (ship record index << 8) | active
bits. GETTER 0x396cc (0x396f2 `mov ax,WORD[esi+eax*4+0x2]; sar 8; and 0x7f` ->
idx, asserts idx < 0x6b, returns 0x3a095 + idx*0x162). SETTER 0x39760 (0x397fa/
0x39806 `word2 = (word2 & 0xff) | (idx << 8)`), asserted ORBITAL-ONLY at 0x39780
(`cmp si,[ecx+0x18]` jae -> reporter 0x40f). THREE writers, the only call sites:
0x3987c LAND (fn 0x39810: free-ring scan 0x39834..0x39857, then 0x39859 kind:=3,
0x3985d parent:=planet, 0x39863 byte1:=0x17, 0x3986b word2:=1, 0x3987c stamp);
0x3b860 UI assign; 0x3f87b BUILD-ALLOCATE (after 0x38818 allocates the cell).
The ship record itself stores only kind +0x58 and parent +0x59 — the port's
orbitCell is a MIRROR of the slot field, stored on the wrong side and late.
F2 MEASURED (240 saves, banks bank-play-20261111 / t1086-preplay / t1096 /
t1253-preresolve / t1254 / playcap save + save-bank-20261207): kind-3 back-link
(ship -> parent planet -> the item-23 slot whose marker == its pool index)
1360 FOUND / 0 MISSING; kind-1 (UNDER CONSTRUCTION) 440 / 0 — so the marker
exists FROM ORDER TIME, not completion; marker!=0 AND word2 bit0 set == 1280 ==
the kind-3 count, bit0 clear == 440 == the kind-1 count; ZERO of 1720 item-23
slots lack a marker. The parent pointer +0x59 maps to a member offset with the
SAME +0x88 heap constant r1_income_law.find_records uses for [planet+0x10] —
confirmed 1360/1360. PITFALL (cost one false run): D_BASE + H (0x242000 + H)
already IS obj1's base (= B + 0x82bb0); adding r1_slot.OFF again double-counts
it and reads kind as 128..140 and turn as 0.
F1b THE COMPLETION BLOCK NEVER CLOBBERS A SHIP MARKER: item 23's runtime FLAGS
word is 0x0000 (measured, runtime item table member 0x2b5ec8 stride 0x28 FLAGS
u16 @+6), so 0x39245 `and al,0x8` / 0x3924c `je 0x39290` skips the constant-
marker write 0x3927a/0x3928b; item 23's completion writes ONLY bit1 (0x3920d
`or BYTE[slot*4+2],0x2`). Closes t345's open "completion writes constant 15"
question for the ship case.
F3 THE DRAW ARM NEVER CONSULTS THE ACTIVE BIT: fn 0x3c8b0 reads the slot's ITEM
byte alone (0x3c8f6 `mov dl,BYTE[eax+1]`), and for item 0x17 resolves the ship
through 0x396cc (0x3c929) then lib WORD[ds:0x6fd60 + 2*(record+0x54 >> 16)]
(OWNER — tSYS2-SHIPART) and record BYTE[record+0xaa] hull class (assert < 4,
0x3c94e). So the vendor paints the ORDERED SHIP'S HULL WHILE IT IS STILL BEING
BUILT. The port has no item-23 cell entry until completion (campaign.cpp
appends items/itemCells at the completion tail ~:1696/:1785), so mid-build it
paints NOTHING. That timing half is LEFT OPEN as tORBIT-CELL-B.
F4 EVERY RELEASE IS CELL-KEYED, AND THE PORT FREED THE WRONG CELL. Leave-orbit
0x49d30 kind-3 leg: 0x49d6a reads the CELL, 0x49d8d resolves it back through
0x396cc, 0x49d92 ASSERTS it is this ship (reporter msg 0x297 @0x8517f), then
0x49de0 frees THAT cell's item byte; abandon takes the same route (0x3d856
hovered cell -> 0x3d862 0x396cc -> 0x3d867 death handler 0x49d2c). The port
freed the FIRST item-23 entry (shipLeaveOrbit) and erased the FIRST orbiter at
the star (abandonCell). MULTI-ORBITER PLANETS ARE REAL — work/r1/playcap/save/
41.sav (the user's own turn-1086 game) planet member 0x26f095 hosts orbiters at
cells 73/75/76 (markers 25/3/31), and bank-play-20261111/41.sav planet 0x270d69
at 73/74/75 (markers 32/33/5) — so the port was wrong ON THE USER'S OWN SAVE:
abandoning one orbital slot erased a DIFFERENT ship and left the abandoned
cell's orbiter alive. FIXED cell-keyed (campaign.cpp shipLeaveOrbit ~:2437,
abandonCell ~:2386); abandonCell has a UI caller (ui.cpp:1893) so that half is
PLAYER-VISIBLE (CHANGELOG 2026-12-11); shipLeaveOrbit has NO ui/ caller today,
so that half is correctness-for-the-record and is NOT claimed as shipped.
REFUTED (do not re-try): "an orbiter arriving by a route OTHER than build
completion has orbitCell == -1 and falls through to planitem 23". The port's
orbiters_ has EXACTLY ONE producer (campaign.cpp:1893, grep
orbiters_.push_back = 1 hit in src) — there IS no arrival route, so the
predicted fall-through cannot occur. The real defect was the release DIRECTION,
not the stamp. Also refuted by the census: a markerless item-23 slot (the state
the hypothesis assumed the vendor never had) does not occur in 1720 samples.
PIN PITFALL (banked): the first pin draft returned `ag::Campaign*` into a local
std::optional — use-after-free, segfault at test ~910 with an otherwise green
suite. A fixture must RETURN the optional (the owner), never a pointer into it.

LANDED tNEBRNG-2 2026-12-11 (BG2-A SEED SOURCE CLOSED AS CLOCK-SEEDED —
THE VENDOR NEVER PERSISTS THE NEBULA-RING SEED; IT COMES FROM cosmos.txt'S
SEED FIELD WITH A -1 -> DOS-CLOCK FALLBACK, AND THE ASSIGNMENT'S
[game+0x48a6] PREMISE IS REFUTED TWICE OVER). docs/re/_wip_tNEBRNG2.md F1-F4,
scripts/tNEBRNG2_seedscan.py, work/tNEBRNG2_seedscan.json. F1 STATIC: the
+0x48a6 field has exactly THREE writers (0x5454b, 0x5988f, 0x598c9), every one
storing the CONSTANT 0 or 0xffffffff — it is a mode/init flag in the
+0x48aa/+0x48b6 group, not a seed store; the cited 0x54f0d site only READS it
as the gate deciding WHETHER to re-seed (srand's argument edx comes from the
caller). F2 srand(0x78273) inventory = 5 sites total; single RNG state
ds:0x9730 (rand 0x7824f: s=s*0x41C64E6D+0x3039, out=(s>>16)&0x7fff). F3 THE
SEED SOURCE: cosmos loader 0x213e0 seeds srand(CLOCK via 0x7821c) FIRST at
0x213fc, then fopen string-idx 0x98d = "cosmos.txt" (0x21412; string-table
payload 0x8353d verified in work/ascend_restored.bin), sscanf fmt
"%s %d %s %d %s %d" (push 0x998 at 0x21472), third %d lands [esp+0x550],
cmp 0xffffffff at 0x21489: -1 keeps the clock seed, else srand(SEED) at
0x21490. Shipped cosmos.txt (game/ascend00.cob, 51 B, identical in all 5
scratch dirs) = "STARS 50 / RACES 5 / SEED -1" => the shipped game's ring seed
IS the DOS clock; a custom SEED n makes the ring table a pure function of n.
F4 MEASURED: across the 40 witness save dirs (the ones whose resident ring
table yielded the tNEBRNG-1 brute-forced seeds) DS 0x176b6 == 0x0 in 40/40,
and the witness seed DWORD plus its LCG predecessor (TRUE inverse 0xEEB9EB65 —
the assignment's 0xB9B33993 fails round-trip) appear NOWHERE in any Memory
blob. The persisted ring table never carries its seed. PORT: already faithful
— main.cpp:52-53 seedExplicit models the 0x21489 sentinel (tNAME-1 law); no
code change; absolute azimuths vs an arbitrary vendor game are unrecoverable
BY CONSTRUCTION (clock), not by missing data. REFUTED-ROUTES entry R-tNEBRNG-2
appended. OQ-SYSSCR seam BG2-A rewritten CLOSED (row stays OPEN on its other
named seams). NEXT: tORBIT-CELL (the only offline-measurable OPEN seam left).

LANDED tNEBRNG-1 2026-12-11 (THE NEBULA-RING GENERATOR IS CLOSED AT
MEASUREMENT AND PORTED — 0x22728 TRANSCRIBED, ALL 40 BANKED TABLES REPLAYED
FROM BRUTE-FORCED SEEDS, docs/re/_wip_tNEBRNG1.md F1-F3): the generator is
FUN_00022728 (work/r331_disasm.txt 0x22728..0x22877): count = arg>>16 clamped
to 9 (0x22743), per record TWO draws of the MSVC LCG FUN_0007824f (state
ds:0x9730, next = s*0x41C64E6D + 0x3039, out = (s>>16)&0x7fff), azimuth
az_i = q1*i + (r1 % step) - offset with q1 = 360/n = 40 at [esp+0x20] (0x2277d
idiv), step = (3*q1)/4 = 30 (0x22794 sar 2), offset = step/2 = 15 (0x227a2 sar
1) — an earlier draft that used step=30 for BOTH the accumulator and the
modulus reproduced NOTHING; the accumulator init at 0x227b0 is edi = q1 - step
= 10; height = r2 % 600 (0x22816 idiv 0x258); row byte = i (0x227be); stored
slot+1 = 1000*cos(az), slot+9 = -1000*sin(az) via the 0x5324c rotate-about-y of
(1000,300,0) (fmul ds:0x88b88 = pi/180, sin/cos 0x7754a/0x77556). REPLAY
(scripts/tNEBRNG1_dump_tables.py -> work/tNEBRNG1_tables.jsonl 40 tables/360
records; scripts/tNEBRNG1_seedbrute.c full 2^32 sweep per table via
scripts/tNEBRNG1_brute_all.sh -> work/tNEBRNG1_seeds.txt 40/40 seeds, 0
failures; scripts/tNEBRNG1_replay.py): every banked table's 9 azimuths AND 9
heights reproduce EXACTLY in ROW ORDER from its witness seed — 720/720 integer
values; floats 999/1080 bit-exact, max abs delta 6.1e-05 = the vendor's x87
MSVC sin/cos vs the host libm, NOT the law (the pin asserts the integer
lattice only). SEED SOURCE (static): srand sites 0x213fc/0x59aa9 = MSVC
time() via 0x7821c ((date<<16)|time, year-1900, +1 nudge if low word < 500),
0x21490 = loaded value from a 0x998-byte block read (0x77fe1), 0x54f0d =
[ecx+0x48a6] game-state seed field, 0x35800 = srand(0); the 40 recovered seeds
are NOT unix timestamps (23/40 land 1990..2027, 17 do not) — clock-seed plus
intervening rand() draws from the 61 call sites, so per-save seeds stay
brute-force-only and the port seeds from scenarioSeed(). PORT:
au::nebulaRingTable(seed) (sysview.h) returns the 9 {azDeg,height} rows in
GENERATION ORDER (the vendor writes row i at record i, never sorts; slot+9 =
-sin so the port's axis map negates az at the call site); systemNebulae() now
runs the VENDORED generator — the old reject-and-sort sampler is GONE. Pins:
nebring_generator_tnebrng1 replays all 40 witness tables + the 10..70 gap /
0..360 shape law over 399 seeds; nebring_law_tsys2bg2 golden anchors
RE-GOLDENED under the generator (seed 202 yaw 0: one kept member, rec 7 at
(449,214); probe tests/probe_tnebrng1_gold.cpp regenerates them); suite
910/0. SEAM STATUS: BG2-A GENERATOR LAW CLOSED; the SEED-SOURCE residue is
the next task (tNEBRNG-2: find the writer of [game+0x48a6] (DS offset 0x176b6
under the tSYS2LANES-6 base law) and cross-check the 40 witness seeds against
the save dirs that carried the ring tables — hit closes BG2-A, miss converts
it to CLOSED-AS-CLOCK-SEEDED with the offset census as citation).

LANDED tSYS2FOCAL-5 2026-12-11 (THE 0x5bf71 "ANTIALIAS RAMP" IS REFUTED —
THE VENDOR LINE RENDERER DRAWS SOLID IN THE MODE THE GRID USES, AND THE
2310-px GRID RESIDUAL IS RE-ATTRIBUTED AT MEASUREMENT TO SCENE ART INSIDE THE
SCORER MASK + SUB-PIXEL ENDPOINT DRIFT = FOCAL-4a; offline disasm + capture
analysis, no capture run, NO PORT CHANGE; docs/re/_wip_tSYS2FOCAL5.md F1-F3;
scripts/tSYS2FOCAL5_gapcensus.py + tSYS2FOCAL5_rasterizer.py):
F1 0x5bf71 READ END TO END (work/r331_disasm.txt 86296..87310): THREE draw
modes, NONE antialiases. mode 0 (0x5c4b8 `mov BYTE [edi],al`) writes the
colour index VERBATIM — this is the mode BOTH grid call sites push (0x1e320 /
0x1e626 `push 0x0` before the colour arg; signature eax=rect ptr, [ebp+0x1c]
mode, [ebp+0x20] colour). mode 1 (0x5c4e9 `xlat ds:[ebx]`, ebx = the colour
ARG) is a 256-entry palette-MAPPING table keyed on the DESTINATION pixel —
fade/palette-swap use, not AA. mode >1 (0x5c537 `call [ebp+0x20]`) is a
per-pixel callback plotter. The "ramp core" the FOCAL-4 note cited at
0x5c06c..0x5c08c is the dx/dy-abs + `div ebx` minor*2^32/major setup of a
plain integer walker (octant arms 0x5c199..0x5c455 round-half-up the clipped
start; draw loop accumulates `add edx,q; adc edi,stride` 0x5c4bc). NOTHING
reads an endpoint fraction to pick a blend level. THE PREMISE WAS WRONG: the
port's 1-px solid Bresenham already matches what 0x5bf71 does for the grid.
F2 RESIDUAL DECOMPOSED (tSYS2FOCAL5_gapcensus.py on t338): of the 2310 missed
px, 1707 are EXACTLY palette 97 and 1695 of those sit <=1 px from a line the
record render already draws (a SHIFT, not a gradient); 603 are NOT pal97 at
all — (20,52,117) 204, (24,48,109) 132, (20,56,93) 66, (56,77,109) 58,
(105,154,203)=pal213 45, ... — lane-ramp/nebula SCENE ART inside
tSYSSCR2_fidelity.py's is_blue mask, which over-collects for a grid metric.
On a GRID-COLOUR-ONLY mask (vendor px == pal97: 12971 px) the record render
scores F1 0.8499 and THE PORT'S LIVE SHOT 0.8418 (13339 drawn > 12971 vendor
— nothing under-drawn; port within 0.008 of the record-render ceiling).
F3 NO RASTERIZER CONVENTION CLOSES THE REMAINDER
(tSYS2FOCAL5_rasterizer.py, pal97 mask): bresenham (port rule) 0.8499,
halfup 0.8499, python-round 0.8503, a full transcription of the vendor
0x5c455 fixed-point accumulator 0.8412, floor 0.8410, ceil 0.7782; a float32
replay of 0x53374 changes NOTHING (0.8499); forward|reversed double-draw
0.8502 — all within +-0.01, none closes the gap. The residual DRIFTS 0 ->
+1..+2 px toward the FAR end of each constant-x chord (per-chord profile
k=90..135 [1,1,1,2,1,1,0]) = sub-pixel ENDPOINT error growing with depth =
seam FOCAL-4a (the R/zoom composition, capture-blocked), NOT renderer law.
SEAM STATUS: FOCAL-4b/FOCAL-5 CLOSED AS NONEXISTENT (docs/OPEN-QUESTIONS.md
OQ-SYSSCR + docs/REFUTED-ROUTES.md 2026-12-11 entry); remaining grid seams
FOCAL-4a + FOCAL-4b-minors both capture-blocked. SCORER NOTE for future
iterations: score grid fidelity against EXACT palette 97, not is_blue.
COLLATERAL (feeds the NEXT task): while reading the 0x5bf71 caller region the
NEBULA-RING GENERATOR was located — 0x22728/0x2272c writes ds:0x4348d ring
table (base law ebp+0x3067d with ebp=game base 0x12e10 — the tSYS2LANES-6
base), stride 0xd, row byte = loop index (0x227be), count clamped 9 (0x22743)
into ds:0x43502 (ebp+0x306f2), radius constant 0x447a0000=1000.0f, height
constant 0x43960000=300.0f, azimuth via idiv [esp+0x1c] (=360/n) + sincos
helper 0x5324c, TWO draws per record from the MSVC LCG 0x7824f (state
ds:0x9730, next = s*0x41c64e6d+0x3039, return (s>>16)&0x7fff), caller 0x2270a
in the map-build sequence — the BG2-A generator the queue said was missing.

LANDED tSYS2FOCAL-4 2026-12-11 (THE FIT-GAUGE GRID IS REPLACED BY THE VENDOR
LATTICE TRANSCRIPTION — fieldGridLines() draws FUN_0001df1c's world-space
lattice through the save record's own camera; the 27 ladder rows land 27/27
EXACT and the port render scores F1 0.8235 vs the fit gauge's 0.8121 on the
t338 mask; offline disasm + save reads, no capture; docs/re/
_wip_tSYS2FOCAL4.md F1-F7; scripts/tSYS2FOCAL4_score.py):
F1 THE CAMERA RECORD is IDENTICAL in all 60 banked saves (zip member Memory,
DS 0x242000 + obj1 shift -0x82bb0 per the OQ-011 pointer law): affine
[win+0x4e86] rows (1,0,0|0)(0,.9486833,-.3162278|.0000665)(0,.3162278,
.9486833|zoom), focal [win+0x4e6e] = 726.2952271, centre words (229,232) ->
screen (236,239), plane y = zoom*0.125 (ds:0x83206), R [win+0x4f2a] =
4446.7402, zoom [win+0x4f16] = 7051.6289. R/zoom = 0.630598 in 60/60 — but
EVERY save holds the SAME zoom, so that ratio is a ONE-POINT measurement
(seam FOCAL-4a: the R-recompute writer 0x1cd9e..0x1ce0f composes R from
[win+0x4f26] = 0.0 in every save, cannot produce 4446.7402 — the dial path
is UNMEASURED).
F2 LATTICE LAW CORRECTED from FOCAL-3's transcription (re-read 0x1dfa3..
0x1e034 with full stack-slot trace): running-x SEED [esp+0xa0] = 32*((round
(R*0.03125)+2)>>1)+16 (0x1dfaf/0x1dfb6 shl5/0x1dfc5 +0x10/0x1dfcf), NOT the
32*round(R*0.00625)+16 first drafted (coincides at the record R = 2256 only);
CAP [esp+0xc8] = 160*((round(R*0.00625)+2)>>1)+16 minus 160 while over seed
(0x1dfff..0x1e034); the idiv-5 MAJOR test 0x1e2e9 subtracts the equality-
LATCH anchor [esp+0xcc] (latched 0x1e0ca when loopvar == cap, pre-set -1
0x1e041/48) — at the record R seed == cap so anchor 0 and the phase is k%5,
the 27/27 ladder phase (the literal entry-slot reading = (R/2)^2 float bits,
phase 3, is REFUTED by the ladder). ds constants re-verified from a save
WITH the obj1 shift (960.0 at member 0x2426da = base+(0x83202-0x82bb0)):
0x64a=0.03125, 0x64e=0.00625, 0x65a=-32.0, 0x83202=960.0, 0x83206=0.125.
F3 PORT LANDED: fieldGridLines() sysview.h/.cpp (header cites every address);
ui.cpp gridOn block REPLACES the fieldRowY/fieldChord fit drawing inside the
existing field clip (ui.cpp:2856); majors pal97 (20,93,142), minors game.pal
[104] via chromePaletteArgb (0x1dfe9) gated R < 960 (0x1e056); two chord
families (fixed-x chords in z 0x1e0b7..0x1e375, fixed-z chords in x
0x1e3c3..0x1e689), sqrt guard 0x1e0f4; zoom/R scale together as 1/fc.zs.
fieldProject and the fit gauge UNTOUCHED (the object pass rides the 0x2859a
window-record path, different origin words — FOCAL-3 closing note).
F4 VALIDATION: port render F1 0.8235 vs the t338 mask (13658 port px / 13723
vendor / 11274 intersect) vs the OLD fit 0.8121; ladder at x=238+-1 = the 27
measured rows 253..440 max |delta| 0 px (scripts/tSYS2FOCAL4_score.py);
suite 909/0 with pins sysfield_lattice_rows_tsys2focal4 +
sysfield_lattice_gate_and_zoom_tsys2focal4; MUTATION 2/2 CAUGHT (step 32->31
27 fails; seed half-cell +16 dropped 3 fails incl. both new pins), restored
909/0; witness tSYSSCR1_witness.sh 20/20 PASS unchanged.
F5 RESIDUE: ~2450 vendor px = the 0x5bf71 AA ramp between ladder lines
(seam FOCAL-4b -> tSYS2FOCAL-5 NEXT); minors have NO vendor witness (gate
shut at the saved zoom).

LANDED tSYS2FOCAL-3 2026-12-11 (THE GRID DRAWER IS FOUND — FUN_0001df1c — AND
IT HAS NO ORIGIN PATH OF ITS OWN: THE COLUMN-238 ANCHOR IS THE LATTICE'S
HALF-CELL, AND THE SAVE RECORD'S CAMERA REPRODUCES THE DRAWN GRID 27/27 ROWS
AT +0.000 PX AND SCORES F1 0.8374 > THE FIT'S 0.8121 — offline disasm + save
reads, no capture; docs/re/_wip_tSYS2FOCAL3.md F1-F6; scripts/
tSYS2FOCAL3_grid_sim.py + tSYS2FOCAL3_score.py):
F1 THE DRAWER: FUN_0001df1c, sole caller the state-16 frame painter 0x1d85d at
0x1d905 (TOGGRID [win+0x503a] gate + rotate-inhibit [win+0x4f2f]&1 — the
tSYS2BG F1/F3 gate was pointing right all along). Lattice law MEASURED
(0x1df50..0x1e034, constants read from a SAVE at their ds addresses: ds:0x64a
=0.03125, 0x64e=0.00625, 0x65a=-32.0): R=[win+0x4f2a], N=round(R*0.03125)+2
lines, start x=32*((round(R*.03125)+2)>>1)+16 clamped to ((round(R*.00625)+2)/
2)*160+16, step -32, cell 32, MAJOR every 5th (idiv 5 @0x1e2e9) colour 97,
MINOR colour 104 ONLY while R < ds:0x83202=960.0 (else ebx=-1 -> draw SKIPPED
0x1e302/0x1e313); TWO chord families (0x1e0b7 fixes x=32k chords z=+-sqrt((R/2)
^2-x^2); 0x1e3c3 fixes z chords x); plane y=[win+0x4f16]*0.125+[win+0x1d22];
world centre triple [win+0x1d1e/+0x1d22/+0x1d26] = 0,0,0 in every banked save.
F2 PREMISE REFUTED: all four 0x53374 calls (0x1e294/0x1e2dc/0x1e5a2/0x1e5ea)
push sar16[win+0x4f20]/[win+0x4f22] + focal [win+0x4e6e] — the SAME words as
the background star pass; whole-image census: readers 0x1bb79/0x1c2ec/0x1c544/
0x1c82d/0x1c92a/0x1cc00 + the four grid sites + 0x1e924/0x1e936 + 0x1f48e,
WRITERS ONLY 0x1cf3a/0x1cf4c/0x1cf5e + 0x1eee6/0x1eef4 — NO THIRD ORIGIN PATH.
F3 THE WORDS ARE WHOLE-PIXEL RECT HALF-EXTENTS, NOT 16.16: the writer computes
(right-left) then OVERWRITES the low half with (right-left)>>1, and (bottom-
top)>>1 lands at +0x4f24; every reader's `sar eax,0x10` extracts the HIGH word
-> (229,232) for rect (7,7,465,472) -> screen (236,239) after 0x5bf71 adds the
clip origin (0x5c006..0x5c015 add [rect+4]/[rect+8]=7,7). THE +2 COLUMNS IS
THE LATTICE: at the live R=4446.7402 the lattice spans x [-2224,+2256], CENTRE
+16 = HALF A CELL, projecting +1 px far / +2 px near — exactly the measured
column-238 anchor (tSYS2FOCAL3_grid_sim.py prints it). F4 THE RECORD CAMERA
REPRODUCES THE CAPTURE: projecting the 29 majors through the SAVE RECORD's own
affine [win+0x4e86] (rows (1,0,0|0)(0,.9486833,-.3162278|.0000665)(0,.3162278,
.9486833|7051.629) — tilt atan2(.3162278,.9486833)=atan(1/3) EXACT) + 0x53374 +
(236,239) hits the t338 ladder 27/27 rows mean delta +0.000 px, no unmatched
row, spine spacing mean |delta| 0.39 px; a parameter-free render of BOTH chord
families + rim scores F1 0.8374 (13536 drawn vs 13723 vendor px, 11413
intersect) on tSYSSCR2_fidelity.py's metric > the F9 fit's 0.8121; the residual
2310 vendor px are the AA ramp BETWEEN ladder lines (0x5bf71 is a ramped line —
named seam FOCAL-5). WHY FOCAL-2's mode A lost (0.7522): its row(Y)=H+B/(DC+Y)
gauge fits the LADDER ONLY and hardcodes column 238 with a fitted s0 — THE
CAMERA WAS NEVER WRONG, THE FIT WAS THE WORSE MODEL. F5 PORT DECISION: the
assignment's step-2 antecedent ("IF the origin words DIFFER") is FALSE ->
fieldProject UNTOUCHED this iteration (no rewrite/src change, no CHANGELOG
line); the object ITEM pass is a DIFFERENT window (sar16[win+0x574]/[win+0x576]
+ focal [win+0x102] at 0x2859a/0x285a4/0x285bb) so (236,239) governs the GRID
and the STAR PASS only. NEXT: tSYS2FOCAL-4 ports the lattice (the port's
-13..13 fit-gauge grid is now the known-worse model). OQ-SYSSCR row annotated;
row stays OPEN (no OQ closed — strict-close: the seam answer is recorded, the
port change is not yet made).


LANDED tSYS2FOCAL-2 2026-12-11 (THE MEASURED CAMERA TRIPLE TESTED AGAINST THE
GRID CAPTURE: FIT KEPT, THE DISAGREEMENT IS THE PRINCIPAL POINT, NOT THE TILT
OR FOCAL — offline, no capture; docs/re/_wip_tSYS2FOCAL2.md F1-F5; scripts/
tSYS2FOCAL2_joint.py + tSYS2FOCAL2_diag.py modes A-D):
F1 BASELINE REPRODUCES: F9 fit scores F1 0.8121 on the t338 grid mask (recorded
0.8123); a free-5 hill-climb from F9 reaches only 0.8130 — F9 SITS AT THE
METRIC'S OPTIMUM. F2 THE ASSIGNMENT'S NAIVE RECORD-DERIVED GAUGE SCORES 0.4208
AND ITS DERIVATION HAD AN ALGEBRA ERROR: the tilted-pinhole row law gives
B = f*h/cos^2(t), not f*h/cos(t) (the assignment's B=15808.0 is the value
implied by s0 = cos t/h); and its D=38.28 was F9's standoff computed AT THE 30-
DEG ASSUMPTION — at the measured tilt the fit implies D = 42.03 (D is a SCENE
parameter the camera record does not pin). F3 DECOMPOSITION (f,tilt,p pinned ->
h,D,R free): best F1 0.7522 (h=19.4980 D=41.9997 R=13.986, ladder 24/27);
freeing p too: 0.8048 at p=237.491 (ladder 26/27); both BELOW the fit's 0.8121
-> per the assignment's rule the FIT IS KEPT, fieldProject UNCHANGED, sun-lift
re-solve SKIPPED (its gate was the port). F4 THE BINDING DISCREPANCY IS THE
PRINCIPAL POINT: fit-implied tilt asin((239-H)/(B*s0)) = 18.518 deg vs measured
atan(1/3) 18.4349 (0.083 deg — the tilt was never the problem; B*s0*cos t =
727.383 vs focal 726.295, 0.150%); but the DRAWN GRID is anchored at column 238
(blue-run midpoints median 238.0 over 145 rows; spine column 238 = 121 blue px,
most of any column; cx 238->236 alone: F1 0.8121->0.6714) and row ~237.4-237.6
(+-(0.5) px on H alone drops F1 to 0.40/0.20), while 0x53374's centre-adds give
(236,239) — and _wip_tSYSSCR2 measured the GRID IS NOT DRAWN VIA 0x53374 (no
call in FUN_000284bc's grid loop), so the grid has its own origin path: NAMED
SEAM FOCAL-3 (find the grid drawer's origin adds; if they are (238,~237.4) the
whole gap is explained and the record gauge can port without the F1 loss).
F5 PINNED regardless: test_focalpin_tsys2focal2.cpp — bg_gauge_is_the_measured_
triple (every systemBackground dot re-derived bit-exact from the record triple;
MUTATION-VERIFIED: focal 726.2952271 -> 766.7293 breaks it, 21 failed, restored
0) + focal_identity_object_gauge_vs_record (B*s0*cos t vs the measured focal to
0.2%; fit-implied tilt within 0.15 deg of atan(1/3); the fitted H/B/DC/s0
themselves pinned). Suite 907/0. OQ-SYSSCR BG-2 residue paragraph updated; no
OQ closed (strict-close: the honest negative is the result, seam FOCAL-3 open).


LANDED tSYS2FOCAL-1 2026-12-11 (SEAM BG-2 CLOSED AT MEASUREMENT + PORTED —
THE VENDOR FOCAL IS A SHIPPED 35-DEGREE-FOV CONSTANT = float32(229/tan(17.5deg));
THE CAMERA TILT IS atan(1/3) = 18.4349 deg, NOT 30; THE PORT'S B*s0 = 766.73 IS
f/cos(tilt), NOT THE FOCAL — offline static + save reads, no capture; docs/re/
_wip_tSYS2FOCAL1.md F1-F9, scripts/tSYS2FOCAL1_cob.py + _win.py + _pitch.py):
F1 THE FOCAL IS A CONSTRUCTION, NOT A FIT: [win+0x4e6e] = 726.2952270507812 =
bits 0x443592e5 = EXACTLY float32(229/tan(35.0deg/2)); the float immediately
BEFORE it in the vendor record is 35.0 (the FOV), then 1.0 (aspect), 100000.0;
229 = half the BatModeWnd width (the window's own head words rect 7,7,465,472
read out of the saves: 465-7 = 458 = 2*229). F4 THE WRITER IS THE RECORD COPY:
14 copies in ascend02.cob, TWO PER TSV BLOB in all seven (battle/beginnew/
galactic/planet/ship/species/tutintro — beginnew and tutintro share offsets,
tutintro is a copy), ALL FOURTEEN the same value — the assignment's
per-resolution/per-view-class hypothesis is an honest NEGATIVE, no zoom-law
exists; the save's window block holds the record's float lattice at the SAME
relative offsets (rotation pair 0.948683/-0.316228 = (3,1)/sqrt(10) at
win+0x4e56..6a, FOV 35.0 at +0x4e6a, focal, 1.0, 1e5), which is why no
'mov [reg+0x4e6e]' literal exists anywhere (12 refs, all reads) — BG-2's
"no writer, live-save-only" premise is dead twice over. F7 THE PROJECTOR
0x53374 DECODED VERBATIM: out = round(f*coord/depth + 0.5) + centre, ONE f for
both axes, centre = sar16[win+0x4f20/0x4f22] = (229,232) = the RECT CENTRE ->
screen principal point (236,239); both passes (bg 0x1e947, object 0x1e283) push
the same focal and the same centres; the 16.16 pair is a PIXEL CENTRE, which
independently confirms tSYSVIEWBANK-1 F7's retraction of the yaw/elev reading
(232.0035 is a row, not an angle). F8 THE TILT: the window's own camera vector
[win+0x4f02/06/0a] = (0, 0.3162277, 0.9486833), |v| = 1.0000000, atan2 =
18.434948 deg = atan(1/3) EXACTLY (and 0x1cc62 computes the middle component as
focal x float32(1/3) — the save's +0x4ee2/+0x4ee6 ratio is 0.33333332); the
[win+0x4e7a] triple is the same 1:3 direction at the zoom length (|v| = 7048.6
vs zoom [win+0x4f16] = 7051.63 — zoom moves the CAMERA, corroborating F11).
F9 THE ANSWER: hypothesis (b) plus a third term — the port's f = B*s0 = 766.7293
is f/cos(tilt) (726.2952 x 1.0059 = 766.73, 0.15%) AND the port's tilt was
wrong; the plane row law y = H + B/(DC+Y) is TILT-INDEPENDENT (the -C and
+h*tan t terms cancel at z=0), so the tSYSSCR-2 grid fit never constrained the
tilt and the error hid in kSunLiftCells (5.4 -> 5.601 re-solves the same sun
row 237.4). DECISIVE CROSS-CHECK (independent of the record): the measured
triple puts the horizon at 239 - 726.2952*tan(atan(1/3)) = -3.10 vs the
capture-fitted H = -4.50 (_wip_tSYSSCR2 F9, 27/27 ladder rows) — 1.4 px, where
the old triple hit -4.5 only by CONSTRUCTION (Hc was DEFINED as H + f*tan30).
PORTED: systemBackground + systemNebulae use the measured triple (focal
726.2952271, principal point rect-origin+(229,232), sin/cos 1/sqrt(10),
3/sqrt(10)); pins bgstars_law/cull_law_tsys2bg + nebring_elevation_band
updated to the measured tilt/band (rows 7..472 -> elevations -0.72..-36.22,
all nine ring records still inside), nebring goldens re-anchored rec6
(44,83)->(64,68) rec7 (238,201)->(236,168) — the x-shift 238->236 IS the
measured principal column; suite 905/0, gate green. THE OBJECT PASS
(fieldProject, the F9 fit H/B/DC/R/s0) IS UNTOUCHED — reconciling it with the
measured record is tSYS2FOCAL-2 (the F9 fit remains its authority until re-
scored); the object path's own gauge, the sun-lift re-solve (5.4 -> 5.601 at
the measured tilt, witness-pinned +-2 px), and the per-planet field-position
law remain open on OQ-SYSSCR.

LANDED tSYSVIEWBANK-1 2026-12-11 (THE SYSTEM-VIEW WINDOW OBJECT IS IN EVERY
SAVE — F14'S ABSENCE CLAIM WAS A SCAN BUG; THE VENDOR FOCAL IS MEASURED AND IS
A GAME-FILE CONSTANT; THE NEBULA HEIGHT BAND CORRECTED 52..588 -> 0..597 AND
PORTED — offline save-tree scan + static COB read, no capture; docs/re/
_wip_tSYSVIEWBANK1.md F1-F10, scripts/tSYSVIEWBANK1_scan.py +
tSYSVIEWBANK1_pass2.py):
F1/F4 THE TASK'S OWN QUESTION ANSWERED NEGATIVELY BUT FOR A DIFFERENT REASON
THAN BELIEVED. tSYS2-BG2 F14 said the BatModeWnd system-view window object is
NOT resident in the banked saves. That was an ADDRESSING BUG in
scripts/tSYS2BG2_nebwin.py:124: the candidate scan indexes a u32 numpy VIEW
(offset=CAP_OFF), so element i sits at byte CAP_OFF+4i and the window base is
4*i; the script computed int(c) - CAP_OFF, wrong by CAP_OFF+3i, read an
unrelated site, got count 0 / focal 0.0, and concluded absence. Fixed in place
(with the bug documented at the site). Corrected: the window object is at
ds-relative 0xd9a89c in 786/786 readable saves across 403 save dirs (magic
0x12345678 at +0x00, class-name literal "BatModeWnd" at +0x20, capacity 0x80 at
+0x1d2e, nebula draw gate 0xffffffff at +0x504a in ALL 786 — the gate has NEVER
been toggled in any save, so BG2-C's OFF state can never be witnessed from
saves). Pass 2 locates blocks by CLASS NAME, not by a value signature.
F5 SEAM BG-2 CLOSED AS A VALUE: the focal [win+0x4e6e] = 726.2952270507812
(bits 0x443592e5) in 639 saves; 0.0 in the other 147, which all also carry the
round default yaw 0xe50000 = 229.0000 exactly (never-initialised views). The
value is NOT computed at runtime: it occurs 14x in game/ascend02.cob in SEVEN
PAIRS (intra-pair delta 6690 B: 0x529de/0x54400, 0x5fed1/0x618f3, 0x7c407/
0x7de29, 0x8ff0a/0x9192c, 0xa3e3f/0xa5861, 0xbb858/0xbd27a, 0xc8d4b/0xca76d),
each inside the float sextet 0.0, 1.0, 35.0, FOCAL, 1.0, 100000.0 — a record
signature, probably one pair per screen/view class. work/r331_disasm.txt has 11
READERS of [reg+0x4e6e] (0x1c307/0x1c55f/0x1c848/0x1c945/0x1cc39/0x1ced2/
0x1cedd/0x1e283/0x1e2cd/0x1e591/0x1e5db) and ZERO writes in the image, so the
fill is a struct copy or computed-offset store — that writer is the NEXT task.
F6 THE RATIO IS AN OPEN SEAM, NOT A CONTRADICTION RESOLVED: 726.2952/766.73 =
0.94726 against the port's pinned F16 gauge f = B*s0 = 15831.7*0.04843; the two
are different quantities and the factor between them is UNMEASURED, so the port
keeps f = B*s0 (the pinned visible band depends on it) and the reconciliation
is the next task, not this one.
F7 WITHDRAWN: [win+0x4f20]/[win+0x4f22] are NOT the camera yaw/elevation —
elev is the CONSTANT 15204581 (=232.0035 as 16.16 deg) in ALL 786 saves
including the 147 never-initialised ones, far outside the pinned visible band
-32.5..-0.65 deg, and yaw spans only 0.66 deg corpus-wide. Do not port them.
F9 THE SAVE-SCAN ROUTE IS DEAD FOR TWO QUEUED ROWS: the projected kind-4 item
ARRAY is resident in ZERO of the 786 blobs (F14's needle test: kind byte 4 at
p-1 with dword[p] == 0x4348d+13i, the producer's literal store at
0x1d740+0x1d748). The 54 dirs whose [win+0x1d32] count is non-zero (17..27) are
NOT hits: [win+0x1d36] holds u32 POINTERS whose deltas are multiples of the
0x35 item stride, and they dereference into shape-library NAME TEXT
("data\nebulae.shp" at linear 0xfe199a of playcap-20261014-214407/save/41.sav),
yielding zero plausible items. So BG2-B (per-capture camera yaw) and the
per-planet field-position law need a LIVE capture and can never come from a
save bank — both queue rows re-tagged BLOCKED-ON-CAPTURE.
F8 MEASURED + PORTED: the nebula ring table ds:0x4348d (count WORD ds:0x43502)
is resident in EVERY save, so the tree yields 40 DISTINCT vendor tables / 360
records instead of F3's two. CONFIRMED as laws: n==9 in 400/400 dirs, radius
hypot(slot0,slot2) == 1000.0000 in 360/360, azimuth an exact integer degree in
360/360, row byte == row index in 40/40, azimuths strictly DESCENDING with wrap
and no duplicates in 40/40. CORRECTED: the height (slot1) band is 0..597, not
the two-table 52..588 — 23 of 40 tables hold a height below 52 and 7 hold one
above 588, extremes 0 and 597 both observed, all 360 exact integers. REFUTED:
any azimuth-spacing rule (circular gap ranges 12..68 deg over 360 gaps, so no
>= 20 deg floor exists). PORTED kBgNebulaHeightMin/Max 52/588 -> 0/597
(rewrite/src/ui/sysview.h), golden anchors re-derived from the shipped code
(seed 202 rec6 (63,252)->(44,83), rec7 (238,269)->(238,201)), new pin
nebring_height_band_tsysviewbank1, MUTATION-VERIFIED (reverting the band to 52
fails the new pin at 3 CHECKs + the golden = 4 FAILED, restored 905/0), suite
905/0, and scripts/tSYS2BG2_witness.sh RE-RUN PASS after the constant change
(seed 5, rec 7 az 81 anchor (367,133): 105 exact-palette px of 1321 written vs
control band 0 of 1042). CHANGELOG line added (player terms).
HONEST NEGATIVES: no system-view-OPEN save exists in the corpus (the item array
is never resident); the per-capture yaw and the per-planet field positions stay
blocked, now on a measured-correct blocker; the 0.94726 focal ratio is
unexplained; the ring RNG is still unpinned (40 tables constrain it, they do
not determine it); [win+0x4f20]/[win+0x4f22] semantics unknown.
LANDED tSYS2LANES-11 2026-12-11 (CONNECTOR-PASS LAW WITNESSED ON 40
INDEPENDENT VENDOR MAPS; ALL FOUR UNWITNESSED CLAUSES MEASURED — offline
replay, no capture; docs/re/_wip_tSYS2LANES11.md F1-F6, scripts/
tSYS2LANES11_distinct.py + tSYS2LANES11_replay.py + tSYS2LANES11_dense.py):
the task's premise was FALSE and the honest gate was re-opened by measurement:
bank-*/r1sav-* holds exactly TWO distinct star layouts (623+20 saves of the
same two maps, F1) BUT the whole work/ tree holds 40+ distinct vendor maps
(F1b: sampled census 1169 saves/403 dirs; the r1deep/r1ad/r1size/r1dens series
each generated their OWN map at every OQ-012(a) size 15/25/50/75/100; the
61-name cap in r1_star_table.find_star_names had HIDDEN the dense maps —
raising it reads 100/100 valid records, idx==k & cls<13 & |xyz|<5000).
REPLAY (tSYS2LANES10_sim law reused verbatim, head/tail split by lane+0x23
bit0 per pool index): 40/40 distinct maps reproduce the vendor tail EXACTLY as
a SET AND IN CREATION ORDER (K=1 x22, K=2 x18, none >2; every map carries >=1
cycle-closer: 1x28, 3x10, 4x2 — the t10 cycle-closer law now holds on 40 maps,
not 2). MUTATION BATTERY closes ALL FOUR t10 residues: C1 target-tie
FIRST-WINS (last-wins breaks 50-star map de78386ca079 where the tie fires);
C2 hub-group-tie FIRST-WINS (tie fires once on the 75-star map
work/r1/RESCUE-sessionA-t478/41.sav; last-wins swaps Bob--Philadelphia ->
Bob--Rhovid, breaks set-equality); C3 adjacency skip 0x246e4 REAL (removing it
breaks 355749d0a941; fires 8x corpus-wide); C4 tail metric TRUNC not round
(round-half-up changes a mid-pass argmin on the same 75-star map,
Chippendale->Pendulon instead of Ribulon, breaks set-equality — tail metric
now matches the head metric's measured t9-F2 truncation). Provenance note:
the C2/C4 witness dir is a RESCUE session; lane graph intact (clean flag
split, 0 dropped lanes) and the law reproduces it edge-for-edge, which is
itself the mapgen-provenance evidence. NO rewrite delta (mapgen.cpp already
transcribes the law). RESIDUE: the group-builder assert paths
(0x245a4/0x2469d/0x247c0/0x2443c/0x2440c) fire on none of the 40 maps —
unwitnessed by construction, ported as continue-guards. OQ lane row stays
OPEN (assert paths + BG2/planet-field rows untouched). Ledger entry appended
to the tSYS2-LANES-10 block in docs/OPEN-QUESTIONS.md. No gate/suite change
(no code touched); next: tSYSVIEWBANK-1 (the 403-dir corpus re-scan for a
system-view-open save — the tSYS2-BG2 F14 negative only ever scanned the
turn-1086 bank, and TWO queue rows wait on that save).
