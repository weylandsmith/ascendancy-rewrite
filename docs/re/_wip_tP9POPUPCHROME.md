# tP9-POPUPCHROME (Q4) — the notice popup's button wells + frame chrome:
# what does the vendor's EVENTWIN paint path (0x34a04) actually DRAW for the
# frame and the button wells, vs the port's 1-px outlines + top-anchored text?

TASK (STATE.md NEXT ACTION 2026-12-20): ui.cpp notice painter (~8154-8235)
draws well fill 8,32,49 + 1-px outline 150,130,110 and text at br.y0+6; the
vendor's bevel/frame chrome is unmapped. RE FIRST (static), then a pixel
witness, then port + geometry/pixel pin. EVIDENCE-ROLE: PRESENTATION only.

KNOWN INPUTS (prior tasks, do not re-derive):
- EVENTWIN paint slot = 0x2b3b4 = `jmp 0x34a04` (tEVENTBTN W2). Band pass
  0x34aad..0x34b1d lays child rects; runtime window rect 80,120-415,375 from
  0x33f40 (tEVENTBTN W6). Witness work/r1/t298-run2-swallowed-popup/
  _raw_11_popup.png, scale 1.0, guest = img-(80,100) (tEVENTBTN W7).
- Witness button bar: ONE CONTINUOUS dark bar guest x 87..407 y ~334..368,
  light separator rows 329..333, dialog bottom frame 369..371 (tEVENTBTN W7).
- Body text ink rows 250..259 / 263..272 / 289..299, left ink edge x 101
  (tEVENTBTN W8).
- help.txt blocks: `pos 10 120` body anchor window-relative; inset rect law
  0x34b23..0x34b67 = (win.x0+10, win.y0+10, win.x0+0x145, win.y0+0xcf)
  (ui-runtime.md:907 + _wip_t631POPUPART W8).

## W1 THE 0x34a04 PAINT PASS, FULL READ (work/ascend_restored.bin, capstone)

Order of operations inside 0x34a04 (window=eax, rect fields +8/+c/+10/+14):
  0x34a13  push 0xf2; esi=eax+4; call 0x5e940   DIALOG FACE FILL palette 0xf2
           over the WHOLE window rect (0x5e940 = clip-intersected solid fill,
           banked t631POPUPFRAME W1/W8 — already ported: ui.cpp fills 12,32,48).
  0x34a2a  if word[win+0x18] != -1: blit SHAPEFRAME win+0x1c via 0x1fc34 slot
           remap word[0x6fd44+2*lib] + 0x5caac at rect win+4. EVENTWIN's
           SHAPEFRAME = -1 (windows.txt ln 2187 verbatim this iteration) ->
           NO frame blit for the notice dialog. So the vendor's dialog face is
           a FLAT 0xf2 fill; the bright frame edges in the witness are the
           face-vs-black-background boundary, not a drawn bevel.
  0x34a6e  call 0x55240 (frame/edge op on win+4 — banked elsewhere).
  0x34a7d..0x34b1d  the BAND pass (tEVENTBTN W2): children with [child+0x35]
           == -1 get x0 = X0+8 stepping by (W-0x10)/n, x1 = next col start -1
           clamped X0+0x147; y0 = Y0+0xd9 (217), y1 = Y0+0xf7 (247).
  0x34b23..0x34b67  inset rect = (X0+10, Y0+10, X0+0x145, Y0+0xcf) (banked).
  0x34be9..0x34cfc  help-record loop (banked t631POPUPART W5/W8): TYPE 0 ->
           shape blit; TYPE 1 -> text 0x2fb38 with flags [rec+0xf] and the
           inset rect copied to [esp+0x5c]; TYPE 2 -> skip.
  0x34d08  call 0x314a8 — THE CHILD PAINTER: loops the [win+0x67] child array
           (bound 0x14), and for every child with [child+0x39] == -1 calls
           [class+0xc] (the child's OWN paint slot). EVENTBUTTON0/1 are TYPE 0
           -> class table 0x5cb8 -> paint slot 0x30fb4. (0x314a8 is reached
           from 0x34a04 ONLY after records; [child+0x39] is armed -1 by the
           band pass's sibling leg — the same -1-writer family as +0x35.)

## W2 THE BUTTON WELL PAINTER 0x30fb4 (TYPE-0 class paint slot) — THE CHROME

Verbatim read 0x30fb4..0x311b6 (this iteration; corrected push-order reading):
  0x30fc6  if [win+0x39] == 0: ret (not armed — nothing paints).
  0x31004  shape-frame arm: word[win+0x1c] != -1 -> blit shape (lib word
           [win+0x18] remapped via word[0x6fd44+2*lib], 0x1fc34) at win+4.
           EVENTBUTTON0/1 SHAPEFRAME = -1 (windows.txt ln 2204/2221 verbatim)
           -> arm NOT taken for the notice buttons.
  0x31042  word[win+0x9f] != 0 -> jmp 0x3117a -> 0x31384 (a different
           painter — NOT the notice-button path; ctor default 0).
  FLAT arm (0x31053..0x31175), taken when +0x9f == 0:
    0x31053  push 0xf2; push esi(win+4); call 0x5e940  -> WELL FACE FILL =
             palette 0xf2, the SAME colour as the dialog face (the well fill
             is INVISIBLE against the dialog; only the bevel lines define it).
    0x31096..0x310be LABEL CALL (four pushes, register args eax=rect
      0x7d3a2 = the button rect 5-dword copy at 0x31066..0x31070, ecx =
      win+0x20 NAME string, edx = [win+0x59]>>16): stack (0, 0xff, -1,
      flags) with flags = (bit1 if WORD[win+0x59]==-1) | (bit0 if
      WORD[win+0x5b]==-1) computed 0x3107a..0x31094. Field-init 0x30b74
      (0x30bae/+0x5b=0xffff, 0x30bc0 dword[+0x5f]=0) gives flags=3 for
      windows.txt buttons. In 0x2fb38 (F3 bank _wip_t631RSART + this
      iteration's 0x2fb38..0x2fda4 full read): pen = 0xf3 default (0x2fb8f,
      the colour-int -1 leg); flags bit0 = CENTRE X on the rect extent
      (0x2fc71..0x2fc8d x = x0 + (W-(textw+1)+1)/2 signed); NO fill leg
      (bit 0x80 of the pen arg clear); the vertical placement runs through
      the line drawer 0x2f8a0 with the y-offset from the edx register
      ([win+0x59]>>16 = -1 for default buttons) — the exact vertical formula
      is NOT fully decoded (NAMED RESIDUE); the witness measures the ink
      top at band-top + 8 (W3).
    0x310c6  *** THE BEVEL GATE: cmp dword [win+0x5f],-1 / jne 0x31184 — the
             four 0x5bf71 line calls (colour 0xf3, rect-local endpoints: top
             0,0->x1-x0,0 at 0x310ed; the other three 0x31112/0x3113d/0x31170)
             run ONLY when [win+0x5f] == -1. Field-init 0x30b74 sets
             dword[+0x5f]=0, and a resyncing whole-code-segment write census
             (scripts/tMSGPARAM1_scan.scan over 0x14bb0..0x82bb0, the
             non-resyncing capstone generator truncation trap avoided) finds
             EXACTLY ONE writer of dword[+0x5f] = -1: 0x558c3, inside the
             0x557xx/0x558xx family that ALLOCATES its own small (0xab-byte)
             text-width bottom-right buttons (0x78b4c allocs, names from
             string id 0x1e, +0x5b=-1, +0x5d=5/2, rect x0=win.x1-w-10,
             x1=win.x1-3) — NOT the windows.txt EVENTBUTTON0/1. So the
             EVENTWIN notice buttons NEVER draw the bevel lines.
  0x31184  call 0x55240(win+8) — frame edge op (0x55240 = edge-call wrapper:
           edx==0 -> 0x55208 with (surf, x1=[+0x10], y0=[+0xc]) — banked).
  0x311a1  if word[win+0x6b] != 0: recurse 0x314a8 (grandchildren).

CONSEQUENCE FOR THE PORT (defect statement): ui.cpp:8226.. draws the well as
fill (8,32,49) + a 1-px 4-side outline (150,130,110). The vendor draws fill
0xf2 (SAME as the dialog face — the port's darker fill is invented) plus a
bevel of FOUR 0xf3 lines (two top-left-ish, two bottom-right-ish per the
arg pattern above), and centres the label by the 0x2fb38 half-shift leg at
y0+32 of a 31-px-tall band (y0..y0+30) — NOT at y0+6.

## W3 THE WELL PAINTER'S FOUR LINE CALLS EXIST BUT PRODUCE NO MEASURABLE
## OUTLINE — THE WITNESS SAYS THE WELL IS FLAT (decisive, this iteration)

Pixel census of the banked witness _raw_11_popup.png (guest px, palette
matched against extracted/ascend01/data/game.pal scaled x4 — 0xf2 raw
(3,8,12)*4 = (12,32,48) EXACT match to the dialog face pixels):
  * Dialog face + the ENTIRE button band guest y 337..367, x 88..406 is
    UNIFORMLY palette 0xf2 (12,32,48): rows 337 and 367 (the would-be
    top/bottom bevel rows) are 319/319 px pure 0xf2; columns 88, 89, 246,
    247, 248, 405, 406 over rows 337..367 are 31/31 px pure 0xf2.
    => NO visible well outline of ANY colour, and the well face == the
    dialog face colour. The vendor well is FLAT and INVISIBLE; only the
    label is drawn on top.
  * Label ink rows 345..354 (white (255,255,255) = palette 0xf/0xf3
    (63,63,63)x4), x 135..199 ("Go to Planet") and 320..334 ("OK") —
    ink top 345 = band top 337 + 8, ink centre row 349.5 vs band centre
    352 (glyph cell vs ink asymmetry; the port must use the font CELL, see
    W4).
  * Rows 330..336 above the band are a multi-palette ramp (0x30..0x3f)
    spanning the full band width — that is the MESSAGE PANEL's own bottom
    bevel (tEVENTBTN W7 "light separator"), NOT button chrome; rows
    368..371 are the dialog's bottom frame ramp. Neither is the port's
    button's business.
CONSEQUENCE: the four 0x5bf71 calls at 0x310d0..0x31175 (colour arg 0xf3,
rect-local endpoints) leave ZERO pixels in the only banked EVENTWIN witness.
Their arg-shape mapping (6 vs 7 pushes across the four calls against a
single add esp,0x1c) is UNRESOLVED and NAMED AS RESIDUE — but under
EVIDENCE-ROLE the witness is the arbiter for PRESENTATION: the port must
draw NO well outline and NO darker well fill. The port's current
fill(8,32,49)+outline(150,130,110) (ui.cpp:8226..8233) is INVENTED chrome:
the outline is the user-visible defect, the darker fill is a subtler seam.

## W4 LABEL LAW (0x2fb38 call site 0x31096..0x310be, read verbatim)
Args: eax = rect struct 0x7d3a2 (the button rect 5 dwords copied into
0x7d3aa at 0x31066..0x31070 — the LABEL IS LAID OUT IN THE BUTTON'S OWN
RECT); edx = [win+0x59]>>16 = pen byte; ecx = win+0x20 = the window NAME
string ("Go^to^Planet"/"OK" — the label IS the windows.txt NAME field);
stack: y=0, 0xff, colour-int -1 -> DEFAULT PEN 0xf3 (0x2fb8f), flags where
flags = (bit1 if [win+0x59] word == -1) | (bit0 if [win+0x5b] word == -1)
computed 0x3107a..0x31094; field-init 0x30b74 sets BOTH to 0xffff
(0x30bae/0x30bb4) so windows.txt buttons carry flags = bit0|bit1. bit0 =
CENTRE X on the rect extent (0x2fc71..0x2fc8d) — the witness label ink
centres 167.0/327.0 vs the band-column centres 167.75/327.25 (tEVENTBTN W7)
CONFIRM it. The vertical leg chain 0x2fd01/0x2fd63/0x2fda4 selects among
y-arg / (H-texth)/2-centring / y-arg legs; the exact leg taken for
flags=3,edx=-1 is NOT fully decoded (0x2fcd6 disassembles as garbage —
capstone desync in that stretch, NAMED RESIDUE) — the WITNESS fixes the
answer: label ink rows 345..354, band top 337 -> INK TOP = BAND TOP + 8,
ink height 10 (the popup .shp face, ui-runtime.md pitch-12 law). The pen
0xf3 = game.pal (63,63,63) x4-convert = (255,255,255) EXACT = the measured
label ink RGB (255,255,255); the port's kText (235,235,235) is NOT the
vendor pen for this call site.

## W5 VERDICT + PORT (EVIDENCE-ROLE: all PRESENTATION)
1. WELL: vendor = fill 0xf2 (== the dialog face colour, invisible) + bevel
   lines ONLY when dword[win+0x5f]==-1 (gate 0x310c6; field-init 0x30bc0
   writes 0; the resyncing census finds the SOLE -1 writer at 0x558c3, the
   dynamic 0x557xx bottom-right text-width button family — NOT EVENTBUTTON
   0/1). Witness: band region uniformly 0xf2, ZERO outline pixels (rows
   337/367 319/319 pure, edge columns 31/31 pure). PORT: DELETE the invented
   fill (8,32,49) + outline (150,130,110) at ui.cpp:8226..8233 — draw
   NOTHING for the well (the face fill already covers it).
2. LABEL PEN: 0xf3 = RGB(255,255,255) (default-pen leg 0x2fb8f + witness
   ink exact). PORT: kText(235) -> white.
3. LABEL POSITION: x-centred per flags bit0 (already the port law, W7
   witness-verified 0.75 px); y ink-top = band y0 + 8 (W3 measurement; the
   vendor vertical-leg selection is the named residue). PORT: br.y0+6 ->
   br.y0+8.
RESIDUES NAMED: (a) the 0x2fb38 vertical-leg selection for flags=3; (b) the
vendor label ink is the .shp popup FACE (10 rows), the port draws smfont
(h=8) — the pre-existing glyph-height seam (ui-runtime.md RESIDUES), the
port draws its 8-row glyph at the vendor ink-top row; (c) the 0x5bf71
four-line bevel endpoint mapping (unreachable for EVENTBUTTON — gate 0x5f
never -1); (d) the dialog body text ink sits at win.y0+130 while the port
draws at +120 (tEVENTBTN W8 named the anchor; the 10px face-inset is the
same face-height seam (b) — NOT touched this task).
