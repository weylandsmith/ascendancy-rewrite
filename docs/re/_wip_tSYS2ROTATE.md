# tSYS2-ROTATE — D43 item 5: system-view rotate/zoom HOLD-NOT-LATCH

## F1 (measured, work/r331_disasm.txt) — BatModeWnd msg dispatcher fn 0x1aef8
Dispatcher head 0x1aef8 (msg in dx, win=eax, ebp=win, ebx=param1, [esp+0x10]=
send-type dh). EXACT tree (jb/jbe re-read — the first jb takes <0x3a so the
following jbe takes EXACTLY 0x3a):
  msg<0x3a -> 0x1b82b sub-dispatch (50/51/54/55 -> 0x1b3ab per 0x1b843..0x1b865;
     52/53 default — the COSMOS window shares ids 50..57 but this window's
     sub-tree sends ONLY 50/51/54/55 to 0x1b3ab)
  msg == 58 (0x3a) -> 0x1b513  (THE PER-FRAME PUMP — msg value unread inside)
  msg == 59 (0x3b) -> 0x1b7ed -> 0x1b812 -> 0x1b578  (THE RELEASE-CLEAR)
  0x3c..0x46 -> 0x1b812 default (70 -> 0x1af7c); 71 RECENTER -> 0x1b648;
  74/75 TOG -> 0x1b600; 0x4c=76 TogElevation -> 0x1b620; 0x50..0x51 -> 0x1b5ba.
windows.txt (extracted/ascend00/windows.txt:1211..1268): BatModeWnd buttons
BATROTLEFT msg 50 SENDPARAM1 999, BATROTRIGHT 51, BATZOOMIN 54, BATZOOMOUT 55.

## F2 (measured) — STATE DWORD wnd+0x4f2f: axis-active + direction bits
Init 0 (0x1ad62, 0x1b05d msg-1 init, 0x1b64a, 0x1d246).
bit0 = ROTATE ACTIVE, bit1 = ROTATE DIRECTION (0=L,1=R);
bit2 = ZOOM ACTIVE,   bit3 = ZOOM DIRECTION (0=OUT,1=IN).
PRESS handlers 0x1b3ab (per-msg branches; eax result 3=rotate axis,
0xc=zoom axis feeds the release-arm tail):
  msg50 LEFT  0x1b3c7: active&dir  -> CLEAR dir (FLIP to left), keep moving;
              active&!dir         -> CLEAR active (STOP) + refresh 0x1d7dc(0);
              !active             -> SET active, CLEAR dir (START left).
  msg51 RIGHT 0x1b417: active&dir  -> CLEAR active (STOP) + refresh;
              active&!dir         -> SET dir (FLIP to right);
              !active             -> SET active|dir (START right).
  msg54 ZIN   0x1b464: exact mirror on bits 2/3 (active=bit2, dir=bit3).
  msg55 ZOUT  0x1b4a7: mirror of 51 on bits 2/3.
RELEASE-ARM TAIL 0x1b4e6 (common to all four press branches): iff
send-type [esp+0x10] == 4, ONE-SHOT msg 0x3b is posted via 0x5669c
(eax=app 0x7a35c, edx=win+0x41, ebx=1 = fire-condition flag, ecx=0x3b msg,
stack param = axis mask 3 (rotate) / 0xc (zoom)). 0x5669c = one-shot slot
table +0x4610 stride 0x12 (slot: +0 target, +0x14 flag, +0x18 msg, +0x1a
param); the dispatcher 0x56798 fires a slot when slot+0x14 & input-state bits
match (bit0 set iff ds:0x484dc == -1 = mouse button NOT held).
=> LEFT-BUTTON presses (send-type 4) ARM a release-stop; other send-types
   (right button) DO NOT arm -> the latch persists = the help.txt law
   "Use the right mouse button if you want to zoom or rotate continuously"
   (extracted/ascend00/help.txt:1204 batspin, verbatim). [send-type 4 == left
   button is INFERRED from the help text + the arm-skip; the hold law itself
   is measured code.]

## F3 (measured) — THE PER-FRAME PUMP msg 58 + RELEASE msg 59
PUMP 0x1b513 (msg 0x3a, registered INTERVAL-0 at window init 0x1b041 via
0x56374 = fires EVERY fire-loop pass, the tPF-7b cadence law):
  bl = state; test bit0 -> edx = bit1 ? +2 : -2; call fn 0x1ca00(win, edx).
  test bit2 -> edx = bit3 ? +10 : -10; call fn 0x1ce68(win, edx).
  test state & 0x5 -> refresh fn 0x1d7dc(edx=0) [lists +0x1d36/+0x253a/
  +0x2d3e refresh 0x1a338 x3, +0x3542 0x1a8dc, frame updater 0x1bfa4,
  0x1a39c x2, virtual repaint [vtbl+0xc]].
ROTATE STEP fn 0x1ca00: fild edx; fmul ds:0x9f108; call 0x206a0 (= camera
yaw add 0x5324c + 0x53584). ds:0x9f108 = the GLOBAL SPEED SCALE f32, init
1.0 (0x3580f stores 0x3f800000), scaled by msg 12/13 handlers (0x1af85 x0.8
f64 ds:0x82ff6=0.8; 0x1afb5 x1.25 f64 ds:0x436=1.25) = game-speed. Step =
2 units x speed-scale per fire-loop pass — the SAME 2-unit step as the cosmos
dial (kRotStepDeg 2.0, tPF-7b 58.5 deg/s @ 29.25 passes/s).
ZOOM STEP fn 0x1ce68: fild edx; CLAMP to [-50,+50] (f32 ds:0x4e0=50.0,
ds:0x4e4=-50.0); fmul 0.01 (ds:0x4e8); fmul ds:0x9f108; +1.0 -> factor;
zs [wnd+0x4f16] *= factor; then clamp zs to [wnd+0x4f1a .. wnd+0x4e6e]
(max first: if zs >= max zs=max; else if zs <= min zs=min).
=> ZOOM IS MULTIPLICATIVE x1.1 (or x0.909) PER PASS, NOT a fixed ratio 1.25.
RELEASE 0x1b578 (msg 0x3b, ebx = axis mask param): state &= ~mask
UNCONDITIONALLY (0x1b57a..0x1b588); if send-type dh & 1 -> refresh 0x1d7dc(0);
0x56730 cancels the pending msg-0x3b slot.

## F3b (measured) — PRESS TRANSITION TABLE, EXACT (0x1b3c7..0x1b4e1)
State bits: bit0 ROTATE-ACTIVE, bit1 ROTATE-DIR(right), bit2 ZOOM-ACTIVE,
bit3 ZOOM-DIR. msg50 LEFT: act&R -> clear R (FLIP, keeps moving); act&!R ->
clear act + refresh (STOP); !act -> set act clear R (START left).
msg51 RIGHT: act&R -> clear act (STOP) + refresh; act&!R -> set R (FLIP);
!act -> set act|R (START right). msg54/55 mirror on bits 2/3 (zoom STOP legs
skip the refresh call — a redraw optimisation, same state law).
PUMP decoder 0x1b513: spin edx = bit1 ? +2 : -2 (iff bit0); zoom edx = bit3
? +10 : -10 (iff bit2); fn 0x1ca00 = fild*ds:0x9f108 -> yaw add (0x206a0 ->
0x5324c+0x53584 camera rotate). fn 0x1ce68 ZOOM: raw edx clamped [-50,+50]
(f32 ds:0x4e0=50.0/-50.0), scaled 0.01 (ds:0x4e8) and by the game-speed
scalar ds:0x9f108 (init 1.0 at 0x3580f; msg 12/13 handlers scale it x0.8/
x1.25 — game speed, not modelled by the port), factor = 1+edx*0.01*speed
MULTIPLIES [wnd+0x4f16] — THE SAME FIELD the tSYS2-LANES dropline plane law
uses (plane = 0x4f16*ds:0x83056 + wnd+0x1d22, _wip_tSYS2LANES F13) — i.e. it
is a CAMERA-TO-PLANE DISTANCE scalar: BIGGER = FARTHER = SMALLER on screen.
SIGN (measured, 0x1b464 vs 0x1b4a7): BATZOOMIN msg54 press-from-idle sets
bit3 CLEAR -> edx = -10 -> factor 0.9 (distances shrink = objects GROW);
BATZOOMOUT msg55 sets bit3 -> +10 -> 1.1 (shrink). THE PER-PASS FACTOR IS
1+-0.1*speed on a DISTANCE scalar — the port's zs is a screen-SCALE scalar
(screen offsets = zs*B/...), so the port maps factor f -> zs *= 1/f:
ZOOMIN zs*=1.1, ZOOMOUT zs*=1/1.1. The cosmos camera's kZoomStep 1.25 is a
DIFFERENT law on a different camera and stays there.
PUMP CADENCE: msg 0x3a registered INTERVAL-0 at window init 0x1b041 via
0x56374 = fires every fire-loop pass (the tPF-7b 34 ms law — same cadence
class as the cosmos dial, so 2 deg/pass and factor 1+-0.1/pass are the
measured rates).
RELEASE: the press handler tail 0x1b4e6 arms a ONE-SHOT msg 0x3b via the
deferred queue 0x5669c (slot table +0x4610 stride 0x12, fire-condition flag
ebx=1) carrying the axis mask (3 rotate / 0xc zoom); the frame dispatcher
0x56798 fires the slot when the input-state bits match (bit0 set iff
ds:0x484dc == -1 = mouse-button-UP, 0x567be/0x567fb: the slot FIRES ONLY ON
THE FRAME WHERE THE BUTTON IS NO LONGER HELD) — and the msg-0x3b handler
0x1b578 clears the pair UNCONDITIONALLY (state &= ~ebx_mask, 0x1b57a..
0x1b588), then re-posts itself via 0x56730 (0x1b59c) while... NO: 0x56730
CANCELS the slot (0x56730 is the one-shot CANCEL — it zeroes slot+0x4610).
=> HOLD: motion runs while the button is held, STOPS on the first pumped
frame after release (one pump tick of overshoot is inherent: the release
stop itself only lands on the next pump pass). help.txt batspin
(extracted/ascend00/help.txt:1213 verbatim): "Use the right mouse button if
you want to zoom or rotate continuously" — the CONTINUOUS latch is the
RIGHT-button case; the LEFT-button press arms the release. (The left/right
attribution of the send-type-4 arm condition is INFERRED from this help text
+ the conditional arm at 0x1b4e6; the hold state machine itself is measured
code. Port maps: SDL left press = arm release, SDL right press = no arm.)

## F4 — THE LAW (what the port must do)
LEFT press on rotate/zoom button: set the axis active+direction per the
press table (start / flip / stop-same-direction); ARM a release that clears
the axis pair. Motion advances ONE STEP per fire-loop pass while the bits
are set; button release clears the pair -> motion STOPS. RIGHT button (non-
send-type-4) does NOT arm the release -> continuous latch (the help-text
feature). Zoom step x1.1 per pass (clamped), rotate step 2 deg x speed.
THE PORT DEFECT: ui.cpp uses Camera3d::dialLatch (press/stop/flip toggle,
the COSMOS law) with NO release leg — every left press LATCHES; the user
sees "rotate/zoom keeps going" (the vendor's RIGHT-button behaviour) as the
only behaviour. (The tSYSSCR-2 comment "same msg ids 50/51 as COSMOSWnd,
t416 0x27d6f chain" conflated the shared msg IDS with the shared LAW — the
BatModeWnd handlers 0x1b3ab/0x1b513/0x1b578 are a different state machine
from the cosmos dial latch.)

## F5 — PORT (SHIPPED)
- sysview.h: enum SysHold bits mirroring wnd+0x4f2f (kSysHoldRotActive 0x1,
  kSysHoldRotRight 0x2, kSysHoldZoomActive 0x4, kSysHoldZoomIn 0x8, masks
  0x3/0xc); sysHoldPress(state,msg) pure state machine of the F2/F3b table
  VERBATIM incl. the dir-bit-persists STOP arms; sysHoldRelease(state,mask)
  = state & ~mask; sysHoldSpinDir = F3 spin decoder (+-1, port sign mapping
  seam G2); sysHoldZoomFactor = 1 + edx*0.01*speed (edx=+-10, clamp +-50 per
  ds:0x4e0/0x4e4 — inert for the +-10 step; the FACTOR applies to the
  distance scalar, the port's screen-scale zs takes 1/factor).
- ui.cpp press cases (RotateLeft/Right, ZoomIn/Out share one hold branch
  keyed on kSysCtl[].sendMessage 50/51/54/55): sysHoldPress + arm sysHoldBtn
  = axis mask; Recenter zeroes both. SDL_MOUSEBUTTONUP leg (LEFT, sysHoldBtn
  armed) applies sysHoldRelease (the msg-0x3b law).
- Pump: spin yaw += dir*2 deg/pass (kRotStepDeg), zoom zs *= 1/sysZoomFactor
  — replaces kZoomStep 1.25 for the SYSTEM view only (the cosmos camera
  keeps its own measured 1.25 law).
- zs clamp: vendor runtime bounds [wnd+0x4f1a, wnd+0x4e6e] are RUNTIME values
  (init sites not traced this iteration) — port keeps its existing zs range;
  NAMED seam (the clamp STRUCTURE is ported, the bounds are not measured).
PINS (SHIPPED): rewrite/tests/test_sysviewhold_tsys2rotate.cpp — P1 press
table (4 msgs x 3 pre-states incl. the dir-persists stop + cross-axis
independence + press->release == 0), P2 release mask law, P3 pump decoders
(incl. speed scaling), P4 LIVE wiring grep (press keyed on sendMessage,
release leg on MOUSEBUTTONUP+sysHoldBtn, pump uses both decoders, old
sysLatch names GONE, system pump free of kZoomStep). Suite 788/0.
MUTATION 4/4 CAUGHT: stop-arm clears dir instead of active -> 1 fail;
pump ignores active bit -> 3; release ignores mask -> 5; zoom dir flipped
-> 4. Header restored, suite re-green after each.
