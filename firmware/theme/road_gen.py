# road_gen.py [PICTURE.png]: turns the shapes of road_*.py into road.h, bytes the detector draws from (road.c). usage, from theme/: python3 road_gen.py
# a shape: one byte corners<<5|colour, then the corners x,y (1: ellipse cx,cy,rx,ry. 2: box x0,y0,x1,y1. 3 to 6: a convex shape, its lowest corner first, and before the corners one byte: how high it reaches. 7: four corners in any order, only made by road_*.c). x: 120 = the object's own half width. y: 240 = its height, 0 the ground
# 0<<5|n: the next shape shows only while (t>>3&3)==n-1. 0: the end, then the lamps: x,y,radius,mode<<5|colour (mode 0 steady, 1 blinks slowly, 2 also a pool of light on the ground), then 0xff
import math, re, sys, colorsys
import numpy as np
N='PIN PINL PIND TRK TRKL STL STLL RED ROCK ROCKL ROCKD WOOD WOODL ROOF WIN WHT SGN NEO1 NEO2 NEO3 LAVA LAVB CRUST OBS OBSL GLS SNW BLK YEL'.split()
SAME=dict(CONC='ROCK',CONCL='ROCKL',GRY='ROCKL',DEER='WOOD',DEERL='WOODL')          # colours of the kit too close to another one to be worth keeping
I={n:i+1 for i,n in enumerate(N)}; I.update({a:I[b] for a,b in SAME.items()}); I['INK']=I['BLK']
DAY=dict(PIN=(26,88,62),PINL=(74,146,86),PIND=(14,54,46),TRK=(74,52,38),TRKL=(122,90,62),STL=(74,90,106),STLL=(170,188,200),RED=(255,50,40),ROCK=(100,108,114),ROCKL=(162,168,166),ROCKD=(54,62,72),WOOD=(116,76,48),WOODL=(178,126,82),ROOF=(60,72,86),WIN=(120,180,206),WHT=(232,236,236),SGN=(26,112,70),NEO1=(255,80,170),NEO2=(60,230,246),NEO3=(255,206,80),LAVA=(255,120,24),LAVB=(255,220,90),CRUST=(66,40,38),OBS=(38,36,52),OBSL=(120,116,146),GLS=(110,160,184),SNW=(240,246,252),BLK=(18,24,32),YEL=(244,190,50))
NIGHT={k:tuple(int(v*(.46 if k[-1]=='L' or k=='WHT' else .34)+a) for v,a in zip(c,(6,12,26))) for k,c in DAY.items()}
NIGHT.update(RED=(255,40,36),WIN=(255,206,110),NEO1=(255,50,160),NEO2=(40,226,250),NEO3=(255,196,50),LAVA=(255,110,16),LAVB=(255,226,100),SNW=(116,130,168),YEL=(110,86,40),SGN=(20,92,62),WHT=(128,140,168))
SUN={k:tuple(min(255,int(v*m)) for v,m in zip(c,(.80,.50,.56))) for k,c in DAY.items()}
SUN.update({k:NIGHT[k] for k in('RED','WIN','NEO1','NEO2','NEO3','LAVA','LAVB')}); SUN.update(PINL=(150,104,60),STLL=(255,166,120),ROCKL=(236,140,100),WOODL=(220,120,70),SNW=(244,186,180),OBSL=(190,100,120),WHT=(255,196,166))
TOD=[DAY,SUN,NIGHT]
class C:
    def __init__(s,A): s.A=A; s.H=42; s.S=[]
    def q(s,x,y): return max(-127,min(127,round(x/s.A*120))),max(0,min(255,round(y*240)))
    def rect(s,x0,y0,x1,y1,c):
        if c: a,b=s.q(x0,y0),s.q(x1,y1); s.S.append((2,[*a,*b],c))
    def ell(s,x,y,rx,ry,c): s.S.append((1,[*s.q(x,y),max(1,min(127,round(rx/s.A*120))),max(1,round(ry*240))],c))
    def line(s,P,c,w=.02):
        for (x0,y0),(x1,y1) in zip(P,P[1:]):
            if y0==y1: s.rect(min(x0,x1),y0-w/2,max(x0,x1),y0+w/2,c); continue
            if x0==x1: s.rect(x0-w/2,min(y0,y1),x0+w/2,max(y0,y1),c); continue
            if abs(x1-x0)>2*abs(y1-y0): s.poly([(x0,y0-w/2),(x1,y1-w/2),(x1,y1+w/2),(x0,y0+w/2)],c)
            else: s.poly([(x0-w/2,y0),(x0+w/2,y0),(x1+w/2,y1),(x1-w/2,y1)],c)
    def poly(s,P,c):
        if not c: return
        Q=[]
        for p in P:
            p=s.q(*p)
            if not Q or p!=Q[-1]: Q.append(p)
        if Q[0]==Q[-1]: Q.pop()
        cr=lambda a,b,d:(b[0]-a[0])*(d[1]-a[1])-(b[1]-a[1])*(d[0]-a[0]); ar=sum(a[0]*b[1]-b[0]*a[1] for a,b in zip(Q,Q[1:]+Q[:1]))
        if ar<0: Q=Q[::-1]
        cv=lambda R:all(cr(R[i-1],R[i],R[(i+1)%len(R)])>=0 for i in range(len(R)))
        out=[Q]
        if not cv(Q) or len(Q)>6:          # cut into triangles, then join them again as far as they stay convex
            T=[]; R=Q[:]
            while len(R)>3:
                for i in range(len(R)):
                    a,b,d=R[i-1],R[i],R[(i+1)%len(R)]
                    if cr(a,b,d)<=0: 
                        if cr(a,b,d)==0: R.pop(i); break
                        continue
                    if any(cr(a,b,e)>=0 and cr(b,d,e)>=0 and cr(d,a,e)>=0 for e in R if e not in(a,b,d)): continue
                    T.append([a,b,d]); R.pop(i); break
                else: break
            T.append(R); go=True
            while go:
                go=False
                for i in range(len(T)):
                    for j in range(len(T)):
                        if i==j or go: continue
                        for k in range(len(T[i])):
                            a,b=T[i][k],T[i][(k+1)%len(T[i])]
                            if a in T[j] and b in T[j]:
                                m=T[j].index(b)
                                if T[j][(m+1)%len(T[j])]!=a: continue
                                n=[T[j][(m+1+z)%len(T[j])] for z in range(1,len(T[j])-1)]; U=T[i][:k+1]+n+T[i][k+1:]
                                if len(U)<=6 and cv(U): T[i]=U; T.pop(j); go=True; break
                    if go: break
            out=T
        for R in out: s.S.append((len(R),[v for p in R for v in p],c))
    def when(s,n): s.S.append((0,[],n+1))          # the next shape only in quarter n of a 32 tick round
def bytes_(S): return sum(1+len(d)+(n>2) for n,d,_ in S)
def draw(S,A,H):          # the same sums as road.c, to look at a shape list and to see which shapes nobody would miss
    HW=int(H*A*16); w=int(H*A)*2+5; im=np.zeros((H+1,w),int); cx=w//2; skip=False
    for r in range(H+1):
        v0=(r*240)//H; v1=((r+1)*240)//H; v=(v0+v1)//2; y=H-r
        for n,d,c in S:
            if n==0: skip=c!=1; continue
            if skip: skip=False; continue
            if n==2:
                if d[1]>=v1 or d[3]<=v0: continue
                a,b=d[0]*HW//120,d[2]*HW//120
            elif n==1:
                e=v-d[1]
                if abs(e)>=d[3]: continue
                k=d[2]*HW//120*math.isqrt(256*256-(e*256//d[3])**2)//256; m=d[0]*HW//120; a,b=m-k,m+k
            else:
                a,b=1<<20,-1<<20
                for i in range(n):
                    x0,y0,x1,y1=d[i*2],d[i*2+1],d[(i*2+2)%(2*n)],d[(i*2+3)%(2*n)]
                    if (y0>v)==(y1>v): continue
                    x=x0*16+(x1-x0)*16*(v-y0)//(y1-y0); x=x*HW//1920; a=min(a,x); b=max(b,x)
                if a>b: continue
            a=(cx*16+a+8)>>4; b=(cx*16+b+8)>>4; b=max(b,a+1); im[y,max(0,a):b]=c
    return im
def slim(S,A,tol):          # drops shapes as long as next to nothing changes in the three sizes that are seen
    Z=(12,24,42); ref=[draw(S,A,h) for h in Z]; S=list(S)
    while True:
        best=None
        for i,(n,d,c) in enumerate(S):
            if n==0 or (i and S[i-1][0]==0): continue
            T=S[:i]+S[i+1:]; e=max((draw(T,A,h)!=r).sum()/max(1,(r>0).sum()) for h,r in zip(Z,ref))/(1+len(d))
            if best is None or e<best[0]: best=(e,i)
        if best is None: return S
        T=S[:best[1]]+S[best[1]+1:]; e=max((draw(T,A,h)!=r).sum()/max(1,(r>0).sum()) for h,r in zip(Z,ref))
        if e>tol: return S
        S=T
# name: file, function, half width, height compared with depth, flags, lamps, how much may go
SNOWLESS,LIVE,NOSHADE,WIDE,OVER,KEEP=1,2,4,8,16,32          # snowless: no snow lies on it. live: road_*.c draws more. wide: stands further out. over: flies over the road. keep: not mirrored on the left
E=dict(globals()); E.update(I); O={}; SETS={}
def ob(name,f,A,h,fl=0,lamps=(),tol=.03,t=0): O[name]=(f,A,h,fl,lamps,tol,t)
E['ob']=ob; E['SETS']=SETS
for k in('any','mountains','city','neon','volcano'): E['K']=k; exec(compile(open(f'road_{k}.py').read(),f'road_{k}.py','exec'),E)
if __name__=='__main__':
    pal=[l.split() for l in open('assets.h') if l.startswith('#define ')]; ix={int(p[2]):p[1] for p in pal if len(p)>2 and p[2].isdigit()}
    P=[int(v) for v in re.search(r'pal\[\]=\{([^}]*)',open('assets.h').read()).group(1).split(',')]
    def lab(c):
        r=[((v/255+.055)/1.055)**2.4 if v>10 else v/255/12.92 for v in c]; X=.4124*r[0]+.3576*r[1]+.1805*r[2]; Y=.2126*r[0]+.7152*r[1]+.0722*r[2]; Z=.0193*r[0]+.1192*r[1]+.9505*r[2]; f=lambda t:t**(1/3) if t>.008856 else 7.787*t+16/116; a,b,d=f(X/.9505),f(Y),f(Z/1.089); return np.array([116*b-16,500*a-500*b,200*b-200*d])
    rgb=lambda v:((v>>11)*255//31,(v>>5&63)*255//63,(v&31)*255//31); ban=set(range(42))|{i for i,n in ix.items() if n[:2]=='NB' or n in('PAN','CITY')}          # live colours and those that count as sky
    ok=[i for i in range(len(P)) if i not in ban]; L={i:lab(rgb(P[i])) for i in ok}; maps=[]; worst=[]
    for t,T in enumerate(TOD):
        m=[0]
        for n in N: c=lab(T[n]); i=min(ok,key=lambda i:np.linalg.norm(L[i]-c)); m.append(i); worst.append((round(float(np.linalg.norm(L[i]-c)),1),n,('day','sunset','night')[t],T[n],rgb(P[i])))
        maps.append(m)
    worst.sort(reverse=True); print('colours furthest from the kit:',*worst[:8],sep='\n  ')
    data=[]; tab=[]; names=list(O); tot0=0; pics=[]
    for n in names:
        f,A,h,fl,lamps,tol,t=O[n]; c=C(A); f(c,t); tot0+=bytes_(c.S); S=slim(c.S,A,tol); off=len(data); pics.append((n,A,c.S,S))
        for k,d,q in S:
            if k>2: m=min(range(k),key=lambda i:d[i*2+1]); d=[max(d[1::2])]+d[m*2:]+d[:m*2]
            data+=[k<<5|q]+[v&255 for v in d]
        data.append(0); la=len(data)-1
        for x,y,r,q,mode in lamps: a,b=C.q(c,x,y); data+=[a&255,b,min(255,round(r*240)),mode<<5|I[q]]
        data.append(255); tab.append((off,la,round(A*64),round(h*64),fl)); print(f'{n:16} shapes {len(c.S):3} -> {len(S):3}  bytes {len(data)-off}')
    a=lambda v:','.join(map(str,v)); H=['/* made by road_gen.py */']
    H+= [f'#define RD_{n.upper().replace(" ","_")} {i}' for i,n in enumerate(names)]+[f'#define rc_{n} {i+1}' for i,n in enumerate(N)]
    H.append(f'HI const u8 rd_sh[]={{{a(data)}}};\nHI const struct{{ u16 at,la; u8 w,h,fl; }} rd_ob[]={{{a("{"+a(t)+"}" for t in tab)}}};\nHI const u8 rd_col[3][{len(N)+1}]={{{a("{"+a(m)+"}" for m in maps)}}};')
    K=['mountains','city','neon','volcano']; H.append('/* what stands beside the road: 8 places per background, then anywhere */'); H.append(f'HI const u8 rd_set[5][8]={{{a("{"+a(names.index(x) for x in (SETS[k]*8)[:8])+"}" for k in K+["any"])}}};\nHI const u8 rd_n[5]={{{a(min(8,len(SETS[k])) for k in K+["any"])}}};')
    open('road.h','w').write('\n'.join(H)+'\n'); print('all shapes',tot0,'->',len(data),'bytes, tables',8*len(tab)+3*len(N)+48)
    if len(sys.argv)>1:
        from PIL import Image; Z=[[],[]]; W=1300; im=Image.new('RGB',(W,2600)); x=y=0
        for n,A,S0,S in pics:
            for q in(S0,S):
                for h in(42,14):
                    g=draw(q,A,h); u=np.zeros((*g.shape,3),np.uint8)+np.array([30,50,80],np.uint8)
                    for i,nm in enumerate(N): u[g==i+1]=rgb(P[maps[0][i+1]])
                    p=Image.fromarray(u).resize((g.shape[1]*3,g.shape[0]*3),0)
                    if x+p.width>W: x=0; y+=135
                    im.paste(p,(x,y)); x+=p.width+6
        im.crop((0,0,W,y+135)).save(sys.argv[1])
