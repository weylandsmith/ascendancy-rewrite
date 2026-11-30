#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tTITLE-WITNESS — what does the VENDOR paint behind the LOAD/SAVE chrome?

Static record (docs/re/boot.md tTITLE section, docs/re/_wip_tTITLE.md F1/F7):
  * windows.txt LOAD  -> SENDMESSAGE 1 / SENDPARAM1 4 ; SAVE -> 1 / 2.
  * LOADSCREEN (7,7)-(632,37) + LOADLIST (7,46)-(632,472), STATE "3 2 4 15":
    ONE screen, reused by the save and load states.
  * States 2/4 have NO TYPE-100 block and NO winmgr lib entry => there is NO
    cited route by which 2savegam.shp / 4loadgam.shp become the backdrop.
What is unmeasured: what the vendor actually paints there. This session answers
it with FRAMES (R-tNGS3c method law: census the repaint DIFF of a capture pair).

CHANNEL LAW (the whole point of this session): the previous iteration's two
title-input rigs were deaf (docs/re/_wip_tTITLE.md F6). This session therefore
reproduces the r1_adcapture environment VERBATIM — production /usr/bin/dosbox-x,
scratch copy, Xvfb 640x480x24, conf shape identical to scripts/r1_adcapture.sh,
tools/xsend window-relative coords, stdin=/dev/null, -time-limit, own pids only
— and includes a CHANNEL-PROOF leg: the exact scheduled boot click
(318,293) = FRESHGAME, which enters the campaign in dozens of banked runs. If
FRESHGAME fires and LOAD/SAVE do not, the answer is a differential finding; if
FRESHGAME is also deaf, bank the negative and STOP (no fourth rig).

Geometry law (measured, docs/re/refcap.md): with no WM the DOSBox-X window
auto-centres, so root = window + ((W-640)/2, (H-400)/2). At 640x480 that is
+0,+40: ROOT row = emulator row + 40. Title button rects are windows.txt rows
(emulator coords): INTRO 200-230, PLAYTUTORIAL 240-270, FRESHGAME 280-310,
RESUME 320-350, LOAD 360-390, SAVE 400-430, EXITTODOS 440-470, x 159-477.
NOTE (this iteration's control-plane fix): the old probe's "teal" census over
root rows 240..270 is the INTRO rect, i.e. a TITLE-IS-UP indicator, NOT hover.
Exit: 0 = LOAD or SAVE repaint observed; 1 = deaf; 2 = harness error.
"""
import os
import os.path as op
import subprocess
import sys
import time

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.join(ROOT, "scripts"))
from PIL import Image, ImageChops                          # noqa: E402

SCRATCH = op.join(ROOT, "work", "r1", "game-w2")
DISP = ":95"
XVFB_GEOM = "640x480x24"
XSEND = op.join(ROOT, "tools", "xsend")
OX, OY = 0, 40            # root offset of the game window at this geometry

# windows.txt button centres, EMULATOR coords (x 159-477 for every title row)
ROWS = {"INTRO": 215, "PLAYTUTORIAL": 255, "FRESHGAME": 295, "RESUME": 335,
        "LOAD": 375, "SAVE": 415, "EXITTODOS": 455}


def log(p, m):
    line = f"{time.strftime('%H:%M:%S')} {m}"
    print(line, flush=True)
    with open(p, "a") as fh:
        fh.write(line + "\n")


def grab(out, name):
    raw = op.join(out, f"{name}.png")
    r = subprocess.run(["import", "-window", "root", raw],
                       capture_output=True, timeout=30,
                       env=dict(os.environ, DISPLAY=DISP))
    if r.returncode != 0:
        log(op.join(out, "session.log"), f"grab fail {name}: {r.stderr[:150]!r}")
        return None
    return Image.open(raw).convert("RGB")


def game_view(im):
    """Crop the root grab to the 640x400 emulator viewport."""
    return im.crop((OX, OY, OX + 640, OY + 400))


def teal(im):
    """Rows whose button-band is the vendor's teal highlight (emulator rows)."""
    px = im.load()
    rows = []
    for y in range(150, 400):
        c = 0
        for x in range(95, 405, 3):
            r, g, b = px[x, y]
            if g > 55 and b > 60 and r < 40:
                c += 1
        if c > 50:
            rows.append(y)
    return rows


def diff(a, b):
    d = ImageChops.difference(a, b)
    h = d.histogram()
    npix = a.size[0] * a.size[1]
    return npix - min(h[0], h[256], h[512]), d.getbbox()


def send(args, env, lp, fires=1, gap=4.0):
    """Fire xsend N times (the adcapture driver re-fires every 11 s; a single
    fire is NOT the banked-working shape)."""
    for i in range(fires):
        r = subprocess.run([XSEND, "DOSBox"] + args, capture_output=True,
                           timeout=20, env=env)
        log(lp, f"  xsend[{i}] {args} rc={r.returncode} err={r.stderr[:70]!r}")
        if i + 1 < fires:
            time.sleep(gap)


def main():
    out = op.join(ROOT, "work", "r1",
                  f"tTITLE-w-{time.strftime('%Y%m%d-%H%M%S')}")
    os.makedirs(out, exist_ok=True)
    lp = op.join(out, "session.log")
    assert op.abspath(SCRATCH).startswith(op.join(ROOT, "work")), SCRATCH
    if not op.exists(op.join(SCRATCH, "ascend.exe")):
        log(lp, f"scratch {SCRATCH} has no ascend.exe")
        return 2
    if not op.exists(XSEND):
        log(lp, f"{XSEND} missing (gate 4c builds it)")
        return 2
    conf = op.join(out, "w.conf")
    # VERBATIM r1_adcapture.sh conf shape (no -savedir, no extra sections).
    open(conf, "w").write(f"""[dosbox]
machine=svga_s3
memsize=16
captures={out}/caps
autosave=10 41-60
saveremark=false
[sdl]
output=x11
fullscreen=false
autolock=false
[mixer]
nosound=true
[autoexec]
MOUNT C {SCRATCH}
C:
ASCEND.EXE
""")
    xv = subprocess.Popen(["Xvfb", DISP, "-screen", "0", XVFB_GEOM],
                          stdout=open(op.join(out, "xvfb.out"), "wb"),
                          stderr=subprocess.STDOUT)
    time.sleep(2)
    env = dict(os.environ, DISPLAY=DISP, TERM="xterm")
    for k in ("http_proxy", "https_proxy", "HTTP_PROXY", "HTTPS_PROXY"):
        env.pop(k, None)
    child = subprocess.Popen(
        ["/usr/bin/dosbox-x", "-conf", conf, "-nogui", "-time-limit", "600"],
        stdout=open(op.join(out, "dosbox.out"), "wb"),
        stderr=subprocess.STDOUT, cwd=out, env=env, close_fds=True,
        stdin=subprocess.DEVNULL)
    log(lp, f"dosbox={child.pid} vnc=none disp={DISP} geom={XVFB_GEOM} "
            f"scratch={SCRATCH}")
    witness = {}
    try:
        # ---- phase 0: wait for the title menu (INTRO band at emu 200..230)
        base = None
        t0 = time.time()
        while time.time() - t0 < 300:
            if child.poll() is not None:
                log(lp, f"dosbox exited rc={child.returncode} before title")
                return 2
            time.sleep(10)
            im = grab(out, f"poll{int(time.time()-t0)}")
            if im is None:
                continue
            tr = teal(game_view(im))
            log(lp, f"poll {int(time.time()-t0)}s teal_emu={tr[:3]}.."
                    f"{tr[-2:]} n={len(tr)}")
            # MEASURED this run: the title screen's steady teal band sits at
            # emulator rows 240..270 (the PLAYTUTORIAL rect — it is the
            # default-highlight/idle band, NOT hover). Title-up = band exists.
            if len(tr) >= 20:
                base = game_view(im)
                break
        if base is None:
            log(lp, "NEGATIVE: title menu never observed")
            return 2
        base.save(op.join(out, "00_title.png"))
        # The banked-working driver's FIRST click of a boot never lands before
        # t=75 s (r1_adcapture SCHEDULE default 75:318:293). Settle to that
        # wall-clock age before firing anything, in case the game ignores
        # input during the opening movie/asset load.
        age = time.time() - t0
        if age < 80:
            log(lp, f"settling {80-age:.0f}s to match the working driver's "
                    f"t>=75 first-click law")
            time.sleep(80 - age)
        base = game_view(grab(out, "01_title_settled"))
        base.save(op.join(out, "01_title_settled_view.png"))
        log(lp, f"BASE settled teal_emu={teal(base)}")

        def leg(nm, args, wait, fires=1):
            send(args, env, lp, fires=fires)
            time.sleep(wait)
            im = grab(out, nm)
            if im is None:
                return 0, None
            gv = game_view(im)
            px, bx = diff(base, gv)
            gv.save(op.join(out, f"{nm}_view.png"))
            log(lp, f"LEG {nm} {args} fires={fires}: px_vs_title={px} bbox={bx} "
                    f"teal_emu={teal(gv)}")
            witness[nm] = {"args": args, "px_vs_title": px, "bbox": bx}
            return px, gv

        # ---- phase 1: LOAD row (windows.txt LOAD centre emulator 375)
        px_load, gv_load = leg("10_load", ["click", "318", "375"], 8, fires=3)
        if px_load == 0:
            px_load, gv_load = leg("11_load_x3", ["click", "318", "375"], 10,
                                   fires=3)
        witness["load"] = {"px": px_load}
        # back toward the title so the SAVE leg starts from a known screen
        send(["key", "Escape"], env, lp)
        time.sleep(5)
        im = grab(out, "15_escape")
        if im is not None:
            gv = game_view(im)
            px, bx = diff(base, gv)
            gv.save(op.join(out, "15_escape_view.png"))
            log(lp, f"LEG escape_after_load: px_vs_title={px} bbox={bx} "
                    f"teal_emu={teal(gv)}")

        # ---- phase 2: SAVE row (windows.txt SAVE centre emulator 415)
        px_save, gv_save = leg("20_save", ["click", "318", "415"], 8, fires=3)
        if px_save == 0:
            px_save, gv_save = leg("21_save_x3", ["click", "318", "415"], 10,
                                   fires=3)
        witness["save"] = {"px": px_save}

        # ---- phase 3: CHANNEL PROOF = the banked-working boot click.
        # FRESHGAME (318,293 window coords) is what r1_adcapture's default
        # SCHEDULE fires to enter the campaign; run it LAST so it cannot
        # contaminate the LOAD/SAVE frames.
        px_fresh, _ = leg("30_freshgame", ["click", "318", "293"], 15)
        for i in range(6):
            time.sleep(10)
            im = grab(out, f"31_fresh_{i}")
            if im is None:
                continue
            gv = game_view(im)
            px, bx = diff(base, gv)
            log(lp, f"  fresh poll {i}: px_vs_title={px} bbox={bx}")
            if px > 20000:
                gv.save(op.join(out, f"31_fresh_{i}_SCREEN.png"))
                witness["channel_proof"] = {"fired": True, "at": f"poll{i}",
                                            "px": px}
                break
        else:
            witness["channel_proof"] = {"fired": False}

        live = bool(px_load or px_save)
        log(lp, f"VERDICT load_px={px_load} save_px={px_save} "
                f"channel_proof={witness.get('channel_proof')} -> "
                f"{'SCREENS OBSERVED' if live else 'DEAF'}")
        import json
        json.dump(witness, open(op.join(out, "witness.json"), "w"), indent=1)
        return 0 if live else 1
    finally:
        for p in (child, xv):
            try:
                p.terminate()
                for _ in range(20):
                    if p.poll() is not None:
                        break
                    time.sleep(0.5)
                if p.poll() is None:
                    p.kill()
            except Exception:
                pass
        log(lp, "cleanup done (own pids only)")


if __name__ == "__main__":
    raise SystemExit(main())
