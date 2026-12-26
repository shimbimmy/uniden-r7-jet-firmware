# bg_city.py: the city strip for bg.c. usage, from theme/: python3 bg_city.py KITDIR/1_backgrounds   writes bg_city.h
# the kit's kind 1 (backgrounds.c), dot for dot. a window's hash picks one of four colour numbers, each with its own day, sunset and night colour, so the lights need no code.
# landmark, 33 columns: a tower that steps down on one side, with a slanting lit crown and a spire, and a cable-stayed bridge beside it. B is the kit's own city at that place
import sys; sys.path.insert(0,'.'); import re, numpy as np, bg_colours as K; from bgbake import bake
sn=[0,12,25,37,49,60,71,81,90,98,106,112,117,122,125,126,127]; sn+=sn[-2::-1]; sn+=[-a for a in sn[1:]]
def Q(a): i=(a>>4)&63; return sn[i]+(((sn[i+1]-sn[i])*(a&15))>>4)
def div(a,b): return int(a/b)                       # like C: towards 0
def hs(n): return (n*0x9E3779B1&0xffffffff)>>24
def h2(a,b): n=(a*73+b*151)&0xffffffff; n^=n>>3; return hs(n*n+a)
def bld(X,C,salt,lo,up):
    c=X//C; h=hs(c*7+salt); r=hs(c*13+salt+5); w=C-1-(h&1); i=X%C
    if i>=w: return 0,i,r
    town=128+Q(X//C*C*4+200); H=lo+div((h>>4)%up*(town+90),256)+((town*town>>8)*(up+3)>>8); t=r&7; H=min(H,19-(h&1)) if H>19 else H
    if t==1 and (i<2 or i>=w-2): H-=3
    if t==2 and (i<1 or i>=w-1): H-=2+(r>>5)
    if t==3: H-=i//2
    if t==4 and i==w//2: H+=4
    if t==5: H+=2 if i==w//2 else 1 if abs(i-w//2)==1 else 0
    return H,i,r
FAR,MID,LIT,N1,N2,N3,N4,FL,ANT,CR,VL,CB,_free,TL,RD,SNW,GL=range(1,18)
def cls(on): return N1 if on<=90 else N2 if on<=150 else N3 if on&4 else N4
R=32; near=np.zeros((R,256),int); far=near.copy(); sw=[]; bc=[]
for X in range(256):
    h,b,r=bld(X,11,3,5,8)
    for q in range(h):
        c=LIT if b==0 else MID
        if b&1 and q&1 and q<h-1:
            on=h2(X//11*8+b,q); all_=h2(X//11,99)<70
            if all_: on=250 if h2(X//11,q)>120 else 0
            elif on>242: sw.append((q,X)); on=h2(b+3601//64,q)
            c=cls(on)
        if r&7==4 and b==4 and q>=h-4: c=MID
        near[q,X]=c
    if r&7==4 and b==4: bc.append((X,h,r&31))
    k,b,r=bld((X+77)&255,8,90,4,7)
    for q in range(k): far[q,X]=FL if b&1 and q%3==1 and q<k-1 and h2((X+77)&255,q)>150 else FAR
    if r&7==4 and k and b==(7-(hs(((X+77)&255)//8*7+90)&1))//2: far[k-1,X]=ANT      # a mast's tip takes no snow
B=np.where(near>0,near,far); S=B.copy()
LM,LN=int(sys.argv[1]) if len(sys.argv)>1 else 99,33
hn=(near>0).sum(0); hf=(far>0).sum(0)
def put(x,q,c): S[q,LM+x]=c
# the bridge: a mast, a harp of cables on both sides, a deck with lamps; the far row shows under and behind it
for x in range(13,LN): S[:,LM+x]=np.where(np.arange(R)<3,FAR,0)
for x in range(13,LN): put(x,3,LIT); 
for k,top in ((3,7),(6,11),(9,15)):
    for q in range(4,top+1):
        d=(top-q)*k//(top-3)
        put(21-d,q,CB); put(24+d,q,CB)
for x in (15,19,26,30): put(x,3,CR)
for q in range(17): put(22,q,TL); put(23,q,MID)
# the tower: one straight face, steps down on the other side only, slim lines of light, a slanting lit crown, the spire off centre
for q in range(25):
    e=12 if q<7 else 9 if q<12 else 6                 # last column of this step
    for x in range(e+1):
        roof=20-x//2 if x<7 and q>=12 else 99          # the slant
        if q>=roof: continue
        c=TL if x==0 else MID
        if x%3==2 and x<e and 0<q<(5 if x>9 else 10 if x>6 else 15): c=VL
        if q>=16: c=CR if q>=roof-2 and 0<x else c
        put(x,q,c)
    if q>=19: put(2,q,TL)
# colours: day, sunset, night. order as the names above
P=[]
for t in range(3):
    far_,mid,lit,w1,w2,wd,rd,snw,gl,a1,_,_=K.P[1][t]
    P.append([far_,mid,lit, (mid,wd,mid)[t],(wd,wd,mid)[t],(wd,w1,w1)[t],(wd,w1,w2)[t],(far_,far_,a1)[t],far_,
      ((150,176,196),(255,214,140),(255,226,168))[t], ((104,136,164),(214,120,78),(86,122,168))[t], ((112,140,164),(214,108,78),(74,90,128))[t], (0,0,0), ((120,148,172),(246,136,84),(62,78,116))[t],
      rd,snw,gl])
# where the far row stands above near roofs the snow must know the near roof: 4 bits a column from NR0 on, 15: the column's own height
nr=[int(hn[x]) if hn[x] and hf[x]>hn[x] else 15 for x in range(256)]; bad=[x for x in range(256) if nr[x]<15 and not(LM<=x<LM+LN)]; NR0=min(x for x in bad if x>=LM+LN)&~1; NR1=218      # past 218 only seven single columns, left out
if __name__=='__main__':
    print('far above near left of the landmark',[x for x in bad if x<LM],'table',NR0,NR1); assert all(hn[x]<15 for x in bad)
    a=lambda v:','.join(map(str,v))
    bare=sum(((hs(c*13+8)&7)==4)<<c for c in range(24))
    # windows that switch now and then: rows and columns, sorted by row
    sw.sort(); t=f'HI const u8 bgc_nr[]={{{a([nr[x]|nr[x+1]<<4 for x in range(NR0,NR1,2)])}}};\n#define bgc_NR0 {NR0}\n#define bgc_NR1 {NR1}\n#define bgc_BARE {bare}\n'
    t+=f'HI const u8 bgc_sx[]={{{a([x for _,x in sw])}}}, bgc_sq[]={{{a([q for q,_ in sw])}}};\n'
    print('switching',len(sw),'beacons',bc)
    open('bg_city.h','w').write(bake('bgc',S,B,LM,LN,P)+t); print('small tables',2*len(sw)+(NR1-NR0)//2)
    from PIL import Image
    im=[]
    for t in range(3):
        for A in (S,B):
            pal=np.array([((40,90,150),(110,40,90),(14,14,34))[t]]+P[t],np.uint8); im.append(pal[A[26::-1,80:166]])
    if len(sys.argv)>2: Image.fromarray(np.vstack([np.hstack(im[i:i+2]) for i in(0,2,4)])).resize((172*8,81*8),0).save(sys.argv[2])
