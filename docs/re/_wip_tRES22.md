# tRES2-2 — D43 RESEARCH ITEM 2: tree connector lines vanish as circles scroll
off + spurious straight-down lines touching circle tops (WIP)

User law (D43 research item 2, docs/DECISIONS.md:1381): "when scrolling down,
the lines to the previous technologies disappear (they should stay as the
previous circles scroll off the screen), and it often draws extraneous lines
going straight down that connect to the top of the circle."

## T1 — VENDOR EDGE DRAW, raw bytes (work/tRES22_edge.asm = capstone
## 0x48275..0x483f0 of work/ascend_restored.bin via scripts/t442_disasm.py)
Per drawn row, prereq loop j=0..4 at 0x48275 (esi advances the 5 prereq bytes,
`mov cl,[esi+0x74784]`, 0xff = end 0x48283):
 - legality gate `call 0x46d3c` on the PREREQ row (0x48298); illegal -> 0x482ec
   skip-line-and-continue.
 - colour 0x6b - clamp(chop(0.25*(0.5*(z_this + z_pre) + win+0xe7)), -3, +3)
   (0x482a8..0x4830d), prereq == word[win+0x9db] -> 0xf3 (0x48314..0x48321).
 - ENDPOINTS (0x48327..0x48367), pushed to line primitive 0x5bf71:
     push colour
     push 0
     push edx = ([win + 2*pre + 0x6b9] sar 16) + 27      ; PREREQ y + 27
     push eax = ([win + 2*pre + 0x5f1] sar 16)           ; PREREQ x
     push eax = ([p_cur + 0x6b9] sar 16) - 27            ; THIS y - 27
     push eax = ([p_cur + 0x5f1] sar 16)                 ; THIS x
     push edx = [esp+0x148]                              ; RECT PTR (clip)
     call 0x5bf71 ; add esp,0x1c
 ** THE SIGNEDNESS FACT: the projection stores a WORD (0x53374 `mov word
 [ebx],ax` / `add word [ebx],ax`), and the drawer reads it back as a DWORD at
 addr-2 then `sar 16` — i.e. the u16 word re-interpreted as SIGNED int16
 (bit15 sign-extends). A projected y above the window is therefore a NEGATIVE
 coordinate at the line primitive, not a huge positive one.
 (Port divergence candidate: researchview.cpp u16wrap() returns
 uint16_t(v & 0xffff) = 0..65535 UNSIGNED, while its own header comment claims
 "(int16 result)". A negative projected Y becomes +6xxxx -> the line runs
 DOWNWARD off the clip; the ancestor line disappears and a stub descends from
 the near node's top. That is BOTH user symptoms from ONE cause.)

## T2 — LINE PRIMITIVE 0x5bf71 CLIP LAW (work/tRES22_line.asm)
arg1 = rect struct ptr: [r+0]=surface, [r+4]=W, [r+8]=H, [r+0xc..0x10] = rect
x0,y0,x1,y1. args 2..6 = x0,y0,x1,y1,colour RELATIVE to the rect origin.
 0x5bf81..0x5bfe7: clamp low = max(rect.x0,0)/max(rect.y0,0), clamp high =
 min(rect.x1, W-1)/min(rect.y1, H-1); if clamped x1 < clamped x0 OR y1 < y0
 RETURN -2 (0x5bffb) = REJECT (whole-segment bbox test only).
 0x5c006..0x5c015: adds the RAW (unclamped) rect x0/y0 to the relative line
 endpoints -> endpoints stay ABSOLUTE-surface signed coords for the rasteriser;
 the clamped rect is the per-pixel clip window (Bresenham bounds at
 0x5c058..). => THE VENDOR CLIPS THE SEGMENT PER-PIXEL TO THE WINDOW RECT; it
 does NOT skip a segment because an endpoint is off-window.
TODO: name the rect (caller slot F+0x130) and its W/H/x0/y0 source.

## T3 — THE PROJECTION STORES A WORD, THE DRAWER READS IT BACK **SIGNED**
## [MEASURED, raw bytes] — THE ROOT CAUSE OF BOTH USER SYMPTOMS
Projection 0x53374 (work/tRES22_proj.asm) STORES the projected coordinate as a
16-BIT WORD: `mov word ptr [ebx], ax` (0x533b4) after the centre add
`add word ptr [ebx], ax` (0x533cb, arg2/arg3 = the 235/240 centres pushed at
0x4804c/0x48057). Args VERIFIED (ret 0x14, 5 stack args, push order
esi,edi,0xf0,0xeb,[ebp+0xd3] at 0x48035..0x48069): arg1 focal win+0xd3,
arg2 235 X-centre, arg3 240 Y-centre, arg4 X word array base win+0x5f3,
arg5 Y word array base win+0x6bb.
READ-BACK (0x48327/0x4832f, 0x48337/0x4833f, 0x4834a/0x48350,
0x4835e/0x48364 in work/tRES22_edge.asm): `mov edx,[ebp + 2*i + 0x6b9]` — a
DWORD load TWO BYTES BELOW the word array, so word[i] lands in the HIGH half —
followed by `sar edx,0x10`. SAR is an ARITHMETIC shift: the word is consumed
as a SIGNED int16 (bit 15 sign-extends). THE HIT SUB READS THE SAME WAY
(0x474fd/0x47503 and 0x47514/0x4751a, compared against the signed mouse dwords
ds:0x484ec/0x484f0) — so signedness is the word's contract everywhere.
CONSEQUENCE: a node projected ABOVE the window (negative y, the ordinary
result of scrolling the camera posY past a column: y = chop(1194.256*vY/vZ+0.5)
+ 240 with vY = Y - posY, Y = 30*k + 15*(i&1)) reaches the line primitive as a
NEGATIVE coordinate, so the prereq line keeps running UP through the window
edge and the primitive's per-pixel rect clip ends it there.

## T4 — PORT DIVERGENCE [MEASURED against rewrite/src]
rewrite/src/ui/researchview.cpp:219 `static int u16wrap(long v) { return
int(std::uint16_t(v & 0xffff)); }` returns an UNSIGNED 0..65535 and is applied
to BOTH projected axes (researchNodeScreen 0x249/0x251, researchNodePos
0x276/0x278) — while its own header comment (researchview.h:250) says "(int16
result)". So a node one column above the window top gets y ≈ 65459 instead of
-77. Consequences in the ui.cpp edge loop (rewrite/src/ui/ui.cpp:4200..4216):
 (a) the ancestor's endpoint is +65459+27, so the segment from the visible
     child's top (c.y-27) runs DOWNWARD to y≈65486 — SDL clips it to the
     RESWIN rect {7,46,470,427}, leaving a stub leaving the TOP OF THE CIRCLE
     STRAIGHT DOWN = user symptom 2 verbatim;
 (b) the segment that should run up through the top edge never exists = user
     symptom 1 ("the lines to the previous technologies disappear").
SDL's own guard confirms the stub shape: RenderDrawLineBresenham
(SDL_render.c:2852..2872, SDL 2.32.4) rejects only a segment whose bbox misses
the VIEWPORT and otherwise rasterises under the renderer clip rect — so the
wrapped endpoint is not dropped, it is drawn downward.
WORKED EXAMPLE (focal 1194.2562255859375 = 320/tan15, vZ=150):
  child Y=90, ancestor Y=60, camera posY=100 -> vY=-10/-40 ->
  vendor y = 161 / -77 (edge 134 -> -50, runs UP off the top edge, clipped);
  port   y = 161 / 65459 (edge 134 -> 65486, runs DOWN; SDL clips at y=472).
FIX: the projected word is int16, not uint16 — store law `word = v & 0xffff`,
read-back law `sar 16` = signed. Both axes, both call sites, plus the ±27
endpoint offsets applied IN SIGNED SPACE (0x48334 adds 27 to the PREREQ end,
0x48353 subtracts 27 from the CURRENT end — the S8-CORRECTION direction).

## T5 — EDGE-DRAW GATE + CLIP RECT [MEASURED]
(a) GATE: the edge loop 0x48275..0x48383 gates ONLY on 0x46d3c(prereq-row)
    (0x48298; illegal -> 0x482ec continue) and the outer draw loop gates on
    0x46d3c(current row) (0x48566). THERE IS NO ON-SCREEN VISIBILITY GATE on
    either endpoint — an ancestor one column above the window still gets its
    line, clipped at the window edge by the primitive. The port's edge loop
    (ui.cpp 4200..4216) additionally skipped edges whose prereq endpoint was
    off-screen (`!centres[pr].visible`) — INVENTED, removed; gates are now
    `legal` on both ends (0x46d3c == state != Blocked, the P10 true-form).
    (The port's vZ>=1 guard never fires in play: vZ = X*sin+Z*cos+150 >= 127
    for radius<=23, so legal == visible in every reachable frame.)
(b) CLIP RECT ARG: the rect passed at 0x4836f is slot F+0x130 = `lea
    eax,[ebp+4]` (0x48148/0x48152) = the WINDOW STRUCT +4: [win+4]=surface,
    [win+8]=W, [win+0xc]=H, [win+0x10..0x1c]=clip x0,y0,x1,y1 — consumed by
    0x5bf71 as W+1/H+1 bounds and the clamp rect (0x5bf81..0x5bfe7), whole-
    segment bbox reject -2 at 0x5bffb/-1 at 0x5bff0, else per-pixel clip with
    endpoints shifted by the RAW rect origin (0x5c006..0x5c015). For RESWIN
    (windows.txt NAME RESWIN X0 7 Y0 46 X1 476 Y1 472) that is the port's
    existing clip{7,46,470,427} (inclusive-inclusive) — the port's clip rect
    was already right; only the endpoint signedness and the invented skip
    were wrong.
(c) SDL2 2.32.4 RenderDrawLineBresenham pre-clips ONLY against the viewport
    (SDL_render.c:2866..2872, bbox reject identical in spirit to 0x5bffb) and
    rasterises under renderer->clip_rect — so passing the signed negative
    endpoint reproduces the vendor's clipped-to-window edge exactly.

## PORT (tRES2-2)
1. researchview.cpp u16wrap -> resVendorWord: int16_t(v & 0xffff) (store law
   word, read-back law sar16). Both axes, researchNodeScreen + researchNodePos.
2. ui.cpp edge loop: gates = centres[i].legal && centres[pr].legal (vendor
   0x48566/0x48298); NO visibility skip; endpoints (cur.x, cur.y-27) ->
   (pre.x, pre.y+27) SIGNED, drawn under the RESWIN clip rect (already set at
   ui.cpp:4148) = the vendor 0x5bf71 per-pixel window clip.
PINS tests/test_researchedge_tres22.cpp. MUTATION scripts/tRES22_mutate.py.


