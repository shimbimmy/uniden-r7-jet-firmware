import math,random
from PIL import Image,ImageDraw,ImageFont
import h as M
c565=lambda c:((int(c[0])>>3)<<11)|((int(c[1])>>2)<<5)|(int(c[2])>>3)
h=[]; pal=[]; ix={}
def col(n,c): ix[n]=len(pal); pal.append(c565(c)); h.append(f"#define {n} {ix[n]}")
arr=lambda b:"{"+",".join(map(str,b))+"}"
for i in range(16): col(f"Y{i}",(0,0,0))                      # 0-15 live colours: sky, land, sun. filled in every frame
for i in range(26): col(f'BG{i}',(0,0,0))                      # the background's live colours, see bg.c
G=(60,255,130)
for n,c in dict(INK=(0,0,4),G1=(60,255,130),G2=(38,170,86),G3=(24,120,62),G4=(10,52,30),PAN=(0,8,6),WHT=(235,255,240),AM=(255,176,40),AMD=(120,74,14),RED=(255,36,30),RDD=(110,10,12),RD3=(52,6,10),CY=(110,220,255),CYD=(30,90,120),GRY=(140,150,150),OFF=(18,24,24),
 E1=(20,24,32),E2=(38,46,58),E3=(66,78,94),E4=(110,126,146),E5=(170,188,206),SIL=(18,52,38),
 F0=(255,250,225),F1=(255,214,110),F2=(255,150,40),F3=(214,70,20),F4=(110,24,14),F5=(44,12,12),B0=(190,225,255),B1=(90,150,255),B2=(36,64,170),
 RW=(16,20,26),RL=(255,190,80),CITY=(150,104,40),T0=(244,250,255),T1=(196,212,228),T2=(120,140,162),T3=(62,76,96),T4=(30,38,52),STEEL=(88,104,124)).items(): col(n,c)
for i,c in enumerate([G,G,(170,255,60),(230,230,40),(255,176,40),(255,120,30),(255,36,30),(255,36,30)]): col(f"Q{i}",c)
for i in range(8):
    c=[G,G,(170,255,60),(230,230,40),(255,176,40),(255,120,30),(255,36,30),(255,36,30)][i]; col(f"U{i}",tuple(min(255,v+70) for v in c))
col('CARG',(236,120,40)); col('CARG1',(176,60,22)); col('CARG2',(84,22,16)); col('CARC',(84,98,120)); col('CARC1',(44,54,70)); col('CARC2',(24,30,42)); col('PNK',(255,130,160)); col('PRP',(120,50,150)); col('SN1',(178,154,120)); col('SN2',(120,100,78)); col('SN3',(62,50,40)); col('SN4',(214,168,112)); col('NB0',(24, 14, 48)); col('NB1',(44, 24, 70)); col('NB2',(76, 44, 96)); col('NB3',(10, 20, 52)); col('NB4',(18, 36, 78)); col('NB5',(46, 64, 112))
col('XB',(60,255,130)); col('XD',(24,120,62))          # the green of X alerts and of SILENT: never the HUD's
for f in 'hole race fin sand herd light'.split():          # the colours of the five new visitors, one file each: NAME r g b
    for l in open(f'nv_{f}.col'):
        l=l.split('#')[0].split()
        if l: col(l[0],tuple(map(int,l[1:4])))
h.append("static const unsigned short pal[]="+arr(pal)+";\n#define PALN %d"%len(pal))
# --- sky through the day: 8 sky bands from the horizon up, ridge, ground, grid x2, haze, sun, cloud, star
N1=[(58, 32, 56),(42, 26, 56),(28, 20, 52),(20, 16, 45),(14, 12, 36),(9, 9, 28),(6, 6, 20),(3, 4, 14),(9,16,28),(3,9,10),(10,64,40),(16,96,56),(6,16,20),(226,226,200),(26,34,56),(150,170,205)]
N2=[(48, 34, 92),(36, 32, 84),(28, 28, 74),(21, 23, 62),(15, 17, 50),(11, 13, 40),(8, 9, 31),(5, 6, 23),(8,14,26),(3,8,10),(10,60,40),(16,92,56),(5,13,20),(230,230,205),(24,32,56),(170,190,220)]
SR=[(255,176,96),(240,120,84),(182,82,94),(114,62,104),(66,50,100),(38,40,86),(22,30,66),(13,21,48),(40,24,42),(13,12,18),(16,78,50),(24,112,68),(52,30,40),(255,232,160),(214,104,92),(110,110,150)]
DY=[(104,150,168),(74,124,156),(50,100,142),(36,80,126),(26,64,108),(19,52,92),(14,42,78),(10,33,66),(20,44,56),(8,24,24),(18,92,58),(34,132,80),(26,56,62),(255,250,214),(120,150,168),(40,80,110)]
SS=[(255,128,44),(244,78,50),(188,48,74),(118,38,86),(70,33,84),(40,29,72),(23,23,54),(14,16,40),(34,14,34),(11,8,14),(15,72,46),(22,104,62),(48,18,30),(255,206,120),(200,66,70),(100,96,140)]
HOT=[(140,36,20),(104,21,18),(84,16,17),(66,12,16),(52,10,16),(38,8,15),(22,6,14),(10,4,12),(30,6,10),(12,3,5),(90,14,14),(140,24,18),(26,6,8),(200,60,40),(70,14,18),(120,60,60)]
h.append("static const unsigned char keys[5][48]={"+",".join(arr([v for c in k for v in c]) for k in(N1,SR,DY,SS,HOT))+"};")
sb=[]
for d in range(72): sb.append(0 if d<3 else 1 if d<6 else 2 if d<9 else 3 if d<14 else 4 if d<20 else 5 if d<27 else 6 if d<36 else 7)
h.append("static const unsigned char band[72]="+arr(sb)+";")
nz=[sum(math.sin(2*math.pi*f*x/256+p)*a for f,p,a in((2,1,30),(5,2,17),(13,.4,8),(29,1.3,4))) for x in range(256)]; m=max(map(abs,nz)); h.append("static const signed char noise[256]="+arr(int(v/m*63) for v in nz)+";")
h.append("static const signed char sn[65]="+arr([round(127*math.sin(i*math.pi/32)) for i in range(65)])+";")
# --- glyphs
def pack(g,st):      # a glyph: bytes per row, rows kept, a bit per row that differs from the one above, the rows
    R=[tuple(g[i:i+st]) for i in range(0,len(g),st)]; u=max([j+1 for r in R for j,v in enumerate(r) if v]); m=[0]*((len(R)+7)//8); o=[]
    for i,r in enumerate(R):
        if i==0 or r!=R[i-1]: m[i>>3]|=1<<(i&7); o+=r[:u]
    return [u,len(o)//u]+m+o
def bits(im): return [sum((1 if x+j<im.width and im.getpixel((x+j,y)) else 0)<<(7-j) for j in range(8)) for y in range(im.height) for x in range(0,im.width,8)]
def glyph(ch,hh,sq=1.0,font='DejaVuSansCondensed-Bold.ttf',w=None,slant=0,st=0):
    f=ImageFont.truetype('../fonts/'+font,200); ref=f.getbbox('8',stroke_width=st); k=hh/(ref[3]-ref[1]); b=f.getbbox(ch,stroke_width=st)
    L=Image.new('L',(b[2]-b[0],b[3]-b[1])); ImageDraw.Draw(L).text((-b[0],-b[1]),ch,font=f,fill=255,stroke_width=st)
    if slant: s=int(slant*L.height/hh); L=L.transform((L.width+s,L.height),Image.AFFINE,(1,s/L.height,-s,0,1,0))
    ww=max(1,round(L.width*k*sq)); HH=min(hh,round((b[3]-b[1])*k)); L=L.resize((ww,HH),Image.LANCZOS).point(lambda v:255*(v>120)); K=Image.new('L',(w or ww,hh),0); K.paste(L,(0,hh-HH)); return K
def font(name,chs,hh,sq,**kw):
    gs=[glyph(c,hh,.72 if c=='W' else sq,**kw) for c in chs]; W=max(g.width for g in gs); st=(W+7)//8; o=[]
    for g in gs: K=Image.new('L',(W,hh),0); K.paste(g,((W-g.width)//2 if chs[0]=='0' else 0,0)); o.append(bits(K))
    h.append(f"#define {name}_W {W}\n#define {name}_H {hh}\n#define {name}_S {st}\nstatic const unsigned char {name}[]="+arr([v for x in o for v in pack(x,st)])+";"); return W
font('n25','0123456789',25,1.0); h.append('#define n25c_W 15'); font('n18','0123456789',18,.82); font('n11','0123456789',11,.95); font('l22','KaX',22,1.0); font('nesw','NESW',25,1.0)
def pl(ps):
    im=Image.new('L',(20,31),0); d=ImageDraw.Draw(im)
    for v,p in ps: d.polygon(p,fill=255*v)
    return im
LS=[pl([(1,[(0,0),(6,0),(6,24),(19,24),(19,30),(0,30)])]),
 pl([(1,[(5,0),(14,0),(19,6),(19,30),(13,30),(13,21),(6,21),(6,30),(0,30),(0,6)]),(0,[(7,8),(8,6),(11,6),(12,8),(12,15),(7,15)])]),
 pl([(1,[(4,0),(19,0),(16,6),(6,6),(6,12),(15,12),(19,16),(19,26),(15,30),(0,30),(3,24),(13,24),(13,18),(4,18),(0,14),(0,4)])]),
 pl([(1,[(0,0),(19,0),(16,6),(6,6),(6,12),(15,12),(15,18),(6,18),(6,24),(19,24),(16,30),(0,30)])]),
 pl([(1,[(0,0),(15,0),(19,4),(19,15),(15,19),(19,30),(13,30),(9,19),(6,19),(6,30),(0,30)]),(0,[(7,6),(12,6),(12,13),(7,13)])])]
h.append("#define las_W 20\n#define las_H 31\n#define las_S 3\nstatic const unsigned char las[]="+arr([v for x in LS for v in pack(bits(x),3)])+";")
R=''.join('-./0123456789:')+'ABCDEFGHIJKLMNOPQRSTUVWXYZ'
t=[]
for o in range(45,91):
    g=['1']*5+['0','1'] if o==59 else M.F5.get(chr(o)); t.append([len(g[0]) if g else 3]+[int(r,2)<<(8-len(r)) for r in g] if g else [3]+[0]*7)
# five bytes a letter: seven rows of five dots, then the width
def t5(q): v=sum((r>>3)<<(35-5*i) for i,r in enumerate(q[1:]))|q[0]; return list(v.to_bytes(5,"big"))
h.append("static const unsigned char tiny[46][5]={"+",".join(arr(t5(x)) for x in t)+"};")
# title: heavy, slanted, with a clean stencil cut
from shapely.geometry import Polygon
FX={'S':([(2,0),(13,0),(13,3),(3,3),(3,5),(11,5),(13,7),(13,11),(11,13),(0,13),(0,10),(10,10),(10,8),(2,8),(0,6),(0,2)],None,13),'H':([(0,0),(3,0),(3,5),(10,5),(10,0),(13,0),(13,13),(10,13),(10,8),(3,8),(3,13),(0,13)],None,13),'I':([(0,0),(3,0),(3,13),(0,13)],None,3),
'M':([(0,13),(0,0),(3.2,0),(7.5,6),(11.8,0),(15,0),(15,13),(12,13),(12,5),(7.5,11),(3,5),(3,13)],None,15),'R':([(0,0),(11,0),(13,2),(13,6.6),(11.2,8.4),(13.4,13),(9.8,13),(7.6,8.5),(3,8.5),(3,13),(0,13)],[(3,3),(10,3),(10,5.5),(3,5.5)],13.2),
'A':([(0,13),(5.1,0),(8.9,0),(14,13),(10.6,13),(7,3.4),(3.4,13)],None,14),'D':([(0,0),(10,0),(13,3),(13,10),(10,13),(0,13)],[(3,3),(8.8,3),(10,4.2),(10,8.8),(8.8,10),(3,10)],13)}
ltr=[]; lo=[]; q4=lambda v:max(0,min(255,round((v+.5)*16)))
for k_ in 'SHIMRAD':
    p_=list(Polygon(FX[k_][0]).buffer(.42,join_style=2,mitre_limit=1.6).exterior.coords)[:-1]; lo.append(len(ltr)); ltr+=[len(p_)]+[q4(v) for q in p_ for v in q]
    if FX[k_][1]: ltr+=[len(FX[k_][1])]+[q4(v) for q in FX[k_][1] for v in q]
    ltr.append(0)
assert len(ltr)<=360; ltr+=[0]*(360-len(ltr)); lo+=[lo[0]]*2          # room for any nine letters (the installer)
W_='SHIMRADAR'; gap=4.4; x_=-(sum(FX[c][2]+gap for c in W_)-gap)/2; lx=[]
for c in W_: lx.append(round(x_+88)-88); x_+=FX[c][2]+gap
open('boom.h','w').write('#define NPAL %d     /* every colour in pal[]. too few gave red clouds in v203 to v205 */\n'%len(pal)+'static const u8 ltr[] __attribute__((section(".rx1")))='+arr(ltr)+';\nstatic const u16 lo[9]='+arr(lo)+';\nstatic const s8 lx[9]='+arr(lx)+';\nstatic const u8 wd[9]='+arr(['SHIMRAD'.index(c) for c in W_])+';\n'); print('letters',len(ltr))
# --- aircraft. same shapes as the concept, plus my own jet from behind and from the side
D={M.D1:'E1',M.D2:'E2',M.D3:'E3',M.D4:'E4',M.D5:'E5',M.RD:'RED',M.RDD:'RDD',M.AM:'AM',M.AMD:'AMD',M.WH:'WHT'}
J=dict(M.JET); D1,D2,D3,D4,D5=M.D1,M.D2,M.D3,M.D4,M.D5
sw=lambda x:x if abs(x)<30 else (30+(abs(x)-30)*.36)*(1 if x>0 else -1)
def bake(polys,xf=True): return [(D.get(c,c),m,[((sw(x) if xf else x),(y*1.12+3 if xf else y)) for x,y in p]) for c,m,p in polys]
REAR=[('E2',1,[(16,2),(58,12),(58,15),(18,12)]),('E4',1,[(16,2),(58,12),(58,13),(18,5)]),('E3',1,[(14,-6),(27,-34),(33,-34),(27,2)]),('E5',1,[(27,-34),(33,-34),(31,-26),(29,-27)]),('E2',1,[(14,8),(38,18),(38,20),(14,14)]),
 ('E3',0,[(-26,0),(-16,-10),(16,-10),(26,0),(22,14),(-22,14)]),('E4',0,[(-20,-6),(-14,-10),(14,-10),(20,-6)]),('E2',0,[(-6,-10),(-3,-17),(3,-17),(6,-10)]),('E1',1,[(3,-2),(8,-7),(17,-7),(22,-2),(22,7),(17,12),(8,12),(3,7)]),('E5',1,[(3,-2),(8,-7),(17,-7),(16,-5),(9,-5),(5,-1)])]
import models as MD
B2=[('E2',1,[(0,16),(60,-6),(57,-10),(36,0),(22,-9),(11,-2),(0,-8)]),('E4',1,[(0,17),(60,-6),(59,-7.3),(0,15.3)]),('E1',0,[(-11,7),(0,12),(11,7),(9,-1),(0,-6),(-9,-1)]),('E3',1,[(14,6),(20,4),(18,-3),(14,-2)])]
TOP=[('E2',1,[(7,-14),(32,0),(32,5),(7,6)]),('E4',1,[(7,-17),(32,-2),(32,0),(7,-13)]),
 ('E3',0,[(-8,4),(-8,-14),(-4,-28),(0,-38),(4,-28),(8,-14),(8,4)]),('E4',0,[(-4,-28),(0,-38),(4,-28),(3,-27),(0,-34),(-3,-27)]),('E1',0,[(-3,-16),(0,-31),(3,-16),(0,-12)]),('AM',0,[(-2,-21),(0,-28),(1,-20)])]          # the top of a jet, tail at 0, nose up. lies under the back view
A=[MD.KA,MD.K,MD.X,MD.KAR,MD.KR,MD.XR,REAR,B2,TOP]
cl=lambda v:max(-127,min(127,round(v*2)))
jw=0
for i,P in enumerate(A):
    if i<6: jw=max(jw,sum((1+(m!=0))*(3+3*len(p)) for c,m,p in P))
    b=[]
    for c,m,p in P:          # colour, then bit 7: mirrored too, bits 4-6: which corner is furthest from the first, bits 0-3: corners. the first is the highest or the lowest, so jet() can skip a shape without looking at the rest
        q=[(cl(x),cl(y)) for x,y in p]; ys=[y for _,y in q]; n=len(q); k=ys.index(max(ys)); l=ys.index(min(ys)); d=(l-k)%n
        if d>7: k,d=l,n-d
        assert d<8 and n<13 and max(abs(x) for x,_ in q)<=120 and max(map(abs,ys))<=76; b+=[ix[c],m<<7|d<<4|n]+[v&255 for xy in q[k:]+q[:k] for v in xy]
    h.append(f"static const unsigned char jp{i}[]"+(" __attribute__((section(\".%s\")))"%{0:'rx9',2:'rxb',3:'rxa',7:'rxe'}[i] if i in(0,2,3,7) else "")+"="+arr(b+[0,0])+";")
h.append("#define JETW %d          /* numbers a jet needs in the big memory, both sides, see jprep() */"%jw); h.append("static const unsigned char*const jets[9]={jp0,jp1,jp2,jp3,jp4,jp5,jp6,jp7,jp8};")
# --- sunrise / sunset for the place in place.py, minutes after midnight standard time, every 10 days
from place import LAT,LON,ZONE
h.append("#define TZMIN %d          /* minutes from UTC to the local standard time */"%(round(ZONE*60)%1440))
def sun(n,lat=LAT,lon=LON):
    B=2*math.pi*(n-81)/365; eot=9.87*math.sin(2*B)-7.53*math.cos(B)-1.5*math.sin(B); de=math.radians(23.45)*math.sin(2*math.pi*(284+n)/365); la=math.radians(lat)
    ha=math.degrees(math.acos((math.sin(math.radians(-.833))-math.sin(la)*math.sin(de))/(math.cos(la)*math.cos(de))))*4; noon=720-4*(lon-15*ZONE)-eot; return round(noon-ha),round(noon+ha)
T=[sun(1+10*k) for k in range(38)]; h.append("static const unsigned char sunt[38][2]={"+",".join(arr([max(0,min(255,v)) for v in((x+y)//2-700,(y-x)//2-260)]) for x,y in T)+"};")
for d_,n_ in((356,'Dec 22'),(172,'Jun 21'),(80,'Mar 21')): r_=sun(d_); print(n_,'sunrise %d:%02d sunset %d:%02d (standard time)'%(r_[0]//60,r_[0]%60,r_[1]//60,r_[1]%60))

SP=dict(
cowW=["W............","W........WWW.","WWWW..WWWWWW.",".WW...WWWWW..",".WWWWWWWWW...",".WWW.WWWW....",".W.W...W.W...",".W.W...W.W..."],
cowK=["..........K..","..........K..","....KK....K..","...KKK.......",".............","....K........",".............","............."],
cowL=["W............","W........WWW.","WWWW..WWWWWW.",".WW...WWWWW..",".WWWWWWWWW...",".WWW.WWWW....","W..W..W...W..",".............  "[:13]],
foot=["...KKK...","..KKKKK..","..KKKKK..",".KKKKKKK.","KKKKKKKKK","KKKKKKKKK","KK.KKKKKK","KK.KKKK.K","K..KKKK.K","...KKKKK.","..KKK.KKK",".KKK...KK",".KK....KK","KKK...KK."],
fooT=["...KKK...","..KKKKK..","..KKKKK..",".KKKKKK..",".KKKKKKK.",".KKKKKKK.",".KKKKKKK.",".KKKKKKK.","..KKKKK..","..KKKK...","..KKKK...","...KKKK..","...KK.K..","..KKKK..."],
drgA=[".............KK................","............KKKK...............","...........KKKKKK..............","..........KKKKKKKK.............",".KK......KKKKKKKKKK............","KKKKK...KKKKKKKKKKKK...........","KKKKKKKKKKKK..KK..KKK........KK",".KK.KKKKKKKKKKKK....KK......KK.","......KKKKKKKKKKKKKKK......KKK.","........KKKKKKKKKKKKKKKKKKKKK..","..........KK...KK...KKKKKKK....","...........K....K.............."],
drgB=["...............................","...............................","...............................","...............................",".KK............................","KKKKK..........................","KKKKKKKKKKKKKKKKK............KK",".KK.KKKKKKKKKKKKKKKKK.......KK.","......KKKKKKKKKKKKKKKKK....KKK.","........KKKKKKKKKKKKKKKKKKKKK..",".........KKKKKKKKKK.KKKKKKK....","..........KKKKKKKK............."],
war=["......KKK........K",".....KKKKK......KK","..KKKKKKKKKKK..KKK",".KKKKKKKKKKKKKKKKK",".KKKKKKKKKKKKKKKK.","..KKKKKKKKKK......","....KKKKKK........"],
helo=["..........KKK..............","......KKKKKKKKKK..........K","....KKKKKKKKKKKKK........KK","..KKKKKKKKKKKKKKKKKKKKKKKKK","KKKKKKKKKKKKKKKKKKKKKKKKK..","KKKKKKKKKKKKKKKK...........",".K.KKKKKKKKKKK.............","......K...KKKKK............",".....KKK..KKKKK............"])
SP.update(
f1R=["...............................","...R....RRRR...................","KRRR..RRRRRR.R.................",".RRRRRRRRRRRRRRRR..............","....RRRRRRRRRRRRRRRRR..........",".....RRRRRRRRRRRRRRRRR.........","....................RR.....RRR.","..............................."],
f1K=["KKKK......KK...................","K...........WWK................","K...........WW.................","...............................",".KKK...................KKK.....","KKKKK.................KKKKK....","KKKKKKKKKKKKKKKKKKKK..KKKKK..KK",".KKK...................KKK..KKK"],
car=["......WWWWWWWWW.........","....WW...W....WW........",".WWWWWWWWWWWWWWWWWWWWW..","WWWWWWWWWWWWWWWWWWWWWWWW","WWWWWWWWWWWWWWWWWWWWWWWW","WW.....WWWWWWWWW.....WWW","WW.....WWWWWWWWW.....WW."],
carK=["........................","......KKK.KKKK..........","........................","........................","...KKK...........KKK....","..KKKKK.........KKKKK...","..KKKKK.........KKKKK...","...KKK...........KKK...."],
wolf=["..........K....",".........KK....","........KKK....","....K..KKKK....","....KKKKKK.....",".....KKKKK.....",".....KKKKK.....","....KKKKKK.....","...KKKKKKK.....","...KKKKKKKK....","..KKKKKKKKK....","..KKKKKK.KK....","K.KKKKK..KK....","KKKKKKK..KK....",".KKKKKKK.KKK..."])
def spb(r,ch=None): return [sum((x<len(q) and q[x]!='.')<<(15-x) for x in range(16)) for q in r],[sum((x<len(q) and q[x]!='.')<<(31-x) for x in range(31)) for q in r]
SEC=dict(f1R='rxd',f1K='rxd',car='rxb',carK='rxd',wolf='rxc')
SP.update(
trk=["...........WWWWWWW......","...........W..WW..W.....","W..........W..WW...W....","WWWWWWWWWWWWWWWWWWWWWWW.","WWWWWWWWWWWWWWWWWWWWWWWW","WW.....WWWWWWWWW.....WWW","WW.....WWWWWWWWW.....WW."],
apch=["..........KKKKK..........KK","..........................K","....KKKKKKKKKKKK.........KK","..KKKKKKKKKKKKKKKKKKKKKKKKK","KKKKKKKKKKKKKKKKKKKKKK.....","KKKKKKKKKKKKKKK............","..KK...KKKKKKK.............",".KK....K..K................","......KKK................K."],
line=["KK.........................","KKK........................","KKKKKKKKKKKKKKKKKKKKKKK....",".KKKKKKKKKKKKKKKKKKKKKKKKK.","...KKKKKKKKKKKKKKKKKKKKKK..","..........KKKKK............","........KKKK..............."])
for n,r in SP.items():
    S_=' __attribute__((section(".%s")))'%SEC[n] if n in SEC else ''
    w=max(len(q.rstrip()) for q in r); assert w<=31
    if w>16: h.append("static const unsigned int s_%s[%d]%s={"%(n,len(r),S_)+",".join(map(str,spb(r)[1]))+"};")
    else: h.append("static const unsigned short s_%s[%d]%s={"%(n,len(r),S_)+",".join(map(str,spb(r)[0]))+"};")
open('assets.h','w').write("\n".join(h)); print(sum(len(x) for x in h),'chars',len(pal),'colours')
