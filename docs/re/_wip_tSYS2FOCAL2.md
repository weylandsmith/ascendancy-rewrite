# tSYS2FOCAL-2 — the measured camera triple vs the fitted object-pass gauge

Task: reconcile the tSYS2FOCAL-1 measured triple (focal 726.2952271
[win+0x4e6e], tilt atan(1/3)=18.434949 [win+0x4f06/0a], principal point
(236,239) = rect 7,7..465,472 + centre-adds (229,232)) with the tSYSSCR-2 F9
FIT gauge the object pass still runs (H=-4.50 B=15831.7 DC=48.60 R=13.98
s0=0.04843, tilt ASSUMED 30 deg at the time). Offline only; witness =
work/r1/dbg-t338-20261107-224027/10_state16_screen.png.

Scripts: scripts/tSYS2FOCAL2_joint.py (first pass), scripts/tSYS2FOCAL2_diag.py
(modes A/B/C/D; `python3 scripts/tSYS2FOCAL2_diag.py A|B|C|D`).

## F1 (MEASURED) — BASELINE REPRODUCES.
scripts/tSYSSCR2_fidelity.py at the F9 constants scores F1 = 0.8121 against the
t338 grid mask (recorded 0.8123; the 2e-4 difference is the fidelity script's
constrained-coarse starting point, not the constants — a free-5 hill-climb from
F9 reaches 0.8130, i.e. F9 sits AT the metric's optimum, diag mode C).

## F2 (MEASURED) — THE TASK'S NAIVE RECORD-DERIVED GAUGE SCORES 0.42, AND THE
## TASK'S DERIVATION OF IT CONTAINS AN ALGEBRA ERROR.
The assignment's recipe (H = 239 - f*tan t = -3.10, h = cos t/s0 = 19.589,
DC = h*tan t + 38.28 = 44.81, B = f*h/cos t = 15808.0) scores F1 = 0.4208.
Two independent causes, both measured:
  (a) ALGEBRA: the perspective row law row(Y) = p - f*tan t +
      f*h*sec^2 t/(D + h*tan t + Y) gives B = f*h/cos^2(t), NOT f*h/cos(t).
      The assignment's B = f*h/cos t = 15808.0 is exactly the value implied by
      s0 = cos t/h; with the correct B = f*h/cos^2 t = 16663.2 the same
      gauge is no longer broken. (The F9 fit itself already satisfies
      B*s0 = f/cos t: 766.729*0.9486833 = 727.383 vs measured 726.295, 0.15%.)
  (b) STANDOFF: the assignment's D = 38.28 was F9's standoff computed AT THE
      30-DEG ASSUMPTION (48.60 - (cos30/s0)*tan30 = 38.276). At the MEASURED
      tilt the same fit implies D = 42.03. D is a SCENE parameter (camera foot
      to disc centre) that the camera record does NOT pin; it must be fitted.

## F3 (MEASURED) — THE GAUGE DECOMPOSITION (diag modes A/B/C).
Parameterisation row(Y) = H + B/(DC+Y) with H = p - f*tan t, B = f*h/cos^2 t,
DC = D + h*tan t, s0 = cos t/h; free scene params p (principal row), h, D, R.
    mode  constraint                              best F1   params
    A     f,t,p pinned to the record              0.7522   h=19.4980 D=41.9997
                                                          R=13.986 s0=0.048655
                                                          ladder 24/27
    B     f,t pinned; p FREE                      0.8048   p=237.491 h=19.6000
                                                          D=42.0175 R=13.795
                                                          ladder 26/27
    C     nothing pinned (metric's own optimum)   0.8130   H=-4.500 B=15831.8
                                                          DC=48.600 R=13.959
                                                          s0=0.048432
    baseline F9                                   0.8121   ladder 27/27 exact
DECISION PER THE ASSIGNMENT RULE ("if it scores worse, KEEP the fit"): the
record-pinned gauge scores WORSE (0.7522 vs 0.8121), so the object pass KEEPS
the F9 fit and fieldProject is unchanged.

## F4 (MEASURED) — THE BINDING DISCREPANCY IS THE PRINCIPAL POINT, NOT THE TILT.
Inverting the F9 fit through the identity p = H + f*tan t, B*s0 = f/cos t
(giving sin t_fit = (p - H)/(B*s0)) at the record's principal row p = 239:
t_fit = asin(243.5/766.7293) = 18.518 deg — 0.083 deg from the measured
atan(1/3) = 18.4349. (The tan-form inversion through f = 726.295 directly
gives 18.534; the two disagree by 0.016 deg because the fit satisfies
B*s0 = f/cos t only to 0.15%.) The 30-deg tilt CONSTANT hardcoded in
fieldProject's z-law is the wrong number, but the FIT the gauge's
H/B/DC/s0 encode was never 30 deg; fit and record agree on tilt to ~0.1 deg.
What does not agree:
  - the fit's principal ROW under the measured tilt, p_fit = H + f*tan(atan(1/3))
    = -4.5 + 242.098 = 237.60 (mode B's free-p optimum 237.491, 0.11 px away —
    the grid's own row anchor), against the record's centre-add row 239:
    1.4 px apart (the same 1.4 px as the horizon cross-check -3.10 vs -4.50).
  - the DRAWN GRID's principal COLUMN, measured directly off the capture:
    per-row blue-run midpoints over 145 rows centre on 237.9-238.0 (median
    238.0; the densest rows 440-445 give 236.5..238.5; the central spine
    column 238 carries the most blue of any column, 121 px vs 108 for 237),
    against the record's centre-add column 236:  2 px apart.
  - metric sensitivity (diag D): shifting H alone by 0.5 px drops F1
    0.8121 -> ~0.40/0.20 (the 27-row ladder is integer-quantised, so F1 is a
    step function of H); shifting cx alone 238 -> 236 drops F1 0.8121 ->
    0.6714. The grid is HARD-ANCHORED at column 238.
So: (236,239) is the principal point of the projection routine 0x53374 (the
BACKGROUND star pass adds exactly those words), but the DRAWN GRID of the
t338 capture is anchored at (238, ~237.4). Either the object/grid pass adds a
different origin than 0x53374's centre-adds (a +2/-1.6 sub-window offset), or
the t338 capture's grid is not centred on the camera principal point (panned).
NOT RESOLVED THIS ITERATION — named seam FOCAL-3 below.

## F5 (MEASURED) — THE FIT IS ALREADY THE MEASURED GAUGE TO WITHIN THE METRIC'S
RESOLUTION. F9's implied tilt 18.5344 deg vs measured 18.4349; implied
B*s0*cos t = 727.383 vs measured 726.295 (0.15%); implied h = 19.5953 vs the
record-derived 19.5888 at the fit's s0; implied D = 42.03 (the scene standoff,
free). The only F9 number that conflicts with the record is the 30-deg tilt
CONSTANT hardcoded in fieldProject's z-law (sysview.cpp:118-133 kCosTh/kTanTh)
— that constant is used ONLY for the z (height) term, never for the plane law,
which is why the fit and the record could diverge there unnoticed.

## DECISION / PORT STATUS
- object-pass plane gauge: NO CHANGE (F3 mode A < baseline; assignment rule).
- sun-lift re-solve: SKIPPED per the assignment's own gate (only if (1) ports).
- background pass: already on the measured triple (sysview.cpp:454
  kFocal=726.2952271, kSinTh/kCosTh = 1/sqrt10, 3/sqrt10, centre (236,239)) —
  step (3) pin checked, see below.

## NEXT (FOCAL-3, named, not started)
Resolve WHERE the object/grid pass adds its screen origin: Ghidra on the grid
renderer's add sites (the object-pass 0x1e26b/0x1e275 add pair per
_wip_tSYS2FOCAL1 F7) — if the grid pass adds a different origin word than
[win+0x4f20/0x4f22], the +2/-1.6 px offset is explained and the record triple
can be ported to the object pass WITHOUT the F1 loss. Until then the F9 fit is
the object-pass gauge and the record triple is the background-pass gauge.
