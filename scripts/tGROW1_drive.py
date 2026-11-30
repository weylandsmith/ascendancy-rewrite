#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tGROW-1 continuation driver for an r1_adcapture.sh run (adaptive phase).

Why not r1_step2_drive.sh: it declares STALL after 2x10 s without a turn
bump — run r1ad-20261130-020233 showed presses landing LATE (turn bumped to 4
after the driver exited), and it never drains popups (cadence law: modal
views swallow NEXTTURN clicks). This driver per turn:
  1. drain popups (t250 OK-target law: white-row bottom group, label-row TOP
     minus 3 — verbatim detector from r1_t250_turndrive.popup_ok_center,
     DISPLAY-parameterised);
  2. xsend click NEXTTURN (511,67) [verified windows.txt NEXTTURN X0 474
     Y0 52 X1 548 Y1 82 -> center; r1_step2 law, run-verified try 3];
  3. poll the NEWEST autosave's u16 turn (phys 0x254e10 + H pointer law)
     up to POLL_S; 3 consecutive no-advance turns = STOP-AND-LOOK (t285
     drive law) -> exit 1.
The inner r1ad harness checkpoints every 10 s tick, so ck/ + turns.log grow
on their own; this script only presses and verifies.

usage: tGROW1_drive.py <run-dir> --target-turn N [--display :93] [--max-min M]
Exit 0 = target turn reached; 1 = stall/timeout (honest); 2 = harness error.
"""
import argparse, glob, os, struct, subprocess, sys, time, zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
from r1_sav_scan import build_anchors, find_base   # noqa: E402

XSEND = os.path.join(ROOT, "tools/xsend")
NEXTTURN = (511, 67)
PAY = os.path.join(ROOT, "work", "ascend_payload.bin")
LOG = None


def log(msg):
    line = f"{time.strftime('%H:%M:%S')} {msg}"
    print(line, flush=True)
    if LOG:
        with open(LOG, "a") as f:
            f.write(line + "\n")


def newest_turn(out, anch):
    files = sorted(glob.glob(os.path.join(out, "save", "*.sav")),
                   key=os.path.getmtime)
    for f in reversed(files[-3:]):
        try:
            m = zipfile.ZipFile(f).read("Memory")
        except Exception:
            continue                      # mid-write slot: try older
        v, _ = find_base(m, anch)
        if not v:
            continue
        H = v.most_common(1)[0][0] - 0x1BF450
        try:
            return struct.unpack_from("<H", m, 0x254E10 + H)[0]
        except Exception:
            continue
    return None


def grab(display, path):
    from PIL import Image
    r = subprocess.run(f"DISPLAY={display} import -window root {path}",
                       shell=True, capture_output=True, timeout=90)
    return Image.open(path).convert("RGB") if r.returncode == 0 else None


def popup_ok_center(im):
    """Verbatim t250 law (r1_t250_turndrive.popup_ok_center)."""
    px = im.load()
    rows = {}
    for y in range(330, 470):
        xs = [x for x in range(170, 486)
              if px[x, y][0] > 190 and px[x, y][1] > 190 and px[x, y][2] > 190]
        if len(xs) > 8:
            rows[y] = xs
    if sum(len(v) for v in rows.values()) < 120:
        return None
    ybot = max(rows)
    groups = []
    for x in sorted(set(rows[ybot])):
        if groups and x - groups[-1][-1] <= 8:
            groups[-1].append(x)
        else:
            groups.append([x])
    ok = groups[-1]
    ytop = min(y for y in rows if y >= ybot - 12)
    return (sum(ok) // len(ok), ytop - 3)


def xsend(display, args):
    env = dict(os.environ, DISPLAY=display)
    subprocess.run([XSEND, "DOSBox-X"] + [str(a) for a in args],
                   capture_output=True, timeout=30, env=env)


def drain(display, maxn=6):
    closed = 0
    for _ in range(maxn):
        im = grab(display, "/tmp/_tgrow1_popup.png")
        if im is None:
            break
        c = popup_ok_center(im)
        if c is None:
            return closed
        xsend(display, ["click", c[0], c[1]])
        closed += 1
        time.sleep(2.5)
    return closed


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("run")
    ap.add_argument("--target-turn", type=int, default=55)
    ap.add_argument("--display", default=":93")
    ap.add_argument("--max-min", type=float, default=40.0)
    ap.add_argument("--poll-s", type=int, default=50)
    args = ap.parse_args()
    global LOG
    LOG = os.path.join(args.run, "tgrow1_driver.log")
    pay = open(PAY, "rb").read()
    anch = build_anchors(pay)
    t_end = time.time() + args.max_min * 60
    stalls = 0
    while time.time() < t_end:
        cur = newest_turn(args.run, anch)
        if cur is None:
            log("WARN: turn unreadable (no valid slot); retry")
            time.sleep(10)
            continue
        if cur >= args.target_turn:
            log(f"TARGET reached: turn {cur}")
            return 0
        d = drain(args.display)
        if d:
            log(f"drained {d} popup(s); turn {cur}")
            cur = newest_turn(args.run, anch) or cur
        xsend(args.display, ["click", NEXTTURN[0], NEXTTURN[1]])
        deadline = time.time() + args.poll_s
        advanced = False
        while time.time() < deadline:
            time.sleep(6)
            t = newest_turn(args.run, anch)
            if t is not None and t > cur:
                log(f"turn {cur} -> {t}")
                stalls = 0
                advanced = True
                break
        if not advanced:
            stalls += 1
            log(f"no advance after press (turn {cur}, strike {stalls}/3)")
            if stalls >= 3:
                log("STOP-AND-LOOK: 3 consecutive no-advance presses")
                grab(args.display, os.path.join(args.run, "diag_final.png"))
                return 1
    log(f"max-min budget exhausted at turn {newest_turn(args.run, anch)}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
