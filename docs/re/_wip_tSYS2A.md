# tSYS2-A WIP — D43 item (2): the system-screen object list must SELECT (2026-12-05)

TASK: D43 item 2 (scratchpad/t551-build-notes.txt "I can't select anything in
the object window under the buttons"). NEXT ACTION ordering: item (2) rides the
just-landed tSHIP-ORBIT row-list law.

## F1 — SITTING CHECK (pre-task, mandatory)
live-timeline.jsonl mtime 2026-12-05 12:47 tail = turn 1086 (8438 records
scanned from the last 200 MB, max_turn 1086 = the ring banked max). The rig
(pid 2836775, revived D42) is idling at title, autosave cadence writes
identical-turn records. NO new sitting -> r1_t85g_sitting.py NOT owed; the
STATE.md assignment stands.

## F2 — WHAT THE PORT DOES TODAY (defect confirmed in code)
rewrite/src/ui/ui.cpp:1754-1860: the state-16 click chain handles console
buttons (sysCtlFor) then orbit dots (hitOrbitDot). NOTHING hits kBatListWnd
(474,142-632,394): a click inside the list falls through to inert. systemRowList
(sysview.cpp) builds the rows; no row-selection state exists anywhere
(grep sysRowSel/rowSel = 0 hits). => the D43 complaint is exactly true.

## F3 — THE VENDOR ROW-CLICK EVIDENCE ALREADY ON DISK (offline, zero capture)
Banked witness pair t9G dbg-tSYSSCR9gB-a1: 79_crell_after.png (view entry,
rows = ship 'Escutcheon B' + Crell I + Crell II per F50/F51) clicked (543,250)
= row-1 band then (543,292)x2; 81_row_after.png. Banked debugger facts for the
SAME run (session.log + verdict.json): row click fired fn 0x14bc0 chain
0x33299 (vtable row painter) with ebx=0x80000001 edx=0x2701d4 = Crell II, then
mode_setter 0x32ee0 ebx=0x0 idx=1 chain ret 0x16c12 (the 0x16741 mode-2-arm
build-slot writer). F48/F50 banked: 0x16c0d writes mode 0|1 SIGN-CLEAR into
[list+0xcb+8*idx] for the SELECTED row's build slots.
PIXEL MEASUREMENT (scripts/tSYS2a_rowclick_measure.py, THIS session):
  - List bands: ALL THREE bands wipe to near-black after the click
    (nonblack before 2653/7937/8121 -> after 913/816/756; interior top colour
    (0,0,0) x39190 of 39190*... interior) — the list CONTENT is gone, only the
    frame remains (16-25 px/band = frame/scroller chrome).
  - FIELD SELECTION MARKER: exactly ONE new near-white object appears inside
    BatModeWnd: a HOLLOW RECTANGLE bbox (279,204)-(303,227) = 25x24 px,
    top+bottom rows full (25 px each), side columns 2 px wide every row
    (vertical edges at x=279 and x=303), fill 94/600 = 0.157 = hollow box.
    BEFORE has 66 near-white px (starfield/sun noise, bbox 177,194-245,247);
    AFTER 160. THE ROW CLICK DRAWS A WHITE HOLLOW BOX IN THE FIELD AROUND THE
    SELECTED BODY. (The box sits at the Crell-II-class body's projected
    sphere; the after-frame's list is empty BECAUSE the click happened while
    the debugger event-window overlays existed — measure2 re-checks this.)
  - Right-panel top (466..640, 5..142): header band 5..45 nonblack 5225->4234,
    button row1 50..100 8682->5009, row2 100..140 6960->6960 (unchanged). The
    after-frame's top region shows the Crell II planet art + empty button
    wells — the header star-name/class area CHANGED (the detail panel replaced
    the header? measure2 row census).
## F3b — the vision read of the after-frame (human-readable): the right panel
shows Crell II art at top, an EMPTY black list, and the console buttons
redrawn; mid-field a white hollow box around one planet. Consistent with:
row click SELECTS the object (field marker box) and the LIST itself is where
the selection indicator... no — the list went EMPTY. The empty list in the
after-frame is the debugger event window covering the panel (the run opens an
event window at (543,292)-adjacent pixels) OR a real vendor behaviour.
MEASURE-2 DISAMBIGUATES with the VEGA pair (t9E a1 11_ve_after -> 13_row_after,
same click shape, no stuck-guard break in between).

## F4b — MEASURED 2 (scripts/tSYS2a_rowclick_measure3/4.py, THIS session,
## offline on the two banked witness pairs — CRELL t9G gB 79->81, VEGA t9E a1
## 11->13; both pairs = view-entry frame then ONE row click in row-1 band):
### (A) THE FIELD SELECTION MARKER (the answer to D43-2 "can't select"):
A 1-px PURE-WHITE (255,255,255) HOLLOW RECTANGLE appears in BatModeWnd and
NOWHERE else (new-white connected-component analysis: exactly ONE component,
fill ratio 0.14-0.16 = hollow). GEOMETRY BOTH WITNESSES: w=25 h=24 px
(CRELL (279,204)-(303,227); VEGA (231,203)-(255,226)) — top+bottom rows full
25 px, side columns 1 px (col x0/x1 = 24 white px; x0+1/x0+2 = 2 = the
corners only). VEGA's bottom row is 15/25 white = the body's art is drawn
OVER the bottom border (its sphere blob extends to y230 > box bottom 226) =>
THE MARKER IS PAINTED BEFORE/UNDER THE BODY ART (paint order: marker, body).
ANCHOR LAW: box CENTRE-X == the body's STALK column centre EXACTLY in both
witnesses (CRELL stalk cols 289-291 centre 290 vs box centre 291; VEGA stalk
cols 242-244 centre 243 == box centre 243) — the marker is anchored to the
body's projected ANCHOR (the stalk foot x = the plane point), NOT to the
sphere sprite bbox (sphere chroma blobs sit 2-3 px off-centre in both).
VERTICAL: box bottom y == the sphere-bottom/stalk-top junction (CRELL stalk
yellow starts y227 == box bottom 227; VEGA sphere blob bottom 230, box bottom
226 — +-4 px, the sphere art bottom edge is the anchor line). THE BOX IS A
FIXED 25x24 SQUARE whose bottom-centre sits at the body's anchor point
(box = [cx-12, anchorY-23 .. cx+12, anchorY]).
BEFORE-frames have ZERO white px in the box+-2 margin (both witnesses) — the
marker is drawn ONLY for the selected body.
### (B) THE ROW CLICK SWITCHES THE WHOLE RIGHT PANEL INTO OBJECT-DETAIL MODE
(the F48 build-slot writer is the mechanism, now EXPLAINED PIXEL-WISE):
 1. HEADER repaints from STAR (sun disc + star name + class) to the SELECTED
    OBJECT: green name of the OBJECT (VEGA: "Vega" + "White Dwarf" -> "Vega II"
    only; green px 738 -> 393) + a BIG body art (the planet sphere fills the
    header region; chroma art 14863 -> 10896 px, CRELL 15080 -> 10450).
 2. The CONSOLE BUTTON ROWS repaint: Pass 1290->368 nonblack, Auto
    1282->344 (face CLEARED to frame), Repeat/MyItems/OtherItems fully
    repainted (diff ~= full area, count preserved). The bottom console
    (ABANDON/RECENTER/TOGGRID, y>=403) diff = 0 — UNTOUCHED. This is the
    tSYSSCR-1 F11 face-pair question FINALLY ANSWERED IN MOTION: the wide
    k7/k9 faces vs the narrow W/S/Z/I faces are the OBJECT-vs-DEVICE mode
    faces, and the row click TOGGLES the mode.
 3. The LIST repaints from the OBJECT ROWS to the SELECTED RECORD'S BUILD
    SLOTS (the F48 0x16b2b loop over [edi+0x10] count [edi+0x1a], entries
    inserted via 0x32d1c and mode-set 0|1 SIGN-CLEAR via 0x16c0d): VEGA after
    = ONE row "Orbital Missile Base" (green name band y145..206, art = the
    orbital missile-base structure art at the row-0 art rect); CRELL after =
    EMPTY list (Crell II has no orbital build slots — the list goes pure
    black 39190/39190 interior px, only the 60-px cursor remains).
 4. The selection MARKS the body in the field (A above) — the field itself is
    otherwise unchanged (same spheres, same stalks, BEFORE==AFTER blob-for-
    blob except the box).
### (C) THE 0x16741 MODE-2 ARM IS THE CLICK HANDLER (F48 re-read in light of
these pixels): fn 0x16741 gated [esi+0xab]==2, jump table on [esi+0xb9]-1;
its mode-2 arm (a) iterates the selected record's build-slot array into the
row list (0x16b2b loop -> 0x32d1c insert + 0x16c0d mode-set ebx=0|1, ebp/0
per entry), (b) repaints header/console. The row click chain banked live
0x33299<-0x32922<-0x88820<-0x56cdd fn_entry ebx=0x80000001 (planet row) THEN
mode_setter ebx=0x0 idx=1 chain ret 0x16c12 — the ORDER matches: repaint the
clicked row, then run the build-slot arm.
PORT SCOPE DECISION for D43-2 (honest-minimal, cited): (i) row click selects
(a sysRowSel index in the port's ui state); (ii) the field draws the 25x24
white hollow marker anchored bottom-centre at the selected body's anchor;
(iii) the panel switches to the detail view: header = object name + body art,
list = the object's orbital build slots (the port HAS per-planet project
slots — verify the Campaign API), console faces = the object-mode faces;
(iv) clicking a build-slot row / empty = the vendor's next mode (NOT measured
— keep as named seam, do not invent).
## F6 — MARKER ANCHOR LAW REFINED (measure5): the 25x24 box is CENTRED on the
## body's FLOATING position (the lifted sphere centre), NOT the stalk foot:
## CRELL sphere blob (283,205)-(301,224) centre (292.0,214.5) vs box centre
## (291.0,215.5) = +1,+1; VEGA blob (236,204)-(254,230) centre (245.0,217.0)
## vs box (243.0,214.5) = -2,-2.5 (blob includes stalk-top bleed; both within
## sprite asymmetry). The stalk-column-centre hypothesis is REFUTED as the
## anchor (it coincides in x only). PORT MAPPING: the box centres on
## OrbitDot.pos (the lift-applied projected point; sysview.h's kBodyLiftCells
## was DELETED by tQ11-BODYLIFT 2026-12-23 — the lift is the camera height
## sysSunHeightCells, measured against the vendor's own painted planet rows;
## the marker's "centres on the lifted body" law is unaffected, it just tracks
## OrbitDot.pos whatever the lift law is).
## Header detail-mode geometry (measure5): the header repaints the OBJECT
## name green at the SAME line band y10..35 (BEFORE: star name+class rows;
## AFTER: object name only) + emblem-shaped green block bbox (476,11)-(499,35)
## appears at x476 (the owner emblem, tSYSSCR-2 seam S2 draws it at
## kSysHeaderEmblemX/Y); big body art fills the header+ below (chroma
## 15080->10450 CRELL / 14863->10896 VEGA = the sphere REPLACES the sun disc;
## sun-disc rect 474..632/5..45 chroma CHANGED count 1937->2308 = the sphere
## art bleeds into it). Detail-mode art source for a PLANET row: the
## planets.shp record law (tSYSSCR-8 row-sphere law 5*terrain+size UNSCALED at
## a bigger rect — NOT yet measured for the header rect; named seam).
## PORT SCOPE THIS ITERATION (D43-2 minimal honest slice): (i) row click ->
## selection state (row band law y=142+84*i inside BatListWnd); (ii) the
## 25x24 hollow white selection box centred on OrbitDot.pos for the selected
## PLANET row (the measured law); ship rows select but draw NO field marker
## (port ShipInTransit has no field position — GAP-ROW-16 seam, cited);
## (iii) detail-mode header/list repaint = NEXT iteration (needs the header
## art-rect law measured — do NOT guess).
## F5 — windows.txt state-16 census (scripts/tSYS2a_windows16.py, verbatim):
20 records; BatListWnd TYPE 10 PARENT BatControlWnd rect 474,142-632,394
SHAPEFRAME 7 SENDMESSAGE 0. NO child window covers the list interior. The
console buttons (My^Items 804, Other^Items 805, W/S/Z/I 810/811/813/812,
Pass/Auto/Repeat 807/808/809 SENDPARAM1=999 on Repeat) all PARENT BatControlWnd
/ BatModeWnd. The list has NO SENDMESSAGE — selection is IN-WINDOW (the
generic listbox TYPE-10 machinery 0x32d1c/0x32ee0/0x32f34 family, F46).

## OPEN QUESTIONS THIS ITERATION MUST CLOSE (for the port):
Q1 does the vendor row click (a) mark the FIELD body with the white box —
    MEASURED YES (F3 hollow box) — and (b) what happens to the list (empty in
    the witness = suspect event-window occlusion, measure2 VEGA pair decides)?
Q2 what draws the box: which fn paints a 25x24 hollow white rect around the
    selected body (candidates: the field painter after selection; the box is
    NOT a shp lib record at this size? check 16battle.shp + selection fns
    0x28bd8 (the map selection fn, _wip_t331) vs a batmode analogue)?
Q3 what does the selected-object state DRIVE (the header detail panel? the
    My^Items/Other^Items visibility filters 804/805?) — for the PORT scope the
    minimum honest wire is: click row -> select -> field marker + row repaint.

## PORT DECISION (under-construction; commit as the D43-2 WIP):
Port the MEASURED law only: row click selects (row index stored), the field
draws the measured hollow white box (25x24, edge 1px, white) around the
selected body's projected sphere centre, and the selected row repaints
per whatever measure2 shows. Do NOT invent a detail panel beyond evidence.
