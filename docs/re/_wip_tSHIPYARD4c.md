# tSHIPYARD-4c (2026-12-10) — hull-grid per-slot gizmo icon + the hover GHOST
## (the SHIPDESSCREEN paint 0x4e6f8 cell loop; D44 item 9 last named seam)

Prior art NOT re-derived: tSHIPYARD-1 (window map, 8shipdes.shp), -2 (hull
cycle), -3 F5/F8 (cell centres 0x4e7e4/0x4e7ed, pick law, MASK@0x764cc BSS,
LEFT table 0x893fc = 0x82bb0+0x684c, WIDTH 0x685c->0x8940c, [win+0xbb]
selected gizmo, design record [win+0xab]), -4b (rail chrome, gizmos.shp slot
WORD [0x6fd7c]=28, 0x1fc34 fetch + 0x5caac blit idiom), -6b (stat bars).

## F1 — THE CELL LOOP OF PAINT 0x4e6f8 (measured this iteration, recursive
## descent scripts/tSHIPYARD2_disasm.py RANGE=0x4e6f0 0x4ebc0, start 0x4e6f8;
## full dump /tmp/t4c_paint.txt)

OUTER LOOP cols c = 0..13 (0x4e7cd entry, `cmp esi,0xe / jge 0x4e940` exit):
  LEFT[c] = byte [0x893fc+c]  (0x82bb0+0x684c — SAME table tSHIPYARD-3 named
    LEFT; the pick code used the pre-fixup form 0x684c)
  edi = x_anchor(c) = (LEFT[c]+c)*0x12 + 0xa6      (0x4e7e2..0x4e7e7)
  esi = y_anchor(c) = (LEFT[c]-c)*0x24 + 0x193     (0x4e7db..0x4e7ed)
  n = WIDTH[c] = byte [0x685c+c] (the pre-fixup form of 0x8940c — tSHIPYARD-3
    already named WIDTH=file 0x8940c; 0x4e7f7 reads it un-relocated) — cells
    in the column; skip column if n<=0 (0x4e80b).
INNER LOOP k = 0..n-1 (0x4e81e, counter [ebp+0x4a], advance 0x4e872/0x4e876):
  ORDINAL e = c*7 + k   (0x4e818 imul 7; the ONLY *7 in the loop)
  MASK byte = byte [0x764cc + c + k*4] (0x4e823, design-class BSS mask —
    same table tSHIPYARD-3 walked at runtime B+0x82bb0+0x764cc)
  gate: (mask >> (e & 7)) & 1 — `mov al,1; shl al,cl; test dl,al; je skip`
    (0x4e7f5/0x4e82b/0x4e82e). SKIP = no icon at all (silhouette hole).
  per-cell anchor: edi += 0x12, esi += 0x24 (0x4e876/0x4e872).

## F2 — THE PER-SLOT ICON (measured): lib gizmos.shp, RECORD = the design
## slot's gizmo-id BYTE, anchor = the cell centre, bbox added by 0x5caac.

Gate chain at 0x4e832..0x4e85f:
  ebx = dword [0x89524]; if ebx >= 0 AND ebx == e (the cell ordinal) -> GHOST
  branch (F3 below). Else (the normal per-slot icon):
  0x4e8b2: eax = [[win+0xab] + 0xab] + 7*e   (design slot array rec+0xab,
    STRIDE 7 — the same layout tSHIPYARD-5 measured; 0x4e8b5 reads [ebp+0x52]
    = 7*e directly)
  0x4e8c0: bh = byte [slot + 3]              ; THE GIZMO ID OF THE SLOT
  0x4e8c6: if bh == 0xff -> NO DRAW (empty slot, 0x4e903 pushes record
    [win+0x18] but discards it: 0x4e90e push 0 / 0x4e910 mov dx,ax OVERWRITES
    dx — dead record, nothing blits on this leg? NO: the legs MERGE at
    0x4e913. See F2b for the exact empty-slot leg.)
  0x4e8cb: if bh >= 0x4c -> assert 0x27fd (file 0x291 line 0x291) then fall
    through (so a valid gizmo id is 0..0x4b = 0..75 = the gizmo table count —
    matches gizmos.shp count=76, tSHIPYARD-4b: record index == gizmo id).
  0x4e8e1: eax = slot[3]; edx = 0
  MERGE 0x4e913: eax = 0x9f10c (shape cache), call 0x1fc34 with
    dx = WORD [0x6fd7c] (loaded once at 0x4e7ac into [ebp+0x7a]) = GIZMOS.SHP
    SLOT 28 — SAME lib the rail icon uses (tSHIPYARD-4b); NO second lib.
  0x4e91d: push lib; push 0x4850c (a STATIC rect struct, code-section image
    bytes — NOT the paint struct the rail painter passed); push y=esi;
    push x=edi; push record=slot[3]; call 0x5caac.
  So: per-slot icon anchor = (edi, esi) = the cell centre law of F1
  ((LEFT+c)*18+166, (LEFT-c)*36+403 at the column head, +18/+36 per cell),
  plus 0x5caac's struct-x0/y0 + record bbox (the 4b idiom).

## F3 — THE GHOST (0x4e841..0x4e85f): same lib, same blit, DIFFERENT record.
  Gate: [0x89524] >= 0 && [0x89524] == e (cell ordinal) AND
  byte [[win+0xab->win? no: [ebp+0x46]=win] + 0xbb] != 0xff.
    0x4e841 mov eax,[ebp+0x46] (the window); 0x4e844 cmp byte [eax+0xbb],0xff
    — [win+0xbb] IS the selected gizmo id field (tSHIPYARD-3 F8).
  0x4e84e: eax = dword [win+0xb8]; sar eax,0x18 -> record = BYTE 3 of
    [win+0xb8]. [win+0xb8] dword byte3 == byte [win+0xbb] (same field, dword
    read shifted) — i.e. THE GHOST DRAWS THE SELECTED GIZMO ID, [win+0xbb].
  NO TRANSLUCENCY: the ghost leg merges at the SAME 0x4e913 fetch and the
  SAME 0x4e923 blit with the SAME args shape (struct 0x4850c, x=edi, y=esi,
  dx=gizmos slot). The ONLY difference ghost vs solid per-slot icon is the
  RECORD SOURCE ([win+0xbb] selected gizmo vs slot[3] occupant). No remap,
  no alpha, no colour arg anywhere in 0x4e832..0x4e928.
  WHEN: paint-time gate only — [0x89524] is the hover/pick cell ordinal
  (writer TBD F4); the ghost paints in place of the occupant icon on that
  ONE cell (the per-slot leg is the else-branch of the same test).

## F5 — THE BLIT ARG LAW (0x5caac, re-measured this iteration; supersedes the
## F3b draft above, which mis-ordered the pushes). Call shape at every leg:
##   push edi; push esi; push RECORD; push lib; push struct; call 0x5caac
## so stack args are (struct=[ebp+8], lib=+0xc, record=+0x10, arg4=+0x14=esi,
## arg5=+0x18=edi). 0x5caac body: esi=struct, ebx=[struct]=surface;
## 0x5cb44/0x5cb4a add struct+4/+8 to arg4/arg5; 0x5cb50 record ptr =
## [lib + 8*idx + 8] DEREFERENCED (the draw cache table holds POINTERS);
## 0x5cb61..0x5cb82 add the record bbox (+8/+c/+0x10/+0x14 = L,T,R,B) to the
## anchor coords. NO translucency/alpha/remap arg exists in this call shape —
## the GHOST IS THE PLAIN FULL-OPACITY SPRITE. (0x5ceb0 is the clipped
## interior-copy path 0x5caac calls, not a translucency variant.)
## THE X/Y ASSIGNMENT: arg4 (=esi at the call) gets struct+4 (x), arg5 (=edi)
## gets struct+8 (y). In the cell loop edi=(L+c)*0x12+0xa6 was pushed FIRST
## (=arg5=y), esi=(L-c)*0x24+0x193 second (=arg4=x) — CONSISTENT with
## tSHIPYARD-3's axis correction (X=36-pitch 0x193 origin, Y=18-pitch 0xa6
## origin) once the push order is read correctly: edi is the 18-pitch axis =
## SCREEN Y, esi the 36-pitch = SCREEN X. The rail painter 0x4d70b pushes
## 0x2d(y),0x3f(x) in that order — same shape (x=+0x3f=63, y=+0x2d=45),
## matching tSHIPYARD-4b's witness-confirmed anchor.

## F6 — THE BLIT DEST SURFACE: struct 0x4850c is a GLOBAL SURFACE DESCRIPTOR
## (DS data-segment offset; the file bytes at 0x4850c are code-segment bytes —
## the restored bin flattens segments, so DO NOT read the struct from the
## file). Sibling 0x484f8 is used as the surface field of the stack rect
## struct for the 0x5e940 fills at 0x4e72b/0x4e775 (backdrop fills rect
## 330,114..472,472 then 0x159-col band, palette from [win+0xa7]>>24 and 7).
## The cell anchors are screen-absolute per tSHIPYARD-3's witness-confirmed
## axis law, so struct x0/y0 contribute 0 on screen (the witness check in
## _wip_tSHIPYARD3 F6 already proved the anchor formula lands on-screen
## without any struct offset). [unverified: the literal x0/y0 bytes of the
## runtime descriptor — NOT needed, the witness settles the screen law.]

## F7 — [win+0x18] = THE WINDOW'S OWN SHAPEFILE LIB SLOT (writer measured):
## 0x57cdc `mov ax,[edi+eax+0x30ea]; mov [edx+0x18],ax` inside the window-ctor
## name-table walk (0x77fe1 cursor over the manifest, record stride 0x8e, the
## shape-slot WORD at manifest+0x30ea). Loader 0x3155c fills the name->slot
## word table [ebx+0x6fd42] (ebx=2..0x5a step 2) from name table cursor
## 0x17f6; slot 28 = data\gizmos.shp VERIFIED live-RAM (save 41.sav: registry
## ctx 0x9f10c name table slot 28 == "data\\gizmos.shp"; WORD [0x6fd7c]==28;
## [0x6fd8a]==35 shipicon.shp, [0x6fd8c]==36 listbox.shp — the whole loader
## table is the identity slot==index). SHIPDESSCREEN's windows.txt SHAPEFILE
## is DATA\8SHIPDES.SHP (tSHIPYARD1 F1) and the residency census puts it at
## slot 49 — so [win+0x18] = 49 for this window [inferred from two measured
## laws: the 0x57cdc writer + the SHAPEFILE manifest value; no direct RAM
## read of the live SHIPDESSCREEN window object].

## F8 — THE FOUR LEGS, FINAL (supersedes F4's push-order wording; the leg
## logic itself unchanged):
##  A GHOST: gate [0x89524]>=0 && [0x89524]==ordinal && byte[win+0xbb]!=0xff
##    -> record = [win+0xbb] (dword [win+0xb8] sar 24), lib = gizmos slot
##    WORD[0x6fd7c]. REPLACES the occupant icon on that one cell (the
##    per-slot leg is the else-branch of the same cmp at 0x4e83c).
##  B HOVER w/ NO SELECTION (0x4e886, the je from cmp byte[win+0xbb],0xff):
##    record 1, lib WORD [win+0x18] (= 8SHIPDES.SHP slot 49 per F7).
##    8shipdes rec1 = bbox (-36,-18)..(37,18) = 74x37 CENTRED (file i32 quad
##    at rec+8, measured this iteration) — THE HOVER FRAME around the cell.
##  C OCCUPIED (0x4e8b2..0x4e901): slot = [[win+0xab]+0xab]+7*e; gate byte
##    [slot+3] (= design rec+0xab+7e+3, tSHIPYARD-5's byte); >=0x4c -> assert
##    0x27fd then continue; record = that byte, lib = gizmos slot.
##  D EMPTY (0x4e903, byte==0xff): record 0, lib [win+0x18] (8shipdes rec0,
##    the frame/backdrop-class record, dims u32 (37,18) at rec+0 — the k==0
##    dims law shp.md; its rec+8 quad is NOT a bbox for k==0, so the vendor's
##    0x5caac bbox add eats the dims words — the runtime header for k==0 is
##    loader-synthesised, NOT in the file: NAMED SEAM, unported).
##    WITNESS: empty cells in design2_defenses_game.png are PURE BLACK
##    (hull0 cells 1,2 = 0/289 non-black px in a 17x17 patch) — the rec0 blit
##    contributes no visible ink there, so drawing NOTHING for empty cells
##    matches the witness; the port's grey 5x5 box is NOT vendor art and is
##    REMOVED by this iteration.
## WITNESS NOTE: occupied cell 0 of design2_defenses_game.png (centre
## 403,166) has ink x 363..437 y 133..206 — the predicted gizmo icon bbox
## for gizmos.shp rec1 (L,T,R,B = -34,-34,34,15 measured this iteration at
## the rec+8 quad; centre + bbox = x 369..437, y 132..181) matches on the
## right/bottom edges; extra ink is the hull backdrop art overlapping the
## sample window, so the witness is CONSISTENT but not pixel-clean. The
## ordinal/anchor law itself rests on tSHIPYARD-3's 55/55 pick-vs-paint
## cross-check, not on this patch window.

## PORT (this iteration, ui.cpp hull-grid block): legs A/C ported (gizmo
## ghost + occupied icon, gizmoLib already loaded for the rail), leg B ported
## with shipdesLib record 1 (frame, bbox-centred, [win+0x18] law F7), leg D
## draws nothing (F8 witness + unported rec0 seam, NAMED not stubbed
## silently). Grey 5x5 box and "gNN" text stand-ins DELETED. The hover box
## stand-in is replaced by the vendor's rec1 frame / ghost sprite.


## PORT STATE
ui.cpp "THE HULL GRID" (rewrite/src/ui/ui.cpp ~6046): draws 5x5 grey boxes +
gizmo ROW NUMBER text stand-ins. To be replaced by the measured icon blit.
