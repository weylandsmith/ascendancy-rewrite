#!/usr/bin/env python3
"""tMSGPARAM1 W5: which call sites post a message whose PARAM1 comes from a
window record's +0x47 (SENDPARAM1), and with what MSG value.

Scans every call to the two delivery functions (0x56ad4 queue-post:
eax=reg edx=msg ebx=param1 ecx=param2; 0x56ca4 direct-post:
eax=reg edx=slot-id ebx=msg ecx=param1 stack=param2) and reports the loads of
+w+0x43/0x45/0x47/0x4b in the 16 bytes before the call.
usage: tMSGPARAM1_posters.py
"""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tMSGPARAM1_scan import scan, fmt, DATA

TARGETS = {0x56ad4: "queue-post", 0x56ca4: "direct-post"}
calls = []
for a in range(0x14bb0, 0x82bb0 - 5):
    if DATA[a] == 0xe8:
        t = a + 5 + struct.unpack_from('<i', DATA, a + 1)[0]
        if t in TARGETS:
            calls.append((a, t))

hits = []
for a, t in calls:
    lo = max(0x14bb0, a - 24)
    ctx = scan(lo, a + 5, lambda x: True)
    loads = [(x, i) for x, i in ctx if i.mnemonic.startswith('mov')
             and i.operands and i.operands[0].type == 1
             and i.disp in (0x43, 0x45, 0x47, 0x4b)]
    if loads:
        hits.append((a, t, loads))

print("call sites of the two posters that load SEND* fields nearby: %d" % len(hits))
for a, t, loads in hits:
    print("\n%s @ %07x" % (TARGETS[t], a))
    for x, i in loads:
        print("   " + fmt(x, i))
