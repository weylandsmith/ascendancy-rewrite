# _wip_tRESWINKEY — naming the two floats the research-window key arms move (2026-12-18)

Assignment: docs/STATE.md NEXT tRESWINKEY-1. Name (a) the reader of [w+0xe3]
and (b) the reader of global float [0x9f108], then decide the port delta.
Prior art: docs/re/_wip_tRS-SC.md P2/P3/P4 (field-role correction + paint
clamp), research.md S8/S17, _wip_t631RSSCROLL.md, flowmap-keyboard.md F1..F3.

## HEADLINE — BOTH FLOATS NAMED, MEASURED; FLOWMAP KEY LABELS CORRECTED
(a) [w+0xe3] = the research camera's POSITION Y (camera struct base win+0xab,
    pos triplet cam+0x34; tRS-SC P3). The msg-3 key arms write SCROLL-TO-TOP
    posY=-100.0f (0x47a5b) / SCROLL-TO-BOTTOM posY=+1.0e6 (0x47a82, the value
    is 1000000.0f — earlier prose "994684.0"/"1e15" was a decode slip,
    struct-verified this iteration). The READER is the per-paint clamp
    0x47ef1..0x47fbd (re-read verbatim below): posY is clamped every paint to
    the Y-extent of the rows passing the 0x46d3c draw scope, so the sentinels
    saturate to top/bottom of the frontier — a keyboard scroll-to-end pair.
(b) [0x9f108] = the PUMP DELTA SCALE (f32, shared by the reswin and cosmos
    pumps). Consumers (verbatim): 0x47cac rot delta +-3.0 x scale, 0x47cf4
    scroll delta +-1.0 x scale (pump legs), cosmos 0x283e4-class delta scale
    (_wip_t416 F3). Runtime value MEASURED 1.0 EXACT 40/40 saves
    (scripts/tRESWINKEY_f4.py; matches tPF7_zoomscale_census 4233/4233 — the
    keys were never pressed in any captured session).

## F0 SCANNODE MAP CORRECTION (capstone tree 0x47aa1..0x47b40 + raw-byte
branch re-derivation; an earlier simulated pass THIS session mis-solved the
first jb target — conclusions re-derived from the capstone listing, which
matches the raw bytes 83 f9 2e 72 51 0f 86 f2 fd ff ff exactly).
Tree (ECX = raw AT set-1 scancode = INT 16h AH, flowmap F1 register law):
  0x0c '-'  -> 0x479e1 scale arm | 0x0d '=' -> 0x47a1c scale arm
  0x20..0x2d -> 0x47828 debug SET-all (Z=0x2c, X=0x2d are DEBUG-GATED, not
    the scale keys — the flowmap's "sc Z/X" label was a BIOS set-3 mislabel)
  0x21 ',' -> 0x47929 CLEAR-all: UNREACHABLE (the 0x20..0x2d jbe at 0x47b09
    routes 0x21 to 0x47828 first) — DEAD CODE, first such arm found here
  0x2e 'C' -> 0x478a0 debug SET-all variant (per-row, reads [0x76492])
  0x32..0x35 M/J/K/L -> 0x479a5: `not [0x764ae]`, call 0x5a294(0x14),
    [0x764b8]=-1, [0x764c0]=-1, repaint. [0x764c0] is the pump's both-pairs-
    dead word (0x47d18 gate) — an unnamed pump/latch reset, effect still
    unnamed, stays out of scope.
  0x47 Kp7/HOME -> 0x47a53 TOP | 0x49 Kp9/PGUP -> 0x47a53 TOP
  0x4a..0x4e (Kp* Kp4 Kp5 Kp6 Kp-) -> DEFAULT repaint (flowmap wrongly
    listed Kp4..Kp6/Kp- as bottom-scroll: they are 0x4b-0x4e -> default)
  0x4f Kp1/END -> 0x47a7a BOTTOM | 0x51 Kp3/PGDN -> 0x47a7a BOTTOM
  rest -> default repaint 0x47b33 (hover re-hit 0x47478).
Cosmos handler 0x26b34 tree 0x27614: sc 0x0c -> 0x275b0, 0x0d -> 0x275e4 —
SAME keys, same shared [0x9f108], separate constant copies.

## F1 THE SCALE ARMS — MEASURED CONSTANTS (40/40 saves, two scripts)
Verbatim arms (reswin 0x479e1/0x47a1c; cosmos 0x275b0/0x275e4 identical
shape with its own pool copies):
  '-' (0x0c): fld [0x9f108]; fcomp qword LO; jbe skip; v *= f64 MULT_DOWN
  '=' (0x0d): fld [0x9f108]; fcomp dword HI; jae skip; v *= f64 MULT_UP
TRAP FOUND: the four displacement immediates are FIXUP-PATCHED at load
(work/fixup_sites.tsv rows 25562/25566 + scripts/tRESWINKEY_f4b.py reads the
RUNTIME code bytes: file 0x24f0/0x24f4/0x24fc/0x2504 -> runtime
0x2444f0/4/0x2444fc/0x244504 = ds-pool). The restored image shows garbage
f64s at the decoded payload addrs; tRS-SC P4's "f64[0x850b4] (~2?)" and the
flowmap's "x2.0 / x0.5" were both reads of that garbage. MEASURED at the
runtime addresses (scripts/tRESWINKEY_f4.py, 40 saves across
playcap/save + save-bank-20261213, unanimous):
  reswin:  HI f32 ds:0x24f0 = 10.0 | MULT_UP f64 ds:0x24f4 = 1.25
           LO f64 ds:0x24fc = 0.1  | MULT_DOWN f64 ds:0x2504 = 0.8
  cosmos:  HI f32 ds:0xf29 = 10.0  | MULT_UP f64 ds:0xf2d = 1.25
           LO f64 ds:0xf35 = 0.1   | MULT_DOWN f64 ds:0xf3d = 0.8
  scale f32 ds:0x9f108 = 1.0 EXACT in 40/40 saves.
So: '-' divides pump step toward 0.1 (x0.8 per press, guard v<=0.1 skip),
'=' multiplies toward 10.0 (x1.25 per press, guard v>=10.0 skip). Reachable
from 1.0: down to 0.0832 (0.104>0.1 presses once more), up to 11.92.
Both arms repaint via 0x47478 and change NO position — they change the STEP
of the msg-50..53 pump (0x47cac/0x47cf4 multiply the +-3.0 deg / +-1.0 unit
deltas by the scale). D46 roles: TRIGGER msg-3 sc tree (measured), PREDICATE
the guards (measured), RESOLVER the scale store (measured). CHAIN COMPLETE.

## F2 THE SCROLL ARMS — READER NAMED (the paint clamp, verbatim re-read)
0x47ef1: min=max=worldY(row0) (win+0x147, stride 0xc); loop 0x47f1f over all
rows passing 0x46d3c (owned+frontier): 0x47f4f/0x47f68 min, 0x47f68..0x47f80
max; 0x47f89 fld [ebp+0xe3] fcomp min -> below: min; 0x47fa4 fcomp max ->
above: max; 0x47fbd mov [ebp+0xe3]. World Y = 30k+15(i&1) >= 0, so -100
clamps to TOP of the frontier extent and +1e6 to BOTTOM, every repaint.
The same field is pumped +-1.0xscale by the move pair (0x47cd0..0x47d12).
Port ALREADY has posY + resClampPosY (researchview.h:180, .cpp:326,
ui.cpp:5831 — tRS-SC P4). WHAT THE PORT LACKS: the four key arms and the
pump scale. That is the delta.

## F3 PORT DELTA (implemented this iteration)
rewrite/src/ui/researchview.{h,cpp}: ResCam::pumpScale (default 1.0, vendor
ds:0x9f108 default measured 1.0) applied to BOTH pump legs in tick()
(0x47cac/0x47cf4 multiply BOTH deltas); free fn resPumpScaleStep(scale,
coarser) = the measured guard+multiplier law; sentinels kScrollToTop=-100.0 /
kScrollToBottom=1.0e6 (0xc2c80000/0x49742400). ui.cpp key arm gated
screen==kScreenResearch (vendor: the msg-3 broadcast reaches the reswin
handler only while it is the live window): scancodes HOME/PAGEUP + KP_7/KP_9
-> posY=kScrollToTop (AT 0x47/0x49; SDL splits keypad cluster vs extended
keys — both accepted, BIOS strips the E0), END/PAGEDOWN + KP_1/KP_3 ->
kScrollToBottom (AT 0x4f/0x51), MINUS/EQUALS -> resPumpScaleStep (AT
0x0c/0x0d; KP_MINUS/KP_PLUS are AT 0x4e/0x55 -> vendor default, NOT bound).
After the store, clamp posY through resClampPosY then re-run the hover re-hit
(the vendor calls paint [w+0xa7]+0xc THEN 0x47478 in every arm; the clamp
LIVES in the vendor paint, so the port clamps explicitly before re-hitting —
otherwise one frame would hover-hit against the unclamped sentinel).
NOT ported (D46 BLOCKED, TRIGGER known / effect unnamed): 0x479a5 M/J/K/L
latch reset ([0x764ae]/[0x764b8] unnamed), 0x47828/0x478a0/0x47929 debug-
gated tech-mask arms ([0x10ba0], out of scope), K5 batmode quirk.
Pin: tests/test_reswinkey_tRESWINKEY.cpp — scale law (guards at 0.1/10.0,
multipliers, reachable extremes), tick() applies scale to both legs,
sentinels clamp to frontier min/max via resClampPosY.

## F4 PORT LANDED + MUTATION-VERIFIED (2026-12-18)
researchview.{h,cpp}: ResCam::pumpScale=1.0 applied to BOTH tick() legs
(0x47cac/0x47cf4 law); resPumpScaleStep(v, coarser) = the measured
guard-then-multiply law; kScrollToTop=-100.0 / kScrollToBottom=1.0e6.
ui.cpp key arm (screen==kScreenResearch, !abilityOpen): HOME/Kp7/PGUP/Kp9 ->
clamp(kScrollToTop) + hover re-hit (vendor arms tail-call paint THEN 0x47478:
0x47a6c/0x47a93 — the clamp lives inside the vendor paint, so the port
clamps explicitly before re-hitting); END/Kp1/PAGEDOWN/Kp3 -> bottom;
MINUS/EQUALS -> resPumpScaleStep (KP_MINUS/KP_PLUS deliberately NOT bound:
AT set-1 Kp- = 0x4e -> DEFAULT arm, Kp+ = 0x55 -> default).
Tests: tests/test_reswinkey_treswinkey.cpp (4 tests: scale law incl. guard
edges + reachable extremes 0.8^11=0.08590 / 1.25^11=11.640625; both-legs
scaling; sentinel saturation through resClampPosY; wiring census).
hoverpane_writer_census hv 2->3 (the key arm is a legitimate third
`resSel = hv;` writer — vendor re-hits 0x47478 at the tail of EVERY msg-3
arm). FULL SUITE 1050/0. MUTATIONS ALL CAUGHT: MULT_UP 1.25->1.5 (2 fail),
coarse guard < -> <= (1 fail), scroll-leg scale removed (2 fail), rot-leg
scale removed (2 fail), MULT_DOWN 0.8->0.5 (2 fail); restore md5
7cba5d4c9343610d5c839bc90b322551 re-verified clean.

## OPEN RESIDUES (banked, not this iteration)
- Cosmos Z/X arms share [0x9f108]; the port's cosmos zoom (systemCam.zs) is a
  different mechanism (sysZoomScalar, not a pump delta scale) — a future task
  decides whether the port's cosmos pump consumes pumpScale too. One shared
  scale in the vendor means pressing '-' in the research window also speeds/
  slows the cosmos camera pump; the port cannot mirror that until the cosmos
  pump model exists.
- 0x479a5 M/J/K/L: `not [0x764ae]` + call 0x5a294(0x14) + clears 0x764b8/
  0x764c0. [0x764c0]=-1 is the pump's both-pairs-dead value; the toggle's
  observable effect unnamed — BLOCKED, TRIGGER known.
- 0x47929 CLEAR-all is unreachable dead code (0x20..0x2d jbe shadows 0x21) —
  banked so nobody re-derives it as live.
