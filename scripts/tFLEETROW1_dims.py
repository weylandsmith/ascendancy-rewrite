import struct, glob, os
# Port's shp.cpp law: count=u32@4, tsz=u32@8 (==8*(count+1)), te=0x10+tsz,
# starts: te then (count-1) u64 dir entries at 0x10+8k.
# k==0: stream rec+8, bbox quad at rec-8 (final dir slot doubles as metadata)
# k>=1: stream rec+0x18, bbox quad at rec+0x08 (signed L,T,R,B)
def parse(path):
    img = open(path,'rb').read()
    magic = struct.unpack_from('<I',img,0)[0]
    count = struct.unpack_from('<I',img,4)[0]
    tsz   = struct.unpack_from('<I',img,8)[0]
    te = 0x10 + tsz
    starts=[te]
    for k in range(count-1):
        starts.append(struct.unpack_from('<Q',img,0x10+8*k)[0])
    out=[]
    for k in range(count):
        rec = starts[k]
        nxt = starts[k+1] if k+1<count else len(img)
        s_off = rec+8 if k==0 else rec+0x18
        b_off = s_off-0x10
        L,T,R,B = struct.unpack_from('<iiii',img,b_off)
        # also raw u16 quad at rec+8 (the t434b "rec head" reading)
        u16 = struct.unpack_from('<4H',img,rec+8)
        out.append(dict(k=k,rec=rec,nxt=nxt,b_off=b_off,L=L,T=T,R=R,B=B,
                        w=R-L+1,h=B-T+1,u16=u16,
                        i32_at_rec8=struct.unpack_from('<ii',img,rec+8),
                        i32_at_rec10=struct.unpack_from('<ii',img,rec+0x10)))
    return magic,count,out

for p in sorted(glob.glob('extracted/ascend01/data/smship*.shp')):
    m,c,recs = parse(p)
    parts=[]
    for r in recs:
        parts.append("r%d@%#x bbox(%d,%d,%d,%d) L=%d T=%d %dx%d" % (
            r['k'],r['rec'],r['L'],r['T'],r['R'],r['B'],r['L'],r['T'],r['w'],r['h']))
    print(os.path.basename(p), "n=%d"%c, " | ".join(parts))
