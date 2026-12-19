# _wip_tCOSFOV-1 — the cosmos zoom leg's real law: an FOV accumulator (2026-12-18)

Assignment: docs/STATE.md NEXT tCOSFOV-1 — replace the port's multiplicative
cosmos focal step (`Camera3d::zoom`, focal *= 1.25) with the vendor's additive
FOV accumulator. Prior art: docs/re/_wip_tCOSPUMPSCALE.md F1/F4 (the scale
census + the ported pump), _wip_tNGS (the dial pump), _wip_t416 (dial latch).

## F1 THE FOCAL LAW IS MEASURED — 0x203b8/0x203e4 VERBATIM (task step (a))
```
0x203b8  push edx
0x203b9  mov  edx,[esp+8]  ; arg1 fov(DEGREES, float bits)  -> [cam+0x24]
0x203c0  mov  edx,[esp+0xc]; arg2 near  (pushed 0x3f800000 = 1.0) -> [cam+0x2c]
0x203c7  mov  edx,[esp+0x10];arg3 far   (pushed 0x47c35000 = 1e5) -> [cam+0x30]
0x203ce  mov  edx,[esp+0x14]; arg4 = half-width (int, sign-extended)
0x203d2  mov  dword [eax+0x70], 0x3f800000     ; 1.0 (aspect)
0x203d9  call 0x203e4 ; 0x203df ret 0x10
0x203e4  ...  mov [esp],edx                    ; half-width
0x203ed  fld  dword [eax+0x24]                ; fov
0x203f0  fmul dword [0x5900]                  ; deg2rad 0.01745329238474369 MEASURED
0x203f6  fmul dword [0x833a4]                 ; 0.5 MEASURED
0x203fc  sub  esp,8 ; fstp qword [esp]         ; (fov*deg2rad/2) as double
0x20402  call 0x77567                          ; fld q[esp+4]; 0x77562 fptan/fstp; ret 8
0x20407  fild dword [esp]                      ; half-width
0x2040a  fdivrp st(1)                          ; half-width / tan(fov_rad/2)
0x2040c  fstp dword [ebx+0x28]                 ; FOCAL
```
LAW: **focal = halfWidth / tan(fov_deg * 0.0174532924 * 0.5)**, fov in DEGREES
(task step (a) answered: DEGREES, converted at 0x203f0 — the accumulator
[win+0x57a] is degrees, NOT a focal length). Constants read from the ds pool
through the fixup table (ds:0x5900 -> file 0x884b0 = 0x3c8efa35 = deg2rad;
ds:0x833a4 -> file 0x833a4 = 0x3f000000 = 0.5). The reswin citation
researchview.cpp:207 ("focal = 320/tan(fov/2)") is the same fn with a 640-wide
viewport — corroborated, not re-derived.

## F2 CORRECTION TO THE t416 NOTE: there is NO [1.0, 100000.0] focal clamp
cam3d.h:36-38 records "hard clamp [1.0, 100000.0] (pushed 0x3f800000/0x47c35000
at 0x28494/0x2848f)". WRONG ROLE ASSIGNMENT — those two immediates are the
**near and far plane arguments** of the camera init (arg2/arg3 of 0x203b8,
stored to [cam+0x2c]/[cam+0x30]). The same pair is pushed at every one of the
9 call sites (0x1cc34, 0x203aa, 0x26ac9, 0x26dcc, 0x26eb1, 0x270fd, 0x27187,
...). The ONLY clamp on the zoom accumulator is the 20.0/60.0 PAIR GUARD in
0x28428 (F3). Nothing clamps focal to [1, 1e5].

## F3 THE 20/60 GUARD IS A LATCH-STOP, NOT A VALUE CLAMP (0x28428 verbatim)
```
0x28428 (eax/ebx = COSMOSWnd, edx = dir)
0x28432 fld  [eax+0x57a] ; fcomp [0xfb0]=20.0 (MEASURED ds:0xfb0 -> file
                          0x83b60 = 0x41a00000); jae 0x28447
0x28443   test edx,edx ; jl 0x2845f      ; at/below LO and dir<0 -> STOP leg
0x28447 fld  [ebx+0x57a] ; fcomp [0xfb4]=60.0 (file 0x83b64 = 0x42700000);
                          jbe 0x2846b
0x28458   cmp [esp+4],0 ; jle 0x2846b    ; above HI but dir<=0 -> still step
0x2845f and byte [ebx+0xc0],0xef         ; CLEAR LATCH BIT 4 (ZOOMIN) -> ret
0x2846b fild [esp+4]          ; (float)dir
0x2846f mov  eax,[ebx+0x574]  ; packed viewport: hi word = half-WIDTH
0x28475 fld  st(0)
0x28477 fmul dword [0x9f108]  ; * pump scale  (the tCOSPUMPSCALE F1 reader)
0x2847d sar  eax,0x10         ; half-width (sign-extended word)
0x28482 fadd [ebx+0x57a]      ; fov += dir*scale
0x28489 fstp [ebx+0x57a]
0x2848f push 1e5 / 0x28494 push 1.0 / 0x28499 lea eax,[ebx+0xda]
0x2849f push [ebx+0x57a] ; 0x284a5 call 0x203b8   ; re-init camera from new FOV
```
Consequences that a naive clamp would get wrong (guard re-read verbatim):
```
0x28441  jae 0x28447        ; fov >= 20.0 -> go to upper check
0x28443  test edx,edx
0x28445  jl 0x2845f         ; fov < 20 AND dir < 0 -> REFUSE (edx = edx(dir),
                             not the [esp+4] copy — same value, 0x2842e stored it)
0x28456  jbe 0x2846b        ; fov <= 60.0 -> STEP
0x28458  cmp [esp+4],0
0x2845d  jle 0x2846b        ; fov > 60 AND dir <= 0 -> STILL STEP (unwinding
                             direction always executes)
0x2845f  ... ret            ; REFUSE path: only (fov<20 && dir<0) or (fov>60 && dir>0)
```
 * REJECT condition: (fov < 20 && dir < 0) || (fov > 60 && dir > 0) — a step
   toward the interior always runs; only pushing further out refuses.
 * the bound is tested BEFORE the step, so with any scale >= 1 the boundary
   value itself still steps (fov 20.0 steps to 19.0; fov 60.0 steps to 61.0
   at scale 1) — reachable extremes are 20 - scale and 60 + scale, NEVER
   clamped; the latch only stops on the NEXT pass.
 * the refuse leg clears bit4 of the dial latch [win+0xc0] (0x2845f
   `and byte [ebx+0xc0],0xef`): the bound-stop releases the zoom latch
   itself — the pump stops without another player press.
 * half-width comes from [win+0x574] hi word — a WORD (sar 0x10 sign-extends),
   so the focal is quantised to integer half-pixels.

## F4 [win+0x57a] writer census (15 sites, disp32 sweep of obj0 [0x14bb0,0x82bb0))
init to 35.0 (0x420c0000) at 0x26a9f (recenter CENTERHOLO), 0x26da2, 0x26e87,
0x270d3, 0x2716c (window init — matches the t416 "35.0 at window init");
step writer 0x28489 (F3); other readers 0x28432/0x28447 (the guards),
0x26ac3/0x26dbf/0x26ea4/0x270f0/0x27181 (the init/re-init calls), plus
0x294fe (fstp writer) and 0x296fd (fld reader) — see F5.

## F5 THE FULL CALLER SET OF 0x203b8 (scripts/tCOSFOV1_callers.py, rel32 sweep of
obj0): 9 call sites, and 8 of them push the accumulator [win+0x57a] as the fov
argument with the SAME near/far pair (1.0, 1e5):
  0x26ac9  recenter path (0x26a9f has just stored 35.0 into [win+0x57a])
  0x26dcc / 0x26eb1 / 0x270fd / 0x27187  the four resize/init paths — EACH ONE
           stores 35.0 (0x420c0000) into [win+0x57a] immediately before the
           call => RESIZING OR INITIALISING THE COSMOS WINDOW RESETS THE ZOOM
           to fov 35.0. Measured behaviour, ported as reset() semantics.
  0x284a5  the zoom leg (F3) — the ONLY caller that preserves the accumulator
  0x1cc34  BatModeWnd (system view) camera init: half-width from
           fild [edx+0x4f26], own accumulator [edx+0x4f1a], camera at +0x4e46
           — a DIFFERENT window's camera object, not the cosmos one.
  0x203aa  the shared camera-init wrapper's own tail (`lea edx,[eax-0x74]`).
So [win+0x57a] has exactly THREE writer kinds: the 35.0 stores (init/resize/
recenter), the zoom leg 0x28489, and 0x294fe (fild of an integer from a
0x194-byte stack frame = a save/restore slot, not a game rule).

## F6 THE HALF-WIDTH ARGUMENT (the focal's numerator) — window geometry
0x203b8 arg4 (edx at entry, `[esp+0x14]` after the pushes) is the half-width
WORD: every caller derives it by an INTEGER halving (`sar eax,0x10` of the
packed dword [win+0x574] == the word at [win+0x576], or `sar reg,1`), and the
writers at 0x269e8/0x26d77/0x26e5c/0x270a8/0x2713a store
  [win+0x576] = width/2 (integer), [win+0x578] = (rec[0x14] - inset)/2
so the focal is quantised to whole half-pixels of the window's width. For
COSMOSWnd (windows.txt:200-205 X0 7 / X1 465) that is (465-7)/2 = 229.
CROSS-CHECK from an independent camera in the same engine: the system-view
focal already banked in this repo is 726.2952271 == float32(229/tan(17.5deg))
(docs/re/_wip_tSYS2FOCAL4 lineage, rewrite/src/ui/sysview.cpp:741) — same
half-width 229, same 35-degree default, same 0x203e4 formula. So the vendor's
cosmos focal at the default accumulator value is 726.2952271 px, NOT the
port's documented-default 680.

## F7 THE DIRECTION BITS (msg 54/55 -> pump edx -> fov sign) — ZOOMIN DECREASES FOV
windows.txt: ZOOMIN sends msg 54, ZOOMOUT sends msg 55 (extracted/ascend00/
windows.txt lines 293-360 region, SENDMESSAGE 54/55 on the COSMOSWnd children).
Handler legs: msg 54 -> 0x27963 chain, msg 55 -> 0x279ac chain; the latch word
[win+0xc0] bit4 = "zoom pair ACTIVE", bit5 = "direction". From IDLE, msg 54
sets bit4 and CLEARS bit5 (0x27990 `or ah,0x10` then `and dl,0xdf`); msg 55
sets BOTH (0x279db `or ah,0x30`). The pump 0x27a85: `test ch,0x10` gates the
leg, `test ch,0x20 ? edx=+1 : edx=-1`. Therefore
  ZOOMIN  (54) -> bit5 clear -> edx = -1 -> fov DECREASES -> focal GROWS
  ZOOMOUT (55) -> bit5 set   -> edx = +1 -> fov GROWS     -> focal SHRINKS
which is the sane direction (focal = hw/tan(fov/2)). The port's existing sign
convention (pressZoom(+1) on MapCtl::ZoomIn, focal *= 1.25) agrees, so the
port maps dir=+1 -> fov -= scale. The bound-refuse leg 0x2845f clears bit4,
i.e. hitting a bound RELEASES the zoom latch itself — the pump stops without
the player pressing again.

## F8 PORT DECISION (task step (b)) — keep the port standoff, replace focal
The vendor's own standoff is 1500.0 (0x26a9c recenter, cam3d.h). The port keeps
kStandoff 1760 for the t399 fit law (cam3d.h names that seam). Adopting the
FOV law with the port's standoff:
  focal(fov) = 229/tan(fov/2):  fov 60 -> 395.81, fov 35 -> 726.295, fov 20 -> 1297.72
  max projected extent of the r=440 shell at standoff 1760 is
  sqrt(R^2-z^2)*f/(1760+z) maximised at z=-R^2/d=-110 -> 426.06*f/1650:
    fov 60 -> 102 px, fov 35 -> 187 px, fov 20 -> 335 px (half-width 229)
  so the DEFAULT (35) still fits the whole galaxy on-window (the t399 D11
  bounds pin holds) and zooming IN clips, which is what zoom means. Adopting
  the vendor standoff 1500 instead would clip the tangent ring at the default
  zoom (426.06*726.3/1650*1760/1500 ~ 220... recomputed: 426.06*726.3/1390 =
  222 px, marginal) — REJECTED, standoff stays 1760 (named seam, unchanged).
kFocalMin/kFocalMax (340/2720) are DELETED: F2 shows the vendor has no focal
clamp at all; the only bound is the directional FOV guard with latch release.

