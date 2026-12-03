#!/usr/bin/env python3
"""tSYSSCR-9F — ENTER THE ICARUS SYSTEM VIEW ARMED, FIRE THE SHIP-ROW ARM.

QUESTION (docs/re/_wip_tSYSSCR8.md F46, STATE.md tSYSSCR-9F): the ship-vs-
sphere row choice is the PER-ROW MODE TABLE [list+0xcb+8*idx] written at VIEW
ENTRY by the population loop (fn ret 0x168b9): LOOP A 0x167cb keeps OWN SHIPS
([rec+0x58]==4 AND ([rec+0x54]>>16)==byte[0x7458e]) -> insert 0x32d1c + mode
setter 0x32ee0 with ebx SIGN CLEAR; LOOP B 0x1683f keeps own-race planets ->
ebx = 0x80000000|idx. The vtable painter 0x33293 loads ebx=[esi+idx*8+0xcb]
into fn 0x14bc0 (`test edi,0x80000000; je 0x14d07` = ship arm). VEGA HAS NO
OWN SHIPS -> ship_arm 0x14d07 is structurally unreachable there (t9E 3/3
zero). THE WITNESS = THE ICARUS HOME SYSTEM (t338 row 1 "Icarus II" is a
LOOP-A ship row).

LEGS (payload file offsets; code-linear = file + P0, NO +H):
  fn_entry     0x14bc0  mode split (edi=ebx arg; sign clear -> ship arm).
                        Dump esi row window + race byte.
  ship_arm     0x14d07  THE TARGET. esi = row record -> EXPECT [rec+0x58]==4
                        AND ([rec+0x54]>>16)==race (a SHIP record, not a grid
                        record — resolves the F36(2) cross-stride anomaly).
  mode_setter  0x32ee0  ENTRY ABI verified by capstone this iteration:
                        esi=eax(list) ecx=edx(idx) edi=ebx(mode) BEFORE any
                        write; store [esi+8*(idx&0xffff)+0xcb]=edi @0x32f28
                        gated [slot+0xc7]!=0. Dump eax/edx/ebx DIRECTLY = the
                        DIRECT F46 witness (ship mode = ebx sign clear).
NEVER caller+callee pairs (F40 freeze law): population-loop call sites
(0x1681e/0x16838/0x1686e/0x16886) are NOT armed; 0x32ee0 is armed standalone.

DRIVERS:
  P1 ICARUS PIP CLICK (238,282) — MEASURED state-16 ENTER px (t338 S1);
     star_candidates EXCLUDES d_ic<50 so it cannot reach this pip; click it
     directly, verify entry by screen diff > 15000.
  P2 in-view ROW CLICKS row0 centre (543,250) + row1 centre (543,292)
     (F8 row rect {525,166+84i,562,203+84i}) + pulses — repaint driver.

rc=0 iff ship_arm banked >=1. Vega-shaped runs (mode_setter all sign-set) are
the NEGATIVE CONTROL, not a pass.
"""

import json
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
QUOTA = {"fn_entry": 3, "ship_arm": 3, "mode_setter": 6}
CAP_TOTAL = 12
HL = L.HL_STOP

ICARUS_PIP = (238, 282)        # t338 S1 measured state-16 ENTER pixel
ROW_CLICKS = [(543, 250), (543, 292)]   # row0 / row1 rect centres (F8 law)
RACE_BYTE_LINEAR = P0 + 0x7458E         # byte ds:0x7458e = current race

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
        # THE F46 DIRECT WITNESS: mode-setter entry args (eax list, edx idx,
        # ebx mode). sign-clear ebx = SHIP row, sign-set = planet idx.
        if leg == "mode_setter":
            ebx = regs.get("ebx")
            edx = regs.get("edx")
            if ebx is not None:
                rec["mode"] = ebx
                rec["mode_sign_set"] = bool(ebx & 0x80000000)
                rec["mode_idx"] = ebx & 0xFFFF
            if edx is not None:
                rec["idx_word"] = edx & 0xFFFF
        # row-object dumps: fn_entry passes rowp in edx (t9e law), ship_arm
        # passes the record in esi.
        rowp = regs.get("edx") if leg == "fn_entry" else regs.get("esi")
        if rowp and P0 < rowp < 0x40000000:
            wb = s.dump_mem(rowp, 0x100, f"{tag}_row")
            if wb and len(wb) >= 0x60:
                rec["rowp"] = hex(rowp)
                rec["rowp_fields"] = row_fields(wb, 0)
                rec["rec58"] = wb[0x58]
                race = None
                rb = s.dump_mem(RACE_BYTE_LINEAR, 1, f"{tag}_race")
                if rb:
                    race = rb[0]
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
        # ENTRY GATE: the pip click must land on the MAP (star_candidates>0
        # proves map state; the Icarus pip itself is excluded from cands).
        cands = self.star_candidates(im0) if im0 is not None else []
        if not cands:
            return {"fail": "no_star_candidates_after_gate"}
        res["n_cands"] = len(cands)
        if not s.arm_census(LEG_ORDER):
            return {"fail": "arm_failed"}
        lines, ok, hdr = s.req("EXEC RUN", 20.0)
        s.log(f"armed RUN hdr={hdr} legs={LEG_ORDER}")
        time.sleep(1.5)
        s.pty_new()
        # P0: map-idle control (system view closed -> expect ~0 stops)
        res["mapidle_stops"] = window(s, "idle", 15, 1)
        # P1: ICARUS VIEW ENTRY — the direct pip click (F46: the ONLY way to
        # reach the pip; star_candidates excludes d_ic<50 by the t308b law).
        res["oracle_before"] = self.sel_oracle("icarus_before")
        s.send(["click", str(ICARUS_PIP[0]), str(ICARUS_PIP[1])])
        s.log(f"P1 ICARUS pip click {ICARUS_PIP} armed")
        res["ve_stops"] = window(s, "ve", 150, 7)
        im1 = s.grab("ve_after")
        res["viewentry_diff"] = s.diff_px(im0, im1) if im1 else -1
        s.log(f"VIEWENTRY screen diff={res['viewentry_diff']}")
        res["oracle_after"] = self.sel_oracle("icarus_after")
        # P2: in-view row clicks (row0 + row1 centres) + pulses.
        s.close_eventwin()
        s.send(["click", str(ROW_CLICKS[0][0]), str(ROW_CLICKS[0][1])])
        s.log(f"P2 ROWCLICK0 {ROW_CLICKS[0]} armed")
        res["row_stops"] = window(
            s, "row", 180, max(1, CAP_TOTAL - res["mapidle_stops"]
                               - res["ve_stops"]),
            pulse_queue=ROW_CLICKS[1:] + [ROW_CLICKS[1]])
        im2 = s.grab("row_after")
        res["rowclick_diff_vs_view"] = (s.diff_px(im1, im2)
                                        if (im1 and im2) else -1)
        s.log(f"ROWCLICK screen diff vs view={res['rowclick_diff_vs_view']}")
        s.disarm_run("row")
        return res


def attempt(tag, disp, port, tl, settle):
    ds = S9(tag, LEG_ORDER, [], 240, disp, port, tl, settle, 3)
    s = ds.s
    rc = 1
    try:
        s.log(f"tSYSSCR9f session start out={s.out}")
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
    ap.add_argument("--tag", default="tSYSSCR9fA")
    ap.add_argument("--disp", default="97")
    ap.add_argument("--port", type=int, default=55997)
    ap.add_argument("--tl", type=int, default=2400)
    ap.add_argument("--settle", type=int, default=45)
    ap.add_argument("--attempts", type=int, default=3)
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
