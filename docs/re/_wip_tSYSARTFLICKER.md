# t631-SYSARTFLICKER — system-view planet art intermittently stops drawing (WIP)

## Assignment (docs/STATE.md NEXT ACTION, 2026-12-16)
User playtest note System-1 (scratchpad/t631-build-notes.txt line 35, verbatim):
"It showed the planet art at the beginning of the game, but somewhere along the
line it stopped drawing it. Then later, it started drawing it again."
FIRST PROBE per the assignment: enumerate every branch in the vendor object
pass that can SKIP a kind-1 (planet) / kind-3 (lane) draw, rank by which game
state flips them, and try to REPRODUCE on the port in a fresh game before
porting anything. A static-only close is not enough for an INTERMITTENT
symptom; if no port-side reproduction is reachable, name the seam and put it
on the ruling page rather than guessing a gate.

## SITTING CHECK (first act)
work/r1/playcap/live-timeline.jsonl = 485,804 lines, tail records 50.sav/51.sav
turn 1086 T=50 wall 08:56:08 — the same turn the last iteration banked
(t631-RSHOVER, 2026-12-16). No new sitting since the assignment was written,
so scripts/r1_t85g_sitting.py has nothing new to re-run and the STATE.md
assignment stands.

## PORT-SIDE SKIP-BRANCH ENUMERATION (read, ui.cpp field painter 5779..6180)
The port's planet-art path has exactly FOUR ways to draw nothing but the
fallback owner disc, and ONE way to draw nothing at all:
  P1  `systemOrbits()` returns no dot for the body (sysview.cpp 218-243): the
      loop is over `s.planets` with NO visibility/knowledge gate at all, so a
      missing dot means the STAR RECORD has no planet, not a gate.
  P2  `artRec < 0` — orbitArtRecord (campaign.h:682) returns -1 only for an
      out-of-domain star/orbit index; the stored pair is (rng%11)<<8|rng%5 so
      the value itself is always in domain 0..10 x 0..4.
  P3  `kLibs[4].count() == 0` — planets.shp refused at load (data-less run;
      prints "ui chrome lib refused").
  P4  `blitShapeScaleF` returns false — the ONLY runtime-false leg is
      `!(scale > 0.0)` (vendortext.cpp:221). scale =
      sysFieldSpriteScale(systemCam.zs) = clamp(0.25*zs, .., 2.0)
      (sysview.h:381) — false iff zs <= 0.
  P5  drawn but CLIPPED: the whole field paints inside
      SDL_RenderSetClipRect(vf) (ui.cpp 5803) so a projected point outside
      BatModeWnd draws nothing.
  P6  THE CACHE LEG (vendortext.cpp tPF6-CPU, 145-170): blitCacheGet keys on
      (lib POINTER, rec, mode, a, b, palette-ready) and returns a cached
      SDL_Texture created on an EARLIER renderer unless
      g_blitCacheOwner != ren. A cache hit skips the decode entirely and
      RenderCopies the old texture.
P2/P3 are static for a session, so they cannot flicker. The flicker candidates
are P4/P5 (camera state) and P6 (renderer identity). NONE of them is a
knowledge/visibility gate — the port has NO visibility gate on the system-view
planet art at all, which is itself the finding this iteration must settle
against the vendor: if the VENDOR gates kind-1 draws on a knowledge byte, the
port's flicker must come from P4/P5/P6 instead, and the vendor gate is a
SEPARATE fidelity gap.

## F1 (MEASURED ON THE PORT, scripts/tSYSARTFLICKER_repro.sh) — THE FLICKER IS
## REPRODUCED, AND IT IS CAMERA STATE, NOT DATA STATE, NOT A VISIBILITY GATE.
Fresh campaign (`--ui --seed 5`), home star clicked into the system view, then
the console ZOOM buttons held (ZoomIn rect 518,403-548,418 centre 533,410;
ZoomOut 518,419-548,433 centre 533,426 — ui/sysview.h SysCtl windows.txt
rects). Field-interior census (crop x10..460 y20..460, distinct colours and
the two cited field colours: pal144 stalk (211,255,8), sun core (255,158,66)):

    state           distinct  nonblack  stalk px  sun core px  sprite colours(>=3px)
    s0 default          121     15990        135           100                    88
    s1 zoom-out x12      98     40317         37           100                    61
    s2 zoom-in  x18      75      5939          0             0                    50
    s3 zoom-in  x43      76      2400          0             0                    51
    s4 RECENTER         121     15990        135           100                    88

s4 is BYTE-IDENTICAL in size and census to s0: the app's own log line after the
Recenter click reads `ui sysview cam yaw 0.00 pitch 30.00 focal 722 grid 1`,
i.e. the identical focal the default frame had. So the art is NOT lost — it is
PROJECTED OUTSIDE THE BatModeWnd CLIP RECT (ui.cpp 5803 `SDL_RenderSetClipRect
(vf)`) and comes back the instant the camera returns. THE USER'S SYMPTOM
("showed at the beginning … stopped … started drawing again") IS THIS: zoom in
or out far enough and the whole body pass (sun, stalks, planet sprites) leaves
the window; zoom back and it returns. The app log's focal column is the proof
of the mechanism: focal 722 (default) -> 656, 597, 542, 493, 448, 408, 371,
337, 306, 278, 253 (12 zoom-OUT pumps, focal = 722*zs so zs 0.319) -> then
256, 284, 351 … 4884, 6030, 6700 (18+ zoom-IN pumps, zs ~ 8.4 and climbing).

WHY NOTHING ELSE IN THE PORT CAN DO THIS (the P1..P6 enumeration above, now
ranked): P2 (art record out of domain) and P3 (planets.shp refused) are static
for a session and would fall back to the owner disc, never to nothing; P6 (the
tPF6-CPU blit texture cache) re-verifies its owner renderer on every lookup
(vendortext.cpp blitCacheGet) and every SDL_DestroyRenderer site calls
releaseBlitCache() (4 sites: ui.cpp 174, 7400, 7500; title.cpp 175, 1522), so
a stale-renderer hit is not reachable; P1 (no dot at all) requires the star to
have no planet. Only P5 (clip) explains ALL bodies vanishing AND returning.

## F2 (MEASURED, 20/20 banked saves — scripts/tSYSARTFLICKER_zoomclamp.py) THE
## VENDOR CLAMPS THE ZOOM SCALAR AND THE PORT DOES NOT. THIS IS THE DEFECT.
The vendor's zoom handler 0x1ce68 (work/r331_disasm.txt 0x1ce68..0x1cf1e)
steps the camera-to-plane distance and THEN clamps it, every pump:

    0x1cec2 fld  DWORD [ebx+0x4f16]      ; the zoom scalar
    0x1cec8 fmul DWORD [esp+0x4]         ; *= (1 + edx*0.01*speed)  (0x1ce71..0x1cebe)
    0x1cecc fst  DWORD [ebx+0x4f16]
    0x1ced2 fcomp DWORD [ebx+0x4e6e]     ; PREDICATE: zoom vs LOWER bound
    0x1cedb jae  0x1cee5
    0x1cedd mov  eax, [ebx+0x4e6e]       ; clamp UP to the lower bound
    0x1cee5 fld  DWORD [ebx+0x4f16]
    0x1ceeb fcomp DWORD [ebx+0x4f1a]     ; PREDICATE: zoom vs UPPER bound
    0x1cef4 jbe  0x1cf02
    0x1cef6 mov  eax, [ebx+0x4f1a]       ; clamp DOWN to the upper bound
    0x1cefc mov  [ebx+0x4f16], eax
    0x1cf02 lea  eax,[ebx+0x4e7a]; push [ebx+0x4f16]; call 0x52ff4   ; rebuild the
    0x1cf15 call 0x1cda0                                            ; matrices + R

MEASURED VALUES (BatModeWnd object, base ds 16632100, magic 0x12345678, class
name at +0x20 — the tSYSVIEWBANK-1 corrected base, i.e. 4*i into the u32 view,
NOT 4*i-CAP_OFF): IDENTICAL in 20/20 readable saves (41..60.sav) —
    [win+0x4f16] zoom (live)   = 7051.628906      <- the record camera
    [win+0x4e6e] LOWER clamp   =  726.295227      <- == the projector focal the
                                                    0x53374 calls read, so the
                                                    base address cross-checks
                                                    against _wip_tSYS2BG2 F8
    [win+0x4f1a] UPPER clamp   = 7300.080566
    [win+0x4f12]               = 10701.668945  (the 0x1cdf7 derived term, not a
                                              clamp; 0x4f12 is written only by
                                              the saved-window loader 0x1eeb2)
    [win+0x4e72] = 1.0  and  [win+0x4e76] = 100000.0  (the F3 depth-window
                                              bounds — see F3; they are the
                                              item-depth cull, NOT zoom bounds)
CLAMP RANGE: 7300.080566/726.295227 = 10.051120 total zoom range, and the saved
live zoom sits at 7051.628906 = 9.709039x the lower bound, i.e. the saved game
is 96.6% of the way ZOOMED IN — the vendor's zoom-OUT range is only 3.4% below
the record camera (0x1cef6 clamps it at 7300.08, 3.5% above). THE USER'S
System-2 NOTE ASKS FOR EXACTLY THIS: "There should be a maximum zoom out value
that's just larger than all of the objects in the system."

PORT MAPPING: the port's scalar is the magnification INVERSE, zs = kZoom0/zoom
with kZoom0 = 7051.6289 (sysview.h FOCAL-4 note, the same measured record
value), so the vendor band maps to
    zs in [7051.628906/7300.080566, 7051.628906/726.295227]
       = [0.9659659, 9.7090393]
The port's ONLY zs writer is the pump (ui.cpp:7180 `systemCam.zs *=
1.0/sysZoomF;` — grep confirms one writer plus the Recenter reset
`systemCam = SysFieldCam()` at ui.cpp:2882) and it has NO CLAMP. Measured
drift from the repro: 12 zoom-out pumps -> zs 0.319 (3.0x BELOW the vendor
floor), 18 zoom-in pumps -> zs ~8.4, 43 -> ~20 (2x ABOVE the vendor ceiling).

## F3 (READ, work/r331_disasm.txt 0x1c248..0x1c375, esp-normalised walk
## scripts/tSYSARTFLICKER_updater.py) — EVERY BRANCH IN THE VENDOR OBJECT PASS
## THAT CAN SKIP AN ITEM, WITH ITS EVIDENCE ROLE. Loop: items at
## [ecx+0x1d36] stride 0x35, count [ecx+0x1d32] (0x1c1c5/0x1c360), append site
## 0x1c350 `call 0x1a344`.
  S1 0x1c24b kind==6 dispatch (jne 0x1c27e) — PREDICATE, kind gate, not planet.
  S2 0x1c256/0x1c25b kind 6 requires [win+0xb7] in {2,3} else SKIP — PREDICATE
     (a mode byte; kind 6 only).
  S3 0x1c268 [win+0xaf] != 0 -> SKIP (kind 6 only) — PREDICATE.
  S4 0x1c278 [win+0x1d0e] == 0x49742400 -> SKIP (kind 6 only) — PREDICATE.
  S5 0x1c281 `cmp BYTE[esi],0xff / je 0x1c355` — the EMPTY-SLOT marker: an
     item whose kind byte is 0xff is skipped. PREDICATE. The port has no item
     array, so nothing corresponds; it cannot lose a planet this way.
  S6 0x1c2da (kind 4 / nebula only) rotated depth >= 0 -> SKIP. PREDICATE,
     kind 4 only — the nebula ring's back-half cull, not a planet gate.
  S7 0x1c518 `fld [esp+0xcc]; fcomp [win+0x4e72]; jbe 0x1c355` — OBJECT-PATH
     DEPTH CULL: item depth <= [win+0x4e72] -> SKIP. MEASURED bound = 1.0.
  S8 0x1c52e `fld [esp+0xcc]; fcomp [win+0x4e76]; jae 0x1c355` — the far
     bound: depth >= [win+0x4e76] -> SKIP. MEASURED bound = 100000.0.
  S9 0x1c593 kind==7 adds -1.0 (ds:0x8305a) to the depth before the scale —
     RESOLVER, kind-specific depth nudge.
  S10 0x1a5a3 (renderer) `mov dx,[esi+5]; cmp dx,0xffff; je 0x1a70a` — the
     0xffff no-art slot skips the BLIT (already ported: orbitArtRecord's -1).
  S11 0x1a57f/0x1a58f item+0x33 bit3 / bit2 route to 0x18590 instead of the
     shape blit — PREDICATE, and _wip_tSYS2LANES-F20 F21 already proved bits
     2/3 are never set for kinds 1/3.
NONE OF S1..S11 IS A VISIBILITY/FOG GATE. The only per-item culls that can
take a PLANET (kind 1) out of the list are S7/S8, the depth window (1.0,
100000.0), and those cannot fire while the zoom is clamped: the item depth
[esp+0xcc] is the rotated camera-space depth (0x53324 affine then the
subtract at 0x1c43d), which for on-plane items at the record camera is
~zoom-scale (thousands), 3 orders of magnitude inside the window. THE VENDOR
CANNOT LOSE ITS PLANETS THE WAY THE PORT DOES — the clamp F2 measured is what
keeps the depth inside (S7, S8) and the projection inside the window. Porting
S7/S8 is POINTLESS without the clamp, and with the clamp they are unreachable;
named as residue, not ported.

## F4 (DERIVED FROM ALREADY-CITED CONSTANTS) — WHY THE PORT'S BODIES LEAVE THE
## WINDOW AT ALL: THE PORT'S ZOOM MOVES THE PLANE ROW, THE VENDOR'S CANNOT.
The vendor's system-view projection (cited in sysview.h 300..340 from
0x53324/0x53374 and the measured BatModeWnd record):
    cym = (3/sqrt10)*y - (1/sqrt10)*z + 0.0000665
    czm = (1/sqrt10)*y + (3/sqrt10)*z + zoom          <- zoom is ADDITIVE depth
    sy  = round(f*cym/czm) + 239,  f = 726.2952271
and the PLANE HEIGHT IS ITSELF zoom-scaled: plane y = zoom*0.125 (ds:0x83206,
cited sysview.h 315). Substitute y = 0.125*zoom, z = 0:
    cym = 0.11858541*zoom + 0.0000665 ; czm = 1.0395284*zoom
    sy  = 239 + 726.2952271*cym/czm  =  321.86  AT EVERY ZOOM (zoom cancels).
So IN THE VENDOR THE PLANE'S SCREEN ROW IS ZOOM-INVARIANT, and zoom instead
scales the horizontal spread (sx = 236 + f*x/czm, czm ∝ zoom) and the sprite
scale (0x1c5a3 `fld [win+0x4f1a]; fmul ds:0x83052(16384.0); ... fdiv
[item+0x2f]` -> 16.16 at 0x1c77d, ceiling 131072.0 = 2.0 at 0x1c755): the
vendor zooms by changing DEPTH, and the plane rides with it.
The port's field law is y = H + zs*B/(DC+Y) with H = -4.50 FIXED (the tSYSSCR-2
F9 fit gauge), i.e. zoom SCALES every row's offset from a row ABOVE the window
top (H = -4.5 < y0 = 7). Measured consequence (fieldProject, window y 7..472):
    zs 0.319 (12 zoom-out pumps) -> plane centre row  99.3, far rim 121 (the
                                    whole field squeezed into the top strip)
    zs 1.0    (record)           -> centre 321.3, rim 252.5..440.2  (correct)
    zs 1.111 (ONE zoom-in pump)  -> far rim 489.6 = BELOW the window bottom
    zs 8.4    (18 pumps)         -> centre ~2700, everything off-screen
The vendor's plane row would stay 321.86 at every one of those zooms. So the
CLAMP (F2) bounds the damage and is the measured, portable half; the ZOOM
PIVOT is the vendor's additive-depth law and belongs to t631-SYSZOOM, which
this iteration must NOT re-derive (STATE.md ordering law). RESIDUE NAMED FOR
t631-SYSZOOM: replace the zs-numerator gauge with the cited affine form (zoom
as additive depth + plane y = 0.125*zoom), which makes the plane row
zoom-invariant, the horizontal spread ∝ 1/zoom, and the sprite scale ∝ zs —
all three already cited, no new measurement needed.

## F6 (MEASURED ON THE FIXED BUILD, 2026-12-16, same repro script) — THE CLAMP
## LANDED AND IS NECESSARY, BUT IT DOES NOT BY ITSELF CURE THE SYMPTOM.
Rebuilt with the clamp (ui.cpp pump now `zs = sysZoomClampZs(zs * 1.0 / f)`),
same Xvfb repro, same census (field interior x10..460 y20..460):

    state           distinct  nonblack  stalk px  sun px  sprite cols(>=3px)
    s0 default          123     17885        135      100              97
    s1 zoom-out x12     123     18385        132      100              91
    s2 zoom-in  x18      83     11811          0        0              63
    s3 zoom-in  x43      83     10220          0        0              63
    s4 RECENTER         123     17885        135      100              97

App log confirms the clamp is LIVE where F1's run had focal climbing past 6700
unbounded: focal now saturates at 7010 = 722 x kSysZoomZsMax (9.709).
What changed vs F1: zoom-OUT now keeps the art (stalk 37 -> 132 px; F1's 12
pumps drove zs to 0.319, this build floors zs at 0.966). What did NOT change:
deep zoom-IN still loses the whole body pass (stalk 0) at zs = 0.9^-18 = 6.59,
which is INSIDE the vendor band — proof the clamp is not sufficient. The
residual defect is F5's PIVOT LAW: the port scales row offsets from H = -4.50
(above the window top) while the vendor's plane row 321.86 is zoom-INVARIANT
(zoom enters the depth term, not the numerator). Fixing the symptom needs the
t631-SYSZOOM affine-depth re-gauge, NOT more clamping. The clamp still ships:
it is the measured vendor law (F2), it bounds the runaway (60 pumps: 580x past
the ceiling before, pinned dead now), and it restored zoom-out art.
