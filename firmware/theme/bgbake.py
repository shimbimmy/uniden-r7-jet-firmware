# bgbake.py: packs a skyline for bg.c. S: rows from the horizon up, 256 wide, colour numbers 0-14 (0: sky). a second strip B holds what stands at lm..lm+ln-1 when the landmark is not there.
# every column is kept as its height and its dots from the ground up, two to a byte; columns that are alike, or a part of another, share their bytes. a hole under something (sky with something above it) becomes 15:
# it is drawn in the sky's colours, but nothing behind the skyline shows through it
import numpy as np, random
def pack(E):
    """the shortest string of bytes that holds every piece of E (dots, two to a byte, -1: a dot nobody reads), and where each begins. the pieces are laid over each other end on start; which follows which is searched for"""
    fits=lambda a,b: all(x==y or x<0 or y<0 for x,y in zip(a,b)); find=lambda a,b: next((i for i in range(0,len(b)-len(a)+1,2) if fits(a,b[i:])),-1); K=[]
    for e in sorted(E,key=lambda e:(-len(e),e)):
        n=next((n for n,k in enumerate(K) if find(e,k)>=0),None)
        if n is None: K.append(e)
        else: k=K[n]; i=find(e,k); K[n]=k[:i]+tuple(map(max,e,k[i:]))+k[i+len(e):]
    N=len(K); W=[[next(k for k in range(min(len(a),len(b)),-1,-2) if k==0 or fits(a[-k:],b)) if a is not b else 0 for b in K]+[0] for a in K]+[[0]*(N+1)]; R=random.Random(1); best=None          # piece N: nothing, where the string begins and ends
    for rd in range(40):
        nx={}; pv={}; end=list(range(N+1))
        def root(i):
            while end[i]!=i: i=end[i]
            return i
        for _,i,j in sorted(((-W[i][j]*8-R.random()*(1+rd%4*4),i,j) for i in range(N+1) for j in range(N+1) if i!=j)):
            if i not in nx and j not in pv and root(i)!=root(j): nx[i]=j; pv[j]=i; end[root(i)]=root(j)
        o=[next(i for i in range(N+1) if i not in pv)]
        while o[-1] in nx: o.append(nx[o[-1]])
        better=True
        while better:          # move a run of 1 to 8 pieces to where it shares more
            better=False
            for L in range(1,9):
                for i in range(N+1):
                    o=o[i:]+o[:i]; a,b,c,d=o[0],o[L-1],o[-1],o[L]; g=W[c][a]+W[b][d]-W[c][d]; t=o[L:]; m,k=max((W[t[k]][a]+W[b][t[k+1]]-W[t[k]][t[k+1]],k) for k in range(len(t)-1))
                    if m>g: o=t[:k+1]+o[:L]+t[k+1:]; better=True
        i=o.index(N); o=o[i+1:]+o[:i]; m=()
        for i in o: b=K[i]; k=next(k for k in range(min(len(m),len(b)),-1,-2) if k==0 or fits(m[-k:],b)); m=m[:len(m)-k]+tuple(max(x,y) for x,y in zip(m[len(m)-k:],b))+b[k:]
        if best is None or len(m)<len(best): best=m
    best=tuple(max(x,0) for x in best); return bytes(best[i]|best[i+1]<<4 for i in range(0,len(best),2)),{e:find(e,best)//2 for e in E}
def bake(name,S,B,lm,ln,pal):
    """S,B: arrays [q][x]. pal: three lists (day, sunset, night) of up to 20 (r,g,b); numbers 1-14 are the strip's, 15-20 only for what moves. returns C text"""
    S=np.asarray(S); B=np.asarray(B); cols=[S[:,x] for x in range(256)]+[B[:,x%256] for x in range(lm,lm+ln)]; assert S.max()<15 and B.max()<15 and lm+ln<=256
    enc=[]
    for c in cols: nz=np.nonzero(c)[0]; H=int(nz.max())+1 if len(nz) else 0; assert H<32; enc.append((H,tuple([int(a) or 15 for a in c[:H]]+[-1]*(H&1))))
    data,at=pack({e for _,e in enc if e}); assert len(data)<2048,(name,len(data)); w=[(at[e]<<5 if e else 0)|H for H,e in enc]
    for v,c in zip(w,cols): assert [data[(v>>5)+(q>>1)]>>(q&1)*4&15 for q in range(v&31)]==[int(a) or 15 for a in c[:v&31]] and not c[v&31:].any()
    p=[]; n=max(map(len,pal))
    for P in pal: p+=[v for c in list(P)+[(0,0,0)]*(n-len(P)) for v in c]
    print(name,'columns',2*len(w),'dots',len(data),'colours',n,'highest',max(H for H,_ in enc)); f=lambda a:','.join(map(str,a))
    return f'HI const u16 {name}_col[]={{{f(w)}}};\nHI const u8 {name}_px[]={{{f(data)}}};\nHI const u8 {name}_pal[]={{{f(p)}}};\n#define {name}_LM {lm}\n#define {name}_LN {ln}\n#define {name}_NC {n}\n#define {name}_TOP {max(H for H,_ in enc)}\n'
