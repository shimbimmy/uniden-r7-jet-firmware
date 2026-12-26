import math,random,re,sys
from PIL import Image,ImageDraw,ImageFont
W,H=176,60
G=(60,255,130);GD=(24,120,62);GDD=(10,52,30);WH=(235,255,240);AM=(255,176,40);AMD=(120,74,14);RD=(255,36,30);RDD=(110,10,12);CY=(110,220,255);CYD=(30,90,120)
F5={}
def _f():
    rows={'A':"01110 10001 10001 11111 10001 10001 10001",'B':"11110 10001 10001 11110 10001 10001 11110",'C':"01111 10000 10000 10000 10000 10000 01111",'D':"11110 10001 10001 10001 10001 10001 11110",'E':"11111 10000 10000 11110 10000 10000 11111",'F':"11111 10000 10000 11110 10000 10000 10000",'G':"01111 10000 10000 10011 10001 10001 01111",'H':"10001 10001 10001 11111 10001 10001 10001",'I':"111 010 010 010 010 010 111",'J':"00111 00010 00010 00010 00010 10010 01100",'K':"10001 10010 10100 11000 10100 10010 10001",'L':"10000 10000 10000 10000 10000 10000 11111",'M':"10001 11011 10101 10101 10001 10001 10001",'N':"10001 11001 10101 10101 10011 10001 10001",'O':"01110 10001 10001 10001 10001 10001 01110",'P':"11110 10001 10001 11110 10000 10000 10000",'Q':"01110 10001 10001 10001 10101 10010 01101",'R':"11110 10001 10001 11110 10100 10010 10001",'S':"01111 10000 10000 01110 00001 00001 11110",'T':"11111 00100 00100 00100 00100 00100 00100",'U':"10001 10001 10001 10001 10001 10001 01110",'V':"10001 10001 10001 10001 10001 01010 00100",'W':"10001 10001 10001 10101 10101 11011 10001",'X':"10001 10001 01010 00100 01010 10001 10001",'Y':"10001 10001 01010 00100 00100 00100 00100",'Z':"11111 00001 00010 00100 01000 10000 11111",
    '0':"01110 10001 10001 10001 10001 10001 01110",'1':"010 110 010 010 010 010 111",'2':"01110 10001 00001 00110 01000 10000 11111",'3':"11110 00001 00001 01110 00001 00001 11110",'4':"00010 00110 01010 10010 11111 00010 00010",'5':"11111 10000 11110 00001 00001 10001 01110",'6':"01110 10000 10000 11110 10001 10001 01110",'7':"11111 00001 00010 00010 00100 00100 00100",'8':"01110 10001 10001 01110 10001 10001 01110",'9':"01110 10001 10001 01111 00001 00001 01110",':':"0 1 0 0 0 1 0".replace(' ',' '),'.':"0 0 0 0 0 0 1",'-':"000 000 000 111 000 000 000",' ':"000 000 000 000 000 000 000",'/':"00001 00010 00010 00100 01000 01000 10000"}
    for k,v in rows.items(): F5[k]=v.split()
_f()
def tw(s): return sum(len(F5[c][0])+1 for c in s)-1
def text(im,x,y,s,c,sh=(0,0,0)):  # sh=None: no outline
    p=im.load()
    for ps in ((1,sh),(0,c)):
        X=x
        for ch in s:
            g=F5[ch]
            for j,r in enumerate(g):
                for i,b in enumerate(r):
                    if b=='1':
                        for dx,dy in (((-1,0),(1,0),(0,1),(0,-1)) if ps[0] else ((0,0),)):
                            a,q=X+i+dx,y+j+dy
                            if 0<=a<W and 0<=q<H and ps[1] is not None: p[a,q]=ps[1]
            X+=len(g[0])+1
def tc(im,cx,y,s,c): text(im,cx-tw(s)//2,y,s,c)
_fc={}
def big(im,x,y,s,h,c,out=(0,0,0),track=0,sq=1.0,font='DejaVuSansCondensed-Bold.ttf'):
    key=(s,h,font,track,sq)
    if key not in _fc:
        gs=[]; f=ImageFont.truetype('../fonts/'+font,200); ref=f.getbbox('8'); k=h/(ref[3]-ref[1])
        for ch in s:
            b=f.getbbox(ch); 
            if ch=='.': m=Image.new('L',(3,h),0); ImageDraw.Draw(m).rectangle([0,h-3,2,h-1],fill=255); gs.append(m); continue
            w=max(1,round((b[2]-b[0])*k*sq)); hh=round((b[3]-b[1])*k); L=Image.new('L',(b[2]-b[0],b[3]-b[1])); ImageDraw.Draw(L).text((-b[0],-b[1]),ch,font=f,fill=255); L=L.resize((w,hh),Image.LANCZOS).point(lambda v:255*(v>120)); m=Image.new('L',(w,h),0); m.paste(L,(0,h-hh)); gs.append(m)
        _fc[key]=gs
    X=x
    for m in _fc[key]:
        for dx,dy in((-1,0),(1,0),(0,-1),(0,1)): im.paste(out,(X+dx,y+dy),m)
        im.paste(c,(X,y),m); X+=m.width+1+track
    return X
random.seed(4); STAR=[(random.randrange(W),random.randrange(34),random.choice([(70,90,120),(40,56,84),(110,130,160)])) for _ in range(46)]
MT=[sum(math.sin(x*f+p)*a for f,p,a in((.05,1,3.2),(.13,2,1.7),(.31,.4,.8))) for x in range(1200)]
def world(t,spd,roll=0,pitch=0,hot=0):
    im=Image.new('RGB',(W,H)); p=im.load(); tr=math.tan(roll); scroll=t*spd/67.
    sky=[(4,8,22),(7,14,34),(12,22,48),(24,34,64),(52,46,72),(92,58,66)] if not hot else [(10,4,12),(22,6,14),(40,8,16),(66,12,16),(100,20,18),(140,36,20)]
    for x in range(W):
        hy=37+pitch+(x-88)*tr
        for y in range(H):
            d=hy-y
            if d>=0: k=5-min(5,int(d/ (3 if d<9 else 7))+ (0 if d<9 else 1)); 
            else: k=-1
            if k>=0: 
                k2=max(0,min(5,k)); 
                if (x+y)%2 and d%7>5 and k2>0: k2-=1
                p[x,y]=sky[k2]
            else: p[x,y]=(3,9,10) if not hot else (12,3,5)
    for sx,sy,c in STAR:
        if sy<30+pitch: p[sx,sy]=c if not hot else (120,70,60)
    d=ImageDraw.Draw(im)
    for x in range(W):                                                   # far ridge
        hy=37+pitch+(x-88)*tr; h=4+MT[int(x+scroll*.25)%1200]*.9
        if h>0: d.line([(x,hy-h),(x,hy)],fill=(9,16,28) if not hot else (30,6,10))
    gc=(10,64,40) if not hot else (90,14,14); gc2=(16,96,56) if not hot else (140,24,18)
    for k in range(-9,10):                                              # ground grid, rushing at you
        x0=88+k*7; x1=88+k*62; d.line([(x0,37+pitch+(x0-88)*tr),(x1,H+14+(x1-88)*tr*.3)],fill=gc)
    for k in range(7):
        z=((k-(scroll*.09)%1)+.25); 
        if z<=.05: continue
        yy=37+pitch+15/z*.9
        if yy<H+20: d.line([(0,yy-88*tr),(W,yy+88*tr)],fill=gc2 if z<1.5 else gc)
    return im
def dim(c,k): return tuple(int(v*k) for v in c)
S7={'0':'abcdef'}
def speedbox(im,t,v,c=G,small=False):
    d=ImageDraw.Draw(im); s=str(v)
    if small:
        d.rectangle([2,44,26 if v<100 else 34,58],fill=(0,8,6),outline=dim(c,.5)); big(im,5,46,s,11,c); return
    d.rectangle([0,11,8,49],fill=(0,6,5))
    for k in range(-3,4):                                                # moving tape
        y=30+k*7+int((v*7/2+ t*.0)%7)
        if 12<=y<=48: d.line([(0,y),(3 if k%2 else 6,y)],fill=dim(c,.55))
    d.line([(0,11),(8,11)],fill=dim(c,.55)); d.line([(0,49),(8,49)],fill=dim(c,.55))
    w=20*len(s)+6 if v<100 else 62
    d.polygon([(5,30),(10,25),(10,14),(12+w,14),(12+w,46),(10,46),(10,35)],fill=(0,10,7),outline=c)
    big(im,14,18,s,25,WH)
def heading(im,t,h,x0=66,x1=132,c=G):
    d=ImageDraw.Draw(im); cx=(x0+x1)//2; d.line([(x0,9),(x1,9)],fill=dim(c,.5)); N={0:'N',45:'NE',90:'E',135:'SE',180:'S',225:'SW',270:'W',315:'NW'}
    for a in range(-60,61,15):
        b=(round(h/15)*15+a); x=cx+int((b-h)*.75)
        if x0<=x<=x1:
            q=b%360; d.line([(x,7 if q%45 else 9),(x,9)],fill=dim(c,.7))
            if q in N and x0+4<x<x1-4: tc(im,x+1,1,N[q],WH if abs(b-h)<10 else dim(c,.85))
    d.polygon([(cx,11),(cx-2,14),(cx+2,14)],fill=c)
def fpm(im,x,y,c=G):
    d=ImageDraw.Draw(im); d.ellipse([x-3,y-3,x+3,y+3],outline=c); d.line([(x-8,y),(x-4,y)],fill=c); d.line([(x+4,y),(x+8,y)],fill=c); d.line([(x,y-6),(x,y-4)],fill=c)
def ladder(im,cx,cy,roll,pitch,c=GD):
    d=ImageDraw.Draw(im); co,si=math.cos(roll),math.sin(roll)
    for k in(-1,0,1):
        o=k*13+pitch; L=26 if k==0 else 15
        for s in(-1,1):
            a=(cx+s*11*co-o*si,cy+s*11*si+o*co); b=(cx+s*L*co-o*si,cy+s*L*si+o*co); d.line([a,b],fill=c)
            if k: d.line([b,(b[0]-2*k*si*0,b[1]-(3 if k>0 else -3))],fill=c)
# ---- aircraft, seen nose-on. (colour, mirror, points) in a 100-unit half span
D1=(20,24,32);D2=(38,46,58);D3=(66,78,94);D4=(110,126,146);D5=(170,188,206)
JET={
'KA':[ # stealth twin-tail
 (D2,1,[(10,-6),(24,-38),(30,-38),(26,0)]),(D3,1,[(24,-38),(30,-38),(28,-20)]),
 (D2,1,[(14,-4),(100,8),(100,11),(18,12)]),(D4,1,[(16,-4),(100,8),(100,9),(18,1)]),
 (D3,0,[(-30,-2),(-16,-15),(16,-15),(30,-2),(24,14),(0,20),(-24,14)]),(D4,0,[(-28,-3),(-15,-14),(15,-14),(28,-3),(12,-6),(-12,-6)]),
 (D1,1,[(13,-4),(27,-1),(22,11),(13,12)]),(RDD,1,[(16,-1),(24,1),(20,8),(16,8)]),
 (D2,0,[(-11,2),(0,-7),(11,2),(0,16)]),(D4,0,[(-7,1),(0,-6),(7,1),(0,4)]),
 (AMD,0,[(-8,-13),(-5,-22),(0,-25),(5,-22),(8,-13)]),(AM,0,[(-5,-15),(-3,-20),(1,-22),(2,-15)]),
 (D5,1,[(44,12),(48,12),(48,18),(44,18)]),(RD,1,[(45,17),(47,17),(47,19),(45,19)]),(D5,1,[(64,11),(67,11),(67,16),(64,16)]),(RD,1,[(65,15),(66,15),(66,17),(65,17)])],
'K':[ # single-intake fighter
 (D3,0,[(-3,-20),(0,-50),(3,-20)]),(D2,1,[(8,0),(96,4),(96,8),(12,10)]),(D4,1,[(8,0),(96,4),(96,5),(10,4)]),(D5,1,[(94,-1),(100,-1),(100,9),(94,9)]),
 (D2,1,[(6,10),(34,20),(33,23),(5,15)]),(D3,0,[(-14,0),(-10,-16),(10,-16),(14,0),(10,14),(-10,14)]),(D4,0,[(-11,-2),(-8,-15),(8,-15),(11,-2)]),
 (D1,0,[(-13,8),(13,8),(11,24),(0,28),(-11,24)]),(D4,0,[(-14,6),(14,6),(13,9),(-13,9)]),(RDD,0,[(-8,13),(8,13),(6,21),(-6,21)]),
 (AMD,0,[(-8,-14),(-6,-26),(0,-30),(6,-26),(8,-14)]),(AM,0,[(-5,-16),(-4,-24),(1,-27),(2,-16)]),(D5,1,[(50,8),(55,8),(55,14),(50,14)]),(RD,1,[(51,13),(54,13),(54,15),(51,15)])],
'X':[ # long-wing drone
 (D2,1,[(4,4),(30,22),(27,24),(2,10)]),(D3,1,[(6,-3),(100,-8),(100,-6),(8,3)]),(D4,1,[(6,-3),(100,-8),(100,-7),(8,-1)]),
 (D3,0,[(-13,0),(-10,-14),(0,-19),(10,-14),(13,0),(8,10),(-8,10)]),(D4,0,[(-9,-4),(-7,-13),(0,-17),(7,-13),(9,-4)]),
 (D1,0,[(-8,8),(8,8),(9,16),(5,22),(-5,22),(-9,16)]),(RD,0,[(-3,12),(3,12),(4,16),(0,19),(-4,16)]),(WH,0,[(-2,13),(0,13),(0,15),(-2,15)]),(D5,1,[(34,-2),(37,-2),(37,6),(34,6)])]}
def jet(im,kind,cx,cy,s,roll=0,tint=None):
    big_=Image.new('RGBA',(W*3,H*3)); d=ImageDraw.Draw(big_); co,si=math.cos(roll),math.sin(roll)
    for c,m,pts in JET[kind]:
        for sg in((1,-1) if m else (1,)):
            q=[]
            for x,y in pts: x=(x if abs(x)<30 else (30+(abs(x)-30)*.36)*(1 if x>0 else -1))*sg; y=y*1.12+3; q.append(((cx+(x*co-y*si)*s)*3+1,(cy+(x*si+y*co)*s)*3+1))
            d.polygon(q,fill=(tint if tint else c)+(255,))
    sm=big_.resize((W,H),Image.BOX); a=sm.split()[3].point(lambda v:255*(v>95)); im.paste(big_.resize((W,H),Image.NEAREST).convert('RGB') if s<.18 else Image.merge('RGB',[ch for ch in _un(sm)]),(0,0),a)
def _un(sm):
    r,g,b,a=sm.split(); import numpy as np
    A=np.asarray(a).astype(float); 
    return [Image.fromarray(np.where(A>0,np.minimum(255,np.asarray(c)),0).astype('uint8')) for c in(r,g,b)]
def brackets(im,x0,y0,x1,y1,c,L=6,th=1):
    d=ImageDraw.Draw(im)
    for x,y,sx,sy in((x0,y0,1,1),(x1,y0,-1,1),(x0,y1,1,-1),(x1,y1,-1,-1)):
        for k in range(th): d.line([(x,y+k*sy),(x+L*sx,y+k*sy)],fill=c); d.line([(x+k*sx,y),(x+k*sx,y+L*sy)],fill=c)
def arrow(im,x,y,dr,c,t):   # little jet from above, points where the signal is
    top=[(0,-15),(2,-8),(3,-3),(12,5),(12,8),(3,5),(3,9),(7,13),(7,15),(0,13)]
    ang={1:0,2:math.pi,3:0}[dr]; d=ImageDraw.Draw(im)
    if dr==3:
        for s in(-1,1): d.polygon([(x+s*14,y),(x+s*5,y-9),(x+s*5,y-4),(x+s*2,y-4),(x+s*2,y+4),(x+s*5,y+4),(x+s*5,y+9)],fill=c)
        return
    pts=top+[(-a,b) for a,b in top[::-1]]; q=[(x+a*math.cos(ang)-b*math.sin(ang),y+a*math.sin(ang)+b*math.cos(ang)) for a,b in pts]
    d.polygon([(a,b) for a,b in q],fill=c,outline=(0,0,0)); f=6+(t%3)*2; s=1 if dr==1 else -1; d.line([(x,y+s*15),(x,y+s*(15+f//2))],fill=AM)
def ladderbar(im,lv,x0=72,y0=52,c=None,t=0):
    d=ImageDraw.Draw(im); cols=[G,G,(170,255,60),(230,230,40),AM,(255,120,30),RD,RD]
    for k in range(8):
        x=x0+k*13; on=k<lv; f=(c or cols[k]) if on else (18,24,24); d.polygon([(x+3,y0),(x+12,y0),(x+9,y0+6),(x,y0+6)],fill=f)
        if on: d.line([(x+3,y0),(x+11,y0)],fill=tuple(min(255,v+70) for v in f))
BC={'KA':RD,'K':AM,'X':G}
def home(t,v=67,h=38,roll=None,time='3:42',gps=True):
    roll=math.sin(t*.05)*.09 if roll is None else roll; pt=math.sin(t*.033)*2; im=world(t,v if gps else 30,roll,pt)
    ladder(im,103,37,roll,pt); fpm(im,103,34); heading(im,t,h,72,134) if gps else None
    d=ImageDraw.Draw(im)
    if gps: speedbox(im,t,v); text(im,14,51,'MPH',dim(G,.8)); text(im,148,2,time,WH)
    else:
        d.rectangle([4,12,62,47],fill=(0,8,6),outline=GD); tc(im,33,16,'NAV ALIGN',G); n=(t//3)%8; [d.rectangle([9+k*6,29,13+k*6,33],fill=G if k<=n else GDD) for k in range(8)]; tc(im,33,37,'GPS SCAN',GD)
    text(im,W-tw('HWY')-3,12,'HWY',G); d.line([(150,21),(173,21)],fill=GD)
    text(im,W-tw('ALT 840')-3,51,'ALT 840',dim(G,.8)) if gps else None
    text(im,W-tw('SCAN')-3,24,'SCAN'[:1+(t//4)%5] if (t//4)%5<4 else 'SCAN',GD)
    return im
def alert(t,band,freq,lv,dr,v=67,state=None,pack=()):
    lvf=lv; hot=1 if state is None and lv>=6 else 0; roll=math.sin(t*.11)*.12; im=world(t*2,v,roll*.8,-6+math.sin(t*.09)*2,hot); d=ImageDraw.Draw(im)
    c=BC[band] if state is None else {'friend':CY,'quiet':G,'mute':(140,150,150)}[state]
    s=.13+.052*lvf; cx=33+math.sin(t*.17)*1.2; cy=(31 if lv>5 else 27)+math.sin(t*.23)*1.2
    for i,(b2,l2,d2) in enumerate(pack): jet(im,b2,11 if i==0 else 57,9,.09+.016*l2,-roll)
    jet(im,band,cx,cy,s,roll,(22,60,44) if state=='quiet' else None)
    if state is None and lv>=7 and t%4<2:
        for sg in(-1,1): x,y=cx+sg*19*s,cy+3; d.polygon([(x,y-5),(x+2,y-1),(x+6,y),(x+2,y+1),(x,y+5),(x-2,y+1),(x-6,y),(x-2,y-1)],fill=(255,240,170))
    w=max(10,min(31,56*s+3)); hh=max(9,min(21,36*s+4)); lock=lv>=6 and state is None
    brackets(im,int(cx-w),int(cy-hh),int(cx+w),int(cy+hh),c if (not lock or t%4<2) else WH,5,2 if lock else 1)
    if state=='friend': tc(im,33,1,'FRIENDLY',CY); tc(im,33,51,'AUTO MUTE',CY)
    elif state=='quiet': tc(im,33,1,'SILENT',G)
    elif lock: d.rectangle([6,0,60,8],fill=RD if t%4<2 else RDD); text(im,14,1,'LOCKED',(255,255,255),None)
    if state!='friend': speedbox(im,t,v,G,True)
    arrow(im,84,27,dr,c,t); x=big(im,104,3,{'KA':'K','K':'K','X':'X'}[band],22,c)
    if band=='KA': big(im,x+1,3,'a',22,c)
    big(im,102,30,freq,18,WH if state!='friend' else CYD if 0 else (150,190,200),sq=.82); ladderbar(im,lv,c=(CYD if state=='friend' else GD if state=='quiet' else None),t=t)
    for i,(b2,l2,d2) in enumerate(pack):
        y=3+i*9; X=150; s1={1:[(X,y+6),(X+3,y),(X+6,y+6)],2:[(X,y),(X+3,y+6),(X+6,y)],3:[(X,y+3),(X+3,y),(X+6,y+3),(X+3,y+6)]}[d2]; d.polygon(s1,fill=WH); text(im,X+10,y,b2,BC[b2])
    if lock and lv>=8 and t%4<2: d.rectangle([0,0,W-1,H-1],outline=RD)
    return im
def missile(im,cx,cy,r,t):
    d=ImageDraw.Draw(im)
    for k in range(16): a=k*math.pi/8+t*.3; R=r*(1.5+.35*((k*7+t)%5)/4); d.polygon([(cx+math.cos(a-.2)*r*.8,cy+math.sin(a-.2)*r*.8),(cx+math.cos(a)*R,cy+math.sin(a)*R),(cx+math.cos(a+.2)*r*.8,cy+math.sin(a+.2)*r*.8)],fill=[AM,(255,90,20),(255,220,120)][k%3])
    for k in range(4):
        a=math.pi/4+k*math.pi/2+t*.05; q=lambda R,o:(cx+math.cos(a+o)*R,cy+math.sin(a+o)*R); d.polygon([q(r*.7,-.16),q(r*1.75,-.05),q(r*1.75,.05),q(r*.7,.16)],fill=D4,outline=D2)
    for R,c in((1,D2),(.93,D4),(.8,D3),(.62,D1),(.5,RDD),(.36,RD),(.17,(255,200,180))): d.ellipse([cx-r*R,cy-r*R,cx+r*R,cy+r*R],fill=c)
    d.arc([cx-r*.88,cy-r*.88,cx+r*.88,cy+r*.88],190,280,fill=D5)
def laser(t,name='STALKER',r=None):
    im=world(t*3,90,math.sin(t*.3)*.1,-6,1); d=ImageDraw.Draw(im); r=r or 17+math.sin(t*.8); random.seed(3)
    for k in range(14): a=random.random()*6.28; q=((t*3+k*11)%40)+20; d.line([(33+math.cos(a)*q,29+math.sin(a)*q),(33+math.cos(a)*(q+9),29+math.sin(a)*(q+9))],fill=(255,140,70))
    missile(im,33,29,r,t); on=t%4<2; brackets(im,3,1,63,58,RD if on else WH,9,2)
    big(im,70,12,'LASER',24,WH if on else RD,track=1,sq=.84); d.rectangle([69,1,172,9],fill=RD if on else RDD); text(im,121-tw('MISSILE LOCK')//2,2,'MISSILE LOCK',(255,255,255) if on else (255,160,150),None)
    text(im,71,41,name,CY); text(im,71,51,'CHECK SPEED',RD if on else AM); return im
def camera(t,dist=300,v=67):
    im=world(t,v,0,-6); d=ImageDraw.Draw(im); x=33; 
    for k in range(3):
        q=((t*2+k*9)%27); d.arc([x-q,24-q,x+q,24+q],200,340,fill=dim(AM,1-q/34))
    d.polygon([(x-15,50),(x-10,38),(x+10,38),(x+15,50)],fill=D2,outline=D4); d.rectangle([x-2,28,x+2,38],fill=D3); d.polygon([(x-13,18),(x+13,18),(x+8,29),(x-8,29)],fill=D3,outline=D5); d.ellipse([x-2,21,x+2,25],fill=RD)
    brackets(im,8,12,58,53,AM,6); speedbox(im,t,v,G,True); text(im,70,3,'SPEED CAM',AM); d.line([(70,12),(172,12)],fill=AMD); X=big(im,72,19,str(dist),26,WH); text(im,X+3,38,'FT',AM); text(im,70,51,'GROUND THREAT',dim(AM,.7)); return im

# ---- start-up film
def carrier(t):
    im=Image.new('RGB',(W,H)); d=ImageDraw.Draw(im)
    if t<26:                                                              # 1 systems wake up
        L=['RADAR','LASER','GPS NAV','WEAPONS']; d.rectangle([0,0,W-1,H-1],fill=(1,6,5)); 
        for y in range(0,H,2): d.line([(0,y),(W,y)],fill=(2,10,8))
        for k,n in enumerate(L):
            if t>k*5: text(im,8,6+k*13,n,GD if t<k*5+3 else G); q=min(1,(t-k*5)/4); d.rectangle([62,8+k*13,62+int(64*q),11+k*13],fill=G if q==1 else GD); 
            if t>=k*5+5: text(im,138,6+k*13,'OK' if k<3 else 'HOT',WH if k<3 else RD)
        return im
    if t<66:                                                              # 2 runway, faster and faster, lift off
        u=t-26; v=u*u*.55; pt=0 if u<27 else (u-27)*2.6; im=world(0,0,0,min(40,pt)+3); d=ImageDraw.Draw(im); hy=40+min(40,pt)
        d.polygon([(82,hy),(94,hy),(150,H+40),(26,H+40)],fill=(16,20,26))
        for k in range(9):
            z=((k*1.0-(v*.02)%1)+.12); y=hy+9/z; y2=hy+9/(z+.35)
            if y2<H: d.polygon([(88-(y2-hy)*.05,y2),(88+(y2-hy)*.05,y2),(88+(y-hy)*.06+.6,y),(88-(y-hy)*.06-.6,y)],fill=WH)
            for sg in(-1,1):
                q=(y-hy); X=88+sg*(6+q*1.0); 
                if y<H+30: r=max(0,int(q/11)); d.ellipse([X-r,y-r,X+r,y+r],fill=(255,190,70))
        if u>8:
            random.seed(u)
            for k in range(int(u*.5)): a=random.random()*6.28; q=30+random.random()*60; d.line([(88+math.cos(a)*q*1.4,hy+math.sin(a)*q*.7),(88+math.cos(a)*(q+u*.6)*1.4,hy+math.sin(a)*(q+u*.6)*.7)],fill=(60,90,110))
        fpm(im,88,30,G); s_=str(min(186,int(u*5.2))); d.rectangle([3,18,36,38],fill=(0,8,6),outline=G); big(im,6,22,s_,13,WH,sq=.85)
        tc(im,88,1,'AFTERBURNER' if u>12 else 'THROTTLE UP',AM if u>12 and u%4<2 else G if u<=12 else RD); return im
    if t<72: 
        q=t-66; c=[(255,255,255),(255,240,200),(255,190,90),(200,90,30),(90,30,14),(20,10,10)][q]; d.rectangle([0,0,W,H],fill=c); return im
    u=t-72; im=world(t*2,80,0,8); d=ImageDraw.Draw(im); sh=(1 if u%2 else -1)*max(0,3-u//2)      # 3 the name, then a flyby
    x=(W-150)//2+2
    for k in range(3): d.line([(0,20+k*12+sh),(W,20+k*12+sh)],fill=(8,40,26))
    big(im,14,17+sh,'SHIMRADAR',24,WH if u>2 else RD,sq=.74); d.line([(12,46+sh),(163,46+sh)],fill=G)
    n='ALL SYSTEMS HOT'; text(im,88-tw(n)//2,50,n[:max(0,(u-8))],G) if u>8 else None
    f=u-14
    if 0<=f<24: 
        X=-30+f*11; Y=10-f*.2; d.polygon([(X+26,Y),(X+6,Y-3),(X-8,Y-9),(X-6,Y-2),(X-16,Y-6),(X-15,Y),(X-16,Y+3),(X-2,Y+3),(X-10,Y+9),(X+4,Y+4),(X+18,Y+2)],fill=D3,outline=D5); d.polygon([(X-16,Y-1),(X-34-(f%3)*5,Y),(X-16,Y+2)],fill=(120,200,255)); d.line([(X-16,Y),(X-28,Y)],fill=WH)
    return im
