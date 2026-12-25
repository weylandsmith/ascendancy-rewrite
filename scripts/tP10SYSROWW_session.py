#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP10-SYSROW-WITNESS — ONE-LEG LIVE WITNESS that a STATPLANLST row press
changes the SCREEN (OQ-P10-SYSROW clauses L1/L2; docs/re/_wip_tP10SYSROW.md
F13/F15 closed the chain statically, D46 withholds the TRANSITION port until
the trigger is witnessed).

MEASURED STATIC CHAIN (save 49.sav runtime bytes, _wip_tP10SYSROW F13/F15 —
DO NOT RE-DERIVE):
  STATPLANLST row press -> class msg fn 0x32664 -> fn 0x33320 posts msg 0x1c01
  -> STATUSWND handler fn 0x51834 arm 0x51a67 -> split `cmp [ds:0x484ec],0x96`
  at 0x51a78:  >150 -> DAT 0x43508 = row rec + enqueue {code 1, id 0x11}
                (call 0x56ad4 @0x51a9a);
                <=150 -> DAT 0x43504 = star rec + enqueue {code 1, id 0x10}
                (call 0x56ad4 @0x51ad1).
  fn 0x56ad4 (enqueue, MEASURED this session 0x56ad4..0x56b5a): eax=mgr,
  edx=CODE word -> mgr+idx*10+0x422c, ebx=MSG ID -> +0x422e, ecx=PARAM ->
  +0x4232, inc word [mgr+0x44ac].  mgr = 0x2bc35c (DS 0x7a35c).
  fn 0x56e10 (screen change, F15): entry eax=mgr edx=NEW SCREEN ID (edi=edx at
  0x56e1b); early-out if id == [mgr+0x4228]; THE SCREEN-CHANGE STORE is
  0x56f66 `mov word [mgr+0x4228], di`; enter-handler of the new id at
  entry+0x30ec (fn 0x5a294 template switch).  [mgr+0x4228] == the save-axis
  state word u16 B+0x4228 (t337 law, r338 oracle measured {0,1,16,17}).

LEGS (ONE real leg + one enqueue corroboration; tSYSSCR-9D caller/callee
freeze law: 0x56fdb is INSIDE 0x56e10's body and is NOT armed; 0x56ad4 is not
a caller/callee of 0x56e10 — it rets at 0x56b5a, and 0x56e10 calls 0x56ca4,
not it. Last-4 tokens 6e10 / 6ad4 unique — preflight audits):
  setstate_56e10  0x56E10  screen-change ENTRY. At the stop: edx = requested
                           screen id, eax = mgr; banks [mgr+0x4228] BEFORE,
                           the ring entry area, [esp] ret0 (names the DRAINER
                           — L1: static says its callers are below CODE_LO
                           0x14bb0, so ret0-P0 < 0x14bb0 CONFIRMS the pump is
                           off the code span), mouse X [ds:0x484ec], and
                           DAT 0x43504/0x43508.
  post_56ad4      0x56AD4  enqueue ENTRY. At the stop: ebx = msg id, edx =
                           code, ecx = param. Proves the row press posts
                           {1,0x11}/{1,0x10} live. Quota 4 then dropped
                           (hot-leg hygiene, t303).

DRIVE (Oct-29 RESUME.GAM scratch, t292/t338 laws): campaign -> STATUS rail
(553,145 = windows.txt STATUS rect 474,130-632,160 centre; its SNDMSG 1 10 1
makes it the CONTROL — expect setstate edx=0x0a and state 1->10) -> click
STATPLANLST rows (rect 7,46-632,472): x=300 (>150, planet branch, expect
post ebx=0x11 then setstate edx=0x11 and state -> 17 PLANETALLOC) and x=100
(<=150, star branch, expect 0x10 / state 16). Each press is TWICE (hover then
press — fn 0x33320 requires [list+0x8cd]>>16 != -1, the hover row).

WITNESS = (a) leg post_56ad4 stop ebx=0x11/0x10 inside a row-click window,
(b) leg setstate_56e10 stop edx=0x11/0x10 in the SAME window, (c) the save-axis
state word (r338 oracle, debugger-independent) moving 10 -> 17/16 after that
click, (d) the screen actually changing (grab diff). [mgr+0x4228] at the stop
is the BEFORE value (the store at 0x56f66 is downstream of the entry bp).

SAFETY: scratch game-wp only (preflight asserts, never game/); OWN ring dir;
private Xvfb :97; core=normal; -time-limit; teardown SIGKILL recorded PIDs;
base assert B==0x1BF4D8 before arming. Exit 0 = witness (b) landed with (a) or
(c); 1 = honest negative; 2 = harness error.
"""
import argparse
import json
import os
import os.path as op
import struct
import sys
import time

ROOT = op.abspath(op.join(op.dirname(__file__), ".."))
sys.path.insert(0, op.join(ROOT, "scripts"))
import r299_leg_session as L                        # noqa: E402
import r1_dbg_session as D                           # noqa: E402
import r337_state_word as SW                         # noqa: E402

P0 = D.P0
MGR_LINEAR = 0x2BC35C          # DS 0x7a35c mgr (F15; = P0+0x82bb0+0x7a35c)
MOUSE_X_LINEAR = 0x28A4EC      # DS 0x484ec (t310: LAST MOUSE X, measured 2/2)
DAT43504_LINEAR = 0x285504     # DS 0x43504 star record (star branch writes it)
DAT43508_LINEAR = 0x285508     # DS 0x43508 planet record (planet branch)

NEW_LEGS = {"setstate_56e10": 0x56E10,   # screen-change entry (THE leg)
            "post_56ad4": 0x56AD4}       # ring enqueue (corroboration)
D.LEGS.update(NEW_LEGS)
L.LEGS.update(NEW_LEGS)
LEGS_ALL = ["setstate_56e10", "post_56ad4"]
LEG_SET_A = ["post_56ad4"]        # enqueue witness windows
LEG_SET_B = ["setstate_56e10"]    # screen-change witness windows
QUOTA = {"post_56ad4": 4, "setstate_56e10": 8}
# ret0 file offsets that PROVE which arm posted (run 1 measured the STATUS
# button's post at ret0 0x30e92 — the button dispatch — NOT these):
POST_SITES = {"planet_branch_0x51a9a": 0x51A9F,   # call 0x56ad4 ret-addr
              "star_branch_0x51ad1": 0x51AD6}

STATUS_BTN = (553, 145)        # windows.txt STATUS rect 474,130-632,160
# Row ys from the t428f witnessed row click (200,105 opened a planet detail on
# the status screen). fn 0x33320's gate 0x33340 requires y-offset < list height,
# so stay well inside the list top; x splits the branch at 150 (0x51a78).
ROWS_PLANET = [(300, 105), (300, 150), (300, 200)]   # x > 150 branch
ROWS_STAR = [(100, 105), (100, 150)]                 # x <= 150 branch


class SysrowSess(D.DbgSession):
    """DbgSession + per-stop operand capture (mgr state word, ring entry,
    ret0 caller, mouse X, DAT pair) + the r338 save-axis state oracle."""

    def __init__(self, *a, **k):
        super().__init__(*a, **k)
        self.per_id = SW.file_truth()
        self.state_hist = []
        self.fires = []
        s = self.s
        orig = s.bank_stop

        def bankx(tag):
            rec = self._capture(tag)
            r = orig(tag)
            if isinstance(r, dict) and rec:
                r.update(rec)
                try:
                    with open(op.join(s.out, "hits.json"), "w") as fh:
                        json.dump(s.hits, fh, indent=1)
                except Exception:
                    pass
            # quota hygiene: drop a leg from the re-arm set once banked enough
            leg = (r or {}).get("leg")
            if leg:
                n = sum(1 for h in s.hits if h.get("leg") == leg)
                if n >= QUOTA.get(leg, 99) and leg in s.legs:
                    s.legs = [x for x in s.legs if x != leg]
                    s.log(f"QUOTA {leg} banked {n} -> dropped from re-arm set")
            return r

        s.bank_stop = bankx

        # F16.2 RIG FIX: close_eventwin's t293 white-pixel detector
        # false-positives on the bright status-list panel (881 px vs 400
        # threshold, run dbg-tP10SYSROWW-20261225-083624) and its Escape
        # EJECTS the status sub-screen (state 10 -> 1) before the row click
        # lands. SUPPRESS the Escape whenever the save-axis state is a
        # sub-screen (10/16/17); delegate normally on the map.
        orig_cew = s.close_eventwin

        def cew():
            st = (self.state_oracle("cew_guard") or {}).get("state")
            if st in (10, 16, 17):
                s.log(f"close_eventwin SUPPRESSED (state {st}; F16.2 "
                      "false-positive panel — Escape would eject the screen)")
                return True
            return orig_cew()

        s.close_eventwin = cew

    def whole_log_census(self):
        """Override: count over LEGS_ALL even if quota-dropping removed a leg
        from s.legs mid-run (the pty census must cover both legs)."""
        whole = open(self.s.ptylog, "rb").read().decode("utf-8", "replace")
        self.census = {name: len([m for pt in L.fire_pats(P0 + L.LEGS[name])
                                  for m in pt.findall(whole)])
                       for name in LEGS_ALL}
        self.s.log(f"PTY WHOLE-LOG CENSUS {self.census}")
        with open(op.join(self.s.out, "census.json"), "w") as fh:
            json.dump({"tag": self.tag, "pty_census": self.census}, fh,
                      indent=1)
        return self.census

    def _hx(self, v):
        return f"{v:#x}" if isinstance(v, int) else None

    def _stopped_eip(self, tag):
        """DEBUGGER LAW (STATE.md, _wip_tP9MUSICCYCLE3 F7): read registers
        ONLY while stopped. run dbg-tP10SYSROWW-20261225-083624 measured the
        r299 hot-leg race on this rig: a stale fire render banked a RUNNING
        guest (EV eip 0x20eea4, mid-run garbage) instead of the leg. Probe:
        two EV reads 0.3s apart; different => RUNNING -> BREAK to a cold stop,
        then the caller's register reads are real."""
        s = self.s
        e1 = s.read_reg("eip")
        time.sleep(0.3)
        e2 = s.read_reg("eip")
        if e1 == e2:
            return e1
        s.log(f"CAP {tag}: EV eip raced {self._hx(e1)}->{self._hx(e2)} "
              "(guest RUNNING, stale render) — BREAK to cold stop")
        s.do_break()
        return s.read_reg("eip")

    def _capture(self, tag):
        s = self.s
        eip = self._stopped_eip(tag)
        leg = s.attribute(eip) if eip else None
        out = {}
        if leg not in LEGS_ALL:
            return out
        regs = {r: s.read_reg(r) for r in ("eax", "ebx", "ecx", "edx", "esi",
                                           "edi", "esp")}
        rec = {"tag": tag, "leg": leg,
               "regs": {k: self._hx(v) for k, v in regs.items()}}
        esp = regs.get("esp")
        if esp and 0x1000 < esp < 0x10000000:
            eb = s.dump_mem(esp, 8, f"{tag}_esp")
            if eb and len(eb) >= 4:
                r0 = struct.unpack_from("<I", eb, 0)[0]
                rec["ret0"] = self._hx(r0)
                rec["ret0_file_off"] = (self._hx(r0 - P0)
                                        if P0 <= r0 < L.CODE_END else None)
                rec["ret0_below_CODE_LO"] = bool(r0 - P0 < 0x14BB0) \
                    if P0 <= r0 else None
        mgr = regs.get("eax")
        if mgr == MGR_LINEAR:
            blob = s.dump_mem(mgr + 0x4220, 0x40, f"{tag}_mgr4220")
            if blob and len(blob) >= 0x20:
                u = lambda o: struct.unpack_from("<I", blob, o - 0x4220)[0]
                rec["mgr_state_word"] = struct.unpack_from(
                    "<H", blob, 0x4228 - 0x4220)[0]
                rec["mgr_groups_dword"] = self._hx(u(0x4226))
                rec["mgr_ring_dword_44aa"] = None
            hdr = s.dump_mem(mgr + 0x44a8, 8, f"{tag}_mgr44aa")
            if hdr and len(hdr) >= 8:
                rec["mgr_ring_dword_44aa"] = self._hx(
                    struct.unpack_from("<I", hdr, 2)[0])
            ent = s.dump_mem(mgr + 0x422c, 0x28, f"{tag}_ringent")
            if ent and len(ent) >= 0x10:
                ents = []
                for i in range(4):
                    o = i * 10
                    ents.append({"code": struct.unpack_from("<H", ent, o)[0],
                                 "id": struct.unpack_from("<I", ent, o + 2)[0],
                                 "param": struct.unpack_from("<I", ent, o + 6)[0]})
                rec["ring_entries"] = ents
        else:
            rec["mgr_unexpected_eax"] = self._hx(mgr)
        mx = s.dump_mem(MOUSE_X_LINEAR, 4, f"{tag}_mox")
        if mx and len(mx) >= 4:
            rec["mouse_x_ds484ec"] = struct.unpack_from("<I", mx, 0)[0]
        dp = s.dump_mem(DAT43504_LINEAR, 8, f"{tag}_datpair")
        if dp and len(dp) >= 8:
            rec["dat_43504"] = self._hx(struct.unpack_from("<I", dp, 0)[0])
            rec["dat_43508"] = self._hx(struct.unpack_from("<I", dp, 4)[0])
        self.fires.append(rec)
        with open(op.join(s.out, "fires.json"), "w") as fh:
            json.dump(self.fires, fh, indent=1)
        s.log(f"CAP {tag} leg={leg} edx={rec['regs'].get('edx')} "
              f"ebx={rec['regs'].get('ebx')} state={rec.get('mgr_state_word')} "
              f"ret0={rec.get('ret0_file_off')} "
              f"below_lo={rec.get('ret0_below_CODE_LO')} "
              f"mousex={rec.get('mouse_x_ds484ec')} "
              f"dat={rec.get('dat_43504')}/{rec.get('dat_43508')}")
        return rec

    # ---- r338 save-axis state oracle (debugger-independent) ----
    def state_oracle(self, tag):
        s = self.s
        try:
            p = s.newest_sav()
            mm = s.read_mem(p) if p else None
            if not mm:
                return None
            B, votes, _h = SW.find_base(mm, self.per_id)
            row = {"tag": tag, "sav": op.basename(str(p)),
                   "B": self._hx(B)}
            if B:
                row["state"] = struct.unpack_from("<H", mm, B + 0x4228)[0]
            self.state_hist.append(row)
            with open(op.join(s.out, "state_hist.json"), "w") as fh:
                json.dump(self.state_hist, fh, indent=1)
            s.log(f"STATE-ORACLE {tag} sav={row['sav']} state={row.get('state')}")
            return row
        except Exception as e:
            s.log(f"STATE-ORACLE {tag} error {e!r}")
            return None

    def state_after_new_save(self, tag, t_since, wait=100.0):
        t0 = time.time()
        while time.time() - t0 < wait:
            p = self.s.newest_sav()
            try:
                if p and os.path.getmtime(p) > t_since + 0.5:
                    return self.state_oracle(tag)
            except OSError:
                pass
            time.sleep(2.0)
        return self.state_oracle(tag + "_nostale")

    def set_legs(self, legs):
        self.s.legs = list(legs)

    def row_press(self, xy, tag, seconds=110):
        """Kept for callers: single armed click + state oracle before/after a
        fresh autosave (the hover-then-press variant is _press_twice)."""
        s = self.s
        before = self.state_oracle(f"{tag}_pre")
        t0 = time.time()
        im0 = s.grab(f"{tag}_before")
        recs = s.census_click(xy[0], xy[1], tag, seconds)
        # second click inside the same window is already done by
        # census_click? no — it clicks once; add the hover-then-press twin
        # BEFORE the single click instead (see phase code); here just settle.
        im1 = s.grab(f"{tag}_after")
        dv = s.diff_px(im0, im1) if (im0 and im1) else -1
        after = self.state_after_new_save(f"{tag}_post", t0)
        out = {"click": list(xy), "stops": 0 if recs is None else len(recs),
               "screen_diff": dv,
               "state_pre": (before or {}).get("state"),
               "state_post": (after or {}).get("state")}
        s.log(f"ROW-PRESS {tag} {out}")
        return out

    # ---- cold-leg press window (tP10SYSROWW: avoids the r299
    # resume_and_rearm race that ate run 1's setstate stop: the fire line was
    # PEEKED for liveness, then rearm-RUN resumed the guest BEFORE poll_stop
    # banked it, so EV read running garbage 0x20eea4. Here: on fire detect,
    # BREAK to a cold stop FIRST, read registers stopped, then rearm.) ----
    def cold_press(self, xy, tag, seconds=100, pulses=2):
        s = self.s
        out = {"click": list(xy), "stops": []}
        if not self.cew_guard():
            out["skipped"] = "cew"
            return out
        before = self.state_oracle(f"{tag}_pre")
        out["state_pre"] = (before or {}).get("state")
        t0 = time.time()
        im0 = s.grab(f"{tag}_before")
        if not s.arm_census(s.legs):
            s.log(f"{tag}: ARM FAILED")
            out["skipped"] = "arm"
            return out
        s.req("EXEC RUN", 20.0)
        time.sleep(1.0)
        s.pty_new()
        # hover then press (fn 0x33320 gate 0x33340 needs hover row != -1;
        # xsend 'click' warps+presses+releases — add an explicit warp first)
        s.send(["warp", str(int(xy[0])), str(int(xy[1]))])
        time.sleep(0.6)
        s.send(["click", str(int(xy[0])), str(int(xy[1]))])
        t_pulse = time.time() + 6.0
        t_end = time.time() + seconds
        n_pulses = 0
        while time.time() < t_end and len(out["stops"]) < 4:
            txt = s.pty_new()
            if txt and s.leg_pats and any(p.search(txt) for p in s.leg_pats):
                time.sleep(0.4)
                if not s.do_break():
                    s.log(f"{tag}: BREAK lost after fire — abort window")
                    s.req("EXEC RUN", 20.0)
                    break
                rec = self._capture_cold(f"{tag}#{len(out['stops'])}")
                out["stops"].append(rec)
                # t302 FREEZE LAW: never re-arm the fired BP before the guest
                # has RUN PAST the leg EIP — BPDEL, RUN, prove liveness
                # (autosave growth), THEN re-arm from a fresh BREAK.
                s.req("EXEC BPDEL *", 15.0)
                s.req("EXEC RUN", 20.0)
                t_live = time.time()
                alive = False
                while time.time() - t_live < 40:
                    try:
                        mt = max((os.path.getmtime(op.join(s.savedir, f))
                                  for f in os.listdir(s.savedir)
                                  if f.endswith(".sav")), default=0.0)
                    except OSError:
                        mt = 0.0
                    if mt > t_live + 1:
                        alive = True
                        break
                    time.sleep(2.0)
                s.log(f"{tag}: post-capture liveness={alive}")
                if not alive:
                    s.log(f"{tag}: guest NOT alive after capture — abort window")
                    s.req("EXEC RUN", 20.0)
                    break
                time.sleep(1.0)
                if not s.do_break():
                    s.log(f"{tag}: rearm BREAK lost — window runs leg-free")
                    break
                s.arm_all(list(s.legs))
                s.req("EXEC RUN", 20.0)
                time.sleep(1.0)
                s.pty_new()
                continue
            if n_pulses < pulses and time.time() >= t_pulse:
                s.send(["warp", str(int(xy[0])), str(int(xy[1]))])
                time.sleep(0.4)
                s.send(["click", str(int(xy[0])), str(int(xy[1]))])
                n_pulses += 1
                t_pulse = time.time() + 6.0
            time.sleep(0.7)
        s.disarm_run(tag)
        im1 = s.grab(f"{tag}_after")
        out["screen_diff"] = s.diff_px(im0, im1) if (im0 and im1) else -1
        after = self.state_after_new_save(f"{tag}_post", t0)
        out["state_post"] = (after or {}).get("state")
        s.log(f"COLD-PRESS {tag} stops={len(out['stops'])} "
              f"state {out['state_pre']}->{out['state_post']} "
              f"diff={out['screen_diff']}")
        return out

    def _capture_cold(self, tag):
        """Registers are read at a COLD stop (cold_press BREAKed first). Same
        operand capture as _capture but self-contained and appended to
        s.hits so analyze() sees it."""
        s = self.s
        eip = s.read_reg("eip")
        leg = s.attribute(eip) if eip else None
        rec = {"tag": tag, "cold": True,
               "eip_file_off": self._hx(eip - P0) if eip and eip > P0 else None,
               "leg": leg}
        regs = {r: s.read_reg(r) for r in ("eax", "ebx", "ecx", "edx", "esi",
                                           "edi", "esp")}
        rec["regs"] = {k: self._hx(v) for k, v in regs.items()}
        esp = regs.get("esp")
        if esp and 0x1000 < esp < 0x10000000:
            eb = s.dump_mem(esp, 8, f"{tag}_esp")
            if eb and len(eb) >= 4:
                r0 = struct.unpack_from("<I", eb, 0)[0]
                rec["ret0"] = self._hx(r0)
                rec["ret0_file_off"] = (self._hx(r0 - P0)
                                        if P0 <= r0 < L.CODE_END else None)
                rec["ret0_is_post_site"] = (r0 - P0) in POST_SITES.values() \
                    if P0 <= r0 else False
        mgr = regs.get("eax")
        if mgr == MGR_LINEAR:
            blob = s.dump_mem(mgr + 0x4220, 0x20, f"{tag}_mgr4220")
            if blob and len(blob) >= 0x10:
                rec["mgr_state_word"] = struct.unpack_from("<H", blob, 8)[0]
            hdr = s.dump_mem(mgr + 0x44a8, 8, f"{tag}_mgr44aa")
            if hdr and len(hdr) >= 6:
                rec["mgr_ring_head"] = struct.unpack_from("<H", hdr, 2)[0]
            ent = s.dump_mem(mgr + 0x422c, 0x1e, f"{tag}_ringent")
            if ent and len(ent) >= 0x0a:
                ents = []
                for i in range(3):
                    o = i * 10
                    if o + 10 <= len(ent):
                        ents.append({"code": struct.unpack_from("<H", ent, o)[0],
                                     "id": struct.unpack_from("<I", ent, o + 2)[0],
                                     "param": struct.unpack_from("<I", ent, o + 6)[0]})
                rec["ring_entries"] = ents
        else:
            rec["mgr_unexpected_eax"] = self._hx(mgr)
        mx = s.dump_mem(MOUSE_X_LINEAR, 4, f"{tag}_mox")
        if mx and len(mx) >= 4:
            rec["mouse_x_ds484ec"] = struct.unpack_from("<I", mx, 0)[0]
        dp = s.dump_mem(DAT43504_LINEAR, 8, f"{tag}_datpair")
        if dp and len(dp) >= 8:
            rec["dat_43504"] = self._hx(struct.unpack_from("<I", dp, 0)[0])
            rec["dat_43508"] = self._hx(struct.unpack_from("<I", dp, 4)[0])
        self.fires.append(rec)
        s.hits.append(rec)
        with open(op.join(s.out, "hits.json"), "w") as fh:
            json.dump(s.hits, fh, indent=1)
        s.log(f"COLD {tag} leg={leg} eip={rec['eip_file_off']} "
              f"ebx={rec['regs'].get('ebx')} edx={rec['regs'].get('edx')} "
              f"edi={rec['regs'].get('edi')} "
              f"state={rec.get('mgr_state_word')} "
              f"ret0={rec.get('ret0_file_off')} "
              f"post_site={rec.get('ret0_is_post_site')} "
              f"mousex={rec.get('mouse_x_ds484ec')} "
              f"dat={rec.get('dat_43504')}/{rec.get('dat_43508')}")
        return rec

    def cew_guard(self):
        """F16.2: close_eventwin's white-pixel detector false-positives on the
        bright status panel and its Escape EJECTS state 10->1. Suppress Escape
        while the save-axis says we are on a sub-screen (10/16/17)."""
        st = (self.state_oracle("cew_guard") or {}).get("state")
        if st in (10, 16, 17):
            self.s.log(f"close_eventwin SUPPRESSED (state {st}, F16.2)")
            return True
        return self.s.close_eventwin()

    def run_phases(self):
        s = self.s
        res = {}
        s.census = True
        map_im = s.grab("map0")
        res["state_map"] = (self.state_oracle("map") or {}).get("state")
        # ---- PHASE A CONTROL: STATUS rail with the SCREEN-CHANGE leg armed.
        # Witness target: setstate_56e10 stop with edi/edx=0xa, mgr word
        # before=1; save axis 1->10 (already seen in run 1 via the census).
        self.set_legs(["setstate_56e10"])
        res["A_status"] = self.cold_press(STATUS_BTN, "A_status", 100, pulses=0)
        # ---- PHASE B: row press with the ENQUEUE leg armed (L1 witness:
        # ebx=0x11/0x10 + ret0 in POST_SITES proves the row press POSTS).
        self.set_legs(["post_56ad4"])
        res["B_rows"] = []
        b_rows = ROWS_STAR if getattr(self, "star_only", False) else ROWS_PLANET
        for i, xy in enumerate(b_rows):
            if not self._ensure_status(map_im):
                break
            r = self.cold_press(xy, f"B{i}", 100)
            res["B_rows"].append(r)
            if any((st or {}).get("leg") == "post_56ad4"
                   and (st.get("regs") or {}).get("ebx") in ("0x11", "0x10")
                   for st in r["stops"]):
                s.log(f"PHASE B: {xy} POSTED ebx="
                      f"{r['stops'][0]['regs'].get('ebx') if r['stops'] else '?'}")
        # ---- PHASE C: row press with the SCREEN-CHANGE leg armed (L2 witness:
        # edi/edx=0x11 at entry + mgr word before + save axis ->17).
        self.set_legs(["setstate_56e10"])
        res["C_rows"] = []
        c_rows = ROWS_STAR if getattr(self, "star_only", False) \
            else ROWS_PLANET[:2] + ROWS_STAR
        for i, xy in enumerate(c_rows):
            if not self._ensure_status(map_im):
                break
            r = self.cold_press(xy, f"C{i}", 100)
            res["C_rows"].append(r)
            want = 16 if getattr(self, "star_only", False) else 17
            if r.get("state_post") == want:
                s.log(f"PHASE C: STATE {want} REACHED at {xy}")
                break
        return res

    def _ensure_status(self, map_im):
        """Get back to the STATUS screen (state 10 on the save axis). Escape
        from a sub-screen goes to the map (measured run 1: 10->1); the rail is
        NOT drawn on sub-screens (t405 F7), so only click the rail on the map —
        clicking (553,145) while already on the status screen would hit a LIST
        ROW (x=553 > 150 => a planet-branch post)."""
        s = self.s
        st = (self.state_oracle("ensure_pre") or {}).get("state")
        if st == 10:
            return True
        if st in (16, 17):
            s.send(["key", "Escape"])
            time.sleep(2.0)
            st = (self.state_oracle("ensure_esc") or {}).get("state")
            if st == 10:
                return True
        if st != 1:
            if not s.escape_to_map(map_im):
                return False
        s.click(*STATUS_BTN, "ensure_status", wait=3.0)
        got = (self.state_oracle("ensure_post") or {}).get("state")
        s.log(f"_ensure_status: now {got}")
        return got == 10

    def _click_once(self, xy, tag, seconds):
        s = self.s
        before = self.state_oracle(f"{tag}_pre")
        t0 = time.time()
        im0 = s.grab(f"{tag}_before")
        recs = s.census_click(xy[0], xy[1], tag, seconds)
        im1 = s.grab(f"{tag}_after")
        dv = s.diff_px(im0, im1) if (im0 and im1) else -1
        after = self.state_after_new_save(f"{tag}_post", t0)
        out = {"click": list(xy), "stops": 0 if recs is None else len(recs),
               "screen_diff": dv,
               "state_pre": (before or {}).get("state"),
               "state_post": (after or {}).get("state")}
        s.log(f"CLICK {tag} {out}")
        return out

    def _press_twice(self, xy, tag, seconds):
        """fn 0x33320's gate 0x33340 requires the hover row [list+0x8cd]>>16
        != -1, and an xsend click sends no motion event (t338 note 4). Fire
        the clicks INSIDE the armed window (census_click's own click plus
        pulse_clicks=2 pulses at the same xy, t320 pulse train).
        MEASURED FIX (run dbg-tP10SYSROWW-20261225-083624): close_eventwin()
        FALSE-POSITIVES on the status screen (its bright list panel trips the
        t293 white-pixel detector) and its Escape EJECTS state 10 -> 1 before
        the click lands (B0/B1/C0/C1 all read state_post=1 for exactly this
        reason). So: NO close_eventwin here; the caller asserts state==10 on
        the save axis instead."""
        s = self.s
        s.pulse_clicks = 2
        out = self._click_once(xy, tag, seconds)
        s.pulse_clicks = 0
        return out

    def _back_to_status(self):
        s = self.s
        map_im = s.grab("bts_map")
        if not s.escape_to_map(map_im):
            return False
        s.click(*STATUS_BTN, "bts_status", wait=3.0)
        st = (self.state_oracle("bts") or {}).get("state")
        return st == 10


def analyze(run):
    cpath = op.join(run, "census.json")
    if not op.exists(cpath):
        print("ANALYZE: no census.json")
        return 2
    census = json.load(open(cpath))["pty_census"]
    hits = json.load(open(op.join(run, "hits.json"))) if op.exists(op.join(run, "hits.json")) else []
    state_hist = json.load(open(op.join(run, "state_hist.json"))) if op.exists(op.join(run, "state_hist.json")) else []
    phases = json.load(open(op.join(run, "phases.json"))) if op.exists(op.join(run, "phases.json")) else {}
    set_hits = [h for h in hits if h.get("leg") == "setstate_56e10"]
    post_hits = [h for h in hits if h.get("leg") == "post_56ad4"]
    def ids(hs, key):
        return sorted({h["regs"].get(key) for h in hs if h.get("regs")})
    planet_w = [h for h in set_hits if h["regs"].get("edx") == "0x11"]
    star_w = [h for h in set_hits if h["regs"].get("edx") == "0x10"]
    ctrl_w = [h for h in set_hits if h["regs"].get("edx") == "0xa"]
    post_row = [h for h in post_hits if h.get("ret0_is_post_site")
                or h["regs"].get("ebx") in ("0x11", "0x10")]
    states = [r.get("state") for r in state_hist if "state" in r]
    b17 = any((r or {}).get("state_post") == 17
              for r in phases.get("B_rows", []) if isinstance(r, dict))
    c_rows = [r for r in phases.get("C_rows", []) if isinstance(r, dict)]
    c16 = any(r.get("state_post") == 16 for r in c_rows)
    c17 = any(r.get("state_post") == 17 for r in c_rows)
    if planet_w or star_w:
        v = (f"WITNESSED: setstate_56e10 fired with edx=0x11 x{len(planet_w)} "
             f"(planet branch -> screen 17) / 0x10 x{len(star_w)} (star branch "
             f"-> 16). post_56ad4 row-press ids={[h['regs'].get('ebx') for h in post_row]}; "
             f"ret0 post-site hits="
             f"{sorted({str(h.get('ret0_is_post_site')) for h in post_hits})}; "
             f"save-axis states seen {sorted(set(states))}; "
             f"state_post 17 B={b17} C={c17} 16={c16}")
    elif post_row:
        v = (f"PARTIAL-L1: enqueue leg fired on a ROW PRESS "
             f"(ids={[h['regs'].get('ebx') for h in post_row]}, "
             f"post-site ret0s={sorted({h.get('ret0_file_off') for h in post_row})}) "
             "but the screen-change leg never fired with 0x10/0x11 — the drain "
             "link L1 (FIFO -> fn 0x56e10) is the gap. Row stays open.")
    elif post_hits:
        v = (f"PARTIAL: enqueue leg fired only on the CONTROL press "
             f"(ids={ids(post_hits, 'ebx')}) — the row press never posted while "
             "armed. Row stays open.")
    elif ctrl_w:
        v = ("PARTIAL: control STATUS press witnessed setstate edx=0xa "
             "(leg + id space + L2 mechanism live) but no row-press fire. "
             "Row stays open; the gap is the row press, not the machinery.")
    else:
        v = "VOID: setstate leg never fired at all (instrument silent) — not evidence."
    out = {"census": census, "setstate_ids": ids(set_hits, "edx"),
           "post_ids": ids(post_hits, "ebx"),
           "setstate_hits": set_hits, "post_hits": post_hits,
           "states_seen": states, "state_post_17": b17, "state_post_16": c16,
           "phases": phases, "verdict": v}
    with open(op.join(run, "witness_verdict.json"), "w") as fh:
        json.dump(out, fh, indent=1)
    print("CENSUS", json.dumps(census))
    print("SETSTATE IDS", out["setstate_ids"], "POST IDS", out["post_ids"])
    print("STATES SEEN", states, "post-17", b17, "post-16", c16)
    print("VERDICT:", v)
    return 0 if (planet_w or star_w) else 1


def live_attempt(tag, disp, port, tl, settle, window, star_only=False):
    ds = SysrowSess(tag, LEGS_ALL, [], window, disp, port, tl, settle, 0)
    ds.star_only = star_only
    s = ds.s
    try:
        s.log(f"tP10SYSROWW start out={s.out} legs={LEGS_ALL} window={window}")
        s.launch()
        conn = s.connect()
        if conn is None:
            s.log("NEGATIVE: no MCP connection")
            return 1
        lines, ok, hdr = s.req("PING", 10.0)
        if "PONG" not in " ".join(lines):
            s.log("NEGATIVE: no PONG")
            return 1
        s.log(f"settling {settle}s before BREAK")
        time.sleep(settle)
        if not s.do_break():
            s.log("NEGATIVE: BREAK lottery lost — relaunch")
            return 1
        lines, ok, hdr = s.req("EXEC RUN", 20.0)
        s.log(f"post-lottery RUN hdr={hdr}")
        s.pty_new()
        if not s.wait_title():
            s.log("NEGATIVE: title never appeared")
            return 1
        if not s.enter_campaign():
            s.log("NEGATIVE: campaign entry failed")
            return 1
        time.sleep(settle)
        closed = s.drain_popups()
        s.log(f"post-load drain closed {closed}")
        rows = s.ring_mem_rows()
        mem = s.read_mem(rows[-1]["path"]) if rows else None
        B = L.SL.base_of(mem, s.anch) if mem else None
        s.log(f"ring base B={hex(B) if B else None} (expect {hex(L.EXPECT_BASE)})")
        if B != L.EXPECT_BASE:
            s.log("NEGATIVE: base mismatch — armed addresses invalid")
            return 2
        ds.state_oracle("pre_battery")
        s.pay = open(L.R293.PAYLOAD, "rb").read()
        ph = ds.run_phases()
        if ph is None:
            return 2
        s.disarm_run("final")
        ds.whole_log_census()
        ds.bank_on_exit()
        with open(op.join(s.out, "phases.json"), "w") as fh:
            json.dump(ph, fh, indent=1)
        return 0
    finally:
        ds.teardown()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="tP10SYSROWW")
    ap.add_argument("--disp", default="97")
    ap.add_argument("--port", type=int, default=55998)
    ap.add_argument("--tl", type=int, default=3600)
    ap.add_argument("--settle", type=int, default=45)
    ap.add_argument("--window", type=int, default=110)
    ap.add_argument("--attempts", type=int, default=2)
    ap.add_argument("--star-only", action="store_true",
                    help="skip PHASE B; PHASE C presses only the x<=150 star "
                         "rows and breaks on state 16")
    ap.add_argument("--offline", default=None, metavar="RUN_DIR")
    a = ap.parse_args()
    if a.offline:
        run = op.abspath(a.offline)
        return analyze(run)
    rc = D.preflight(LEGS_ALL)
    if rc:
        return rc
    if not D.port_free(a.port):
        print(f"HARNESS ERROR: MCP port {a.port} busy")
        return 2
    for i in range(1, a.attempts + 1):
        print(f"=== ATTEMPT {i} {time.strftime('%H:%M:%S')} ===", flush=True)
        rc = live_attempt(a.tag, a.disp, a.port, a.tl, a.settle, a.window,
                          star_only=a.star_only)
        cands = sorted((d for d in os.listdir(op.join(ROOT, "work/r1"))
                        if d.startswith(f"dbg-{a.tag}-")), reverse=True)
        run = op.join(ROOT, "work/r1", cands[0]) if cands else None
        print(f"attempt {i} rc={rc} run={run}", flush=True)
        if rc == 2:
            print("ATTEMPT harness error — NOT retrying")
            return 2
        if rc == 0 and run:
            ar = analyze(run)
            print(f"analyze rc={ar}")
            return 0 if ar == 0 else 1
    return 1


if __name__ == "__main__":
    sys.exit(main())
