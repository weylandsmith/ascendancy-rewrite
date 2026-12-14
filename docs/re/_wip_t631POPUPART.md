# t631-POPUPART — project-completion popup CONTENT (WIP)

TASK (STATE.md NEXT ACTION 2026-12-14): the completion popup must draw
(a) planet sprite, (b) completed-project art, (c) the "[planet] has [n] free
population for additional projects." line. Witness
work/r1/evidence/t631-project-completion-popup-rewrite-vs-original.png
(vision-verified this iteration: original left half shows project art left +
planet sphere right side-by-side ABOVE the two text lines; rewrite right half
text-only, missing the free-pop line).

## W1 THE EVENT-POPUP FILLER IS FUN_0002ab04 — TOPIC JUMP TABLE, PER-TOPIC
## ARGUMENT FILL [verified bytes, work/ascend_restored.bin]

0x2ab04(eax=eventwin obj, edx=event record):
  0x2ab30 sprintf(local_38, imm 0x10ec = FILE 0x83c9c "event%02d", WORD[rec])
  0x2ab4d edx=imm 0x10f6 = FILE 0x83ca6 "help.txt"; call 0x33f40 (panel loader
      0x34148 — the tABILUSE/tEVENTBTN block loader, records at obj+0xc95
      stride 0x1b).
  0x2ab54 local_10 = obj+0xc95 (records[0]); 0x2ab5d local_4 = obj+0xcb0
      (records[2]); 0x2ab69 records[0].TYPE != 1 -> ERROR (static 0x55
      "..\eventwnd.cpp"); records count obj+0xda3 > 1 && records[2].TYPE == 0
      -> ERROR 0x57. So an EVENT help block's first record must be TYPE 1
      (header text) and the third must exist.
  0x2abac copies records[0].text (+5) into a 600-byte local (the DSL text).
  0x2abcf rec = obj+0xdaf (the event record saved by the entry at 0x2ab2a):
      rec+0x00 u16 TOPIC (eventNN)
      rec+0x02 ptr  (planet/star/design record — per-topic, see below)
      rec+0x06 ptr  (planet/design record — per-topic)
  0x2abde..0x2ac1e dispatch: `movzx eax, ax; shl 2; lea eax,[edx*4]; shl 4;
      sub eax,edi; add eax,0x74746` then `jmp [edi+0x15eec]` — the topic
      handler table (Ghidra truncates it, known bad-data pattern; handlers
      read by raw disasm 0x2ac25..0x2b37a, 26 cases topic<=0x19).

## W2 THE TOPIC-1 (event01, construction complete) HANDLER 0x2ad76 [verified]

    2ad76 mov ebx,[win+0xdaf]        ; rec
    2ad7c mov edx,[ebx+6]            ; ARG2 = PLANET record
    2ad83 si = WORD[edx+0x42]        ; planet pop used
    2ad87 ax = WORD[edx+0x4c]        ; planet pop cap   (0x42-0x4c == the
    2ad8b eax = free population      #  planetview.h:147 gate law, cited there)
    2ad8d push eax                   ; %d = FREE POP (always formatted, even 0)
    2ad8e push edx+0x24              ; %s = planet name (planet rec +0x24)
    2ad92 push edx+0x24              ; %s again (arg order 3 args for 2 %s?
                                     #  see W3 note)
    2ad96 push ebx+0x34              ; ARG1+0x34 = rec+0x34 -> item name ptr
    2ad9a push local_290             ; DSL text buffer
    2ada8 call 0x76c79               ; the DSL/format sprintf
    2adad eax = (byte)[0x7458e] (player race) + 0xe -> rec[+1] = FORMAT ID 0x1e
    2adc0 movsx ax, BYTE[ebx+0xaa]   ; rec+0xaa byte -> rec[+3] = FORMAT ID 2
    2adcc mov WORD [win+0xccc], 0x1d
    2add5 bx = WORD[edx+0x16] * 5    ; << planet record: terrain
    2adda ax = WORD[edx+0x14]        ;              + size
    2adde add ebx,eax                ; SHAPE RECORD = 5*terrain + size
    2ade3 mov WORD [win+0xcce], bx   ;   (the tSYS2-DETAIL planets.shp law)
    ret

So event01 writes: free-pop count into the text record's format slot, the
PLANET SPRITE record id 5*terrain+size at win+0xcce with lib id 0x1d at
win+0xccc (set by the 0x2ad00-family handlers; event01's own 0x2adcc writes
0x1d too), and formats the DSL text with the item name + planet name + free pop.

## W3 FORMAT-ID RECORDS: the help-block records are WRITTEN by the topic
handler, not just parsed. Painter 0x34a04 (generic dialog paint, t631-
POPUPFRAME W1) record loop 0x34be9: TYPE byte rec+0; TYPE 0 arm 0x34c00 blits
shape rec+0x11/0x13 as (lib,rec) via slot remap word[0x6fd44+2*lib] (0x34c14/
0x34c18 read rec+1/rec+3, remap, 0x1fc34 join, 0x5caac blit at rect+offs).
TYPE 1 arm 0x34c48 = text draw 0x2fb38. TYPE 2 arm 0x34cce = SKIP (the
tABILUSE2 W2 law). Handlers write `WORD[fmtrec+1]=FMTID; WORD[fmtrec+3]=val`
(raw bytes 0x2acc7 `66 c7 40 01 1f 00` / `66 89 50 03`; 0x2ad3c `1e 00` +
`66 89 43 03`) — CONFIRMED against the disasm above.
OPEN: what 0x1d/0x1e/0x1f MEAN at paint time (shape lib id vs format-table id)
— 0x1d=29 sits with the planets.shp record id right beside it, and the
help.txt event01 block has shape lines "shape 0 0 80 50" / "shape 0 0 240 60"
whose lib/rec fields the handler OVERWRITES. Next probe: the shape-record arm
of the loader 0x34148 (which rec fields get the help.txt shape line args) +
the paint dispatch for a TYPE whose +1/+3 carry a lib id, and format-sprintf
0x76c79 (how the DSL text + record format ids interact).

## W4 HANDLER CENSUS (topic -> args, from 0x2ac25..0x2b37a raw disasm)
  0x2ac25: arg2 -> race-name table walk (0x12e17 specnum, stride 35,
      0x74590 race recs), fmt 0x1f = 31.
  0x2ac80: same + rec+0x14/+0x16 -> win+0xcce, win+0xccc=0x1d  (planet sprite)
  0x2ad00: freepop WORD[p+0x42]-WORD[p+0x4c]; item name [0x73e40+45*BYTE[rec+6]]
      +0xa; fmt 0x1e=30; planet sprite 5*terrain+size; win+0xccc=0x1d
      *** THIS IS THE EVENT01 FAMILY SHAPE LAW ***
  0x2ad76: freepop + rec+0x34 name + fmt 0x1e + sprite (WIN+0xccc 0x1d)
  0x2adf2: rec+0x1c name + race name fmt 0x1e + sprite from arg2
  0x2ae74: topic-word==0x14 branch (21?) uses ship design rec +0x42/+0x58 ->
      0x21a20; else race-name fmt; sprite law same
  0x2af7e: topic==9 branch; 0x2b033: byte[edx+0x58]==5 gate; 0x2b0c6/0x2b11f:
      sprite from race table; 0x2b1c4: byte[rec+0x57] race sprite.
  (topic->case table unrecovered (jumptable truncated); identified by the
  0x2aea3 cmp topic==0x14 and 0x2afb4 cmp topic==9 anchors + help.txt texts.)

## W5 TOPIC TABLE RECOVERED (the jumptable the decompiler truncated) [verified]

The `jmp [edi+0x15eec]` table is NOT at image 0x15eec (that address is CODE —
the bytes there are the jmp itself; Ghidra's bad-data jump-table symptom).
The table is the u32 run STARTING AT FILE 0x2aa9c (handler-address scan,
20/26 entries land on the handler heads found by raw disasm):
  topic 0 ->0x2ac25  1 ->0x2acfa  2 ->0x2b0c6  3..7 ->0x2ae74  8,9 ->0x2af7e
  10->0x2b11f 11,12->0x2b17b 13->0x2b1c4 14->0x2b37a 15->0x2b271 16->0x2adf2
  17,18->0x2ad76 19->0x2ae52 20->0x2ae74 21->0x2b2c0 22->0x2ac80 23->0x2b033
  24->0x2b37a 25->0x2b321.
Record layout CONFIRMED: rec+0 u16 topic, rec+2 ptr (arg2), rec+6 ptr (arg3).
HELP-BLOCK RECORD LAYOUT (loader 0x34148 SHAPE arm 0x3436d..0x34417 vs TEXT
arm 0x34398..): record stride 0x1b; TYPE byte +0 (0=SHAPE written at 0x343ac
`mov byte [rec],0` THEN +1=arg1 +3=arg2 +0x13=arg3 +0x15=arg4 from the
`%s %d %d %d %d` parse of 0x84592 — help.txt `shape a b x y`); TYPE 1 = text
(+5 text ptr). PAINTER 0x34a04 TYPE-0 arm 0x34c00 blits rec(+1) remapped
word[0x6fd44+2*lo], rec(+3), x=rec+0x11, y=rec+0x13. So help.txt `shape 0 0
80 50` = slot-0 rec 0 at window+(80,50), and the TOPIC HANDLERS OVERWRITE
+1/+3 with the real lib/rec. Topic-17 handler 0x2ad76 (event17 ship
completion): records[1]+1 = 0x1e, records[1]+3 = BYTE[planet+0xaa]+0xE (the
DESIGN's hull class + 14), records[2]+1/+3 = 0x1d / 5*WORD[p+0x16]+WORD[p+0x14]
(planet sprite, the tSYS2-DETAIL law), win+0xccc=0x1d win+0xcce=2.
FORMAT-ID WRITES: records[2]/records[1] +1 = 0x1f (race name, 0x2ac6b),
0x1e (free pop, 0x2ad3f/0x2adaf); the free-pop value short goes to +3.
0x2b271 (topic 15) writes +1=0x1d +3=5t+s on THE TEXT RECORD + win+0xccc=0x2c,
win+0xcce=2 — the 0xccc/0xcce pair is a SECONDARY (lib,rec) the 0x34a04
painter has NO reader for (zero reads of disp32 0xccc/0xcce in obj form in
the whole code module — exhaustive scan) => consumers are elsewhere
(0x3da24/0x3da37/0x3da57 msg-50 builder also writes them; NAMED RESIDUE).

## W6 TOPIC-17 HANDLER 0x2ad76 FULL READ [verified bytes]
  arg3 = rec+6 = PLANET record: name +0x24, terrain WORD+0x16, size WORD+0x14,
  pop-used WORD+0x42, pop-cap WORD+0x4c (same +0x42/+0x4c law as
  planetview.h:147). arg2 = rec+2; ARG2+0x34 = the built item/ship NAME ptr
  (pushed as fmt arg 1). Formats: (name@arg2+0x34, name@arg3+0x24,
  WORD[+0x42]-WORD[+0x4c]) — the free-population %d is ALWAYS formatted,
  even when 0 (no gate anywhere in the handler; the t245 "line one only"
  vision note is EXPLAINED: the DSL '@' transform eats the newline, not the
  paragraph). Sprite writes: records[1] = (0x1e, hull+14) at the help.txt
  `shape` slot 1 (80,50); records[2] = (0x1d, 5*terr+size) at slot 2 (240,60).
  win+0xccc=0x1d, win+0xcce=2 written too (no reader found — residue).
TOPIC-1 HANDLER 0x2acfa (construction complete — THE TASK'S EVENT): formats
(planitem name via [0x73e40 + 45*BYTE[arg3+6]] + 0xa — THE PLANITEM TABLE
stride 45, name +0xa, index byte arg3+6 — planet name arg3+0x24, free pop
WORD[+0x42]-WORD[+0x4c]) — see raw disasm 0x2ad00..0x2ad75 (the 0x2ad00
block IS topic-1's tail; table says topic1->0x2acfa).

## W7 SLOT TABLE ds:0x6fd44 = per-slot shape-lib ids (ui-runtime.md:786 law).
0x1d=29, 0x1e=30, 0x1f=31, 0x2c=44; slot 37 = help.shp (0x6fd8e, tPF5-A).
RESIDUE: the filename for slots 29/30/31 — run scripts/tSYSSCR3_slotmap.py
(resolver 0x1fe20 call sites -> store globals) + a save read.

## W8 THE 0xccc/0xcce MYSTERY RESOLVES: THEY ARE records[2] (W5 correction)

records base = win+0xc95, stride 0x1b. records[2] = win+0xc95+0x36 = win+0xccc.
So `mov word [win+0xccc],0x1d` = records[2].LIB = 29 and `[win+0xcce] = 5t+s`
= records[2].REC — the PLANET SPRING goes INTO the third help-block record,
which the generic painter 0x34a04 TYPE-0 arm (0x34c00: lib=word[rec+1] remapped
word[0x6fd44+2*lib], rec=word[rec+3], x=word[rec+0x13], y=word[rec+0x15])
draws at INSET-RECT origin + (x,y). Inset rect from 0x34b23..0x34b67:
(win.x0+10, win.y0+10, win.x0+0x145, win.y0+0xcf); blit 0x5caac adds the
record bbox left/top (0x5cb61: dest = rect.x0 + x + rec.left). No mystery
pair, no missing reader. records[1] = win+0xcb0 = the [ebp-4] the handlers
write (W5 mislabelled it records[2]; records[0]=text TYPE 1, records[1] and
[2] = the two `shape` lines TYPE 0 — loader check 0x2ab69/0x2ab7f: rec0 must
be TYPE 1 (text), rec1 must be TYPE 0 (shape)).

## W9 TOPIC-1 (event01) FULL LAW — HANDLER 0x2acfa [verified bytes]
Dispatcher 0x2ab04: ebx=event rec (obj+0xdaf), edx=rec+2 (PLANET rec),
ax=topic WORD[rec+0], esi=rec+6; jump table FILE 0x2aa9c (26 entries, W5);
[ebp-8]=arg2+0x24 (planet NAME), [ebp-0xc]=arg3+0x24, [ebp-4]=records[1],
[ebp-0x10]=records[0]. sprintf 0x76c79 args for topic 1 (0x2ad08..0x2ad37):
  (records[0].text, buf, ITEM NAME = 0x73e40 + 45*BYTE[rec+6] + 0xa,
   planet name, planet name, WORD[planet+0x42]-WORD[planet+0x4c]).
  help.txt event01 has THREE %s + one %d — the planet name fills %s twice
  (witness: "Construction of Automation is complete on Hoxe II. / Hoxe II has
  2 free population for additional projects."). The free-pop para is
  UNCONDITIONAL — the handler always formats it (t245's "line one only"
  vision note was a misread; code wins).
  THEN records[1]+1 = 0x1e (slot 30 = planitem.shp), records[1]+3 = the ITEM
  ID (0x2ad3f/0x2ad4c); records[2] = (0x1d=29 planets.shp, 5*WORD[p+0x16]
  +WORD[p+0x14]) at 0x2adcc/0x2ade3.
SLOT-ID LAW [verified 3-ways]: the slot table ds:0x6fd44+2i == i IDENTITY for
i=0..39 measured in save 58.sav (scripts/tSYSSCR5_slotread reader), slot 37 =
help.shp (tPF5-A live-RAM), and the gwshare.txt .shp line order 0-based puts
planets.shp at index 29 and planitem.shp at 30 (lines 35/37 of
extracted/ascend00/gwshare.txt), restree 31, raceflag 32, smhome 34,
shipicon 35, listbox 36, help 37, 17np 44. planetview.cpp:585 independently
measured WORD[ds:0x6fd80]==30==planitem.shp. IDENTITY TABLE = gwshare order.

## W10 SIBLING HANDLERS (same law family, banked for follow-ups)
- topic 0 (event00 research): records[1] = (0x1f=restree.shp, tech row dx);
  race-name text. -> the research popup's tech ART is records[1] restree.
- topic 15 (event15 free-pop): 0x2b271 records[1] = (0x1d, 5t+s) PLANET at the
  first shape line; win pair = (0x2c=17np, 2) (records[2] = 17np rec 2 at the
  second shape line (150,45)).
- topic 17/18 (ship/refit complete): 0x2ad76 records[1] = (race+14, hull)
  = smship<race>.shp rec hull class (gwshare 14=smship00); name from rec+0x34;
  records[2] = planet (5t+s). Port does not queue 17/18 — named, not built.
- help.txt shape-line args parse `%s %d %d %d %d` (keyword + lib + rec + x +
  y) at loader 0x343db (fmt str 0x84592); loader writes rec+1=lib, +3=rec,
  +0x13=x, +0x15=y (0x343fe..0x34413); the handlers OVERWRITE +1/+3 only.
- event01 shape lines "shape 0 0 80 50" / "shape 0 0 240 60" (help.txt
  2559-2560): slot positions (80,50) and (240,60) INSIDE the inset rect
  (win+10) -> absolute (win.x0+90, win.y0+60) and (win.x0+250, win.y0+70)
  with the record bbox added by 0x5caac. Witness agrees (project art left,
  planet right, both above the text band at win.y0+120).

## W11b PAINT-ORDER + ANCHOR LAW FOR THE POPUP SHAPES [verified]
Painter 0x34a04 record loop 0x34be9 walks records IN ORDER (rec0 text TYPE 1,
rec1/rec2 shape TYPE 0), so the vendor draws TEXT FIRST, shapes SECOND (they
never overlap: shapes sit at y 60/70, text band at y 120). Blit anchor:
0x5cb61 dest = rect.x0 + rec.x + rec.left (bbox added). The port's
blitShapeCircular places dst at {x,y} WITHOUT bbox (vendortext.cpp:345), so
callers add r.left/r.top manually (precedent ui.cpp:3627-3629 status row).
Port blit points therefore: planitem rec=item at
(nw.x0+10+80+r.left, nw.y0+10+50+r.top); planets rec=5*terr+size at
(nw.x0+10+240+r.left, nw.y0+10+60+r.top). planets.shp selector == the status
row law statusPlanetSelector(terrainRow, sizeClassFor(surfaceCells)) — same
+0x16/+0x14 words the handler reads.
planitem.shp MEASURED (extracted/ascend01/data/planitem.shp): 40 records,
rec 0..22 33x33, rec 23 (Ship) 34x28 — record index == planitem row id
(item 38 Lush Growth Bomb, 36 TF both < 40: domain fits exactly).
RESIDUE (named, not fixed): the vendor formats free-pop at DISPLAY time
(handler reads planet +0x42/+0x4c when the popup fills); the port formats it
at PUSH time (buildPhase), so a growth tick between push and display can make
the displayed count 1 lower than the vendor's. Same-tick display makes this
unobservable in normal play.

## W12 WITNESS PIXEL MEASUREMENT (t631-project-completion-popup-rewrite-vs-
## original.png, right half = ORIGINAL, scale guest->img 1.284 x / 1.296 y —
## NON-UNIFORM, the halves were resized independently, so guest px are +-2) [measured]
Frame lines guest y 120.5 (img 155-159) and 422-426/472-476 -> matches
kHelpDialogWin (80,120..415,375) + tEVENTBTN W10. Machine-art blob (saturation
filter) guest x 137.4..204.4 y 172..213 -> CENTRE (170.9, 192.5) == the INSET
origin (win+10) + shape line 1 (80,50) = (170,180) within +-12 y (the y scale
skew + blob asymmetry). Planet disc guest x ~256..377 y ~125..199 (bright-blue
filter, lane-line contamination; centre x ~316 vs predicted inset origin +
(240,60) = 330 — planet disc limb bias, NAMED residue). The machine blob is
~67x40 guest px vs the planitem record 33x33: the capture is ~2x for the ART
while the frame is ~1.28x — the capture tool scaled layers differently; the
CODE LAW (native-scale 0x5caac blit, no scale arg) stands over the capture.
WITNESS ORDER LAW CONFIRMED: project art LEFT, planet RIGHT, both ABOVE the
two text lines; text line 2 "Hoxe II has 2 free population for additional
projects." present exactly as the handler formats it (W9 unconditional para).

## W11 PORT STATE (what to change)
campaign.cpp:1856 queues event01 text WITHOUT the free-pop para ("named
residue, NOT invented" — now RESOLVED: the vendor always formats the second
para; %d = pop_used - pop_cap fields +0x42/+0x4c of the planet record).
ui.cpp notice modal draws text only — no shape arm. Port needs: event record
carries (star, item id, free pop); popup painter draws planets.shp rec
5*terrain+size + planitem.shp rec = item id at the help.txt shape positions
(80,50) and (240,60) window-relative.
NOTE the WITNESS order: art row FIRST (project left ~x80, planet right ~x240),
text below — matches help.txt `pos 10 120` text + shape lines above it.
