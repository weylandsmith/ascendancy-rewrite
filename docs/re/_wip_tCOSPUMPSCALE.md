# _wip_tCOSPUMPSCALE — one global pump scale, three windows (2026-12-18)

Assignment: docs/STATE.md NEXT tCOSPUMPSCALE-1 — share the measured pump scale
with the system-view pump and port the cosmos '-'/'=' key arms.
Prior art: docs/re/_wip_tRESWINKEY.md (reswin side, LANDED same day),
_wip_tSYS2ROTATE F3 (system-view pump), _wip_t416/_wip_tNGS (cosmos dial pump).

## F0 CORRECTION TO THE ASSIGNMENT'S PREMISE (measured, verbatim)
The assignment names 0x275b0/0x275e4 as "the cosmos arms" for the SYSTEM VIEW.
They are the COSMOSWnd arms (handler 0x26b34 msg-3 tree 0x27614). The SYSTEM
VIEW window (BatModeWnd, dispatcher 0x1aef8) has its OWN pair that the
assignment does not name: **0x1af85 / 0x1afb5**. Both pairs mutate the SAME
global f32 [0x9f108] with the SAME constants, so the port must bind BOTH
screens. Full TRIGGER chains below.

## F1 COMPLETE CONSUMER/PRODUCER CENSUS of f32 [0x9f108]
scripts/tCOSPUMPSCALE_census.py — linear sweep of the whole obj0 code range
[0x14bb0,0x82bb0) for disp32 == 0x9f108: **26 sites, exhaustive**.
  WRITERS (6 arms + 1 init):
    0x35805/0x3580f  INIT: stores 0x3f800000 = 1.0 (the only non-arm writer)
    0x1af85 / 0x1afb5   BatModeWnd  (system view) '-' / '='
    0x275b0 / 0x275e4   CosmosWnd                    '-' / '='
    0x479e1 / 0x47a1c   Research window              '-' / '='
  DELTA READERS (6 — every consumer of the scale in the program):
    0x47cac  reswin pump rot delta  +-3.0 deg   (pump msg 0x3a)
    0x47cf4  reswin pump scroll     +-1.0 unit
    0x1ca0b  system-view rotate     fild edx(+-2) -> yaw add 0x206a0
    0x1ceae  system-view zoom       edx(+-10) * 0.01 * scale -> factor
    0x283f8  cosmos orient writer   f32 angle(+-2.0) arg scaled, both axes
    0x28477  cosmos FOV writer      [win+0x57a] += int(+-1) * scale
  => NOTHING ELSE in the program reads or writes the global. In particular
     there is NO game-speed writer: the tSYS2ROTATE F3 label "game-speed
     scalar" for [0x9f108] is REFUTED — the only writers are the six '-'/'='
     key arms and the init. It is a PUMP-SPEED scale the player sets.

## F2 TRIGGER CHAINS (D46) — all three complete
BatModeWnd (system view) — dispatcher 0x1aef8 (msg in dx):
  msg<0x3a -> 0x1b82b -> `cmp dx,3 / jbe 0x1afe1`  (msg 3 = KEYDOWN, ecx =
  AT set-1 scancode: the SAME tree arms on 0x1c=Enter and 0x39=Space at
  0x1afe8/0x1aff3, which corroborates the scancode reading)
    ecx 0x0c '-' -> 0x1af85  PREDICATE fcomp LO 0.1, `jbe` skip;
                             RESOLVER fstp [0x9f108] = v * 0.8
    ecx 0x0d '=' -> 0x1afb5  PREDICATE fcomp HI 10.0, `jae` skip;
                             RESOLVER fstp [0x9f108] = v * 1.25
  CONSUMER: pump msg 0x3a handler 0x1b513 (_wip_tSYS2ROTATE F3, re-read
  verbatim this session) -> bit0 -> 0x1ca00(+-2) -> 0x1ca0b fmul scale;
  bit2 -> 0x1ce68(+-10) -> 0x1ceae fmul scale. CHAIN COMPLETE.
CosmosWnd — handler 0x26b34, msg-3 tree 0x27614 (`cmp ecx,0xc / jbe 0x275b0`,
  `cmp ecx,0xd / je 0x275e4`): same guard/multiplier shape, own pool copies.
  CONSUMER: pump msg 0x3b dispatcher 0x27a18 -> 0x283e4 (0x283f8 fmul scale on
  the +-2.0 deg angle, both axes) and 0x28428 (0x28477 fmul scale on the +-1
  FOV step, guarded [win+0x57a] vs 20.0/60.0). CHAIN COMPLETE.
Research window — already landed (tRESWINKEY F1/F2).
All three arms are the SAME law, so ONE step function serves all three.

## F3 MEASURED CONSTANTS (scripts/tCOSPUMPSCALE_f4.py, 40 saves across
playcap/save + save-bank-20261213, ONE distinct tuple in 40/40)
  scale [0x9f108]              = 1.0 EXACT (never pressed in any capture)
  reswin  HI 10.0  MULT_UP 1.25  LO 0.1  MULT_DOWN 0.8   (ds 0x24f0/24f4/24fc/2504)
  cosmos  HI 10.0  MULT_UP 1.25  LO 0.1  MULT_DOWN 0.8   (ds 0xf29/0xf2d/0xf35/0xf3d)
  batmode HI 10.0  MULT_UP 1.25  LO 0.1  MULT_DOWN 0.8   (ds 0x432/0x436/0x43e/0x446)
  zoom step fn 0x1ce68: clamp +-50.0 (ds 0x4e0/0x4e4), step 0.01 (ds 0x4e8)
  cosmos FOV writer 0x28428 bounds: [win+0x57a] in [20.0, 60.0] (ds 0xfb0/0xfb4)
THE THREE CONSTANT SETS ARE IDENTICAL — one law, three pool copies.

TRAP RE-CAUGHT (the tRESWINKEY F1 trap, cost me one measurement pass): six of
these displacements are FIXUP-PATCHED at load, so work/ascend_restored.bin
shows a payload-pool immediate while the runtime operand is the ds pool.
work/fixup_sites.tsv rows give `disp_off  file_value  runtime_linear  patched_from
kind` and runtime_linear ALREADY INCLUDES the 0x242000 pool base — read the
member at runtime_linear + H, NOT at (runtime_linear - 0x242000) + H. Reading
the file immediate yields 0.0/garbage (my first pass printed cos_LO=0.0,
bat_MULTDN=1.7e-312 — artifacts, not values). Fixed sites: 0x47a00, 0x47a24,
0x275b8, 0x275ec, 0x1afa0, 0x1ceae->0x2e1108.

## F4 PORT LANDED (2026-12-18, mutation-verified)
ONE GLOBAL: rewrite/src/ui/pumpscale.h — `pumpScale()` (inline function-local
static = one instance process-wide, the vendor's ds:0x9f108 shape) +
`pumpScaleStep(v, coarser)` (guard-before-multiply verbatim) + measured
constants kPumpScaleHi 10.0 / kPumpScaleLo 0.1 / kPumpMultUp 1.25 /
kPumpMultDown 0.8 + `PumpScaleScope` RAII for tests.
Writers ported: ui.cpp research arm (was resCam.pumpScale member — REMOVED,
member-ness was the modelling error: three windows, one variable) now steps
pumpScale(); NEW ui.cpp arm on kScreenMap/kScreenSystemView MINUS/EQUALS
(vendor 0x275b0/0x275e4 + 0x1af85/0x1afb5; Kp-/Kp+ NOT bound — AT set-1 0x4e/
0x55 fall to the vendor DEFAULT arms in both trees).
Readers ported: ResCam::tick both legs (0x47cac/0x47cf4); Camera3d::tick
spin+tilt deltas (0x283f8 scales the angle arg both axes); the system-view
pump's spin delta (0x1ca0b) and zoom factor via sysHoldZoomFactor(sysHold,
sysPumpScale) (0x1ceae). The sysview.h "game-speed scalar NOT modelled —
named seam" note is CLOSED by F1 (the only writers are the six key arms +
init — it is the player pump-speed scale, not game speed).
NOT ported (named residue): cosmos FOV leg 0x28477 ([win+0x57a] += +-1*scale,
bounds 20.0/60.0 measured at ds:0xfb0/0xfb4) — the port models that leg as
the documented multiplicative focal step (cam3d.h); stacking the scale on a
modelled law would compound two approximations under one cited claim.
Tests: rewrite/tests/test_pumpscale_tcospumpscale.cpp (3 tests: constants+
shared-global across all three pumps, guard-before-multiply edges + reachable
extremes 0.8^11/1.25^11, wiring census incl. the deliberate UNSCALED cosmos
zoom leg). test_reswinkey_treswinkey updated to the global (member removed).
SUITE 1053/0. MUTATIONS ALL CAUGHT: MULT_UP 1.25->1.5 (5+2 fails), guard
`<`->`<=` (1+1), cosmos spin leg scale removed (2), sysview zoom-factor
scale pinned to 1.0 (1), sysview spin-delta scale removed (1); md5s restored
clean (pumpscale.h ec41d27a..., cam3d.cpp b334c6c2..., researchview.cpp
f7c6ea75..., ui.cpp e4ca58cf...).
