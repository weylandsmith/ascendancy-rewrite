#!/usr/bin/env python3
"""tSYSSCR-9G — FIRE THE SHIP-ROW ARM AT THE CRELL SYSTEM VIEW.

QUESTION (docs/re/_wip_tSYSSCR9g.md F50, _wip_tSYSSCR8.md F49): the offline
ship-table census (ds:0x3a095 stride 0x162, bound [0x43489]>>16=30) shows the
player race (0) owns EXACTLY ONE kind-4 ship record: rec33 @ base+33*0x162,
system ptr 0x256945 = STAR CRELL (k=36). LOOP A of the view-population fn
0x167cb keeps OWN SHIPS ([rec+0x58]==4 AND [rec+0x54]>>16==race) -> mode
setter 0x32ee0 ebx SIGN CLEAR -> painter fn 0x14bc0 takes the SHIP ARM
0x14d07. Vega (t9E 3/3) and Icarus (t9F 2/2, F49) have ZERO own ships ->
structurally unreachable there (REFUTED-ROUTES (i)/(ii)). CRELL IS THE ONLY
NATURAL WITNESS.

PIPS: star_candidates() is deterministic (green-annulus flood); the offline
rest-camera projection to identify Crell's pip is REFUTED (F50a), so THIS rig
identifies pips LIVE, LEG-FREE: click candidate -> wait one autosave (10s
cadence) -> sel_oracle DAT_43504 name; name change = entered, name == 'Crell'
= FOUND; escape_to_map between misses. (t308 law: an ENTERED star click
publishes the star-record ptr into DAT_43504.)

LEGS (armed ONLY for the Crell entry + row clicks): fn_entry 0x14bc0,
ship_arm 0x14d07, mode_setter 0x32ee0 (entry ABI capstone-verified t9F F47:
esi=eax list, ecx=edx idx, edi=ebx mode BEFORE any write; sign-clear ebx =
SHIP row). NEVER caller+callee pairs (F40 freeze law).

PHASE 3 (only if ship_arm never fired): Icarus pip (238,282) entry, row-0
click (fires the 0x16c0d build-slot mode-0 writer per F48), THEN an extra
repaint click watching ship_arm for the mode-0 SLOT row — the F48
second-writer question, explicitly NOT a refuted route.

rc=0 iff ship_arm banked >=1. rc=1 = honest negative (Crell entry banked but
ship_arm zero, OR Crell pip never identified). rc=2 harness error.
"""

import json
import os
import os.path as op
import struct
import sys
import time

HERE = op.dirname(op.abspath(__file__))
sys.path.insert(0, HERE)
ROOT = op.dirname(HERE)

import r1_slot as SL                                          # noqa: E402
import r299_leg_session as L                                  # noqa: E402
import r1_dbg_session as D                                    # noqa: E402

P0 = L.P0
MYLEGS = {
    "fn_entry":    0x14bc0,
    "ship_arm":    0x14d07,
    "mode_setter": 0x32ee0,
}
L.LEGS.update(MYLEGS)
LEG_ORDER = ["fn_entry", "ship_arm", "mode_setter"]
QUOTA = {"fn_entry": 4, "ship_arm": 3, "mode_setter": 6}
CAP_TOTAL = 14
HL = L.HL_STOP

ICARUS_PIP = (238, 282)        # t338 S1 measured state-16 ENTER pixel
ROW_CLICKS = [(543, 250), (543, 292)]   # row0 / row1 rect centres (F8 law)
RACE_BYTE_DS = 0x7458E   # ds offset; LINEAR = B + SL.OFF + 0x7458e (the
                         # ds base is save-derived, NOT P0 — t9G bug: reading
                         # P0+0x7458E returns code-segment garbage 205)
TARGET_STAR = "Crell"

ROW_FIELDS = (0x14, 0x16, 0x52, 0x54, 0x56, 0x57, 0x88, 0x8c, 0x98, 0xa7)


def row_fields(buf, base):
    out = {}
    for off in ROW_FIELDS:
        p = base + off
        if p + 4 <= len(buf):
            out[hex(off)] = struct.unpack_from("<I", buf, p)[0]
    if base + 0x24 + 24 <= len(buf):
        nm = buf[base + 0x24:base + 0x40].split(b"\x00")[0]
        out["name_at24"] = nm.decode("latin1", "replace")
    return out


def make_bank(s):
    def bank(tag):
        rec = {"tag": tag, "wall": time.strftime("%H:%M:%S")}
        regs = {r: s.read_reg(r) for r in
                ("eip", "eax", "ebx", "ecx", "edx", "esi", "edi", "ebp",
                 "esp")}
        rec["regs"] = {k: (hex(v) if v is not None else None)
                       for k, v in regs.items()}
        eip = regs.get("eip")
        rec["eip_file_off"] = (eip - P0) if (eip and eip > P0) else None
        rec["leg"] = s.attribute(eip) if eip else None
        esp = regs.get("esp")
        if esp and 0x1000 < esp < 0x10000000:
            eb = s.dump_mem(esp, 0x140, f"{tag}_esp")
            if eb and len(eb) >= 0x90:
                chain = []
                for o in range(0, 0x110, 4):
                    v = struct.unpack_from("<I", eb, o)[0]
                    if P0 <= v < L.CODE_END:
                        chain.append(hex(v - P0))
                rec["code_stack"] = chain
        leg = rec.get("leg")
        if leg == "mode_setter":
            ebx = regs.get("ebx")
            edx = regs.get("edx")
            if ebx is not None:
                rec["mode"] = ebx
                rec["mode_sign_set"] = bool(ebx & 0x80000000)
                rec["mode_idx"] = ebx & 0xFFFF
            if edx is not None:
                rec["idx_word"] = edx & 0xFFFF
        rowp = regs.get("edx") if leg == "fn_entry" else regs.get("esi")
        if rowp and P0 < rowp < 0x40000000:
            wb = s.dump_mem(rowp, 0x100, f"{tag}_row")
            if wb and len(wb) >= 0x60:
                rec["rowp"] = hex(rowp)
                rec["rowp_fields"] = row_fields(wb, 0)
                rec["rec58"] = wb[0x58]
                race = None
                # t9G FIX: the race datum ds:0x7458e lives at B+SL.OFF+0x7458e
                # (save-derived ds base), NOT P0+0x7458e (code-seg garbage).
                try:
                    p = s.newest_sav()
                    mm = s.read_mem(p) if p else None
                    BB = SL.base_of(mm, s.anch) if mm else None
                    if BB and mm is not None:
                        race = mm[BB + SL.OFF + RACE_BYTE_DS]
                        rec["race_byte_src"] = "sav_ds_base"
                except Exception:
                    race = None
                if race is None:
                    rb = s.dump_mem(RACE_BYTE_DS, 1, f"{tag}_race")
                    if rb:
                        race = rb[0]
                        rec["race_byte_src"] = "dump_ds_off(UNSAFE-P0)"
                if race is not None:
                    rec["race_byte"] = race
                if leg == "ship_arm":
                    rec["is_ship_record"] = (
                        wb[0x58] == 4
                        and (struct.unpack_from("<I", wb, 0x54)[0] >> 16)
                        == race)
        s.hits.append(rec)
        with open(op.join(s.out, "hits.json"), "w") as fh:
            json.dump(s.hits, fh, indent=1)
        s.log(f"STOP {tag} leg={rec['leg']} "
              f"eip={rec['eip_file_off'] and hex(rec['eip_file_off'])} "
              f"mode={rec.get('mode') and hex(rec['mode'])} "
              f"signset={rec.get('mode_sign_set')} idx={rec.get('idx_word')} "
              f"rowp={rec.get('rowp')} rec58={rec.get('rec58')} "
              f"ship={rec.get('is_ship_record')} "
              f"name={rec.get('rowp_fields', {}).get('name_at24')!r} "
              f"chain={rec.get('code_stack', [])[:4]}")
        leg = rec.get("leg")
        if leg is None:
            s.req("EXEC BPDEL *", 15.0)
            s.witnessed.discard(None)
            s.arm_all([l for l in s.legs if l not in s.witnessed])
            s.req("EXEC RUN", 20.0)
            return rec
        n = sum(1 for h in s.hits if h.get("leg") == leg)
        if n >= QUOTA.get(leg, 2):
            s.witnessed.add(leg)
            s.log(f"QUOTA {leg} banked {n} -> dropped from re-arm set")
        s.resume_and_rearm(leg)
        time.sleep(0.5)
        s.pty_new()
        return rec
    return bank


def window(s, tag, seconds, cap, pulse_queue=None):
    t_end = time.time() + seconds
    n = 0
    pulse_queue = pulse_queue or []
    t_pulse = time.time() + 1.5
    while time.time() < t_end and n < cap:
        txt = s.pty_new()
        if txt and HL in txt:
            time.sleep(1.0)
            s.pty_new()
            s.bank_stop(f"{tag}#{n}")
            n += 1
            continue
        if time.time() - t_pulse > 20 and n < cap:
            if s.do_break():
                e = s.read_reg("eip")
                if e is not None and s.attribute(e):
                    s.log(f"STUCK-GUARD {tag}: BREAK landed on leg "
                          f"{s.attribute(e)} eip={hex(e)} -> banking")
                    s.bank_stop(f"{tag}#{n}_stuck")
                    n += 1
                    continue
                s.req("EXEC RUN", 20.0)
                time.sleep(0.5)
                s.pty_new()
            t_pulse = time.time() + 1.5
            continue
        if pulse_queue and time.time() >= t_pulse:
            px = pulse_queue.pop(0)
            s.log(f"PULSE {tag}#{n} at {px}")
            s.send(["click", str(int(px[0])), str(int(px[1]))])
            t_pulse = time.time() + 1.5
            continue
        time.sleep(1.0)
    s.log(f"WINDOW {tag}: {n} stops banked ({seconds}s cap {cap})")
    return n


class S9(D.DbgSession):
    # ---- leg-free oracle scan: identify each pip by the autosave oracle ----
    def newest_mtime(self):
        import glob as G
        try:
            return max((os.path.getmtime(p) for p in
                        G.glob(op.join(self.s.savedir, "*.sav"))),
                       default=0.0)
        except OSError:
            return 0.0

    def oracle_after_new_save(self, tag, t_since, wait=16.0):
        """Wait for an autosave newer than t_since, then read the oracle."""
        t0 = time.time()
        while time.time() - t0 < wait:
            if self.newest_mtime() > t_since + 0.5:
                return self.sel_oracle(tag)
            time.sleep(1.0)
        return self.sel_oracle(tag + "_nostale")

    def scan_pips(self, map_im0, max_n=24):
        """LEG-FREE pip identification: click -> autosave oracle -> escape.
        Returns (crell_xy|None, tried-list-of-(xy,name,entered))."""
        s = self.s
        cands = self.star_candidates(map_im0)
        s.log(f"SCAN: {len(cands)} candidates")
        tried = []
        for i, (d, xx, yy) in enumerate(cands[:max_n]):
            if not s.close_eventwin():
                s.log(f"SCAN {i}: close_eventwin failed")
            t0 = time.time()
            s.send(["click", str(xx), str(yy)])
            time.sleep(2.5)
            im = s.grab(f"scan{i}_{xx}x{yy}")
            dv = s.diff_px(map_im0, im) if im is not None else -1
            entered = dv > 15000
            name = None
            if entered:
                oa = self.oracle_after_new_save(f"scan{i}_oracle", t0)
                name = (oa or {}).get("DAT_43504_name")
            tried.append({"xy": [xx, yy], "diff": dv, "entered": entered,
                          "name": name})
            s.log(f"SCAN {i}: ({xx},{yy}) diff={dv} entered={entered} "
                  f"name={name!r}")
            if entered and name == TARGET_STAR:
                s.log(f"SCAN: TARGET {TARGET_STAR} AT ({xx},{yy})")
                return (xx, yy), tried
            if entered:
                if not s.escape_to_map(map_im0):
                    s.log("SCAN: escape_to_map FAILED — scan aborted")
                    return None, tried
        return None, tried

    def run_phases(self):
        s = self.s
        s.census = True
        s.legs = list(LEG_ORDER)
        s.bank_stop = make_bank(s)
        res = {}
        if not s.assert_on_map("prearm"):
            return {"fail": "not_on_map"}
        s.close_eventwin()
        im0 = s.grab("map_pre")
        if im0 is None or not self.star_candidates(im0):
            return {"fail": "no_star_candidates_after_gate"}
        # PHASE 1 (leg-free): identify Crell's pip by the oracle.
        crell, tried = self.scan_pips(im0)
        res["scan"] = tried
        res["crell_xy"] = list(crell) if crell else None
        with open(op.join(s.out, "scan.json"), "w") as fh:
            json.dump(res, fh, indent=1)
        if crell is None:
            s.log("SCAN: Crell NOT identified in candidate list")
            if not s.escape_to_map(im0):
                return res
        # PHASE 2 (armed): Crell entry + row clicks.
        banked_before = len(s.hits)
        if not s.arm_census(LEG_ORDER):
            res["phase2"] = "arm_failed"
            return res
        lines, ok, hdr = s.req("EXEC RUN", 20.0)
        s.log(f"armed RUN hdr={hdr} legs={LEG_ORDER}")
        time.sleep(1.5)
        s.pty_new()
        if crell is not None:
            res["oracle_before_crell"] = self.sel_oracle("crell_before")
            s.send(["click", str(crell[0]), str(crell[1])])
            s.log(f"P2 CRELL pip click {crell} armed")
            res["ve_stops"] = window(s, "ve", 150, 8)
            im1 = s.grab("crell_after")
            res["viewentry_diff"] = s.diff_px(im0, im1) if im1 else -1
            res["oracle_after_crell"] = self.sel_oracle("crell_after")
            s.close_eventwin()
            s.send(["click", str(ROW_CLICKS[0][0]), str(ROW_CLICKS[0][1])])
            s.log(f"P2 ROWCLICK0 {ROW_CLICKS[0]} armed")
            res["row_stops"] = window(
                s, "row", 150, max(1, CAP_TOTAL - len(s.hits)),
                pulse_queue=ROW_CLICKS[1:] + [ROW_CLICKS[1]])
            im2 = s.grab("row_after")
            res["rowclick_diff_vs_view"] = (s.diff_px(im1, im2)
                                            if (im1 and im2) else -1)
        # PHASE 3 (only if ship_arm never banked): Icarus build-slot mode-0
        # repaint probe (F48 second-writer question — NOT a refuted route).
        fired = any(h.get("leg") == "ship_arm" for h in s.hits)
        if not fired:
            s.log("P3: ship_arm not yet banked — Icarus mode-0 repaint probe")
            if s.escape_to_map(im0):
                s.send(["click", str(ICARUS_PIP[0]), str(ICARUS_PIP[1])])
                res["oracle_before_icarus"] = self.sel_oracle("ic_before")
                s.log("P3 ICARUS pip click armed")
                res["ic_stops"] = window(s, "ic", 120,
                                         max(1, CAP_TOTAL - len(s.hits)))
                imi = s.grab("ic_after")
                res["icarus_diff"] = s.diff_px(im0, imi) if imi else -1
                res["oracle_after_icarus"] = self.sel_oracle("ic_after")
                s.close_eventwin()
                s.send(["click", str(ROW_CLICKS[0][0]),
                        str(ROW_CLICKS[0][1])])
                res["ic_row_stops"] = window(
                    s, "icrow", 120, max(1, CAP_TOTAL - len(s.hits)),
                    pulse_queue=[ROW_CLICKS[0], ROW_CLICKS[1]])
        res["banked_total"] = len(s.hits)
        s.disarm_run("final")
        return res


def attempt(tag, disp, port, tl, settle):
    ds = S9(tag, LEG_ORDER, [], 240, disp, port, tl, settle, 3)
    s = ds.s
    rc = 1
    try:
        s.log(f"tSYSSCR9g session start out={s.out}")
        s.launch()
        conn = s.connect()
        if conn is None:
            s.log("NEGATIVE: no MCP connection")
            return 1
        lines, ok, hdr = s.req("PING", 10.0)
        if "PONG" not in " ".join(lines):
            s.log("NEGATIVE: no PONG")
            return 1
        s.log(f"settling {settle}s")
        time.sleep(settle)
        if not s.wait_title():
            s.log("NEGATIVE: title never appeared")
            return 1
        if not s.enter_campaign():
            s.log("NEGATIVE: campaign entry failed")
            return 1
        on_map = False
        for k in range(3):
            time.sleep(settle if k == 0 else 4)
            im = s.grab(f"entry_gate{k}")
            cands = ds.star_candidates(im) if im is not None else []
            if cands:
                s.log(f"ENTRY-GATE ok: {len(cands)} star candidates")
                on_map = True
                break
            s.log(f"ENTRY-GATE miss {k}: Escape + reclick 318,333")
            s.send(["key", "Escape"])
            time.sleep(2)
            s.send(["click", "318", "333"])
        if not on_map:
            s.log("NEGATIVE: entry gate never reached the map — fail fast")
            return 1
        time.sleep(2)
        closed = s.drain_popups()
        s.log(f"post-load drain closed {closed}")
        res = ds.run_phases()
        whole = open(s.ptylog, "rb").read().decode("utf-8", "replace")
        counts = {n: sum(len(p.findall(whole))
                         for p in L.fire_pats(P0 + MYLEGS[n]))
                  for n in LEG_ORDER}
        res["pty_census"] = counts
        res["banked_by_leg"] = {
            n: sum(1 for h in s.hits if h.get("leg") == n)
            for n in LEG_ORDER}
        res["banked_total"] = len(s.hits)
        res["modes_seen"] = [
            {"leg": h.get("leg"), "tag": h.get("tag"),
             "mode": (hex(h["mode"]) if h.get("mode") is not None else None),
             "sign_set": h.get("mode_sign_set"),
             "idx": h.get("idx_word"),
             "rec58": h.get("rec58"),
             "ship": h.get("is_ship_record"),
             "name": h.get("rowp_fields", {}).get("name_at24")}
            for h in s.hits if h.get("leg") in ("mode_setter", "ship_arm",
                                                "fn_entry")]
        with open(op.join(s.out, "verdict.json"), "w") as fh:
            json.dump(res, fh, indent=1)
        s.log(f"VERDICT {json.dumps(res)}")
        rc = 0 if res["banked_by_leg"].get("ship_arm", 0) >= 1 else 1
        return rc
    finally:
        ds.teardown()


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="tSYSSCR9gA")
    ap.add_argument("--disp", default="98")
    ap.add_argument("--port", type=int, default=55998)
    ap.add_argument("--tl", type=int, default=2400)
    ap.add_argument("--settle", type=int, default=45)
    ap.add_argument("--attempts", type=int, default=2)
    a = ap.parse_args()
    rc = D.preflight(LEG_ORDER)
    if rc:
        return rc
    import socket
    with socket.socket() as sk:
        sk.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        try:
            sk.bind(("127.0.0.1", a.port))
        except OSError:
            print(f"HARNESS ERROR: MCP port {a.port} busy")
            return 2
    for att in range(1, a.attempts + 1):
        print(f"=== attempt {att}/{a.attempts} ===", flush=True)
        rc = attempt(a.tag + f"-a{att}", a.disp, a.port, a.tl, a.settle)
        print(f"attempt {att} rc={rc}", flush=True)
        if rc in (0, 2):
            return rc
    return 1


if __name__ == "__main__":
    sys.exit(main())
