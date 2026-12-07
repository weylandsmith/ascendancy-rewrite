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
updated: 2026-12-07T14:30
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
NEXT tSYS2-PLANET-ART (PORT PHASE) — docs/DECISIONS.md D44 System-screen item 1
"The planets have no art". ORDERING RATIONALE: this is a user-reported defect
(standing rule: user defects outrank census work) and the RE half is now DONE
and cited end-to-end (docs/re/_wip_tSYS2PLANETART.md F0..F9, landed this
iteration); spending another iteration on RE would re-tread it, while the port
is unblocked and is the deliverable the user sees.

THE MEASURED LAW (all cited to instructions; DO NOT re-derive):
  slotfile = the batfx.txt NAME-TABLE index of the shape file; entry 0 is
             "data\planets.shp" (extracted/ascend00/batfx.txt line 3).
             The sysview window loads all 81 names at 0x1ad37..0x1aef6 and
             stores each resolved slot at WORD[wnd + 0x19c6 + 2*i] (0x1ae4c);
             the count lands at [wnd+0x1a8e] (0x1ade9).  F6/F9.
  slot     = WORD[sysview_wnd + 0x19c6 + 2*slotfile]  (helper 0x1ce1c, read at
             0x1ce4d, bounds-checked against [wnd+0x1a8e] at 0x1ce2a).
             WORD 0xffff = NO ART (renderer gate 0x1a5a3 skips the blit).
  record   = 5*WORD[planet+0x16] (TYPE) + WORD[planet+0x14] (SIZE), bounds
             < 55 asserted at 0x1d4db (assert text 0x706/0x5be).  planets.shp
             IS an 11 TYPE x 5 SIZE grid: content px per record cycles
             24 / 38 / 52 / 71 / 95 with period 5 (all 55 bboxes decoded, F7) —
             so the vendor selector and the asset layout agree EXACTLY.
  blit     = 0x5d5a1(surface, 0x1fc34(mgr 0x9f10c, slot), record, x, y, 0,
             0x48c44, 0, SX=SY, flags) from renderer fn 0x1a4f8 shape arm
             0x1a6d8..0x1a707; x = WORD[item+0x25]>>16, y = WORD[item+0x27]>>16;
             SX=SY=DWORD[item+0xf] (both pushed from the same dword).
             0x48c44 is the GIF87a surface descriptor (tSYSSCR-5 F0e), NOT a
             palette table (t5 refuted that; reading it as data yields code).
  scale    = clamp(round(16384.0 * zoom / z), 32768.0, 131072.0) written to
             DWORD[item+0xf] by updater fn 0x1bfa4 at 0x1c5a3..0x1c77d, i.e.
             16.16 fixed point CLAMPED TO [0.5, 2.0]; FLOAT[item+0xb]=1.0 is
             the per-item multiplier set at 0x1a281.  F5.
  placement= dest top-left = anchor + bbox(L,T)*scale (tA1 F2, FUN_00061058);
             the bbox half-extents are cached into item+0x13/15/17/19 by
             0x1a270 via 0x5e14d (0x1a2f8..0x1a310).
  The SUN gets art by the SAME law one loop earlier (kind 0 item, parent
  [0x43504], same slot table) — so the field star/sun art is the same seam.

DO THIS:
 (1) In rewrite/src/ui/ui.cpp the field painter draws
     filledCircle(ren, d.pos.x, d.pos.y, d.radius) (~4780) from
     sysview.h systemOrbits(). Replace it with a planets.shp record blit using
     the law above: record = 5*type + size (the port ALREADY computes this for
     the BatListWnd row sphere ~5163 and the right-rail detail art ~2329 —
     reuse that record source, do not invent a new one), scale from the port's
     existing zoom scalar, dest = projected OrbitDot pos + bbox*scale.
     Keep the measured paint order: selection box UNDER the body art, stalk
     under the disc (tSYS2-A F3/F6).
 (2) The 25x24 selection box is NOT a planets.shp record drawn 1:1: rec20/rec50
     are 25x24 but SOLID discs while the measured box is HOLLOW (fill 94/600,
     tSYS2A F3). Leave the box as the port draws it.
 (3) PIN the law: a test asserting record = 5*type+size lands in the decoded
     11x5 grid for every planet record the port can hold, and that scale is
     clamped to [0.5, 2.0]. Suite green from 844, zero warnings. Do NOT touch
     game/.

KNOWN OPEN SUB-QUESTION (do not block the port on it): the offline PIXEL FIT
IS NEGATIVE and honestly banked (F8): no planets.shp record at any scale in
[0.45, 2.05] reproduces the witness sphere's exact RGB (best 3.7%) or its
palette INDICES (>90% miss) on
work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png. Two caveats are
recorded there: the chroma mask (max-min>25, max>60) kept only 175 px of a
~360-px disc, so the comparison was PARTIAL; and silhouette IoU CANNOT
discriminate (all 11 types are the same disc outline at 5 sizes — measured).
If the fit is reopened, use the FULL opaque mask and test the system-view
palette rather than game.pal. fn 0x5bf71 (called from the renderer at
0x1a56d/0x1a66c/0x1a6a5/0x1a6ce, one per kind arm) is the un-read helper and
the first thing to read if a shading stage is suspected.

HARNESS NOTES (carry-forward, not a task): Ghidra MCP live on 127.0.0.1:8089
with work/ascend_restored.bin loaded (BASE-0: image address == file offset);
decompile_function / disassemble_bytes / get_function_by_address /
get_function_callers all worked tSYS2PLANETART. tool_call accepts ONE local tool
per call, so issue parallel Ghidra reads as separate tool_call entries.
run_tests takes a substring filter arg (tests/main.cpp t295) — mutation loops
should filter, not run all 844 per mutant. RE python: /home/hrethric/tools/
revenv/bin/python (numpy + PIL + capstone 5.0.7); the project .venv is a stub.

## QUEUE (flat — one row per task; the row under NEXT ACTION is the assignment)
## Standing rule: user-reported defects outrank offline census work. Superseded
## queue rows are DELETED, never nested below the live one — git history is the
## archive (nesting is what grew STATE.md to 925 KB). Finished-work history:
## docs/LANDED-ARCHIVE.md — grep it there, not in STATE.md.
(1) tSYS2-HOVER (D44 item 4) — hover popup text for EVERY system object. User
    witnesses verbatim: "Planet Highbeam IV / Owned by Minions" (two lines),
    "Sun Highbeam", "Planet Highbeam II" (NO ownership line when unowned),
    "Star Lane", "Red Link". Derive the text law + which objects carry which
    lines; the name-ink law (0xf white ship / 0x13+4*T18[owner] planet) and the
    owner-emblem law from tSYSSCR-9L/-10 are the nearest measured neighbours.
(2) tSYS2-LANES (D44 item 5) — two stray lines draw but the LANES are absent
    and their ENDS are not clickable. The lane ENDPOINT law and the mask gate
    are already measured (drawer FUN_000284bc kind-1 arm 0x285fa projects the
    endpoint STAR records' own xyz at [lane+0]+8/[lane+4]+8; mask gate 0x2914e
    reads rec+0x20 & viewer mask at DATA-seg 0x6774 — image 0x89324
    double-offset trap); the colour law 0x29bb0..0x29c95 is read exact. What is
    missing is the port DRAWING them + click targets at the ends. Seam G3 (the
    lane+0x23 bit0 CLEAR site) is folded in here as sub-work, not a row.
(3) tSYS2-ROWCLICK (D44 item 6) — clicking a planet ROW navigates nowhere AND
    blanks ALL right-hand button art. Reproduce first; the blanking is the clue
    (button-layer state corruption). The row-click SELECT law + 84-px row-band
    hit law + detail-mode repaint are already measured (tSYS2-A/tSYS2-DETAIL),
    so compare port behaviour against those rather than starting cold.
(4) tSYS2-BG2 (D44 item 7) — background art incomplete: galaxies/nebulae
    pictures missing (star behaviour under camera confirmed correct by the
    user). The background-star work tSYS2-BG BG-2/BG-3 residues are the base.
(5) tSYS2-SHIPART (D44 item 8, REPEAT DEFECT — prior fix it568 did not take in
    the shipped build) — orbital-square "ship" project STILL shows Orbital
    Missile Base art. Reproduce from the PUSHED build first; if it568 fixed a
    different surface, find the one the user sees.
(6) tSHIPYARD-PHASE (PHASE, the biggest item; user: "this needs all the work.
    Let's kick off a loop series to map this one out - UI, framing, art,
    buttons, etc"). Known broken: NO hull-type selection at all; module
    placement likely absent; some upper-right buttons have correct art but their
    dropdowns offer UNRESEARCHED modules (research-gate the option lists).
    Derive the whole screen from RE the way tSYSSCR did the system screen:
    window-class + shape-family census FIRST (windows.txt + the shape libs),
    then framing, the hull selector, the module grid + placement law, the
    research-gated option lists, buttons, cost/stat readout. Break it into
    tSHIPYARD-1..N, one law per row. OQ-019 (per-ship design model) owns the
    data side.
CLOSED — DO NOT RE-RUN: tADJ-AI-ONSET (closed-as-NEGATIVE in the LANDED
history: full-corpus profile 232 dirs / 68 turn-transitions, the 134 arm-item
adds are scenario RELOADS not builds, arm-A threshold 18 stays on disasm
0x3fa58/0x3fa66 + W3 pins, docs/re/_wip_tADJAI.md W5.0/W5.1); tABIL-USE (D44
item 1, closed at measurement 2026-12-07 — the vendor DOES show the Use button
while charging, docs/re/_wip_tABILUSE.md, so re-asking "what does the vendor
do" is re-treading a closed measurement); tABIL-EVENT (D44 item 2, closed at
measurement 2026-12-07 — the vendor's FreeResearch body 0x4414e writes ONLY
progress := cost and the completion + event00 notice run on the next research
tick; the port now defers identically, docs/re/_wip_tABILEVENT.md W1..W7);
tWARN-PUSH5 (the five compile warnings, commit a67bb6aa, zero-warning build
verified).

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

LANDED tSYS2PLANETART 2026-12-07 (D44 SYSTEM ITEM 1 "THE PLANETS HAVE NO ART":
THE FIELD-PLANET ART LAW IS NOW MEASURED END TO END, AND THE OLD LEAD WAS THE
WRONG FUNCTION — MEASURED, docs/re/_wip_tSYS2PLANETART.md F0..F9).
  REFUTED THE INHERITED LEAD (F0): fn 0x2c150..0x2ceb0 (tSYSSCR-8 "loop B", the
  1/3-scale scaled-blit loop the previous assignment named as the field-painter
  candidate) has NO ENTRY POINT. Ghidra has no function there; a whole-image
  scan of work/ascend_restored.bin (scripts/tSYS2PLANET_xref.py,
  tSYS2PLANET_xref2.py) found ZERO E8 rel32 calls and ZERO u32 pointers (raw or
  P0=0x1bf450-relative) to 0x2c150/0x2c156/0x2c385. The pointers that do land in
  that range are mid-function or relocation noise in the object-header region
  below code start 0x14bb0. THE FIELD PAINTER IS NOT THERE.
  THE FIELD PAINTER IS fn 0x1a4f8 (F2), the display-list renderer tSYS2LANES
  F8/F10 already names (list win+0x1d36, called 0x1d92f). Its shape arm
  0x1a6d8..0x1a707 blits a per-item SCALED .SHP record; branch read CORRECTED
  here: 0x1a5b3 cmp BYTE[item],8 / JNZ 0x1a6d8 means kind 8 FALLS THROUGH to the
  leader lines and 0x1a6d8 is the NON-kind-8 shape arm (tSYS2LANES F8 had this
  backwards). WORD[item+5]==0xffff skips the blit (0x1a5a3) = "no art".
  THE ART LAW, four cited legs (F4/F6/F7/F9 + F5 + tA1 F2):
    slotfile = batfx.txt NAME-TABLE index; entry 0 = "data\planets.shp". The
      sysview window loads all 81 names at 0x1ad37..0x1aef6 (open 0x1ad96,
      count -> [wnd+0x1a8e] 0x1ade9 bounds <100 assert 0x3d9, resolve 0x7739d,
      WORD[ESI+0x19c6] <- slot 0x1ae4c, ESI = obj + 2*i).
    slot     = WORD[wnd + 0x19c6 + 2*slotfile], helper 0x1ce1c read 0x1ce4d,
      bounds-checked against the NAME COUNT at 0x1ce2a (assert 0x62b) — so the
      index is the FILE index, NOT a planet index (F9 corrects F4's phrasing;
      every planet shares the one planets.shp slot and differs only by record).
    record   = 5*WORD[planet+0x16](TYPE) + WORD[planet+0x14](SIZE), assert < 55
      at 0x1d4db. planets.shp IS the matching 11 TYPE x 5 SIZE grid: decoded all
      55 records, content px cycle 24/38/52/71/95 with period 5 (F7) — selector
      and asset layout agree exactly, which is independent confirmation of the
      t427 selector law at a fourth site.
    scale    = clamp(round(16384.0*zoom/z), 32768.0, 131072.0) -> 16.16 in
      [0.5, 2.0], updater fn 0x1bfa4 0x1c5a3..0x1c77d -> DWORD[item+0xf];
      FLOAT[item+0xb]=1.0 per-item multiplier set at 0x1a281.
    blit     = 0x5d5a1(surface, 0x1fc34(mgr 0x9f10c, slot), rec, x, y, 0,
      0x48c44, 0, SX=SY, flags); 0x48c44 CONFIRMED the GIF87a surface descriptor
      (reading it as data yields code bytes 00 50 89 f2 8d 84 24 cc — it is NOT
      a palette table, re-confirming t5's refutation).
    The SUN/star item is built by the SAME helper one loop earlier (kind 0,
    parent [0x43504], same slot table) — one seam covers body and star art.
  NEGATIVE, BANKED NOT PAPERED OVER (F8): the offline pixel fit does NOT confirm
  which (type,size) the witness body is. Against
  work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png (blob chroma bbox
  (280,205)-(301,225), 175 px, all 175 exact 6-bit game.pal colours under the
  (v<<2)|(v>>4) law): best exact-RGB over all 55 records x scale 0.20..2.04 is
  3.7% (rec11 @0.52) = noise; best palette-INDEX match >90% miss. Two caveats
  that keep this from refuting the law: the chroma mask kept 175 of a ~360-px
  disc (the dark half falls under the threshold) so the compare was PARTIAL, and
  SILHOUETTE IoU CANNOT discriminate here — all 11 types are the same disc
  outline at 5 sizes (every size-matched candidate scored ~0.48 IoU / 0.92
  coverage). Also NEGATIVE: the measured 25x24 field selection box is NOT
  rec20/rec50 (which are 25x24 but SOLID; the box is hollow, fill 94/600).
  NO PORT CHANGE THIS ITERATION; the law is cited and the port is unblocked —
  NEXT ACTION is the ui.cpp field-painter swap plus pins. Nothing in game/
  touched; no capture run (offline witnesses only).

LANDED tABILEVENT 2026-12-07 (D44 ITEM 2 "NO EVENT POPUP THE NEXT DAY AFTER
USING THE CHAMACHIES ABILITY": THE VENDOR'S ABILITY BODY WRITES ONE WORD AND
THE COMPLETION + NOTICE RUN ON THE RESEARCH TICK — MEASURED; THE PORT NOW
DEFERS THE SAME WAY; OQ-ABILUI CLOSED BOTH ITEMS; SUITE 844/0, MUTATION 4/4).
(1) THE MEASUREMENT (docs/re/_wip_tABILEVENT.md W1..W7, Ghidra on
work/ascend_restored.bin). SA_FreeResearch 0x4414e..0x44189 IS EIGHT
INSTRUCTIONS AND WRITES EXACTLY ONE WORD: read the target WORD[0x76492+2r],
`cmp edx,0xffff / jz 0x4400a` (no target -> exit, charge STILL consumed by the
0x441c9 pre-store + 0x4400a store), compute 75*t, read the restree RUNTIME cost
WORD[0x74744+75t+0x3e] (the same word the tick compares at 0x46c2c), and
0x44182 `mov [ebx+0x764a0],ax` = PROGRESS := COST. NO owned byte, NO seen byte,
NO target clear, NO event post. (2) THE COMPLETION IS THE ORDINARY RESEARCH
TICK FUN_00046aec (SOLE CALLER 0x2502f in the turn resolver FUN_00024f24 —
get_function_callers count 1): tail 0x46c4d owned |= 1<<race, 0x46c5d seen |=
1<<race, 0x46c67 target := 0xffff, 0x46c75 progress := 0, PLAYER GATE 0x46c7e
`cmp al,[0x7458e] / jnz next`, then 0x46c8f `eax=0x7a35c, ecx=0, edx=0, call
0x55a60` = RING TOPIC 0 = help.txt event00 "%s Science Report: Our researchers
have discovered %s." (Go^to^Research msg 1 + OK msg 0), then 0x46c96 ->
0x46cac = the topic-0x15 first-ship one-shot (gate [esi+0x1d6e]==0, four-flag
test FUN_00046cf0, stores -1). THE NOTICE HAS ONE POSTER IMAGE-WIDE AND IT IS
ON THE TICK — an ability that completes inline can NEVER show it, which IS the
user's defect. THE POPUP IS "THE NEXT DAY" BECAUSE THE TICK DELIVERS IT.
(3) ORDERING MEASURED, NOT ASSUMED: in FUN_00024f24 the research tick call
0x2502f precedes the per-race ability leg (0x25083 AI loop / 0x250a5 own race ->
0x3e6e0 -> 0x3ea54 -> 0x3eb3c), and the human fires from the dialog BETWEEN
turns, so fire -> next tick -> completion + notice == one day later. The port's
ui.cpp calls fireAbilityFor between advance() calls, so deferring the completion
to researchPhase reproduces the vendor ORDER for the human path for free.
(4) THE PORT CHANGE (fidelity, not a deviation): campaign.cpp case
FreeResearch is now what 0x4414e is — `techProgress[o] = runtimeCost(t)` and
NOTHING ELSE (no owned/seen write, no queuedTech clear, no inline completion
event; the empty-target leg writes nothing at all, per 0x44165). The existing
researchPhase completion leg (0x46c4d/4b/67/75 analog + the tRESEARCH-EVENT
topic-0 event00 post behind the player gate) completes it on the NEXT tick, and
the abres19 "Done. Your research will be complete in one day." panel the confirm
leg already swaps in (tABIL-USE) stays the fire-time feedback — nothing new is
said at the fire site. PINS: tres23_ready_fire_defers_completion_and_the_notice_
arrives_next_turn (fire: NOT owned, NOT seen, target intact, progress == cost,
ZERO topic-0 notices; one advance later: owned + seen + exactly ONE topic-0
notice naming the tech at turn fire+1, star==-1 per 0x46c8f ecx=0); t256 species
pin now expects the tick's "owner 1 researched X" line; test_seenbadge_tsysscr12
seenTech-writer census 3 -> 2. SUITE 844/0 ZERO WARNINGS; MUTATION 4/4 CAUGHT
scripts/tABILEVENT_mutate.py (M1 inline completion restored, M2 progress write
dropped, M3 target cleared at the fire site, M4 notice leg dropped -> exactly
the D44 regression pin), md5-verified restore 25f281543dd1a47c7e5349b258d0f5b6.
(5) A DOC CLAIM IS REFUTED AND CORRECTED IN PLACE: the tSYSSCR-12 S6 note
("FreeResearch tail sets BOTH bytes / 0x4414e-tail pair law") is WRONG — 0x4414e
writes one word, so rec+0x4b SEEN has exactly TWO port writers (completion
0x46c5d + grant 0x46f64), matching the vendor census. research.md S19 and
ships.md S75 corrected. VISIBLE UPSHOT: the research-tree NEW badge (frame 3,
sole reader 0x4843d) now arrives for an ability-completed tech on the SAME tick
as a normal completion instead of at the fire instant.
(6) LEDGER: OQ-ABILUI CLOSED on BOTH D44 items (item 1 tABIL-USE as a CITED
DEVIATION, item 2 tABILEVENT as fidelity); the OQ-RESEARCH residue F11 is
CLOSED by (1)-(4) and seam S5 by tABIL-USE. ledger_audit + ledger_index_check
both OK (rows=20 closed=18 open=[OQ-016,OQ-019]; OQ-ABILUI is a D-group row the
numeric auditor does not index). docs/DECISIONS.md carries the user-facing
write-up under D44 (no decision needed — this one matches the vendor).
(7) RESIDUE (named, player-invisible): the port runs abilityPhase BEFORE
researchPhase inside one advance(), so an AI-row FreeResearch completes one
tick earlier than the vendor's tick-then-ability order; notices are
player-gated (0x46c7e) so nothing observable differs. DO NOT reorder the phases
without re-measuring the ForcePeace/BlockStarLanes-vs-combat order documented
in docs/re/abilities.md "Turn order".
(8) HARNESS: the Ghidra MCP is live on 127.0.0.1:8089 with ascend_restored.bin
(decompile_function / disassemble_bytes / get_function_by_address /
get_function_callers all worked); tool_call accepts ONE local tool per call, so
parallel Ghidra reads must be separate tool_call entries. get_function_by_
address(0x46c4d) returns the ENCLOSING FUN_00046aec — the completion tail is
not its own function, so read raw ranges with disassemble_bytes. run_tests
takes a substring filter arg (tests/main.cpp t295).

LANDED tABIL-USE 2026-12-07 (D44 ITEM 1 "DON'T SHOW THE USE BUTTON WHILE
CHARGING": THE VENDOR DOES SHOW IT — MEASURED; THE FIX SHIPS AS A CITED
DEVIATION BUILT FROM THE VENDOR'S OWN SUPPRESSION MECHANISM; SEAM S5 CLOSED;
NEW LEDGER ROW OQ-ABILUI OPEN ON D44 ITEM 2; SUITE 838->844/0 ZERO WARNINGS).
(1) THE MEASUREMENT (docs/re/_wip_tABILUSE.md W1..W6, work/ascend_restored.bin
via Ghidra + raw disasm). THE DIALOG IS A PARSED RECORD ARRAY: loader
FUN_00034148 builds 10 records of stride 0x1b at window-record+0xc95 (zero-init
loop 0x34155..0x34168 zeroes [obj+0xcac+0x1b*k] k=0..9 = field +0x17;
0x10e/0x1b == 10 exactly). Record layout from the loader's own writes: +0 TYPE
(0 text / 1 button), +1/+3 shorts, +5 text ptr, +9 short, +0xb style ptr, +0xf
flag word (|=1/2/0x10/0x20), +0x13/+0x15 position shorts, +0x17 next-link
(0x349ce writes -1, bumps obj+0xdab). THE PAINTER FUN_00034a04 walks it (ADD
EBP,0xc95 @0x34bcd; advance ADD EBP,0x1b @0x34cec; bound obj+0xda3) and
DISPATCHES ON THE TYPE BYTE: 0x34bfb MOV AH,[EBP]; AH==0 text draw
0x34c02..0x34c43 (x=WORD[rec+0x13] y=WORD[rec+0x15], text [rec+5], font table
0x6fd44, CALL 0x5caac); AH==1 button draw 0x34c48..0x34ccc (flag [rec+0xf]
bit1 = centring branch, CALL 0x2fb38 — NO state/disabled operand ANYWHERE in
the button path, so A GREYED BUTTON DOES NOT EXIST in this engine); AH==2 ->
0x34cce CMP AH,2 / JZ 0x34ce4 = DRAW NOTHING, falling into the loop tail so the
suppressed record STILL CONSUMES ITS SLOT (records carry absolute coords ->
nothing slides); any other type -> 0x34cd3 CALL 0x2a438 EDX=0x1afd parse trap,
so 2 is first-class and intended.
(2) THE ONLY TYPE-BYTE WRITE IN THE IMAGE LANDS ON THE CHARGE-LINE RECORD, ON
THE READY LEG. 0x37bb9 `MOV byte ptr [EBP+0xccb],2`. scripts/tABILUSE_recscan.py
proves uniqueness two ways: disp32 `cb 0c 00 00` has EXACTLY ONE hit image-wide
(0x37bbb), and only THREE stride-0x1b walks exist near the array (0x34176
loader, 0x34ba1/0x34cec painter), none writing a type byte. 0xccb == 0xc95 +
2*27 == records[2].TYPE, and the same handler sprintf's the countdown into
obj+0xcd0 == records[2]+5 == THAT RECORD'S TEXT POINTER (0x37c15/0x37c2b) —
vendor-attested record identity. For a charged block records[2] IS the third
text block, help.txt "It will take %d day%s to amass the energy needed to use
your ability." (abil19 = extracted/ascend00/help.txt 2434..2437; census 14 of
21 abil blocks carry it == exactly the 14 with a msg-1 Use^Ability button; the
7 passives carry neither). The write sits on the READY leg of the 0x43b50 probe
(0x37bb4 CMP EAX,-1 / JNZ 0x37bc5: not-ready rebuilds the line from static.txt
0x1c ""/0x1d "s" with the day count WORD[0x6780+2*ab] - [rec+0x19e]). SO THE
VENDOR HIDES THE COUNTDOWN WHEN READY AND SHOWS IT WHILE CHARGING — THE
OPPOSITE OF HIDING THE BUTTON. SEAM S5 (abilitylaw.h "what +0xccb=2 paints is
unmapped") IS CLOSED BY THIS.
(3) NO READINESS GATE EXISTS ON EITHER PATH. Rail press 0x55ffb -> 0x56d1c
"ABILITYWIN" (0x85975) -> opener 0x37b14, no readiness test anywhere on it
(0x55fcb/0x55fd8 gate [EBP+0x48a6]/[EBP+0x48aa], a different branch). Fire arm
0x37c9c CMP EBX,1 / JZ 0x37cad -> `edx=1, call 0x43b50`, return IGNORED
(0x37cb6..0x37cef goes straight to sprintf("abres%02d")+0x33f40), so an unready
press consumes nothing (0x43b82 returns before any write) yet STILL swaps in the
abres19 "Done. Your research will be complete in one day." panel. THAT LIE TO
THE PLAYER is what D44 item 1 reported, now reproduced from code. The help-block
button msg fields ARE msg 50's param1 (abil19 2439..2445 Use^Ability msg 1 /
Cancel msg 0; dispatch 0x37b90/0x37b9c/0x37c9c), which means the bare msg==1
arm at 0x37b9a is the PANEL-PRIME leg (builds the charge line / hides record 2
when already ready), not the button — that is why the countdown is on screen the
moment the dialog opens.
(4) THE PORT CHANGE (a CITED DEVIATION using the vendor's own mechanism, NOT an
invented grey-out): ui/abilitylaw.h gains abilityIsReady(charge,cadence) ==
!(cadence > charge) (the 0x43b7c gate inverted) and abilityFaceVisible(b,ready)
== ready || b.msg != 1, plus abilityButtonHitReady() = the existing hit law with
the predicate INSIDE the walk so a hidden face still consumes its slot (0x34ce4
semantics) and a click on it returns -1 = the vendor's ABILBUTTON0/1
msg-50-param1-0 full-rect dismiss (windows.txt ln2152-2185) — no new click
semantics. ui.cpp draw loop skips an invisible face but still advances
bx += w + 10 (Cancel does NOT slide left); the click path calls
abilityButtonHitReady so draw and hit cannot drift. The parsed table is
UNTOUCHED (panelForIndex still returns Use+Cancel verbatim) and the vendor's own
charge-line cue is UNTOUCHED (draws only while not ready). Net player-visible
effect: while charging the dialog shows the countdown and Cancel only, and the
misleading "Done." panel can no longer appear from an ungated click; when ready,
Use draws and fires exactly as tRES23 pinned. PINS
tests/test_abilitygate_tabiluse.cpp x6 (predicate = the gate inverted incl. the
cadence-0 passive case which satisfies it harmlessly because the 7 passive
blocks carry only OK msg 0; fire face hidden while charging / Cancel never /
result-panel OK never; hit-on-hidden-face -> -1 dismiss while Cancel holds its
own slot in BOTH states; parsed table still carries both buttons + the
14-charged/14-charge-line census; unready fireAbilityFor consumes nothing
0x43b82; wiring pins that BOTH draw and hit consult the predicate). SUITE
844/0, zero compiler warnings.
(5) THE DISAGREEMENT IS ON THE RECORD, NOT BURIED: D44 asked "RE the vendor
button state (gated draw vs disabled draw — derive which)". THE ANSWER IS
NEITHER. Recorded in docs/DECISIONS.md under D44 with the one-line revert
(ui/abilitylaw.h::abilityFaceVisible) if the user prefers vendor-exact
behaviour. This is the first D44 item where vendor fidelity and the user's
request point in opposite directions — expect the same shape again and record
it the same way.
(6) LEDGER: new row OQ-ABILUI opened in docs/OPEN-QUESTIONS.md with item 1
CLOSED AT MEASUREMENT + PORTED, and the row STAYS OPEN on D44 ITEM 2 (no
research-completion popup the day after a Chamachi fire — almost certainly the
OQ-RESEARCH F11 residue: the vendor's FreeResearch sets progress:=cost and runs
the completion (owned/seen bytes + target clear + event00 notice) on the NEXT
research tick 0x46c4d/0x46c5d/0x46c67/0x46c8f, while the port completes inline
at the fire site, so the notice leg never runs). ledger_audit +
ledger_index_check both OK (rows=20 closed=18 open=[OQ-016,OQ-019] — OQ-ABILUI
is a D-group row like OQ-SYSSCR/OQ-PLNSCR/OQ-RESEARCH, which the numeric-row
auditor does not index).
(7) HARNESS NOTES FOR THE NEXT SESSION: (a) the Ghidra MCP is LIVE on
127.0.0.1:8089 with ascend_restored.bin loaded — decompile_function /
disassemble_bytes / get_function_by_address all worked this iteration, so
prefer them over raw capstone and use raw byte-scans only for uniqueness proofs
(capstone 5.0.7 lives in /home/hrethric/tools/revenv/bin/python, NOT the
project .venv); (b) scripts/tABILUSE_recscan.py is reusable for any
"who touches this window-record field" question (disp32 sweep over a field
range + stride-walk finder + string-pool dump) — NOTE its string-pool dump
printed garbage for the 0x1a0d/0x1acd pool addresses: those are POOL INDICES,
not file offsets (the pool->file delta 0x82bb0 from tRES23 applies; do not read
pool indices as file offsets); (c) the sitting check was run and NO new sitting
is owed — live-timeline.jsonl mtime 2026-12-06 21:04 predates the last commit;
(d) STATE.md is at 11 blocks after this landing -> rotate --keep 10 + verify.
(8) MUTATION PROOF 3/3 CAUGHT, md5-verified restore (the first wiring pin MISSED
mutant 3 and was tightened for it — see docs/re/_wip_tABILUSE.md W7: pin the
ARGUMENT `shown->buttons, abilReady,`, not the callee name, and count both live
abilityIsReady call sites). (9) ROTATION HARNESS FIX: rotate_landed.py refused
to run because docs/LANDED-ARCHIVE.md had LOST its "Rotations performed (newest
first):" header line (the tROTATE-1 write dropped it) — restored, and the
script's marker insert moved from the BOTTOM of the marker list to the TOP so
the header keeps the newest-first order it promises. Markers live only in the
header, so this cannot touch block bytes; verify_rotation.py against
/tmp/STATE.pre-tABILUSE.md prints VERIFIED ROTATION OK (10 kept + 1 moved,
archive 181 -> 182 blocks, zero deleted lines in the archive diff).

LANDED tROTATE-1 2026-12-07 (STATE.md CONTROL-FILE ROTATION: 925,029 BYTES ->
56 KB, 191 LANDED BLOCKS -> 10 IN PLACE + 181 IN docs/LANDED-ARCHIVE.md,
MULTISET CONSERVATION PROVEN BLOCK-BY-BYTE; THE D43 PUSH VERIFIED
ALREADY-LANDED (THE STEERING ALARM WAS A FALSE POSITIVE); NO OQ ROW MOVED —
strict-close, open=[OQ-016,OQ-019] unchanged; law docs/re/_wip_tROTATE1.md).
(1) STEP 0 PUSH VERIFICATION — THE STEER'S ALARM WAS A FALSE POSITIVE AND NO
PUSH WAS OWED. `git ls-remote ... refs/heads/main` = 84af3ef vs local HEAD
17ad2c70 looks like a dead mid-flight push, but the two CAN NEVER BE EQUAL BY
CONSTRUCTION: scripts/publish_public.sh runs filter-branch three times (vendor
index strip, ISP-token tree scrub, commit-message scrub) and rewrites
author/committer to Weyland Smith <weylandsmith@users.noreply.github.com>, so
every public SHA is a different history from the private repo. MEASURED THE
RIGHT WAY: fetched FETCH_HEAD tree f92f0620788bd5d6a68df03bb476ad3e94c8ab49 ==
export /tmp/pubpush-tpush5c tip tree f92f0620..., both 954 commits, remote tip
subject == local ad7e3c42 subject. Local HEAD is one DOCS-ONLY commit ahead
(17ad2c70 = the push row's own STATE.md + _wip bookkeeping, written after the
export was cut — same shape as tPUSH4). LAW BANKED: for this repo compare
TREE + commit count + subject, never ls-remote SHA vs local HEAD; a future
"the push died" alarm must re-run this test before pushing.
(2) THE MEASURED SHAPE (why the file was 925 KB): 190 block starts, not the
109 the steer counted — the dominant form is a BARE `LANDED ` line (88) not
`## LANDED` (109), and 8 lines that merely BEGIN with the word LANDED are
wrapped paragraph continuations, excluded only by requiring a 2026-MM-DD date
in the first 110 chars (counting by heading level is wrong BOTH ways). Bytes
295..EOF = 904,183 of the 925,029 were LANDED blocks; the superseded
NEXT-ACTION pile the steer blamed was only 4,203 bytes (tPUSH5 had already
collapsed it to one nesting level). File order is NEWEST-FIRST (8 of 189
date-order violations, all in the tail from out-of-order appends), which is why
the rotation keeps the TOP 10 and refuses to sort — sorting would reorder those
stragglers, and this is a move, not a rewrite.
(3) TOOLING + SAFETY PROOF. scripts/rotate_landed.py enforces, in code: a
lossless partition check BEFORE writing (pre + all blocks == original bytes); a
verbatim check after assembly; a newest-first guard that REFUSES to rotate if
the newest block by date is not inside the kept top-N (catches the write-side
failure mode of appending a LANDED block at the BOTTOM, which would archive
fresh work). IT CAUGHT ITS OWN BUG, TWICE, IN THIS ORDER, AND BOTH ARE FIXED:
  (3a) keep-side inversion — the first draft moved blocks[:N] and kept the
       TAIL, i.e. it archived the 10 NEWEST and kept the 10 OLDEST. Caught by a
       --dry-run printout before any write (STATE.md would have gone to 42 KB
       by discarding current work). STATE.md's own order is NEWEST-FIRST, so
       the kept set is the TOP N; the script now refuses to sort (sorting would
       reorder the 8 date-order stragglers in the tail — this is a move).
  (3b) MARKER ABSORPTION, found by the verifier on the SECOND rotation: the
       first archive layout put each rotation's marker line between block
       groups, but block splitting starts a block at a LANDED line, so
       rotation #1's marker was absorbed into the TAIL of rotation #0's last
       moved block — content preserved, byte-identity broken (verify reported
       "block 10 differs", a TRUE positive, not a false alarm). Fixed by keeping
       ALL marker lines in the archive HEADER, never between blocks
       (scripts/rebuild_archive.py rebuilt the archive byte-verbatim from
       /tmp/STATE.md.pre-rotate; 0 blocks now contain marker text).
  (3c) the verifier itself was wrong first: it assumed ONE rotation
       ("re-assemble the pre-copy by concatenating STATE.md then archive
       blocks"), which is meaningless after rotation #2 (reported 191 vs 11).
       Rewritten to the rotation-count-independent invariant: MULTISET
       CONSERVATION — every pre-copy block survives byte-identically in
       exactly one of the two files, nothing in both, nothing duplicated.
(4) STATE.md NOW: NEXT ACTION carries ONE task (tWARN-PUSH5, unchanged — a
user-reported public-build defect outranks census work), the nested "---
preserved queue (do not lose" pile is DELETED and replaced by a FLAT
`## QUEUE` section (SEAM G3, tSYS2-BG BG-2/BG-3, OQ-PLNSCR seams) plus a
CLOSED-DO-NOT-RE-RUN line for tADJ-AI-ONSET (confirmed ABSENT from
docs/REFUTED-ROUTES.md — grep count 0 — so it stays a queue warning, not a
refuted route). Scheduler extractor re-verified after the edit: `awk '/^#+
*NEXT ACTION/{f=1;next} f&&NF{print;exit}'` -> "NEXT tWARN-PUSH5 ...", field 2
= tWARN-PUSH5, so trigger-C queue-drain detection is unaffected. Ledger
untouched: ledger_audit.py rows=20 open=['OQ-016','OQ-019'] closed=18, LEDGER
AUDIT OK.
(5) REGRESSION GUARD (the October slim grew straight back, so the rule is now
enforced): scripts/gate.sh section 3b FAILS the gate if docs/STATE.md exceeds
256,000 bytes (message names rotate_landed.py) and FAILS if
docs/LANDED-ARCHIVE.md is missing or empty — deleting instead of moving is the
rotation's one unrecoverable failure mode. docs/TASK_CONTRACT.txt step (c) now
carries the rotation law: LANDED blocks go at the TOP of the block region,
everything past the 10 most recent goes to the archive, the queue stays FLAT,
superseded queue text is deleted (git history is the archive) — the "preserved
next row (do not lose)" habit is retired by name.

LANDED tPUSH5 2026-12-07 (D43 PUSH GATE: PUBLIC main a7f3861 -> 84af3ef,
39 COMMITS SHIPPED; law docs/re/_wip_tPUSH5.md; NO OQ ROW MOVED — strict-close,
a push ships code and measures nothing; open=[OQ-016, OQ-019] unchanged).
SITTING CHECK: work/r1/playcap/live-timeline.jsonl mtime 2026-12-06 21:04 is
OLDER than the last commit (2026-12-07 08:39) = the rig recording, NOT a new
sitting; no r1_t85g_sitting.py re-run owed; assignment stood.
PUSH (per the D42 law, every leg measured): lease sha READ FROM
`git ls-remote` = a7f38613abfd0ef2eea7a67a2b54240b3b7378ff (identical to the
tPUSH4 post-push record — remote unmoved since 2026-12-04); set-url origin
BEFORE fetch (t389 trap); fetch -> FETCH_HEAD == lease == merge-base =>
FAST_FORWARD, foreign commits 0, tree deletions vs remote 0 (95 added / 39
modified); `--force-with-lease=main:a7f3861...` -> PUSH_EXIT=0; POST-PUSH
ls-remote == 84af3effb23eba96d0d1219a0453520098c3b6ed == export tip;
throwaway GIT_ASKPASS reading ~/.config/gh-pub-token DELETED + verified
absent (token never in argv/URL/config). EXPORT x3 (publish_public.sh
GITHUB_USER=weylandsmith): final /tmp/pubpush-tpush5c "OK: vendor-free
history, 10974 objects, 11M .git, tree intact", 954 commits, identity
uniform weylandsmith@users.noreply.github.com / "Weyland Smith" (1 value
each), vendor paths in ls-files 0. FRESH CLONE FROM GITHUB: tip 84af3ef,
954 commits, `diff -rq` vs the export EMPTY, cmake Debug build exit 0,
./run_tests 838 tests / 434 skipped / 0 FAILED — a stranger with no vendor
data builds and passes public main today (with-data total identical:
838 == 838, 434 skips = the guarded subset).
THE VERIFY LEG CAUGHT A NEW GUARD CLASS (5th occurrence of the data-less
family, 1st of the MISORDERED/UNCLASSIFIED kind — docs/re/_wip_tPUSH5.md
P3): export #1 ABORTED (exit 134) instead of skipping. stdout is
BLOCK-BUFFERED so the last name printed is NOT the aborter — re-run under
`stdbuf -o0` to name it. Culprit test_bgstars_tsys2bg.cpp::bgstars_law_tsys2bg:
its REQUIRE_DATA() sat on the line AFTER
`makeCampaignForDemolish(202)` (test_campaign.cpp:78 -> tables(), aborts
without the corpus) — a guard after the call that dies is not a guard. Fixing
it exposed a SECOND offender in the same file, bgstars_cull_law_tsys2bg, with
NO guard at all. WHY THE DRIFT ALARM SAW NEITHER (MEASURED by loading
scripts/tGUARD_census.py and running its regexes against the original file):
DATA_SIG match = False, LOADER_SIG = True — the file reaches the corpus PURELY
through the shim, never naming kRepo/extracted//a media extension, so
`if not DATA_SIG.search(src): continue` classified the whole FILE as
non-data-reading and BOTH checks skipped it. The census is also INFORMATIONAL
(no tGUARD reference in gate.sh), so the export's data-less suite run is the
ONLY enforcement of this class — that leg is load-bearing, keep it.
HARNESS WORK (so this stops costing one export cycle per offender):
scripts/tPUSH5_find_dataless_aborters.py runs all 838 test names in separate
processes through the runner's t295 substring filter, turning "first crash"
into a complete census in ONE pass. Its first run found exactly the two
offenders plus ONE FALSE POSITIVE (scroll_clamp_wired_painter_tRS_SC) caused
by the harness's own cwd — source-grepping pins resolve "src/ui/ui.cpp"
relative to cwd and gate.sh runs run_tests from the REPO ROOT, so the census
now defaults to cwd=build/.. (argv[3] override); re-run on the shipped export:
"ran 838 tests individually; 0 non-skip non-pass". tGUARD_census.py gains
misordered_guards() (a guard that runs after a data-loading call:
makeCampaign*/tables()/load[A-Z]*/DipFile/.load(/.loadFromFile() — POSITIVE
CONTROL: names test_bgstars_tsys2bg.cpp::bgstars_law_tsys2bg against the
unfixed copy, 0 hits on the fixed tree) and the DATA_READING =
DATA_SIG|LOADER_SIG classifier (80 -> 81 data-reading files; the newly-listed
test_speciesportrait_t441.cpp passes data-less and stays in the informational
backlog — per the standing law only MEASURED failures get guards, blanket
guarding would skip ~300 data-less-passing tests). FIX COMMITS 0dbf7dc3
(bgstars_law guard + misordered_guards) and ad7e3c42 (bgstars_cull guard +
DATA_READING + the census runner); both are IN the pushed history and the
fixed scripts ship. Working repo with-data suite 838/0; final gate
GATE_EXIT=0; ledger_audit OK (rows=20 closed=18 open=[OQ-016, OQ-019]).
OPENED BY THIS ITERATION: the 5 fresh compile warnings the pushed build
emits = NEXT ACTION tWARN-PUSH5 above.

LANDED tPLN2-6 2026-12-07 (D43 PLANET ITEM 6: THE PLANET POPUP "AUTOMATE"
BUTTON — CLOSED AT MEASUREMENT + PORTED; law docs/re/_wip_tPLN26.md A1..A17;
ledger OQ-PLNSCR item 6 CLOSED, row stays OPEN on SEAM A1 + popup-text
seams). THE EARLIER "GOVERNOR-SET ORDER" GUESS IS REFUTED: Automate is a
QUEUED BUILD ORDER. MEASURED (work/r331_disasm.txt byte-exact): handler
0x3da8e = call fn 0x38840 MODE 2 (0x38a38..0x38a99) then parent msg 0x32
dismiss UNCONDITIONAL (refusal silent, 0x38b92). GATE = the generic build
checker 0x3830c(world, cell, 35) == -1 — RULE F 0x38576..0x385b5: cell
ACTIVE, not Ship, NOT ALREADY AUTOMATED (state-word bit1); pop headroom
0x383b3 pops - [0x4c] + UPOP(queued) >= UPOP(35). THE TAIL 0x38a9f..0x38b89
QUEUES world +0x52=cell / +0x54=35; the cell item byte is NOT touched at
press time (0x38b16). THE AUTOMATED FLAG LANDS AT BUILD COMPLETION (0x3920d
`or word[rec+2],2`), cleared only by Abandon's destroy (0x38a09 word:=0);
the recalc NEVER READS bit1 (A14: display + refusal only). COST: completion
picker 0x394d8 prices from the QUEUE CELL'S item byte (0x394f1), x3 ONLY
when THAT byte is 35 (0x39545) — the x3 is keyed on the CELL not the order
item (A12); cell-less queue 0xffff = never completes (A13, seam S4). POPUP
TEXT 0x3df4c fallthrough: an item-carrying cell shows ONE line "Automated "
(static 0x54) + name + " on %s Square" (0x55) iff bit1-set AND surface
(0x3dff); orbital drops the suffix (0x3dffc). PORT: Campaign::automateCell,
PlanetState.cellAutomated, completion leg, pendingCostFor cell-operand,
RULE F in placementBlock, popup text in squareInfoLines, kPbAutomate
dispatch (refusal gone); pins test_automate_tpln26.cpp (6 tests) mutation
4/4 KILLED (RULE F gate, active-cell gate, completion leg, cost operand);
suite 838/0 (was 832). Two earlier pins updated to the measured law:
test_planetview_t418b (item 35 IS RULE-F-gated — the old exempt pin was
wrong; 35 is NOT the Growth Bomb, planitem row 35 = Automation) and
test_automation_tsysscr14 x3-wiring (gate now routes pendingCostFor).

LANDED tRES23 2026-12-07 (D43 RESEARCH ITEM 3: THE CHAMACHI ABILITY
"finish current project in one day" — CLOSED AT MEASUREMENT + PORTED; law
docs/re/ability-fire-tres23.md F1..F11 + abilities.md §2/§3 amendment;
ledger OQ-RESEARCH item 3 CLOSED, row stays OPEN on named residues S1/S5/
F11/msg-forwarding). THE DEFECT WAS STRUCTURAL: the port had the ability
BODY (0x4414e, t256) firing only via the turn-loop auto-fire — a path the
VENDOR DOES NOT HAVE FOR THE HUMAN. MEASURED (raw capstone
work/tRES23_opener.asm + work/tRES23_handler.asm): (1) FUN_00043b50 has
EXACTLY THREE callers image-wide (E8-rel32 scan): 0x37baf + 0x37cb1 inside
the ABILITYWIN msg handler 0x37b6c (class-record slot file 0x8893c), and
0x3eb3c the turn loop. (2) THE TURN LOOP NEVER FIRES THE PLAYER: 0x3e7cf
counts row+0x19e up for EVERY row incl. the player's, 0x3eb22
`cmp dh,[0x7458e]` skips the player row unless autoplay dword [0x10ba4]==-1
(measured 0 in 317/317 banked saves, scripts/tRES21_eventflag.py); at EXACT
equality 0x3e803 the player gets ring event TOPIC 24 (0x3e807 edx=0x18 =
help.txt 2982..2991 "Your species has amassed enough energy to use its
special ability.", ONE OK button msg 0, no goto). (3) THE HUMAN FIRE IS THE
DIALOG CONFIRM LEG: msg in [1,0x32] -> 0x37bab QUERY (edx=0 probe leg
0x43b93: verdict only, touches nothing; not-ready rebuilds the "%d day%s"
line 0x37bc5); msg 50 && param1 1 -> 0x37cad FIRE (`edx=1, call 0x43b50`)
then sprintf "abres%02d" + 0x33f40 SWAPS the panel to the result block
EITHER WAY; else 0x33ff8 dismiss. windows.txt ABILBUTTON0/1 = full-rect
msg-50/param1-0 dismiss backdrop; the help-block buttons carry msg 1
(Use^Ability)/0 (Cancel/OK). (4) THE GATE IS THE BODY'S OWN 0x43b7c
(`cad > counter` -> return 0 touching NOTHING); a ready fire pre-stores 0
at 0x441c9 and every case exits via 0x4400a `mov [row+0x19e],temp` — A FIRE
CONSUMES THE CHARGE EVEN WHEN THE BODY NO-OPS (FreeResearch empty-queue leg
0x44165 jumps straight to the reset). (5) abres result blocks: 14 in
help.txt == exactly the charged indices {5..14,16,17,19,20} (corroborates
the t100 cadence census from an independent data file). PORT:
Campaign::fireAbilityFor (gate 0x43b7c -> body -> reset 0x4400a) with the
body switch extracted verbatim to abilityBodyFor shared with abilityPhase;
abilityPhase player leg counts up but NEVER auto-fires, posts the topic-24
readiness notice at exact equality once; ui.cpp routes the DRAWN button
face's msg (Use^Ability -> fire + abresNN result-panel swap via
loadAbilityResultPanels, 21-slot normalised; any other inside click ->
dismiss; outside inert), "%d day%s" line drawn only while NOT ready;
layout.h topic-24 notice goto. PINS tests/test_abilityfire_tres23.cpp x10
(counts-never-fires; notice once at turn 89 verbatim; not-ready fire
touches nothing; ready fire completes the QUEUED row + consumes; EMPTY-
QUEUE FIRE STILL CONSUMES; AI rows still auto-fire; abres census + abres19
verbatim; button-hit routing; topic-24 one-OK-no-goto; wiring greps) —
SUITE 822->832/0; MUTATION 6/6 CAUGHT scripts/tRES23_mutate.py md5-verified
restore; gate GREEN (GATE_EXIT=0). RESIDUES (row stays OPEN): S1 the
vendor's per-button split of the ABILBUTTON0/1 full rect unmapped (the port
hits the drawn faces); S5 what window byte +0xccb=2 paints unmapped (sole
reference 0x37bb9); F11 the vendor's FreeResearch sets progress:=cost and
COMPLETION runs on the NEXT research tick (0x46c4d/0x46c5d/0x46c67/0x46c8f)
while the port completes inline at the fire site (the t256 law, pinned
there) — one tick early, its own row if tick-exact ordering is ever wanted;
the window library's msg->param1 forwarding site is not measured (the
dispatch endpoints and the help/windows.txt msg fields ARE).

LANDED tRES2-2 2026-12-06 (D43 RESEARCH ITEM 2: TREE CONNECTOR LINES VANISH
AS CIRCLES SCROLL OFF + SPURIOUS STRAIGHT-DOWN LINES TOUCHING CIRCLE TOPS —
CLOSED AT MEASUREMENT + PORTED; law docs/re/_wip_tRES22.md T1..T5 +
research.md S21; REFUTED-ROUTES tRES2-2 entry; suite 817->822/0 incl. pins
test_researchedge_tres22.cpp x5; mutation 5/5 CAUGHT scripts/tRES22_mutate.py
md5-verified restore; probe scripts/tRES22_stacknorm.py = esp-relative slot
normaliser for capstone dumps). ONE CAUSE, TWO SYMPTOMS. THE VENDOR LAW
(raw capstone of work/ascend_restored.bin: edge loop 0x48275..0x48383 in
work/tRES22_edge.asm, projection 0x53374 in tRES22_proj.asm, line primitive
0x5bf71 in tRES22_line.asm): (1) the research edge loop gates ONLY on the
0x46d3c DRAW SCOPE (outer 0x48566 + per-prereq 0x48298) — NO on-screen
visibility gate on either endpoint; an ancestor scrolled above the window
KEEPS its line. (2) THE PROJECTED WORD IS SIGNED: 0x53374 stores 16 bits
(0x533b4 `mov word[ebx],ax` after the 235/240 centre add 0x533cb) and every
consumer reads it back as a SIGNED int16 via a dword load TWO BYTES BELOW the
array + `sar 16` (draw 0x48327/0x4832f, blit 0x48496..0x484a5, hit sub
0x474fd/0x47503 vs signed mouse dwords ds:0x484ec/0x484f0) — a node above the
window reaches the line primitive NEGATIVE (worked example: world Y=0 at
posY=100, vZ=150 -> -556, NOT +64980). (3) The line primitive 0x5bf71 clips
PER PIXEL to the window rect (rect arg = window struct +4 = RESWIN
7,46-476,472 windows.txt; clamps 0x5bf94..0x5bfe7; its ONLY reject 0x5bffb
tests RECT DEGENERACY, never the segment; raw endpoints kept 0x5c006..0x5c015)
— THAT is why vendor lines keep running to the window edge as circles scroll
off. THE PORT DEFECT: researchview.cpp u16wrap read the word UNSIGNED so
y=-556 became +64980 — the ancestor endpoint landed far BELOW and the segment
ran straight DOWN out of the child's top (symptom 2) — while an invented
`!centres[pr].visible` skip dropped the line that should run up through the
top edge (symptom 1). SDL2 2.32.4 RenderDrawLineBresenham (SDL_render.c
2852..2872) pre-clips only the viewport bbox then rasterises under
renderer->clip_rect, so the signed endpoints under the existing RESWIN clip
{7,46,470,427} reproduce the vendor per-pixel clip. PORT: resVendorWord =
int16_t(v&0xffff) at both projection sites (researchview.cpp); edge gates
legal&&legal via new resPrereqEdge (0x48566 && 0x48298, no visibility skip;
endpoints (this.x,this.y-27)->(prereq.x,prereq.y+27) 0x48353/0x48334) consumed
at ui.cpp; test_starttech_tpf8's wiring pin RESEATED from the refuted
`.visible` grep to the measured gate. MUTATION NOTE: an M4 that added
`hi<0||lo>479` to the clip reject SURVIVED as a TRUE EQUIVALENT mutant (after
the clamps it can never fire) — replaced by the clamp-removal mutant, CAUGHT.
SITTING CHECK THIS ITERATION: tail 400 KB = 16 rows all turn 1086 = ring
banked max, zero USER: lines — no new sitting, assignment stood.

LANDED tRES2-1 2026-12-06 (D43 RESEARCH ITEM 1: COMPLETIONS NOTIFY NOT AT
ALL + RESEARCH SITS IDLE — CLOSED AT MEASUREMENT + PORTED; law
docs/re/_wip_tRES2-1.md T1..T11; suite 813->817/0 incl. pins
test_researchnotice_tres21.cpp x4; mutation 5/5 CAUGHT
scripts/tRES21_mutate.py md5-verified restore; both binaries build clean).
THE REPORTED "SITS IDLE" HALF IS NOT A DEFECT: the vendor leaves the human
research queue EMPTY after a completion (target word := 0xffff at 0x46c67, no
re-pick; the picker 0x40018 runs for the player row only when ds:0x10ba4 != 0
OR DAT_0x764ae == -1, and ds:0x10ba4 == 0 in 317/317 banked saves —
scripts/tRES21_eventflag.py, which also reads the human target word
0x76492[0] = 0xffff in 81/317 and a live row in 236/317). The first hypothesis
this iteration (that the port's idle leg early-continue starved an armed row)
was REFUTED by re-reading 0x46bb9/0x46bcb and is recorded as such in
_wip_tRES2-1.md T1. WHAT WAS ACTUALLY BROKEN — three things, all measured:
(1) THE RUINS-DISCOVERY NOTICE NEVER SHOWED. FUN_00046e84 (free-tech grant,
    sole caller 0x39173 = the Xeno Dig completion tail) posts ring topic 0x16
    at 0x46f8e (eax 0x7a35c, ebx = picked row, ecx = the dig planet record the
    caller stashes at 0x39162 and the callee saves at 0x46e98), player-gated
    0x46f71/0x46f77 cmp BYTE ds:0x7458e, text = help.txt 2533..2551 event22
    "%s Science Report: Excavation and analysis of ruins on %s has led to the
    discovery of %s!" (Go^to^Research msg 1 + OK msg 0). The port posted
    "granted free tech <name>" with topic=-1/star=-1 and the ui drain admits
    only star>=0 || topic>=0 => NO MODAL EVER. THE PORT COMMENT "vendor event
    text unrecovered" IS REFUTED — the text is in extracted/ascend00/help.txt.
    PORT: freeTechGrantFor(owner, digStar=-1) posts topic 22 + event22 text +
    star = the dig star.
(2) THE FIRST-SHIP-READY NOTICE DID NOT EXIST. FUN_0x46cac runs at 0x46c96
    after EVERY player completion (inside the 0x46c80 player gate): once-ever
    latch on state dword +0x1d6e (test 0x46cb2, set 0xffffffff at 0x46cdf
    AFTER the post), gate FUN_0x46cf0 returns -1 only when ALL FOUR ownership
    dwords [rec+0x47]/+0x92/+0xdd/+0x128 (restree stride 0x4b => ROWS 0..3 =
    Orbital Structures, Interplanetary Exploration, Tonklin Diary, Spacetime
    Surfing — exactly the "generators, engines, and star lane drives" set
    event21's own text names, restree.txt rows 0..3) carry bit 1<<race; posts
    0x46cda topic 0x15 ebx=ecx=0 (help.txt 2935..2950, ONE button OK). PORT:
    Campaign::maybePostFirstShipNotice from the player-only completion leg.
(3) THE EVENTWIN BUTTON/GOTO LAW. Pump FUN_0x55ae8 arms edi = goto msg type
    (0 = none; 0x55d9c test ebx,ebx / je skips it): topic 0 -> 0x14 (0x55bae)
    RESEARCH; topic 22 -> 0x14 via 0x55d12 cmp ecx,0x16 WHOSE FLAGS SURVIVE
    THE UNCONDITIONAL jmp 0x55d69 into je 0x55bae (an earlier read of this
    iteration called this "no goto" — CORRECTED by re-reading the flag
    fall-through, and the correction is self-consistent with help.txt: event22
    HAS a Go^to^Research button, event21 has only OK); topic 21 falls through
    to 0x55d69 with edi=0 = NO GOTO; topics 1/2/15/16/17/18 -> 0x11 PLANET;
    23 -> 0xd; 25 -> 0x14. The port titled the left button "Go to Research"
    for topic 0 ONLY and routed every other topic to the planet view — so a
    topic-22 notice showed "Go to Planet" and a topic-21 notice a DEAD button
    (star -1). PORT: ui/layout.h noticeButtons(topic)/noticeGoto(topic)
    consumed by ui.cpp (the tRESEVENT wiring pin was reseated to grep the
    layout.h home — the law moved, the assertion did not weaken).
RING-POST CENSUS (all 19 call 0x55a60 sites, edx = topic): 390f7 0x19,
39136 1, 393a4 0xf, 3a492 0xd, 3e763 0xb, 3e815 0x18, 3e9ee 0x17, 41c17 0x10,
44823 2, 4612a 0x14, 46233 9, 46c8f 0, 46cda 0x15, 46f8e 0x16, 499e0 0x10,
49cce 0x12, 4b8d3 0xc, 55ef7 0x13, 55fb6 0x13. PORTED TOPICS: 0, 1, 0x15,
0x16. THE OTHER 11 TOPICS ARE AN UNPORTED-NOTICE ROW OF WORK, NOT PART OF
D43 — named so the next session does not re-derive it. EVENT-RING ABI
(0x55a60 post / 0x55ae8 pump): entry stride 10 at +0x475e (word topic, dword
payload, dword aux), count +0x475a, cursor +0x475c, cap 0x20; guard
ds:0x10ba4 == -1 DROPS every event (writer 0x2132b only when config string
0x94f exists; game/ascend.cfg is 12 zero bytes, and the dword is 0 in 317/317
saves -> events are LIVE in real play, so the port's silence was a port gap,
not a vendor-quiet state). NAMED SEAMS: event22's race word uses the port's
standing "player" placeholder (same seam as event00/event25 — the core holds
no species roster) and its planet word is formatted from the dig star via
colonisedOrbit() rather than a planet-record pointer; event21's help block is
TWO blocks (text + newpage + text) joined with the '@' paragraph DSL into one
modal instead of paging.

LANDED tPLN2-5 2026-12-06 (D43 PLANET ITEM 5: THE SHIP PICK OPENS THE SHIP
DESIGN SCREEN — CLOSED AT MEASUREMENT + PORTED; docs/re/_wip_tPLN2-5.md
T1..T11; suite 808->813/0 incl. pins test_shipbuilder_t5 x4 +
test_tpln25_wiring_t5 static wiring pins; both binaries build clean).
THE VENDOR LAW (all cited, flat disassembly primary — Ghidra decompiler
degraded on the flat binary): the row-pick handler fn 0x3aa08 msg-0x1c01
ARMS at 0x3b425..0x3b45d — checker 0x3830c(planet,item,cell) runs FIRST
(-1 = AVAILABLE per the list-fill test at 0x3b786), then `cmp BYTE
[w+0xab],0x17` at 0x3b44a arms WORD[w+0xb0] := the cell; the order 0x38840
(cmd 2) runs UNCONDITIONALLY after (0x3b464) and the popup-close tail 0x3b4ab
sends msg 0x34 whenever w+0xb0 != 0xffff — THE BUILDER OPENS ON THE ARM, NOT
ON THE ORDER'S SUCCESS. The msg-52 handler 0x3b80d gets/creates the orbital
ship record (0x39760, cell must be an orbital slot 0x39780), finds window
NAME "SHIPDESSCREEN" (0x56d1c, string 0x84aa8), binds the ship (0x4da1c),
SHOW state 8 (0x56ad4(1,8,1)). THE CELL-LESS LEG 0x3b3d6 NEVER ARMS (never
touches w+0xb0) — picking Ship with no cell armed does NOT open the designer.
w+0xb0 is written at EXACTLY three sites (0x3b324 cell-click, 0x3b453
row-pick, 0x3b871 msg-52 p2!=0): these are the ONLY builder opens from the
planet screen. WINDOW: windows.txt ln867 SHIPDESSCREEN TYPE 8 STATE "1 8"
rect 7,114-476,472, seven tabs ln897..1002 (WEAPONS 51 HULL 50 DEFENSES 52
ENGINES 54 SENSORS 53 ENERGY 55 SPECIAL 57 — the t264 53/54 swap preserved),
GIZLIST rect 485,86-632,471 with rows at y89 pitch 64 MEASURED on the t253
witness (six 46-px bands 89/153/217/281/345/409; DEFENSES category count 6
fills six). ART: 8shipdes.shp recs 1..7 widths 30/69/30/30/30/30/30 match
the seven tab rects IN FILE ORDER (T10 width census; rec0 dims words are
garbage — shp.md S16 residual class — so NO backdrop blit, honest-vector
frame). PORT: kScreenShipDesign=8 + screenName "Ship Design Screen"
(help.txt ln809); openShipDesign fires on BOTH armed order legs (arm probed
before orderProject, opens on the arm per the vendor) and NEVER on the
cell-less leg; Escape closes and clears the binding; tabs draw from
8shipdes.shp recs 1..7, tab press re-fills the GIZLIST via the t264
category law. NAMED SEAMS (not faked): per-row gizmo ICON art record
indices unmeasured (names drawn); equipped-slot column + cargo band
geometric id only; per-ship design STATE = OQ-019 (no design model — the
panel shows the tab category list); no live-game witness of the opened
screen yet (geometry from windows.txt + t253 witness). THE D43 PLANET GROUP
IS NOW FULLY CLOSED (items 1..5); queue advances to tRES2-1.
