# sense.py FW SEED [SECONDS] [picture folder] : does what is on the glass make sense? a random drive (signals that swing, fade, stop dead, two bands at once, saved and new ones, laser) with random button presses, through the whole firmware.
# every other test asks "is it the same as stock"; this one looks at the PIXELS and at what was sent, never at our own variables, so it also finds what stock does wrong. what it holds to be sense:
#  empty bar    it beeps for a band, the alert page is up, and no bar is lit
#  wrong number the big frequency on an alert is none that was sent in the last 18 s (stock lets the bars run out for 5 to 6 s after the last message, for up to 15 s when a second signal was there, and ours does the same to 16 ms)
#  stamp        stock code draws while our page is up (that is how 24.150 GHz got onto the mute card). not on the empty frame we give the pages that stock fills itself, such as the choice
#               between two K signals when one is to be saved: there it has to write
#  no alert     a signal has been there for 1.5 s, nothing was pressed for 4 s, and no alert page
#  stuck alert  nothing sent for 18 s, nothing pressed, and still an alert page or beeps
#  no CLEAR, no jet   an alert page went home by itself, without the word, or without burners crossing the sky beside the speed
#  jitter       the word goes INBOUND, OUTBOUND, INBOUND, OUTBOUND within 3 s
#  frozen       home or an alert is up and the picture stands still for a second
# something has to be wrong for a quarter second to count: a picture is drawn from the top down, so half of the old one is there for a moment
import sys,os,random; os.environ.setdefault('GPSACK','1'); from live import *; import numpy as np
REF=open(HERE+'/../ref/ui.bin','rb').read(); LCD=(0x17664,0x1766e,0x176c0,0x17840,0x17850,0x1785e,0x17868); BAND={'X':[10500,10525,10550],'K':[24125,24150,24200],'Ka':[33800,34700,35500]}
px=lambda c:np.frombuffer(c.fbuf(),'<u2').reshape(60,176)
def lum(p): return (p>>11).astype(int)*2+(p>>5&63)+(p&31)*2
def number(p): return (lum(p[30:47,104:176])>110).tobytes()                    # white digits of the big frequency
def bars(p): return [int(lum(p[56:58,75+13*k:78+13*k]).mean()) for k in range(8)]          # unlit ones are dark but there
HWY=[]
def ishome(p): L=p[0:9,150:176]; q=((L>>5&63)>44)&((L>>11)<16); return bool(q[HWY[0]].mean()>.95)          # the green word in the upper right corner of home, with and without GPS
WORDS={}
def word(p):          # INBOUND or OUTBOUND, else None: the letters all there, the holes between them mostly not
    L=lum(p[1:8,4:64])>70
    for n,g in WORDS.items():
        if L[g].mean()>.97 and L[hole(n,g)].mean()<.35: return n
def hole(n,g): x=np.where(g.any(0))[0]; m=np.zeros_like(g); m[:,x[0]:x[-1]+1]=1; return m&~g
def learn(fw):          # what the page looks like with each frequency, one clean signal at a time
    N={}; W={}
    for b,fs in BAND.items():
        for f in fs:
            c=Car(fw,cfg={0xc1:0,0xc8:0,5:0}); [c.radar(300+100*i,b,1,0xa0,f) for i in range(12)]; c.run(1400); N.setdefault(number(px(c)),f)
    c=Car(fw,cfg={0xc1:0}); c.gps(62,1,2,0); c.run(3000); L=px(c)[0:9,150:176]; HWY[:]=[((L>>5&63)>44)&((L>>11)<16)]; assert 20<HWY[0].sum()<90,HWY[0].sum()
    for w,pts in(('INBOUND',[96]*20),('OUTBOUND',[150]*14+[90]*31)):          # 2 o'clock at night: dark behind the letters
        c=Car(fw,cfg={0xc1:0,0xc8:0,5:0}); c.gps(62,1,2,0); [c.radar(300+100*i,'K',1,v,24150) for i,v in enumerate(pts)]; c.run(300+100*len(pts)); WORDS[w]=lum(px(c)[1:8,4:64])>70
    assert len(N)==9; return N
def go(fw,seed,T=60,out=None):
    R=random.Random(seed); N=learn(fw); c=Car(fw,seed=seed,cfg={0xc1:0,0xc8:R.randrange(2),5:R.randrange(2),0xf4:0,0xc6:R.randrange(2)}); L=0x200005cc; old=c.onstub
    sent={}; pressed=[-9999]; bad=[]; stamps=[]; T*=1000
    def stub(pc,a,b,*r):          # the GPS chip answers what the screen chip asks it to save or delete
        if pc==0xf4cc and a in(0xa1,0xa2): c.at(c.now+R.choice([100,400,900]),lambda:(c.w8(0x20000386,1 if a==0xa1 else 2),c.w16(L,b if a==0xa1 else 0),c.w8(L+0x28,int(a==0xa1))))
        return old(pc,a,b,*r)
    c.onstub=stub
    if not c.stock:
        def lcd():
            lr=c.reg_[14]&~1
            if c.now>700 and c.rh(0x20001fc6)!=0xa55a and REF[lr-4:lr]==c.u[lr-4:lr] and (px(c)!=0).mean()>.25: stamps.append((c.now,hex(lr)))
        [c.watchat(a,lcd) for a in LCD if REF[a-2:a+8]==c.u[a-2:a+8]]
    sp=[R.choice([0,25,45,70])]; lost=R.randrange(20000,T) if R.random()<.4 else 10**9
    def gps():          # the GPS chip speaks once a second. in some drives it is lost for a quarter minute
        ok=not lost<c.now<lost+15000; sp[0]=max(0,min(130,sp[0]+R.choice([-9,-3,0,0,3,9]))); c.gps(sp[0],1,None,None,int(ok)); c.w16(0x2000008c,30000 if ok else 0); c.at(c.now+1000,gps)
    hr=R.choice([2,8,13,20]); c.gps(sp[0],1,hr,R.randrange(60)); c.at(100,gps)
    t=1500; last=0; plan=[]
    while t<T-25000:          # the drive
        b=R.choice(['X','K','K','Ka','Ka']); f=R.choice(BAND[b]); d=R.choice([1,1,2,3]); n=R.randrange(8,45); peak=R.randrange(85,190); how=R.choice(['hill','swing','cut','weak']); plan.append((t,b,f,how,n))
        if R.random()<.35: c.at(t-50,lambda f=f:(c.w16(L,f),c.w8(L+0x28,1)))          # one that is saved
        for i in range(n):
            v={'hill':84+(peak-84)*min(i,n-i)*2//n,'swing':R.choice([peak,peak-15,95]) if i%7==0 else None,'cut':peak,'weak':R.randrange(80,96)}[how]; 
            if v is None: v=pv
            pv=v; c.radar(t+100*i,b,d,max(80,min(200,v)),f); c.at(t+100*i,lambda b=b,f=f:sent.__setitem__((b,f),c.now))
        if R.random()<.55:
            q=t+R.randrange(300,2500)
            for _ in range(R.randrange(1,7)): k=R.choice(['mute']*5+['vol_up','vol_dn','plug']); c.tap(q,k,R.choice([60,120,200])); c.at(q,lambda:pressed.append(c.now)); q+=R.choice([250,400,700,1500,3000])
        e=t+100*n
        if R.random()<.2: [c.laser(e+300+100*i,0) for i in range(6)]; [c.at(e+300+100*i,lambda:sent.__setitem__(('L',0),c.now)) for i in range(6)]; e+=900
        t=e+R.choice([500,3000,14000,14000,14000])
    run={}; al0=None; seen=dict(alert=0,home=0,clears=0,ends=0,jets=0); lastal=None; first={}; words=[]; prev=None; still=0; end=None; jets=clr=0
    def say(k,on,*x,n=5):          # n samples of 50 ms in a row
        run[k]=run.get(k,0)+1 if on else 0
        if run[k]==n:
            bad.append((c.now,k)+x)
            if out: c.img(4).save('%s/sense_%d_%d_%s.png'%(out,seed,c.now,k.replace(' ','_')))
    while c.now<T:
        c.run(50); p=px(c); now=c.now; B=bars(p); y=p[53:58,66:74]; big=number(p) in N; lit=sum(b>60 for b in B); al=big and all(x>=12 for x in B)
        n=N.get(number(p)); home=ishome(p) and not big; seen['alert']+=al; seen['home']+=home; quiet=now-pressed[-1]
        fresh=[k for k,v in sent.items() if now-v<250]; beep=any(x[1]=='sound' and x[2]==1 and now-x[0]<300 for x in c.log[-6:]); lsig=max([v for v in sent.values()]+[0])
        say('empty bar',beep and al and lit==0); say('wrong number',al and not any(k[1]==n and now-v<18000 for k,v in sent.items()),n)
        for k in list(first): 
            if k not in fresh: del first[k]
        for k in fresh: first.setdefault(k,now)
        say('no alert',any(now-v>1500 for k,v in first.items()) and quiet>4000 and not al and home,fresh); say('stuck alert',now-lsig>18000 and quiet>5000 and (al or beep))
        w=word(p) if al else None
        if w and (not words or words[-1][1]!=w): words.append((now,w)); bad+=[(now,'jitter',[a for a,b in words[-4:]])]*(len(words)>3 and now-words[-4][0]<3000)
        if not al and words and now-lastal>500: words=[]
        if end is None and lastal is not None and home and not al and now-lastal<=150 and quiet>5000: end=now; jets=clr=0; seen['ends']+=1
        if end is not None:
            s=p[10:60,86:172]; r,g,b_=s>>11,s>>5&63,s&31; jets+=((r>27)&(g>18)&(b_<14)).sum()>=4; clr+=(lum(p[14:32,72:134])>150).sum()>110
            if fresh or quiet<1500: end=None
            elif now-end>2000:          # CLEAR is up for 1.1 s, blinking as it opens: 12 looks of 50 ms at least
                if clr<12: bad.append((end,'no CLEAR',clr))
                if jets<5 and lastband!='L': bad.append((end,'no jet',lastband,int(jets)))
                seen['clears']+=bool(clr>=12); seen['jets']+=bool(jets>=5); end=None
        if al: lastal=now; lastband=[k for k,v in BAND.items() if n in v][0]
        f=p.tobytes(); still=still+1 if f==prev else 0; prev=f; say('frozen',now>3000 and (al or home) and still>=20,n=1)          # some settings make stock hold its first picture for 2 s, too
    if stamps: bad.append((stamps[0][0],'stamp',len(stamps),stamps[0][1]))
    return bad,seen,plan,c
if __name__=='__main__':
    fw=sys.argv[1]; s=int(sys.argv[2]); bad,seen,plan,c=go(fw,s,int((sys.argv+[0]*3)[3] or 60),(sys.argv+[None]*4)[4]); print('seed',s,'signals',len(plan),seen,'| wrong',len(bad),bad[:8],flush=True); sys.exit(bool(bad))
