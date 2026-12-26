# bg_mountains.py: makes bg_mountains.h, the mountains on the horizon (see bg.c, bgbake.py). python3 bg_mountains.py
# S is the approved strip, dot for dot. B: every second time round, two ordinary peaks stand in the big one's place, on its own two feet, so nothing shows at the edges
import math, numpy as np
from bgbake import bake
FAR,FARL,MID,LIT,DRK,PINE,PINL,SNW,MST,WTR,LMP,SMK,ICE,FOAM,GLOW=range(1,16)
def wave(n,seed): v=np.random.RandomState(seed).rand(n); return lambda x:(lambda i,f:v[i%n]*(1-f)+v[(i+1)%n]*f)(int(x*n/256),x*n/256%1)
f1,f2=wave(11,3),wave(29,4)
def peak(S,x,h,wl,wr,seed,ice=0):
    k=np.random.RandomState(seed); jl,jr=k.rand(40),k.rand(40)
    for q in range(h):
        f=1-q/h; a=x-wl*f**1.15-(jl[q//2]-.5)*2.2*f**.4; b=x+wr*f**1.15+(jr[q//2]-.5)*2.2*f**.4; ridge=x+math.sin(q*.75+seed)*1.5*f+(wr-wl)*.12*f
        for X in range(int(round(a)),int(round(b))+1):
            u=X-ridge
            if u<0: c=MID if X-a>3 and (u-q*1.2+seed*2)%9<2.4 else LIT
            else: c=DRK if (u-q*.8+seed)%8<3.2 or (u<1.1 and q<h-1) else MID
            if ice and q>h-ice-(X*5%3): c=ICE if u<0 else SNW
            S[q,X%256]=c
def strip():
    S=np.zeros((24,256),np.uint8)
    for X in range(256):          # the far ridge
        h=int(5+7*f1(X)+3*f2(X))
        for q in range(h): S[q,X]=FARL if q==h-1 else FAR
    for p in((14,9,13,16,1),(40,13,17,14,2),(66,8,11,14,3),(88,12,13,17,4),(168,11,16,13,6),(192,14,17,18,7),(222,9,14,12,8),(243,12,12,15,9)): peak(S,*p)
    peak(S,128,19,25,24,5,4)      # the big one
    return S
S=strip(); LM,LN=119,23
for X in range(256):          # forest along the foot
    h=1+int(3.4*f2(X*3+40)*f1(X+90)*1.5)
    for q in range(max(1,h+(X%3==1))): S[q,X]=PINL if X%3==0 and q==h-1 else PINE
# B: from its own sunny foot (up to column 118) a lower peak, a gap, a small peak, then its own shady foot (from 142). all of it columns that are in the strip already, chosen by trying every way
# to put them together and taking the one with the fewest dots that break off: it looks grown, and costs no dots
B=S.copy(); B[:,LM:LM+LN]=S[:,[*range(38,46),*range(173,184),*range(220,224)]]
# LMP by day is the cabin's own dark: the window only lights up at dusk. GLOW: the light round it, by day the forest's own green. FOAM: the waterfall's second shade
P=[{FAR:(50,84,108),FARL:(68,104,126),MID:(66,84,98),LIT:(134,144,142),DRK:(40,54,70),PINE:(18,52,46),PINL:(38,84,62),SNW:(176,196,216),MST:(108,142,160),WTR:(190,226,240),LMP:(40,54,70),SMK:(120,140,150),ICE:(236,244,250),FOAM:(236,244,250),GLOW:(18,52,46)},
   {FAR:(84,38,78),FARL:(130,56,86),MID:(72,38,62),LIT:(236,120,80),DRK:(40,20,44),PINE:(26,16,32),PINL:(76,34,48),SNW:(170,110,150),MST:(170,72,96),WTR:(255,190,160),LMP:(255,206,110),SMK:(120,70,90),ICE:(255,196,160),FOAM:(255,196,160),GLOW:(255,206,110)},
   {FAR:(18,20,42),FARL:(28,32,60),MID:(22,28,44),LIT:(58,70,100),DRK:(10,12,24),PINE:(4,14,16),PINL:(12,28,30),SNW:(74,88,126),MST:(34,42,70),WTR:(110,136,180),LMP:(255,200,100),SMK:(50,56,78),ICE:(140,156,196),FOAM:(74,88,126),GLOW:(255,200,100)}]
if __name__=='__main__': open('bg_mountains.h','w').write(bake('bgm',S,B,LM,LN,[[p[n] for n in range(1,16)] for p in P]))
