# test_options.py FOLDER ELF : each option, on the finished screen program in the emulator, does what the page says and nothing else
import sys,os,json,math,random,struct; os.environ['LIGHT']='1'; H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,H+'/../tools')
D=os.path.abspath(sys.argv[1]); ELF=os.path.abspath(sys.argv[2]); from fast import *
import numpy as np
J=json.load(open(D+'/list.json')); S=syms(ELF); bad=0
def ok(n,x,t=''):
    global bad
    bad+=not x; print('ok   ' if x else 'WRONG',n,t,flush=True)
def Z(k): z=R7(D+'/'+k+'.ui'); z.m.mem_write(0x20000f00,struct.pack('<I',0x600D64B1)); z.w8(0x200008ec+0xd1,1); z.w8(0x20001f01,22); return z
def raw(z,m,d,h,mi): z.w8(0x20000570,1,27,m,d,h,mi)
# (0x20000f00: the start-up check found the extra memory whole. without it the big visitors stay away)
# ---- visitors: what pick() deals over many slots, by day and by night, at 3 am, on a holiday, at full moon
def deals(k,ph,n=700,gps=(1,12,0),date=(3,10,18,0)):
    z=Z(k); R=random.Random(5); got={}; raw(z,*date); z.w8(0x200005be,*gps)
    for i in range(n): z.w16(0x20001fca,ph); z.w16(0x20001f04,360*(1+i%170)); z.w32(0x20000054,R.getrandbits(32)) if hasattr(z,'w32') else z.m.mem_write(0x20000054,struct.pack('<I',R.getrandbits(32))); z.w8(0x20001fc4,32|z.rb(0x20001fc4)&31); z.call(S['pick']); e=z.rb(0x20001fc4); (e&32) or got.__setitem__(e&31,got.get(e&31,0)+1)
    return got
V=J['V']; std={t:deals('std',p) for t,p in(('night',300),('day',2650))}
print('standard, kinds by night',sorted(std['night']),'by day',sorted(std['day']))
def names(i,t): return set(V[i][t])
for i in range(33):
    k='no_%d'%i; r=[]
    for t,p in(('night',300),('day',2650)):
        if V[i][t]: g=deals(k,p,360); r.append(not(set(g)&set(V[i][t])) and len(g)>=8)
    ok('no '+V[i]['name'],all(r) and len(r)>0)
g=[deals('few',p,300) for p in(300,2650)]; ok('only four kinds',all(set(x)=={3,8,28,30} for x in g),str(g)); g=[deals('noplane',p,500) for p in(300,2650)]; ok('no texts: no banner plane',not any(set(x)&{2,5,13} for x in g[1:]) and 13 not in g[0])
for nm,ph,gps,date,e in(('ghosts at 3 am',300,(1,3,10),(3,10,9,10),22),('holiday fireworks',300,(1,22,0),(7,5,3,0),20)): a=deals('std',ph,120,gps,date).get(e,0); b=deals('nospecial',ph,120,gps,date).get(e,0); ok('no '+nm,a>10 and b==0,'%d and %d'%(a,b))
best=max(range(1,31),key=lambda d:deals('std',300,150,(1,22,0),(3,d,4,0)).get(21,0)); a=deals('std',300,300,(1,22,0),(3,best,4,0)).get(21,0); b=deals('nospecial',300,300,(1,22,0),(3,best,4,0)).get(21,0); ok('no wolf',a>0 and b==0,'%d and %d'%(a,b))
# ---- snow
def snow(k): z=Z(k); r=set(); [ (raw(z,m,10,12,0),z.w16(0x20001f04,t),z.w8(0x20001f08,0),z.call(S['snowing']),r.add((m,z.reg_[0]>0))) for m in range(1,13) for t in range(400,12400,300)]; return {m for m,x in r if x}
ok('snow in winter only',snow('std')=={12,1,2}); ok('no snow',snow('nosnow')==set())
# ---- background: 40 starts each
def backs(k,n=40):
    r=set(); R=random.Random(3)
    for i in range(n):
        z=Z(k); z.m.mem_write(0x20001ef8,bytes(R.randrange(256) for _ in range(264))); z.w8(0x20001f00,0); z.stubat(S['galaxy']); z.call(S['boot_anim'],1); r.add(z.rb(0x20001f02)>>4&3)
    return r
ok('any background',backs('std')=={0,1,2,3})
for i in range(4): ok('always background %d'%i,backs('back_%d'%i,12)=={i})
# ---- the sky: where it is every ten minutes of four days, against the sun worked out here on its own
def sun(la,lo,n):
    B=2*math.pi*(n-81)/365; eot=9.87*math.sin(2*B)-7.53*math.cos(B)-1.5*math.sin(B); de=math.radians(23.45)*math.sin(2*math.pi*(284+n)/365); l=math.radians(la); c=(math.sin(math.radians(-.833))-math.sin(l)*math.sin(de))/(math.cos(l)*math.cos(de)); h=math.degrees(math.acos(max(-1,min(1,c))))*4; noon=720-4*lo-eot; return noon-h,noon+h
def sky(k,m,d): 
    z=Z(k); r=[]
    for t in range(0,1440,5): raw(z,m,d,t//60,t%60); z.w16(0x20001fca,0); z.call(S['skytick']); r.append(z.rh(0x20001fca) if 'skytarget' not in S else 0)
    return r
def settled(z,t,m,d):
    raw(z,m,d,t//60,t%60)
    for i in range(130): z.call(S['skytick'])
    return z.rh(0x20001fca)
worst=0; W=''
for k in [x for x in J['L'] if x.startswith('area_')]+['std']:
    la,lo=J['L'][k]['lat'],J['L'][k]['lon']; z=Z(k); e=0
    for m,d,n in((1,15,15),(4,10,100),(6,21,172),(10,1,274)):
        up,dn=sun(la,lo,n)
        for t0,want in((up,1300),(dn,3560)):          # these two numbers are sunrise and sunset in the theme's day
            f=lambda t:settled(z,int(t)%1440,m,d); lohi=[t for t in range(-40,41,4) if (f(t0+t)>=want)==(t0==up)]; e=max(e,abs(min(lohi) if t0==up and lohi else max([t for t in range(-40,41,4) if f(t0+t)<want],default=99) if t0!=up else 99))
    if k!='area_Anchorage' and e>worst: worst,W=e,k
    if k=='area_Anchorage': print('      Anchorage, past what the table can hold: off by up to %d minutes'%e)
ok('sunrise and sunset in 33 places, four dates',worst<=12,'at most %d minutes off (%s)'%(worst,W))
for k,v in(('day',2650),('night',0)): z=Z(k); r={settled(z,t,m,10) for m in(1,6) for t in range(0,1440,120)}; ok('always '+k,r=={v},str(r))
for k,v in(('day',2650),('night',0)): z=Z(k); z.stubat(S['galaxy']); z.call(S['boot_anim'],1); ok('always %s, before the first fix'%k,z.rh(0x20001fca)==v)
# ---- HUD colours: alerts in random states. only what is HUD may change: the small speed box, the ground and its grid, the shade of white
def alerts(k,n=700):
    a,b=Z('std'),Z(k); R=random.Random(7); U=R.randrange; pal0=J['map']['pal']; c=J['map']['colours']; P=lambda z,i:struct.unpack('<H',z.m.mem_read(pal0+2*i,2))[0]; hud={P(a,c[x]) for x in('G1','G2','G3','G4','PAN','WHT')}; wrong=0; diff=0; T=0
    for i in range(n):
        blk=bytearray(264); q=lambda ad,*v: blk.__setitem__(slice(ad-0x20001ef8,ad-0x20001ef8+len(v)),bytes(x&255 for x in v))
        q(0x20001f01,22); q(0x20001f02,U(256)); q(0x20001fc2,U(256),U(256)); al=R.choice([1,1,1,1,2,3,4]); q(0x20001f08,al,0,U(5,13) if al==1 else U(1,3),U(1,9) if al!=2 else U(21),U(1,4),U(2) if al!=1 else 0); q(0x20001f0e,U(256),U(100)); q(0x20001fca,U(256),U(18)); q(0x20001fcc,U(256),16|U(8)<<5,U(256)); q(0x20001fc0,U(65))
        for j in range(3):
            if al==1 and R.random()<.5: q(0x20001fd0+4*j,1+U(8),U(1,9),U(1,4),U(8,16))
        fl=R.choice([0,0,0,2,3,8]); o=[]
        for z in(a,b): z.m.mem_write(0x20001ef8,bytes(blk)); z.w8(0x200001e2,fl); z.w8(0x200005be,1,12,30,1,62,0,78,3,0); z.m.mem_write(0x2000088c,bytes(24)); z.w16(0x20000516,0); n0=z.n; z.call(S['show']); o.append(np.frombuffer(z.fbuf(),np.uint16).reshape(60,176)); T+=(z.n-n0)*(1 if z is b else -1)
        d=o[0]!=o[1]; diff+=d.sum(); hy=np.zeros_like(d); hy[20:]=1          # the ground may stand from row 20 down
        wrong+=(d&~np.isin(o[0],list(hud))&~hy).sum()
        if al==1 and fl!=1:          # the band's name, its frequency, the bars, the jet's brackets: right of column 104 and rows 52 on
            box=np.zeros_like(d); box[2:30,104:150]=1; box[52:59,70:174]=1; f=d&box&(o[0]!=P(a,c['WHT'])); wrong+=(f&~hy).sum()+(f[52:59]&(np.isin(o[0][52:59],[P(a,x) for x in range(107,123)]))).sum()
    return wrong,diff//n,T/33500/n
for h in('blue','red','purple','cyan','amber'): w,d,t=alerts('hud_'+h); ok('alerts with a %s HUD'%h,w==0 and abs(t)<.02,'%d dots changed on average, all of the HUD, the ground or the shade of white. %+.3f ms'%(d,t))
# ---- names: the film runs through, draws nothing outside, takes as long
T0=None
for k in['std']+[x for x in J['L'] if x.startswith('name_')]:
    z=Z(k); z.m.mem_write(0x20001f00,bytes(200)); m0=z.ms+z.delay; n0=z.n; z.call(S['boot_anim'],1); t=(z.ms+z.delay-m0); T0=T0 or t; ok('film with '+J['L'][k]['name'],z.e.g_oob()==0 and abs(t-T0)<80,'%d ms'%t); open(D+'/film_'+k+'.raw','wb').write(z.fbuf())
print('FAILED %d'%bad if bad else 'all good'); sys.exit(bad>0)
