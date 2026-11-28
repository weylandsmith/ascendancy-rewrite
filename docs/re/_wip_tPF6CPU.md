# tPF6-CPU — ORBITAL HOVER CPU REOPEN (D34) — working log

Assignment (STATE.md 2026-11-28): profile the planet-screen hover path on
:99 headless; fix at the mechanism; pin hover-100-moves frame cost bounded.
NOTE honoured: pass 2 (full-boundary line pass) was DELETED tPL-V1g, so ALL
baselines are RE-MEASURED on the post-pass-2 binary — the tPF-6 numbers
(idle 37-42%, slow 47.2%, flood 41.2%) are pre-deletion and stale.

PRECHECKS (done):
- Sitting check NEGATIVE: live-timeline.jsonl mtime 2026-11-26 00:30, older
  than the last iteration commit (183c8e1) — r1_t85g_sitting.py not run,
  assignment stood.
- DECISIONS.md "ADJ OQ-|ADJ D3|USER:" grep: no new ruling block (latest USER
  lines are the 2026-11-09 D1 batch; D34/D35 blocks are loop-authored
  dispositions, not answers). Tree clean at start.

MECHANISM CANDIDATE (from source read, BEFORE probes) [verified code fact]:
blitShapeCircular (rewrite/src/ui/vendortext.cpp:209..) does, PER BLIT CALL:
  1. lib.decode(rec, a)  — full RLE row-walk (walkRows)
  2. fill b=0x55, fill a=0xAA, lib.decode(rec,a) + lib.decode(rec,b) AGAIN
     (the t411 transparent-skip probe = TWO MORE full RLE walks)
  3. per-pixel ARGB composition loop
  4. SDL_CreateTexture + SDL_UpdateTexture + SDL_RenderCopy +
     SDL_DestroyTexture  — texture alloc/free EVERY FRAME
There is NO texture cache anywhere in the blit path. The planet screen
repaints fully every frame (tPF-6 item 12 law, ui.cpp draw block), and
SDL_WaitEventTimeout(16) wakes on EVERY mouse-motion event and repaints —
so hover-event volume multiplies the full per-frame decode+texture cost.
This is the "hover or interact smashes the CPU" shape: idle ~1 repaint/frame
of the same cost, but motion adds repaints whose per-repaint cost is itself
huge (dozens of shape blits x 3 RLE walks x texture churn).
Vendor contrast: the vendor caches the WHOLE .cob shape pool verbatim in RAM
(OQ-004 law — "the cache is verbatim whole-library", shp.md S20.2 quote in
shp.cpp:242) and its blit reads resident pixels; it never re-decodes per
blit. A port-side texture cache is therefore the FAITHFUL direction, not a
deviation.

P1 BASELINE (post-pass-2 rebuild): scripts/tPF6_cpu_probe.sh re-run — see
below.

P1 RESULT [measured, post-tPL-V1g binary, Xvfb :99 seed 5 nav-to-planet]:
  idle 51.2%  slow-hover 53.0%  FLOOD 83.8%  idle-after 57.2%
  (tPF-6's stale numbers were 37-42/47/41 — the flood class is REAL and
  much worse now; the pre-deletion run could not see it.)

P2 BLIT-VOLUME INSTRUMENT [measured, temp counter in blitShapeCircular]:
  idle 3000 blits/4.93 s (~800/s) vs flood 4000 blits/4.58 s (~870/s).
  BLIT CALL COUNT IS FLAT. The flood does NOT add draw calls.

P3 FRAME INSTRUMENT [measured, temp counter after SDL_RenderPresent]:
  idle 100 frames/3.10 s (32 fps) vs flood 200 frames/4.88 s (41 fps).
  DERIVED: CPU-per-frame idle 0.512*1000/32.2 = 15.9 ms, flood
  0.838*1000/41 = 20.4 ms. MECHANISM [verified from code]: every pending
  event wakes SDL_WaitEventTimeout and forces a FULL repaint, and every
  blit inside that repaint re-runs THREE full RLE walks (the t411
  transparent-skip probe decodes twice more) + per-pixel ARGB composition +
  SDL_CreateTexture/UpdateTexture/DestroyTexture churn — ZERO caching in
  blitShapeCircular/blitShapeScaleF/blitShapePalSwap. A real mouse streams
  motion events continuously -> ~60 full 16-20 ms repaints/s = pegged CPU.
  Vendor contrast: whole .cob pool cached verbatim in RAM (OQ-004), blit
  reads resident pixels — a port texture cache is the FAITHFUL direction.

P4 FIX (in progress): (a) (lib*,rec,scale,clipR,palswap)-keyed static
texture cache in vendortext.cpp shared by all three blit composition paths
(decode+compose ONCE per key), releaseBlitCache() called before EVERY
SDL_DestroyRenderer site (textures die with their renderer);
(b) EVENT COALESCING: drain all pending events per loop pass, paint once
(handles every event — the banked trap was a PollEvent that DISCARDED one;
a drain never discards). Ceiling pin: frame-time ceiling witness over 100
warp moves + source-scan cache/release pins + mutation round.

P4 RESULT [shipped]: vendortext.cpp g_blitCache (std::map<BlitCacheKey,
SDL_Texture*>) — key (lib ptr, rec, mode, a, b, palette-ready); FOUR
composition paths (Circular/Scaled, PalSwap, PalRamp, ScaleF) each check
before decoding and blitCacheStore INSTEAD of SDL_DestroyTexture (file-wide:
zero SDL_DestroyTexture(tex) left in vendortext.cpp). Circular key carries
scale (clip maths + texture dims track it). releaseBlitCache() exported in
ui_internal.h; called before EVERY SDL_DestroyRenderer site in ui.cpp (x4:
campaign exit, intro video, font-fail) and title.cpp (x2: loop exit,
boot-fail) — no-op-safe sites included so the rule is absolute and pinnable;
owner-renderer re-check in blitCacheGet is the backstop. ui.cpp loop head:
SDL_WaitEventTimeout(&ev, waitMs) where waitMs = ms-to-paint-slot; drain
`have = SDL_PollEvent(&ev) != 0;` at the chain tail; `if (!paintNow)
continue; nextPaint = SDL_GetTicks() + 16;` gates the draw+pump block. The
old `const bool gotEvent` shape is GONE.

P5 POST-FIX MEASURED (same instruments, same host, seed 5):
  tPF6_cpu_probe.sh: idle 37.4  slow-hover 34.4  FLOOD 37.6  idle-after 37.2
    (pre-fix 51.2 / 53.0 / 83.8 / 57.2)
  frame instrument: idle 62 fps, flood 62 fps (pre-fix 32 / 41);
    per-frame 6.0 ms / 6.1 ms (pre-fix 15.9 / 20.4)
  scripts/tPF6cpu_ceiling_witness.sh VERDICT PASS: storm 35.5 <= idle 37.2
    + 10 (flood adds NO CPU class — the D34 symptom mechanism is gone;
    hover now costs the same as resting on the same screen).
  Idle itself DROPPED 51->37: the texture cache removes the per-frame
  decode+texture churn even without motion (expected consequence, matches
  tPF-6's original 37-42 band — the planet screen floor on this host).

P6 PINS test_hovercpu_tpf6cpu.cpp x3 (CMakeLists entry ADDED; suite
637->640/0/0): cache law (4 gets / 4 stores / destroy-free / scale-in-key
both legs / palette in key / owner-check), release-before-renderer-death
(file-wide scan ui.cpp+title.cpp: every SDL_DestroyRenderer line has a
releaseBlitCache within 6 lines above; anti-vacuity site-count CHECK),
coalescing+slot (drain count==1, gotEvent GONE, gate+advance+bounded-wait
statements, head<drain<paint<present ORDER anti-vacuity).
MUTATION scripts/tPF6cpu_mutate.sh M1-M5 ALL CAUGHT (M1 drop-store 3,
M2 gate neutered 2, M3 drain removed 2, M4 release-at-exit dropped 1,
M5 key skew get-without-scale 1), restore md5-verified both files.

P7 REGRESSION WITNESSES: tESC1_eject_witness.sh ALL LEGS PASS (renderer
recreate cycle across eject with the cache release); tPF3b_witness.sh
RC=0 OVERLAY PASS (planet-screen pixels unchanged through the cached path).

CLOSURE: D34 row tPF6-CPU CLOSED REPRO+FIX (measured mechanism, shipped,
pinned, mutation-proven, ceiling-witnessed). No OQ row touched —
open=[016,019] unchanged. TPF6-CPU-A (user throttle ruling) stays PARKED:
the shipped paint slot is a 16 ms cadence, NOT a hover-throttle deviation,
so no ruling was owed.
