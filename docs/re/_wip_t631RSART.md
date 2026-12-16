# t631-RSART — RESEARCH RIGHT-PANE ART MISSING (user note Research-2)

Task: the technology art and the art of newly-unlocked project items must show
in the tech info pane. Assigned by STATE.md NEXT ACTION 2026-12-16.

## F1 THE VENDOR'S INFO-PANE PAINTER IS FOUND — IT IS INSIDE THE RESWIN DRAW
## FN, AT 0x486c0..0x48d00 (LIVE bytes, save 46 B=0x1bf4d8;
## scripts run this iteration; dump work/t631RSART_reswin_draw.asm)

Prior banked knowledge only ever worked the 0x483dd read site of the picture
slot word (the IN-TREE disk fill, tRSV2 S9(a)). The slot word 0x6fd82 has FOUR
read sites (live-code u32 scan of code seg 0x14bb0..0x82bb0 for the four slot
words; live-linear = data-linear + 0x242000, member = linear + 0x88 — F15):
  0x2b1d82 (=slot 0x6fd82, restree.shp): 0x2ce8a, 0x476c9, 0x483e0, 0x4873e, 0x48788
  0x2b1d80 (=slot 0x6fd80, planitem.shp): 0x15440, 0x3c86d, 0x3c8d6, 0x47696, 0x48aaa, 0x50975
  0x2b1d7c (=slot 0x6fd7c, gizmos.shp):   0x15232, 0x47683, 0x48c16, 0x4d6e6, 0x4e7a0
  0x2b1d60 (=slot 0x6fd60, race smship lib idx): 0x14d13, 0x1d6fb, 0x2c936, 0x3c89f, 0x3c93a, 0x476ab, 0x48ad8, 0x51db3
SLOT TABLE MEASURED LIVE (save 46, data-linear 0x6fd60+2i, member = +0x88):
identity+14 for i=0..30 (idx0=14 ... idx17=31, idx30=44, idx31=0). So
slot[0x6fd7c]=28 gizmos.shp, [0x6fd80]=30 planitem.shp, [0x6fd82]=31
restree.shp — the gwshare.txt order law (t631POPUPART W9) confirmed live.

THE THREE INFO-PANE ART BLOCKS (all inside the reswin draw fn 0x41e34..0x47eb0
+ 0x48xxx continuation; every byte read LIVE, the restored image differs at 116
bytes in 0x48380..0x48d00 — the F11 pitfall applies, do NOT re-read from
work/ascend_restored.bin):

(A) TECH ART — 0x4871e..0x4879f. Position seeds ebx=0x46 (70), ecx=0x78 (120)
    stored to [esp+0x100]/[esp+0xd8]; shape = 0x1fc34(mgr 0x2e110c,
    edx=WORD[0x2b1d82]=restree, shape index = THE SELECTED TECH ROW
    (`mov si, word [esp+0x138]` 0x48733)); anchor via 0x2fed0; blit 0x5caac
    (unscaled). => restree.shp record[tech row] at the pane anchor. This is
    seam TRSV1-C's "picture consumer" for the PANE (the tree-disk consumer is
    0x483dd, tRSV2 S9(a)).

(B) RING FRAME + TECH NAME + DAYS LINE — 0x487a4..0x489b5.
    frame ebx: 1 default; 0 if row==studied AND not owned (0x487c9..0x487f5);
    3 if owned (0x487f7..0x4882b); 2 if row==word[win+0x9db] (0x48830..0x4883e)
    — the SAME frame law as the tree (research.md S8f/S13), now seen in the pane.
    lib for the ring: 0x1fe20(mgr, edx=0x24451d name string) at 0x487ac..0x487b6.
    name text: 0x2fb38 with ecx = 0x2b6746 + row*75 (restree runtime name).
    days line: 0x46de0 + 0x47010 + strings 0x7b/0x1c/0x1d/0x7c sprintf 0x76c79.

(C) UNLOCKED PLANITEMS — 0x489bc..0x48b54. esi sentinel 0x8e (=142, the x
    cursor "nothing drawn yet"). Loop i = 0..0x26 (39 = the PLANITEM count,
    OQ-014): match test `dl = byte[i*0x28 + 0x2b5e45]` == selected row
    (WORD [esp+0x138]) — i.e. planitem REQUIRES@+5 (OQ-014 record layout).
    First hit draws the heading (string 0x7d) once. Per item:
      name: string 0x7e if item==0x17 (Ship) else 0x2b5e40 + i*0x28 + 0xa
      lib:  WORD[0x2b1d80] = planitem.shp, EXCEPT item 0x17 -> race lib
            WORD[race*2 + 0x2b1d60] (race byte 0x2b658e) — the SAME ship-lib
            swap as the build list (F17 in _wip_t631SHIPLISTALIGN)
      scale: 0x10000 (1.0), 0x8000 (0.5) for item 0x17 — same scale law
      anchor 0x2fed0, blit 0x5d5a1, x cursor advances by 0x48 = 72 px per item
(D) UNLOCKED GIZMOS — 0x48b59..0x48c83. Loop i = 0..0x4b (76) over stride
    0x6a = 106 at 0x2b850c, match byte [i*0x6a + 0x2b8541] (= record+0x35) ==
    selected row; name text at edi; art lib WORD[0x2b1d7c] = gizmos.shp
    (0x48c13), anchor 0x2fed0, blit 0x5caac, cursor advances 0x48 too.
(E) 0x48c84..: rows 0x13 (19) and 0x1f (31) get an extra text note (strings
    0x7f/0x80) — special-tech notes, not art.

D46 ROLES: all of (A)-(E) are PRESENTATION inside the reswin paint; the trigger
is the already-ported row selection/hover (word[win+0x9db]) — porting the art
does NOT port any hover behaviour. TRIGGER: UNKNOWN for hover itself (stays
t631-RSHOVER's problem, untouched here).

## F2 THE ROW SELECTOR + THE PANE'S TRIGGER (LIVE, 0x485b5..0x4871e)
0x485b5 copies the window rect (ebp+4.., 5 movsd) to scratch 0x2bf3aa.
0x485bd ebx = dword[0x2b84bc]; if ebx == -1 the pane block runs (0x485d1 fills
rect 7,432..632,426 = colour 0x1e5 with 0x5e940, then 0x55240 = frame). So the
pane is BLANKED whenever 0x2b84bc == -1 (the same dword the msg handler clears
at 0x476eb on a row change — 0x2b84bc is a "pane dirty/hold" flag, NOT the
row). THE ROW THE PANE SHOWS is [esp+0x138] (0x4862b..0x4865f):
  start 0xffff; if word[esp+0x134] (= studied row, word[0x2b8492+2*race] per
  0x48130..0x48141) != 0xffff use it; then OVERRIDE with word[win+0x9db] (the
  HOVER row, S13) when that != 0xffff. => PANE ROW = hover ?? studied.
  The pane header "Current Project:" (string id 0x7a, live string table
  0x252ba8 read from save 46: 0x7a 'Current Project:', 0x7b '(No Progress)',
  0x7c '(%d day%s)', 0x7d 'Allows', 0x7e 'Ships: Small and Medium Hulls',
  0x7f 'Large Ship Hull', 0x80 'Gigantic Ship Hull', 0x82 '%s Knowledge %s')
  is drawn ONLY when pane-row == studied (0x486ab cmp/jne 0x4871e skips the
  header + days lines); the ART at (A) draws in BOTH cases. So hovering a tech
  shows its art and name WITHOUT the "Current Project" header — this is the
  RSHOVER half of the vendor law falling out of the same code, and it is
  PRESENTATION-ONLY (no state mutation on this path).
0x486c0..0x486e6 sets the header y [esp+0xf4] = 19 + 4*byte[0x254e18+race*2]
when row != hover-row, and -1 when row == hover-row (0x4869f preset).

## F3 TEXT FN 0x2fb38 ARG LAW (live, 0x2fb38..0x2fcb9)
eax = rect struct (0x2bf3a2 scratch = copy of the window rect at 0x2bf3aa),
edx = colour byte (stored to [rect_surface+0xf3] at 0x2fb9d — the pen),
ecx = string ptr; stack args (esp+0x44.. after prologue): flags dword
(bit0 CENTRE on rect x-extent 0x2fc71, bit2 half-shift, bit4 right-align
0x2fc59; the pane passes 2 = none of the alignment legs -> x = ebx cursor),
y dword, colour-int dword (-1 -> default 0xf3 at 0x2fb8f), 0x82. RETURN eax =
total drawn width; THE CALLERS ADVANCE THE CURSOR ebx/esi BY eax (0x48a39
`add esi,eax`, 0x48a8a, 0x48c0c, 0x48cd5) — the pane is a horizontal cursor
flow, cursor start 0xa (10 px) for the header, ART slots are 0x48 (72) wide.
0x2fb38 word-wraps internally against the rect (the 0x2fbd4..0x2fc32 loop with
the 0x2f784 measure call) — the port's naive 18-char wrap is NOT this law.

## F4 THE PANE'S PAINT SEQUENCE (the port's delta), live 0x485d1..0x48dc1
1. blank pane rect (7,432)-(632,426) colour 0x1e5 + frame 0x55240 when
   0x2b84bc == -1 (0x485d1..0x48624).
2. header (studied-row case): 'Current Project:' text (id 0x7a) at cursor 10.
3. TECH ART: restree.shp rec[pane-row] blitted UNSCALED (0x5caac) with the
   anchor rect x=0x46 (70), y=0x78 (120) — ebx/ecx at 0x4871e/0x48723 — via
   the 0x2fed0 ink-bbox anchor (F15 law: dest = anchor + centring - ink min).
4. RING: lib by NAME 0x1fe20(mgr,"data\resring.shp") (0x487ac, string VERIFIED
   live at 0x24451d), frame ebx per the S8f/S13 state law re-derived live at
   0x487bb..0x48840 (1 default; 0 if studied AND not owned; 3 if owned; 2
   overrides when row == hover word[win+0x9db]), blitted 0x5caac at the SAME
   anchor (edi = [esp+0xec] out, 0x48845..0x4886e).
5. TECH NAME: text fn, ecx = 0x2b6746 + row*75 (the restree runtime name,
   OQ-013 stride), cursor = art-anchor + text width (0x488dc lea ebp,[edi+eax]).
6. DAYS LINE (studied case only, 0x488f4..0x489b5): 0x46de0(0x2b6744, race) ->
   progress; 0x47010(studied, word[row+0x3e] cost) -> days or 0xffff; text
   id 0x7b '(No Progress)' when 0xffff else sprintf id 0x7c '(%d day%s)'.
7. ALLOWS-PLANITEMS (0x489bc..0x48b54): loop i 0..38 over the 39-row item
   table 0x2b5e40 stride 0x28, match byte[i*0x28+5] (REQUIRES, OQ-014) ==
   pane-row; heading 'Allows' (id 0x7d) once at first hit; per item NAME
   (id 0x7e when i==0x17 else name @0x2b5e40+i*0x28+0xa) + ART:
   lib WORD[0x2b1d80] planitem.shp EXCEPT item 23 -> race lib
   WORD[race*2+0x2b1d60], scale 0x10000 EXCEPT item 23 -> 0x8000 (the SAME
   ship swap + half-scale law as the build list F17), blit 0x5d5a1, cursor
   += 0x48.
8. ALLOWS-GIZMOS (0x48b59..0x48c83): loop i 0..75 over stride 0x6a at
   0x2b850c, match byte[i*0x6a+0x35] == pane-row; name + gizmos.shp art
   (WORD[0x2b1d7c]) via 0x5caac, cursor += 0x48.
9. ROWS 19 / 31 (0x48c84..0x48dc1): text id 0x7f 'Large Ship Hull' (row 19) /
   id 0x80 'Gigantic Ship Hull' (row 31) + the RACE HULL shape: lib
   WORD[race*2+0x2b1d60], record edi = 2 (row 19) or 3 (row 31), scale 0x8000
   (0x48d85/0x48d8a push 0x8000 x2), blit 0x5d5a1.
THE PORT TODAY (ui.cpp ~5615..5670): centred text only — 'Current Project:',
naive-wrapped name, days, 'Allows' + names. NO tech art, NO ring, NO item art,
NO hull art, and the vendor draws LEFT-FLOWING at a cursor, not centred. That
is the user's Research-2 defect, and (A)-(E) + F2/F3/F4 are its full law.

## F5 WHAT IS STILL NOT MEASURED (honest residues)
- The exact anchor arithmetic of the 0x2fed0 out-pair feeding the pane blits
  (the F19 arg-map trap; the rect passed is the scratch copy of the WINDOW
  rect 0x2bf3aa, whose fields at 0x485d1 are (7,432)-(632,426) per the fill —
  so centring in THAT rect would centre the art in the whole pane, which the
  (70,120) seeds contradict; the seed values are the primary evidence). NOT
  frame-traced this iteration.
- The pane is NOT witnessed in any banked capture: work/refcap/pilot5-121708/
  research-1.png has zero non-black pixels inside x 484..632 y 47..471 (the
  pane was blank in that capture — no studied project at that moment), so no
  pixel witness for the (70,120) anchor exists yet. The port's own capture
  would be the witness after implementing.

## F6 THE PANE IS WITNESSED AFTER ALL — work/screens/t252/research_open.png
## (t252, banked 2026-11-01) IS A FULLY-POPULATED PANE; MEASURED LAYOUT (F6)
F5's second bullet was WRONG: that capture's pane is blank, but
work/screens/t252/research_open.png (and its twin res_pan_v2.png) shows a
populated pane: "Current Project:" / disc / "Accel Energy Replenishment" /
"(16 days)" / "Allows" / "Lush Growth Bomb" + its planitem art. The screenshot
is 800x600 with the 640x480 viewport letterboxed at screen offset (80,60) —
MEASURED, not assumed: chrome columns at screen x 80..86 / 713..719, and the
pane divider at screen 557..564 -> game 477..484 = the tPF-11 texture band
exactly. scripts/t631RSART_witness2.py measures (GAME coords):

  header text      y 57..67   x 516..600  centre x 558.0
  DISC (ring+art)  y 74..132  x 528..587  centre x 557.5   (ring w 60 = the
                   resring bbox (-30,-30,29,29) 60x60, research.md S8.2)
  name line 1      y 142..152 x 524..592  centre 558.0
  name line 2      y 155..165 x 523..593  centre 558.0
  days line        y 168..178 x 535..582  centre 558.5
  "Allows"         y 189..199 x 543..573  centre 558.0
  item name        y 212..222 x 509..608  centre 558.5
  ITEM ART         y 229..280 x 524..591  centre 557.5   (w 68 = planitem
                   bbox L=-34..R=+34 for rec ~5; h 52)

THE ANCHOR LAW, MEASURED (this is the F5 residue, closed): BOTH art slots are
CENTRED in the pane rect. The pane fill rect is x 485..632 (0x485d1's rect
fields 485/7/632/426 read live; measured divider edge 484 agrees):
  ring:  ink 60 wide -> (147-60)/2 = 43; 485+43 = 528 = MEASURED left edge.
  item:  ink 68 wide -> (147-68)/2 = 39; 485+39 = 524 = MEASURED left edge.
i.e. dest_x = rect.x0 + (rect_w - ink_w)/2, exactly the 0x2fed0 out_x law
(F15: out = (rect_w-ink_w)/2 - ink_min, then the blitter adds ink_min back)
with rect = the PANE rect — centring is NOT refuted here; the SHIPLIST
refutation (F15) was a different rect (the 398-px row) and a different blit
arm. Both art draws agree to 1 px.
Y LAW: the art y does NOT come from centring in the 419-px pane height
(centring would put the disc at y~217, it measures 74). The seed ecx=0x78=120
at 0x48723 is the y SEED and the y out is (rect_h - ink_h)/2 - ink_min_y with
the rect's y-extent NOT the fill rect's — NOT fully unfolded; the WITNESS
positions are the porting basis (disc top 74, item art top 229, pitch per
extra item NOT witnessed — one item visible; the code's cursor step 0x48=72 is
the TEXT cursor step between allows entries).
TEXT CENTRING: every measured text band centres on x 558 = pane centre
(485+632)/2 = 558.5 +-0.5 — the port's existing panelCx centring AGREES with
the witness; the port's TEXT Y POSITIONS DO NOT (port 56/104/120/136 vs
vendor 57/142/155/168/189/212) because the port draws NO art between them.
WITNESS TEXT PITCH: name lines 13 px apart, art gaps: header->disc 7,
disc->name 10, days->Allows 11, Allows->item name 13, item name->art 7.

## F7 PORT DELTA IMPLEMENTED (this iteration)
ui.cpp research panel block: draw, in vendor order (F4) at the F6 measured
positions, for PANE ROW = hover-row if hovered else studied-row (F2):
 1. 'Current Project:' header ONLY when pane row == studied row (F2) at y 57;
 2. tech art = restree.shp record[pane row] (slot 0x6fd82 = gwshare idx 31 =
    restree.shp, MEASURED live slot table save 46) 1:1, CENTRED at (558,103)
    (the measured disc bbox centre; restree records bbox (-25,-25) centre on
    the anchor per the tRSV1d anchor law);
 3. the resring frame OVER the art (same anchor), frame per the S8f/S13 law
    re-read live at 0x487bb..0x48840 (1 default; 0 studied-and-unowned;
    3 owned/seen; 2 hover-override LAST);
 4. name at y 142, wrapped lines 13 px apart (witness name1 142..152,
    name2 155..165);
 5. days line at y 168 (studied row only);
 6. 'Allows' at y 189 (vendor draws it at the FIRST matching item, 0x48a00);
 7. per allows-entry: name at its y, then the item ART centred at top
    y = name_y + 17 (witness 212 name / 229 art): planitem.shp record[item],
    EXCEPT item 23 (Ship) -> race smship lib record 0 at scale 0.5 (the F17
    swap, same law as the build list); gizmo entries -> gizmos.shp
    record[gizmo id]; rows 19/31 draw the race hull record 2/3 at scale
    0x8000 (0x48c84..0x48dc1).
NAMED PORT CHOICE (not witnessed): the pitch between MULTIPLE allows entries.
The witness shows ONE entry (Lush Growth Bomb). The code's esi cursor
advances by text-width + 0x48 (72) which reads horizontal, yet the single
witnessed entry's name and art sit VERTICALLY stacked and CENTRED (x centre
558.5 for both) — so the vendor's cursor semantics for entry N>1 are NOT
derivable from this witness (F19-class trap: do not hand-trace the push frame
again). The port stacks entries vertically at 72 px pitch (name + art block),
which reproduces the witnessed single-entry layout exactly.
D46: all PRESENTATION; the hover row is an already-ported UI state (tPF-10);
no trigger or state mutation is imported by this change.

## F8 WITNESSED ON THE PORT (2026-12-16, this iteration closes the loop)
The F7 delta was built (rewrite/src/ui/ui.cpp panel block; full suite
993/993) and captured on Xvfb (scripts flow of t408_research_witness.sh:
RESUME 318,335 -> rail RESEARCH 553,223 -> click advertised centre 64,240
-> "ui research study Orbital Structures"). Band census (non-black rows,
x 485..633) of the port screenshot vs the t252 vendor witness:
  header     vendor 57..67   port 57..63
  disc+ring  vendor 74..132  port 74..133   (ring bbox 60px = resring L=-30)
  name       vendor 142..152 port 142..148
  days       vendor 168..178 port 168..175
  Allows     vendor 189..199 port 189..195
  item name  vendor 212..222 port 212..219
  ITEM ART   vendor 229..280 port 229..281
Every band agrees within 1 px of the vendor witness; the disc band and the
item-art band are COLOURED (disc top colours (36,138,190)/(125,186,231)/
(60,203,255), item art (89,134,138)/(69,105,109)) — real restree/planitem
ink, not text. Multi-entry pitch: the queued tech allows several items; the
port stacks entry 2 at name 284 = 212+72, art 301..356 — the NAMED 72-px
port choice, self-consistent (vendor multi-entry law still unwitnessed, F7).
BLANK-PANE LAW holds: before a project is queued (no hover) the pane census
shows only the chrome bands — matches t268 (vendor blanks it too, F2).
OPEN RESIDUES (kept honest, row stays OPEN): (1) multi-entry pitch is a port
choice, not a measurement; (2) the vendor y-seed arithmetic (seed ecx=0x78
at 0x48723 -> measured y 74) is still unfolded only empirically; (3) the
hover-only pane state (art WITHOUT header) is implemented per F2 but was
witnessed only in the queued state (hover -1 at the click point).

## F9 HOVER-PANE STATE WITNESSED (closes residue 3; side-effect on t631-RSHOVER)
Second capture pass (warp onto the advertised node centre 235,344 of row 2
while row 0 is the studied project; app logged "ui research hover 2", NO new
"ui research study" line — selection unchanged): the pane bands become
(74..133 disc+ring, 142..149 name, 189..195 Allows, 212..218 item name,
230..280 item art) — the 57..63 HEADER band and the 168..175 DAYS band are
GONE, exactly the F2 law (0x486ab: header+days draw only when pane-row ==
studied). The user note Research-1 (hover shows the tech in the pane without
selecting) is therefore ALSO satisfied by this change: the hover TRIGGER was
already ported (resSel, tPF-10); this iteration wired the pane to it under
the cited vendor predicate. t631-RSHOVER's remaining question is only the
vendor handler edge that writes word[win+0x9db], which the port already
models; a verification-and-close pass is the cheap next step.
