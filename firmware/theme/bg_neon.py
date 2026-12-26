# bg_neon.py: the neon city's strip. one hand-placed skyline, 256 wide, row 0 = the horizon; sun from the left, floors as bands, a trim line that is metal by day and neon by night.
# the seeds are part of the drawing: another seed, or another order of the calls, gives other windows
import numpy as np, math
from bgbake import bake
FAR,MID,LIT,W1,W2,BAND,RD,E1,E2,E3,GLS,GRN,FARL,SNW,GL,H1,H2,H3,HULL=range(1,20)          # far row, body, lit edge, warm and cool windows, dark floors, lamp, three trims, glass, gardens, far row's lit edge | snow, haze, three signs, hulls
S=np.zeros((26,256),np.uint8)
def body(x,h,left,right,edge,seed,bands=3):
    r=np.random.RandomState(seed)
    for q in range(h):
        a,b=int(round(x+left(q))),int(round(x+right(q)))
        for X in range(a,b+1):
            c=GLS if (X-a)/max(1,b-a)<.38 else MID
            if q%bands==1 and a<X<b: c=(W1 if r.rand()<.5 else W2) if r.rand()<.55 else BAND
            if X==a: c=LIT
            if X==b and edge: c=edge
            S[q,X%256]=c
def disc(x,q,w,c=LIT,u=MID):
    for X in range(x-w,x+w+1): S[q,X%256]=c
    for X in range(x-w+2,x+w-1): S[q-1,X%256]=u
def sail(x,w,h,e,s,d=1): g=lambda q:w*math.sqrt(max(0,1-(q/h)**2)); body(x,h,(lambda q:0) if d>0 else (lambda q:-g(q)),g if d>0 else (lambda q:0),e,s)
def egg(x,w,h,e,s): g=lambda q:w*math.sin(math.pi*(.22+.76*q/h)); body(x,h,lambda q:-g(q),g,e,s,2)
def flare(x,w,h,e,s):
    g=lambda q:1.5+(w-1.5)*(q/h)**2.2; body(x,h,lambda q:-g(q),g,e,s)
    for X in range(x-w,x+w+1): S[h,X%256]=GRN if (X*7+x)%5 else E3
def twist(x,w,h,e,s): body(x,h,lambda q:-w+1.6*math.sin(q*.42),lambda q:w+1.6*math.sin(q*.42),e,s)
def stack(x,w,h,e,s):
    for i,q0 in enumerate(range(0,h,5)):
        o=(0,2,-2,1,-1)[i%5]; ww=w-i//2; r=np.random.RandomState(s+i)
        for q in range(q0,min(h,q0+5)):
            for X in range(x+o-ww,x+o+ww+1): S[q,X%256]=E2 if q==q0+4 and e==E2 else GRN if q==q0+4 and (X+i)%3 else LIT if X==x+o-ww else ((W1 if r.rand()<.6 else W2) if q%2 and r.rand()<.4 else BAND if q%2 else GLS if X<x+o else MID)
def needle(x,h,qs):
    for q in range(h): S[q,x%256]=LIT; S[q,(x+1)%256]=MID if q<h*2//3 else 0
    for q in range(5):
        for X in range(x-3+q//2,x+5-q//2): S[q,X%256]=GLS if X<x else MID
    for q,w in qs: disc(x,q,w,E2,MID); disc(x,q+1,w-2,LIT,E2)
    S[h,x%256]=RD
def arch(x,w,h,e):
    for q in range(h):
        o=w*math.sqrt(max(0,1-(q/h)**2)); i=(w-4)*math.sqrt(max(0,1-(q/(h-4))**2)) if q<h-4 else -1
        for X in range(x-w,x+w+1):
            d=abs(X-x)
            if d<=o and d>i: S[q,X%256]=LIT if X-x<-o+1 else e if d>o-1 else GLS if X<x else MID
def dome(x,w,h):
    for q in range(h):
        o=w*math.sqrt(1-(q/h)**2)
        for X in range(int(x-o),int(x+o)+1): d=abs(X-x); S[q,X%256]=GRN if q<h-3 and (X*5+q*3)%7<4 and d<o-1 else E2 if d>o-1.2 or q==h-1 else GLS
def bridge(a,b,q,c=E3):
    for X in range(a,b+1):
        if S[q,X%256] in(0,FAR,FARL): S[q,X%256]=c
        if S[q-1,X%256] in(0,FAR,FARL): S[q-1,X%256]=MID
# far row: pale shapes in the haze
rng=np.random.RandomState(12); X=0
while X<256:
    w=int(rng.randint(4,9)); h=int(6+rng.randint(0,9)+5*math.sin(X*2*math.pi/256)); k=rng.randint(4)
    for i in range(w):
        hh=h-(0 if k==0 else abs(i-w//2)*(1 if k==1 else 2) if k<3 else i)
        for q in range(max(1,hh)): S[q,(X+i)%256]=FARL if i==0 else FAR
        if k==1 and i==w//2: S[hh:hh+3,(X+i)%256]=FAR
    X+=w+int(rng.randint(0,3))
# the skyline, left to right
sail(4,9,17,E1,1); egg(24,5,14,E2,2); stack(38,5,15,E3,3); needle(50,21,((13,5),)); dome(62,9,8); sail(83,8,19,E2,4,-1); twist(92,4,15,E1,5)
arch(156,11,13,E3); flare(176,7,14,E2,7); egg(192,6,19,E1,8); stack(207,4,20,E2,9); dome(222,7,6); needle(233,18,((9,4),(14,2))); twist(245,4,18,E3,10)
F=S.copy()
# the landmark: twin towers and their sky bridge. the rungs of light and the halo are live
for i in range(-10,11):
    a=abs(i)
    if a<3: S[10:12,122+i]=[MID,E3 if a else W2]; continue
    h=23-min((a*2)%9,9-(a*2)%9)
    for q in range(h): S[q,122+i]=(LIT if i<0 else E2) if a in(3,10) else (GLS if i<0 and a>6 else MID)
def bridges(): bridge(24,50,9); bridge(83,112,10); bridge(176,207,11,E2); bridge(233,245,8)
bridges(); L=S
# every second pass: two ordinary towers. the bridge from 83 ends in the wall of the first
S=F; sail(112,8,17,E3,21); egg(127,5,13,E2,22); bridges(); B=S; S=L
assert (np.delete(S,np.s_[112:133],1)==np.delete(B,np.s_[112:133],1)).all()
P=[ # FAR MID LIT W1 W2 BAND RD E1 E2 E3 GLS GRN FARL SNW GL H1 H2 H3 HULL. day: pearl, glass and gold. sunset. night: dark bodies, everything trimmed in light
 [(40,70,100),(62,88,116),(236,240,238),(120,190,214),(166,218,228),(44,66,94),(255,70,60),(244,150,120),(120,226,222),(246,204,110),(134,176,196),(86,176,96),(58,92,122),(246,250,255),(74,112,140),(255,70,170),(60,236,250),(255,214,80),(250,250,246)],
 [(92,34,92),(44,20,62),(255,150,96),(255,214,120),(130,226,250),(30,14,46),(255,60,60),(255,60,156),(50,220,240),(255,184,60),(110,46,96),(50,120,80),(140,56,110),(236,180,206),(158,52,112),(255,60,170),(70,232,250),(255,210,80),(255,206,170)],
 [(32,18,62),(14,10,30),(70,46,116),(255,216,126),(120,226,250),(10,8,22),(255,50,60),(255,40,160),(30,225,250),(255,190,40),(30,20,58),(18,96,64),(48,26,86),(140,140,200),(74,20,92),(255,40,170),(40,230,255),(255,200,50),(150,150,190)]]
top=lambda A,x: np.nonzero(A[:,x])[0].max(); assert all(top(S,x)!=top(B,x) for x in range(112,133))          # bgn_snow tells the two passes apart by it
if __name__=='__main__': open('bg_neon.h','w').write(bake('bgn',S,B,112,21,P))
