# bg_volcano.py: the still part of the volcano: kind 3 of the kit's backgrounds.c in Python, dot for dot. usage, from theme/: python3 bg_volcano.py   writes bg_volcano.h (colours: bg_colours.py, noise: bg_noise.h)
# strip: 1 far, 2 mid, 3 lit, 4 snow, 5 the crater, white-hot. only for what moves: 6 orange lava, 7 red, 8 glow, 9 dim glow, 10 and 11 smoke
import sys,re; sys.dont_write_bytecode=True
import numpy as np; from bg_colours import P; from bgbake import bake
noise=[int(v) for v in re.search(r'noise\[256\]=\{([^}]*)',open('bg_noise.h').read()).group(1).split(',') if v.strip()]
U=0xffffffff; hs=lambda n:((n*0x9E3779B1)&U)>>24
def h2(a,b): n=(a*73+b*151)&U; n^=n>>3; return hs(n*n+a)
def tri(a,p): a%=p; return a if a*2<p else p-a
FAR,MID,LIT=1,2,3
def cone(X): c=X-120; a=abs(c); h=20+(a>>1)-(a<2) if a<4 else 840//(a+31)-5; return h+(noise[X*5&255]>>5)
def foot(X): return 4+tri(X,23)//3+tri(X+9,37)//5
def dot(X,q,peak):
    h=cone(X) if peak else 0; k=foot(X); c=X-120
    if q<k and (q>=h or q<k-2):
        s=(X+q)%23*2<23; v=h2((X+q)>>1,q>>1); r=MID if s else LIT
        if v>190: r=FAR if s else MID
        if q>=k-1 and not s and v<150: r=LIT
        return r
    if q<h and q>=h-2 and abs(c)<5: return 5
    if q<h: return (MID if c<0 else FAR) if h2((c*3+q*4)>>4,q>>2)>165 else LIT if c<0 else MID
    return 0
S=np.array([[dot(X,q,1) for X in range(256)] for q in range(32)]); B=np.array([[dot(X,q,0) for X in range(256)] for q in range(32)])
def alike(S,room):          # columns share their bytes until all dots fit in room bytes: a column takes the dots of a kept one (or of a part of it) that differ least, never more than one shade each. outline and crater stay
    H=[int(np.nonzero(S[:,x])[0].max())+1 for x in range(256)]; c=[S[:H[x],x] for x in range(256)]; far=9999
    def cost(a,b):          # a drawn with the dots of b
        n=len(a); best=(far,None)
        for i in range(0,len(b)-n+1,2):
            e=b[i:i+n]
            if (n&1 and i+n<len(b)) or abs(a-e).max()>1 or ((a!=e)&((a>3)|(e>3))).any(): continue
            m=int((a!=e).sum())
            if m*m<best[0]: best=(m*m,e)
        return best
    C=np.array([[cost(c[a],c[b])[0] if H[a]<=H[b] else far for b in range(256)] for a in range(256)]); keep=list(range(256)); size=lambda k:(H[k]+1)//2
    for n in range(256):          # drop the column that costs least for the bytes it frees
        if sum(map(size,keep))<=room: break
        P=np.sort(C[:,keep],1); near=np.array(keep)[C[:,keep].argmin(1)]; f=lambda k:((P[near==k,1]-P[near==k,0]).sum()/size(k),k); keep.remove(min(keep,key=f))
    T=S.copy()
    for a in range(256): T[:H[a],a]=cost(c[a],c[keep[int(C[a,keep].argmin())]])[1]
    return T
R=S; S=alike(S,185)
LM,LN=90,57          # the narrowest window that leaves no step at its edges
B=S.copy(); B[:,LM:LM+LN]=S[:,LM-69:LM+LN-69]          # the other pass: foothills from 69 columns (three folds of rock) further left, so the folds run on and the dots are there already
if __name__=='__main__':
    N=[0,1,2,7,3,4,6,8,9,10,11]; pal=[[p[n] for n in N] for p in P[3]]
    open('bg_volcano.h','w').write(bake('bgv',S,B,LM,LN,pal))
    d=[X for X in range(256) if (S[:,X]!=B[:,X]).any()]; print('columns where the cone shows:',d); print('dots a shade off:',int((R!=S).sum()),'of',int((R>0).sum())); print('left alone outside the window:',[(X,cone(X),foot(X)) for X in d if not LM<=X<LM+LN])
