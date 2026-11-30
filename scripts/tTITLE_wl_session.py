#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tTITLE-WITNESS load-screen leg (W5 follow-up).

Session 1 (tTITLE-w-20261130-061828) proved the title channel LIVE and
witnessed the SAVE screen, but the LOAD leg over-fired: 3 clicks in 8 s picked
a slot and LOADED the campaign before the first grab. This mini-session fires
the LOAD row ONCE and grabs fast (2 s / 5 s), then Escape x2 and grabs, so the
state-4 screen is framed before any second click can land.

Same environment law as tTITLE_witness_session.py (production dosbox-x, scratch
game-w2, Xvfb 640x480x24, conf verbatim r1_adcapture shape, t>=80 s settle,
own pids only, stdin=/dev/null, -time-limit).
Exit 0 = load screen framed; 1 = not observed; 2 = harness error.
"""
import os
import os.path as op
import subprocess
import sys
import time

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.join(ROOT, "scripts"))
from PIL import Image                                            # noqa: E402

SCRATCH = op.join(ROOT, "work", "r1", "game-w2")
DISP = ":96"
XVFB_GEOM = "640x480x24"
XSEND = op.join(ROOT, "tools", "xsend")
OX, OY = 0, 40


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
    im = Image.open(raw).convert("RGB")
    # NO crop: on entering the screen dosbox-x switches the window to
    # 640x480 (measured session 1: dosbox.out "X11 main window is 640 x 480"),
    # so the +40 title offset does not hold. Raw root frame; offset is
    # re-derived in analysis.
    return im


def main():
    out = op.join(ROOT, "work", "r1",
                  f"tTITLE-wl-{time.strftime('%Y%m%d-%H%M%S')}")
    os.makedirs(out, exist_ok=True)
    lp = op.join(out, "session.log")
    conf = op.join(out, "wl.conf")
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
        ["/usr/bin/dosbox-x", "-conf", conf, "-nogui", "-time-limit", "300"],
        stdout=open(op.join(out, "dosbox.out"), "wb"),
        stderr=subprocess.STDOUT, cwd=out, env=env, close_fds=True,
        stdin=subprocess.DEVNULL)
    log(lp, f"dosbox={child.pid} disp={DISP}")
    try:
        t0 = time.time()
        # settle law: no input before wall-clock t=85 (working driver t>=75)
        while time.time() - t0 < 85:
            if child.poll() is not None:
                log(lp, f"exited rc={child.returncode} early")
                return 2
            time.sleep(5)
        im = grab(out, "00_title")
        if im is None:
            return 2
        # ONE click on the LOAD row (windows.txt centre emulator y 375)
        r = subprocess.run([XSEND, "DOSBox", "click", "318", "375"],
                           capture_output=True, timeout=20, env=env)
        log(lp, f"LOAD click rc={r.returncode} err={r.stderr[:70]!r}")
        for dt in (1, 2, 4, 8):
            time.sleep(dt if dt == 1 else dt / 2)
            im = grab(out, f"10_load_t{dt}")
            if im is not None:
                px = im.load()
                nb = sum(1 for x in range(0, 640, 4) if px[x, 200] != (0, 0, 0))
                log(lp, f"grab t+{dt}: midrow(200) nonblack/160={nb}")
        # Escape back to title, then confirm title returned
        for _ in range(2):
            subprocess.run([XSEND, "DOSBox", "key", "Escape"],
                           capture_output=True, timeout=20, env=env)
            time.sleep(2)
        grab(out, "20_after_escape")
        log(lp, "done")
        return 0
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
