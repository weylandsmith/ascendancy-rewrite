# tPOPUPLAYOUT-1 — POPUP TEXT LAYOUT LAW (D37 item 4)
User law verbatim (DECISIONS.md:1078): "the text should be center-justified,
the second line should wrap, and the text should be spaced out in the box more
in general. The text placement observation holds for all of the popups in
general, though it doesn't run out of the box in all of them."

## P0 — STATE AT START
- HEAD a23d9ce (tHALT-1 landed). Tree clean. Timeline mtime 2026-11-26 00:30
  predates last iteration -> assignment stands (no re-scan).
- Defect sites located:
  - EVENTWIN notice modal ui.cpp:3957..3992 — text at FIXED x=70, naive
    "wrap" at 42 CHARS (`ch==' ' && line.size()>42`), line pitch 14, no
    centring. Window rect 60,100..395,355 (windows.txt EVENTWIN verbatim).
  - square-info / indicator popups: ui.cpp ~2607..2640 (l1 large at interior
    +8, l2 at y+40, gbuf y+84), ~3207/3241 (list rows), ~3354..3374.
  - ability dialog: ui.cpp 3829..3843 (kAbilityWin.x0+10, wrap-own law).
  - exit popup: ui.cpp 3943..3948 (shape-only glyph k5; no text) +
    exitpopup.cpp (rect law only).

## P1 — PORT TEXT METRICS ARE ALREADY CITED (do not invent)
- VendorText::draw/width (vendortext.cpp:57/80): advance == glyph width,
  per-glyph u32 widths from smfont.fnt/bigfont.fnt [fnt.md S: "advance ==
  width", "space=4/5/16, A=6/8/22 sm/big/intro"]. kGlyphCount=128; CP437
  high bytes draw as space-width gap.
- => a shared layout helper CAN measure real vendor ink width via
  txt.width(); no eyeballing needed. fnt.md: '@' and '^' are UNIMPLEMENTED
  glyphs in sm/big (all-0xFF body) — the DSL transform converts them before
  draw ('@'->'\n', '_'->' ', see P2), so the helper must operate on
  transformed lines.

## P2 — VENDOR DSL + TRANSFORM LAW [verified]
- help.txt event01 block (extracted/ascend00/help.txt ln ~2551): text/
  endtext DSL, `pos 10 120`, `shape 0 0 80 50`, `shape 0 0 240 60`, buttons
  Go^to^Planet + OK. All eventNN blocks carry `pos 10 120`.
- TRANSFORM [verified disasm 0x2bbcc..0x2bc0d + 0x2bc33..0x2bc71, banked
  earlier as _wip_t412.md "TRANSFORM LAW"]: over the header and body
  buffers: '@'(0x40) -> '\n'(0x0a); '_'(0x5f) -> ' '(0x20). CRAB-WALK
  STRIDE-2 loops (mov ah,[ecx]; cmp ah,0xa/0x40/0x5f) — header buffer at
  ds:0x7d3a2 family, body at ds:0x83e9c-relative?? (loop at 0x2bc37 loads
  edi=0x83e9c as an error string, role aside) — the law is the byte map.
- PARSE SITES for the DSL keywords: fn near 0x34458..0x34754 (helpwin.cpp
  strings 0x845a8 'SHAPE'?, 0x845b7, 0x845c7, 0x845cd, 0x845ec 'POS',
  0x845f2 'TEXT', 0x84621 '%s %d %d %d' + 'ENDTEXT'); eventwnd.cpp strings
  0x83e64 'TEXT' / 0x83e69 'ENDTEXT' (case-SENSITIVE UPPERCASE keywords —
  the file is lower-case, so the parser UP_CASES input or compares via
  0x775aa which is a case-insensitive-ish compare — 0x775aa called with
  (buf, literal) pairs).
- RENDER SITE (intro path, _wip_t412): 0x5caac(&DAT_0004850c,
  0x1fc34(0,7,0x2e)) sets up a text draw; FUN_0002fb38 draws the text with
  args (screen?, colour, 0xff, y?) — immediates (0,0x126,0xff)/(0xf5,...).
  0x5caac arg-composition law 5caac.c:58-64: x = p4 + struct[+4] +
  dir[+0x10], y twin (planets-ui.md S13/S14).

## P3b — VENDOR TEXT-LAYOUT ENGINE FUN_0002fb38 DECODED AT BYTES [verified]
CALLING CONVENTION: reg-args eax=struct*, edx/ebx/ecx + stack pushes.
STRUCT (0x7d3a2 family, 5 dwords copied at every site): +0 font-lib handle
(0x1fc34(0x9f10c, lib=7, rec=WORD[0x6fd52+race*2] — the POPUP FONT record,
site 0x2bc75..0x2bc9d); +0xa..+0x14 = box x0,y0,x1,y1).
FLAGS (pushed first, last push before the call; census of ALL 103 sites):
 - bit0 (1) -> x = box.x1 - totaltextwidth          (RIGHT-justify) 0x2fc6b
 - bit1 (2) -> x = (box.x1 - box.x0 - w)/2          (CENTRE)        0x2fc7c
 - bit2 (4) -> x = point - w/2                       (centre-at-pt)  0x2fc8f
 - bit3 (8) -> per-line draw flags (0x2fcd5); bit4 (0x10) -> block-
   right-align at box.x1 (0x2fc60); bit7 (0x80) -> font-restore tail.
 WRAP LAW: engine CLONES the text (0x788ab), splits at the LAST SPACE
 BEFORE OVERFLOW (0x2fc2b tracks last-space; 0x2fc0e overflow test vs
 box width), i.e. greedy word-wrap by REAL INK WIDTH. Line pitch =
 textWidth(line) call 0x2f784 + 2 (0x2fc42 `add eax,2`, 0x2fc4d imul).
 INK DEFAULT 0xf3 when colour arg == -1 (0x2fb8f — matches fnt.md ink).
 HISTOGRAM: 0x0 x51 (plain left, list/status text), 0x2 x27 (CENTRE —
 THE POPUP FAMILY: fn 0x3cb00 planet popups x2, fn 0x3db80 msg-50
 indicator popups x11, fn 0x4709c reswin x9, fn 0x37894, 0x4e6fc,
 intro body leg 0x2be74), 0x3 x6 (centre+lineflag: newgame desc, reswin
 0x48ee1, newgame-race 0x52203/0x5228d), 0x1 x3, others singletons.
=> THE POPUP JUSTIFICATION LAW IS BIT1 = CENTRE, CITED, AND THE WRAP IS
   WORD-WRAP AT THE BOX WIDTH WITH PITCH = FONT HEIGHT + 2 (sm font h=8
   -> pitch 10 [fnt.md]).

## P3c — EVENTWIN TEXT BOX GEOMETRY [verified 0x55924..0x55956, fn 0x55a60]
Runner builds the draw struct: box.x0 = win.x0 + 0xf (75), box.x1 = win.x1
- 0xf (380), box.y0 = win.y0 + 8 (108), box.y1 = win.y0 + (win.y1-win.y0) +
8 (0x55941/0x5594e/0x55951/0x55956 — bottom edge arithmetic imprecise,
bottom is NOT load-bearing for the port: the engine only needs the line
count); font rec = WORD[0x6fd52 + playerRace*2] (0x2bc80 shape) — popup
font family per race; draw flags for the intro body leg = 2 (CENTRE).
INTRO SITE LEGS (fn 0x2b3bc = eventwnd.cpp asserts): 0x2bd55 (header, box
from 0x7d3a2 struct) flags 0, 0x2bdbf flags 0, 0x2be74 flags 2 +
0x25a/0xff/race-colour args — the '@'->'\n' transform runs BEFORE (P2).
PIXEL CORROBORATION [measured, scratchpad/original-planet-screen-popup-
after-clicking-non-adjacent-square.png, vision]: popup title 'Blue Square'
CENTRED; body 'Blue squares increase the effectiveness of
research-producing structures.' WRAPPED to 2 lines, BOTH CENTRED; OK strip
full-width centred (tPF-2d D5). The user's law matches the vendor bytes.

## P3d — PORT DEFECTS TO FIX (all paint sites):
1. EVENTWIN modal (ui.cpp:3957..3992): fixed x=70 left-draw, 42-CHAR wrap,
   pitch 14. -> box (75,108..380,~350), ink-width word-wrap, CENTRE, pitch
   sm-height+2 (=10). DSL transform ('@'->'\n','_'->' ') before layout.
2. square-info / indicator popups (ui.cpp ~2607..2640, ~3207/3241,
   ~3354..3374) and ability dialog (3829..3843): route through the SAME
   helper (vendor: popup family flags 2).
3. ONE shared helper (ui/layout.{h,cpp}): popupTextLines(text, boxW, face)
   -> vector<pair<string,int>> honouring explicit '\n' FIRST then ink-width
   greedy word-wrap; drawPopupText(ren,txt,box,text,large,col) centres each
   line, pitch = faceHeight+2, never paints outside box width.

## P3 — OPEN QUESTION (remaining)
- Does the vendor CENTRE event text or draw at pos-relative left? User says
  centre. Helpwin/eventwnd paint fn NOT yet read at bytes. NEXT PROBES:
  (1) find callers of 0x2fb38 with per-LINE loop + width measurement (a
      centre leg would subtract txtwidth/2); (2) read the eventwnd runner
      0x5526c region in work/r1/t180/code0.txt for the text-draw loop;
  (3) glyph advance census from the .fnt (already cited via fnt.md).
- WRAP LAW candidate: vendor wraps the body at a width derived from the
  window/shape rect (the '%s %d %d %d' fmt at 0x84621 + POS/TEXT parse
  suggests rect-driven layout). Strict-close: port law must be MEASURED from
  bytes or pixels, not assumed.

## P4 — WITNESS PLAN
- Census tool BUILT: scripts/tPOPUPLAYOUT_census.py (PIL via ~/tools/revenv).
  CALIBRATED on the vendor refcap (scratchpad/original-planet-screen-popup-
  after-clicking-non-adjacent-square.png, box 128,113..382,330, button band
  excluded at y277): THREE bands (title 133..141, body 171..189 + 192..200),
  every ink centre 255.0 == box centre, offset +0.0, no overflow -> CENSUS
  PASS. Same tool runs on OUR screenshots (640x480 native, no resample).
- Ours: tHALT1 choreography re-run to bank the EVENTWIN shot, then census
  the modal box; square popup via tile click (370,240) seed 5; ability via
  the SPECIAL ABILITY rail button.

## P5 — LANDED SUMMARY (this iteration)
- Law: docs/re/ui-runtime.md "POPUP TEXT LAYOUT LAW" (engine 0x2fb38 flags
  census 103 sites; wrap 0x2fbd4..0x2fc35; pitch add-eax-2; DSL transform;
  EVENTWIN box +0xf; refcap pixel witness offsets +0.0).
- Code: layout.{h,cpp} popupDslTransform/popupWrap/popupCentreX/
  kPopupLinePitch=12; ui.cpp routes EVENTWIN modal + square/indicator popup
  draw block + ability dialog + button labels (real ink metrics).
- Pins: test_poplayout_tPOPUPLAYOUT x4 (DSL map, wrap law incl. the user's
  exact "Amoroso I." string never breaking mid-word, centre arithmetic +
  pitch, wiring incl. RETIRED-defect greps). Suite 667 -> 671/0.
- Mutation sweep scripts/tPOPUPLAYOUT_mutate.sh M1-M6 (verdict appended
  below when it completes).
- TRAP RE-WITNESSED: a foreground tool-timeout during a mutation sweep
  kills the wrapper, NOT the sweep (the sweep's EXIT trap survives the
  wrapper death but the tool result is lost) — run sweeps in BACKGROUND
  with notify (tFIRSTCONTACT law, third witness), and NEVER trust a
  "SWEEP PASS" printed while files are mid-mutation (the first run of this
  script printed PASS 6/6 while M6 was still applied — false; the fixed
  run's verdict is the one below).
- Sweep-script defect found + fixed: run_mutant did `cd rewrite` (noisy
  under `set -u`? no — the sweep dir math) so after the FIRST mutant the
  CWD was rewrite/ and every later anchor path rewrite/src/... missed;
  restore() silently failed 3x. Sub-shell cd + absolute-relative paths fix.


## P6 — SWEEP VERDICT (honest negative) + STATE AT ITERATION END
- scripts/tPOPUPLAYOUT_mutate.sh M1-M6 was KILLED mid-run by the iteration
  run-time budget (pkill; no verdict printed). NO SWEEP PASS IS CLAIMED.
  Post-kill the tree verified residue-free: full rebuild + suite 671/0
  green, all six anchor anchors present verbatim (@-map layout.cpp:110,
  npos-break :148, centre layout.h:95, pitch :106, 4 popupCentreX sites in
  ui.cpp). NEXT SESSION: run the sweep in background with notify FIRST and
  append its verdict here before trusting tPOPUPLAYOUT-1 as closed.
- scripts/tPOPUPLAYOUT_witness.sh written (3 popup legs: square-info,
  ability dialog, EVENTWIN halt modal via the tHALT-1 choreography; census
  grades each). NOT YET EXECUTED (budget). Run it before closing D37 item 4.
- STRICT-CLOSE STATUS: the layout LAW is closed by cited measurement
  (engine bytes + vendor refcap census +0.0), and the port code + 4 pins
  are green; the row stays OPEN until the mutation sweep catches 6/6 and
  the OURS-side census passes on real screenshots.


## P7 — OURS-SIDE CENSUS VERDICT (2026-11-29 iteration, GATE 2 GREEN)
scripts/tPOPUPLAYOUT_witness.sh executed against HEAD's build. VERDICT PASS,
all three popup legs centred at real-ink width within +-1.0 px (tolerance 6):
- square-info popup (tile 5, seed 5): 2 bands offsets -0.5 / -1.0.
- ability dialog (ABILITYWIN 60,100-395,355): 4 bands offsets -0.5/+0.0/
  -0.5/+0.0 (title + 3 wrapped body lines; wrap-at-last-space visible live:
  band y225..232 spans 79..376 = full text-box width, next band is the
  remainder).
- EVENTWIN halt modal, the USER'S EXACT SCENARIO: Factory ordered on the
  armed tile-5 cell, CONT, halt at t15 "Construction of Factory is complete
  on Amoroso I." (log verbatim), 1 band offset -0.5.
Choreography fixes made to the witness (NOT layout bugs — the first run's
failures were all harness-side):
1. THIRD Escape removed: from planet view the escape chain is TWO pops
   (Planet Display -> Planets -> map) and a third EJECTS TO TITLE (tESC-1
   law). The first run clicked every later leg against a title screen
   ("window died before release" x N).
2. Ability leg needs `--species 0` (t409 precedent): without it
   abilityOf(player) == -1 and the seam prints instead of opening.
3. Ability rail is MAP-ONLY (railActive, statuslaw.cpp:34-38) — the leg
   runs over the map, and leg 3 re-enters planet view via STATUS rail + row.
4. Census boxes sit INSIDE the dialog fills (dark fill sum 44 < census ink
   threshold 250 suppresses background; boxes avoid the 1px border and the
   button bands).
GATE STATUS: gate (2) OURS-SIDE CENSUS = GREEN. Gate (1) mutation sweep =
running in background with notify (P6 trap honoured this time).
