# nv_mesh_gen.py: writes nv_mesh.h: the two tuner cars, the formula car, the airliner. corners (x along the car, nose +; y out; z up), panels of four corners, the side that faces out always runs the same way round on the screen
import numpy as np
# the body as slices from nose to tail: x, then y,z of the sill, the crease, the shoulder and the inner edge of the top
RING=[(114,(33,5),(37,15),(35,23),(13,25)),(86,(44,5),(48,20),(44,33),(16,33)),(50,(44,5),(48,22),(44,37),(26,37)),(16,(39,5),(41,21),(38,38),(33,39)),(-38,(40,5),(43,23),(40,40),(33,41)),(-68,(46,6),(51,24),(46,43),(30,43)),(-108,(41,10),(46,26),(41,43),(13,44))]
V=[]; P=[]   # corner: (x,y,z); panel: (corners, colour, both sides, wanted direction)
def c(x,y,z): V.append((x,y,z)); return len(V)-1
R=[[c(x,*p) for p in ps] for x,*ps in RING]; M=128
def quad(a,b,d,e,col,both,want): P.append(((a,b,d,e),col,both,want))
SK,ST,SI,GD,GL,LA,TL,TOP,BLK,CHR=2,3,4,6,7,8,9,1,13,14          # nibble colours (see v_race): skirt stripe side dark-glass glass lamp tail top black
n,t=R[0],R[-1]
s=[c(108,40,8),c(-106,42,10)]; quad(s[0],s[0]+M,s[1]+M,s[1],BLK,0,(0,0,1))          # the dark floor: shuts the gaps under the body
quad(n[0],n[0]+M,n[1]+M,n[1],SK,0,(1,0,.3)); quad(n[1],n[1]+M,n[2]+M,n[2],TOP,0,(1,0,.3))                       # nose
quad(t[0],t[0]+M,t[1]+M,t[1],BLK,0,(-1,0,.1)); quad(t[1],t[1]+M,t[2]+M,t[2],SI,0,(-1,0,.1))                     # tail: diffuser, panel
for i in range(6):
    a,b=R[i],R[i+1]
    for j,col in((0,SK),(1,SI),(2,TOP)): quad(a[j],b[j],b[j+1],a[j+1],col,1,(0,1,0) if j<2 else (0,.2,1))
for i in(0,1): a,b=R[i],R[i+1]; quad(a[3],b[3],b[3]+M,a[3]+M,ST,0,(0,0,1))
quad(R[5][3],t[3],t[3]+M,R[5][3]+M,ST,0,(0,0,1))
s=[c(121,30,2),c(121,30,6),c(84,50,2),c(84,50,6)]; quad(s[0],s[0]+M,s[1]+M,s[1],BLK,0,(1,0,.2)); quad(s[0],s[2],s[3],s[1],BLK,1,(0,1,0))          # splitter
s=[c(60,48,2),c(60,48,7),c(-54,48,2),c(-54,48,7)]; quad(s[0],s[2],s[3],s[1],BLK,1,(0,1,0))                          # side skirt blade
l=[c(115,16,17),c(113,36,16),c(104,37,27),c(108,17,25)]; quad(*l,LA,1,(1,0,.3))                                      # lamps
l=[c(-110,43,29),c(-110,15,29),c(-110,15,37),c(-110,43,38)]; quad(*l,TL,1,(-1,0,.1))
e=[c(-112,30,9),c(-112,20,9),c(-112,20,17),c(-112,30,17)]; quad(*e,CHR,1,(-1,0,.1))
NB=len(P)
# the cabin: this is where the two cars differ. windscreen foot, roof front, roof back, back window foot
A=[(38,34,37),(-6,28,60),(-40,27,61),(-86,33,43)]; B=[(44,35,37),(6,31,65),(-62,30,66),(-90,34,46)]
k=[c(*p) for p in A]; C0=k[0]
quad(k[0],k[0]+M,k[1]+M,k[1],GL,0,(1,0,.3)); quad(k[2],k[2]+M,k[3]+M,k[3],GD,0,(-1,0,.3)); quad(k[0],k[1],k[2],k[3],GD,1,(0,1,.2)); quad(k[1],k[1]+M,k[2]+M,k[2],TOP,0,(0,0,1))
p1=[(-18,37,38),(-24,37,38),(-26,29,60),(-20,29,60)]; p2=[(-26,37,39),(-33,37,39),(-28,31,65),(-21,31,65)]; q=[c(*p) for p in p1]; quad(*q,TOP,1,(0,1,.2)); WG=len(P)
# the wing. A: tall, on two legs, with end plates. B: a short lip at the back of the roof
wa=[(-80,44,66),(-106,44,71),(-78,46,60),(-78,46,70),(-110,46,62),(-110,46,79),(-88,26,40),(-88,26,67),(-97,26,40),(-97,26,69)]
wb=[(-56,31,67),(-82,33,69),(-62,31,62),(-62,31,67),(-82,33,64),(-82,33,69),(-84,20,48),(-84,20,48),(-84,20,48),(-84,20,48)]
g=[c(*p) for p in wa]; quad(g[6],g[7],g[9],g[8],BLK,1,(0,1,0)); quad(g[0],g[1],g[1]+M,g[0]+M,ST,0,(0,0,1)); quad(g[1],g[1]+M,g[0]+M,g[0],ST,0,(-.5,0,-1)); quad(g[2],g[3],g[5],g[4],SI,1,(0,1,0))
W2=B+p2+wb; assert len(V)-C0==len(W2)
j=lambda t:','.join('{'+','.join(map(str,r))+'}' for r in t); H=['/* made by nv_mesh_gen.py */']
def emit(n,V,P,more=[]):
    f=lambda i:np.array([V[i&127][0],V[i&127][1]*(-1 if i&M else 1),V[i&127][2]],float); out=[]
    for (q,col,both,want) in P:
        a=[f(i) for i in q]; m=np.cross(a[2]-a[0],a[3]-a[1])
        if m@np.array(want)<0: q=q[::-1]
        out.append((*q,col|both<<4))
    H.append(f'HI const s8 {n}_v[{len(V)+len(more)}][3]={{{j(V+more)}}};\nHI const u8 {n}_p[{len(out)}][5]={{{j(out)}}};\n#define {n.upper()}V {len(V)}\n#define {n.upper()}P {len(out)}'); print(n,len(V),'corners',len(out),'panels')
def loft(st,cols,top=TOP):          # slices along x, each a list of (y,z) from the bottom to the top
    R=[[c(x,*p) for p in ps] for x,*ps in st]
    for a,b in zip(R,R[1:]):
        for k,col in enumerate(cols): quad(a[k],b[k],b[k+1],a[k+1],col,1,(0,1,.2) if k<len(cols)-1 else (0,.3,1))
        if top: quad(a[-1],b[-1],b[-1]+M,a[-1]+M,top,0,(0,0,1))
    return R
emit('r',V,P,W2); H.append(f'#define RWG {WG}\n#define RCB {C0}')
# ---- the formula car
V=[]; P=[]
s=[c(60,39,4),c(-96,39,4)]; quad(s[0],s[0]+M,s[1]+M,s[1],BLK,0,(0,0,1))
s=[c(112,45,7),c(127,45,5),c(108,45,4),c(108,45,17),c(127,45,4),c(127,45,12)]; quad(s[0],s[1],s[1]+M,s[0]+M,ST,0,(0,0,1)); quad(s[2],s[3],s[5],s[4],SK,1,(0,1,0)); w=c(127,45,9); quad(s[1],w,w+M,s[1]+M,SK,0,(1,0,0))
R=loft([(119,(5,9),(8,13),(4,17)),(80,(9,9),(13,17),(6,24)),(45,(13,7),(20,19),(10,33)),(20,(33,5),(39,17),(12,33)),(-30,(33,5),(38,17),(10,36)),(-80,(13,7),(17,16),(6,31)),(-114,(7,11),(9,16),(4,22))],[SK,SI])
quad(R[0][0],R[0][0]+M,R[0][2]+M,R[0][2],ST,0,(1,0,0)); quad(R[-1][0],R[-1][0]+M,R[-1][2]+M,R[-1][2],TL,0,(-1,0,0))
s=[c(26,36,8),c(26,36,24),c(20,14,30),c(20,14,10)]; quad(*s,BLK,1,(1,0,.1))          # the mouths of the side pods
s=[c(40,8,34),c(8,8,34)]; quad(s[0],s[0]+M,s[1]+M,s[1],BLK,0,(0,0,1))               # cockpit
s=[c(6,5,34),c(3,5,55),c(-14,4,55),c(-88,2,30)]; quad(*s,SI,1,(0,1,0)); quad(s[1],s[1]+M,s[2]+M,s[2],TOP,0,(0,0,1)); quad(s[2],s[2]+M,s[3]+M,s[3],TOP,0,(-1,0,2)); quad(s[0],s[0]+M,s[1]+M,s[1],BLK,0,(1,0,0))
FW=len(P)
s=[c(-98,31,50),c(-122,31,57),c(-96,31,26),c(-96,31,54),c(-125,31,60),c(-125,31,26)]; quad(s[0],s[1],s[1]+M,s[0]+M,ST,0,(0,0,1)); quad(s[1],s[1]+M,s[0]+M,s[0],SK,0,(-.5,0,-1)); quad(s[2],s[3],s[4],s[5],SI,1,(0,1,0)); quad(s[3],s[4],s[5],s[2],SK,1,(0,-1,0))
emit('f',V,P); H.append(f'#define FWG {FW}')
# ---- the airliner. three groups: wing and engine, body with the tail, so that the far wing can go first and the near one last. nibbles: 1 white 2 belly 3 livery 4 lower side 5 its shade 6 cockpit 13 dark 10 engine
V=[]; P=[]
wq=[c(34,10,-7),c(-8,10,-8),c(-46,118,6),c(-34,118,6)]; quad(*wq,12,1,(0,0,1)); quad(*wq[::-1],2,1,(0,0,-1))
for x,y in((30,38),):
    e=[[c(X,y+o,z) for o,z in((-r,-19),(0,-19+r),(r,-19),(0,-19-r))] for X,r in((x+14,8),(x-6,9),(x-24,5))]
    for a,b in zip(e,e[1:]):
        for k in range(4): n=(k+1)%4; quad(a[k],a[n],b[n],b[k],(4,1,4,2)[k] if k!=0 else 5,1,((0,-1,1),(0,1,1),(0,1,-1),(0,-1,-1))[k])
    quad(*e[0],13,1,(1,0,0))
s=[c(24,38,-5),c(-6,38,-5),c(-6,38,-15),c(28,38,-12)]; quad(*s,2,1,(0,1,0)); quad(*s,5,1,(0,-1,0))          # the strut that holds the engine to the wing
AW=len(P)
C=lambda r,z:((0,z-r),(r*.7,z-r*.7),(r,z),(r*.7,z+r*.7),(0,z+r)); I=lambda ps:[(round(a),round(b)) for a,b in ps]
R=[[c(x,*p) for p in I(C(r,z))] for x,r,z in((126,3,-4),(117,9,-3),(100,15,0),(-55,15,0),(-95,10,5),(-127,3,10))]
for i,(a,b) in enumerate(zip(R,R[1:])):
    for k,col in enumerate((2,3 if i==9 else 4,1,1)): quad(a[k],b[k],b[k+1],a[k+1],3 if i>=3 and k==2 else col,1,(0,.5,-1) if k==0 else (0,1,-.3) if k==1 else (0,1,.3) if k==2 else (0,.5,1))
s=[c(114,8,3),c(103,13,4),c(103,9,11),c(111,7,8)]; quad(*s,6,1,(.3,1,.3))
s=[c(-88,1,12),c(-112,1,54),c(-127,1,54),c(-122,1,10)]; quad(*s,3,1,(0,1,0))
s=[c(-104,3,10),c(-120,3,10),c(-127,42,14),c(-118,42,14)]; quad(*s,1,1,(0,0,1)); quad(*s[::-1],2,1,(0,0,-1))
emit('a',V,P); H.append(f'#define AWG {AW}')
open('nv_mesh.h','w').write('\n'.join(H)+'\n')
