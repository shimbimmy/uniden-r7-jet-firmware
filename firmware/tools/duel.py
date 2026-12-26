# duel.py : the same drive on stock and on ours, on the whole detector (live.py), and what differs: flags, band, frequency, direction, strength, sounds, pages, timing.
# python3 duel.py single PART PARTS [cfg]     one signal: every band x direction x strength, coming, staying, fading out.  cfg: none | voiceoff | automute | press | quiet
import sys,time,itertools
from live import *
RAW=[0x40,0x56,0x62,0x6c,0x78,0x84,0x8e,0xa0]; FREQ=dict(X=[10525],K=[24150],Ka=[33800,34700,35500],MRCD=[24125],GatsoR3=[24100],GatsoR4=[24199],Kq=[13450])
def squash(l):
    o=[]
    for x in l:
        if not o or o[-1]!=x: o.append(x)
    return o
def summary(c,t0=0):
    L=[x for x in c.log if x[0]>=t0]; snd=[(t,)+tuple(r) for t,k,*r in L if k=='sound']; pg=[(t,)+tuple(r) for t,k,*r in L if k=='page']; st=[(t,)+tuple(r) for t,k,*r in L if k=='state']
    return dict(snd=snd,pages=pg,states=st,flags=squash([(s[1],s[5],s[6]) for s in st if s[1]]))
class Tally:
    def __init__(s): s.n=0; s.bad=[]; s.d1=[]; s.late=[]; s.end=[]; s.beats=[]; s.levels=set(); s.see=[]; s.cut=0; s.quiet=[]
    def check(s,name,a,b,t0):
        """a stock, b ours"""
        s.n+=1; s.last=min(a.now,b.now); A,B=summary(a,t0),summary(b,t0); bad=[]
        if A['flags']!=B['flags']: bad.append(('flags',A['flags'][:6],B['flags'][:6]))
        k=lambda S:squash([x[1:] for x in S['snd']])
        def same(what,p,q):          # the recording stops at a fixed moment, so the later one of two equal stories may lack its last step or two: counted apart, not as a difference
            if p==q: return
            n=min(len(p),len(q))
            if p[:n]==q[:n] and abs(len(p)-len(q))<=2: s.cut+=1; return
            i=next((i for i in range(n) if p[i]!=q[i]),n); bad.append((what+' from step %d'%i,p[max(0,i-2):i+5],q[max(0,i-2):i+5]))
        same('sounds',k(A),k(B))
        def g(S):          # a camera or limit page is drawn as an alert record right after it: one page, not two
            o=[]; pr=None
            for x in S['pages']:
                p=(x[1],)+((x[2],)+x[4:6] if x[1]=='alert' else x[2:3])
                if not(x[1]=='alert' and pr in('camera','gps') and x[2] in(2,3)): o.append(p)
                pr=x[1]
            return squash(o)
        same('pages',g(A),g(B))
        lv=lambda S:squash([x[4] for x in S['states'] if x[1]]); same('levels',lv(A),lv(B))
        s.levels|=set(lv(B))
        if A['snd'] and B['snd']: s.d1.append(B['snd'][0][0]-A['snd'][0][0]); s.beats.append(len(B['snd'])/len(A['snd']))
        fp=lambda S:[x[0] for x in S['pages'] if x[1]=='alert']; 
        if fp(A) and fp(B): s.see.append(fp(B)[0]-fp(A)[0])
        e=lambda S:[y[0] for x,y in zip(S['states'],S['states'][1:]) if x[1] and not y[1]]          # the moment a signal's flags go to nothing (a page change with no signal is not an end)
        if e(A) and e(B): s.end.append(e(B)[-1]-e(A)[-1])
        elif (e(A) or e(B)) and abs(s.last-(e(A) or e(B))[-1])>1200: bad.append(('end',e(A)[-1:],e(B)[-1:]))
        if not A['flags'] and not any(x[1] in('camera','gps') for x in A['pages']): s.quiet.append(name)          # nothing happened on stock: this drive proves nothing
        if bad: s.bad.append((name,bad))
        return bad
    def report(s,show=6):
        q=lambda l:'%d..%d, average %.1f'%(min(l),max(l),sum(l)/len(l)) if l else '-'
        print(s.n,'drives,',len(s.bad),'differ,',s.cut,'cut off at the end. levels seen',sorted(s.levels),'| first sound later by ms:',q(s.d1),'| first alert picture started later by ms:',q(s.see),'| alert ended later by ms:',q(s.end),'| sounds played, ours/stock: %.3f..%.3f, average %.3f'%(min(s.beats),max(s.beats),sum(s.beats)/len(s.beats)) if s.beats else '')
        if s.quiet: print('   nothing happened in',len(s.quiet),s.quiet[:12])
        for n,b in s.bad[:show]: print('  ',n,*('\n       %s\n         stock %s\n         ours  %s'%x for x in b))
CFGS=dict(none={0xc1:0},voiceoff={5:0,0xc1:0},automute={0xc1:8},press={0xc1:0},quiet={0xc1:0,0xd6:45},levels={0xc1:3})
if __name__=='__main__':
    kind=sys.argv[1]; part,parts=int(sys.argv[2]),int(sys.argv[3]); T=Tally(); t=time.time()
    if kind=='single':
        cf=sys.argv[4] if len(sys.argv)>4 else 'none'; ONLY=sys.argv[5] if len(sys.argv)>5 else ''; RAW=RAW if cf=='none' else [0x40,0x68,0x84,0xa0]; job=[(b,f,d,r) for b in(KIND if cf!='quiet' else ['X','K','Ka','MRCD']) if ONLY in('',b) for f in FREQ[b] for d in(1,2,3) for r in RAW]+[('Laser',g,0,0) for g in range(0,13,1 if cf=='none' else 4) if ONLY in('','Laser')]
        for i,(b,f,d,r) in enumerate(job):
            if i%parts!=part: continue
            z=[]
            for fw in('stock','ours'):
                c=Car(fw,cfg=CFGS[cf]); c.gps(speed=30 if cf=='quiet' else 67); c.run(700+37*(i%11)); t0=c.now=1100
                for k in range(20): c.laser(t0+k*100,f) if b=='Laser' else c.radar(t0+k*100,b,d,r,f)
                if cf=='press': c.tap(t0+900,'mute',150)
                c.run(2100)
                c.until(9000,lambda: c.rh(0x20000030)==0); c.run(300)
                z.append(c)
            T.check((b,f,d,hex(r)),*z,1100)
    if kind=='multi':        # PART = seed: random drives with several signals: at once, flickering, swapping, turning round, jumping in strength, vanishing, laser in between
        for n in range(parts):
            R=random.Random(part*1000+n); sigs=[]; ev=[]; t0=1100
            for i in range(R.choice([1,2,2,3,4])):
                b=R.choice(list(KIND)); sigs.append(dict(b=b,f=R.choice(FREQ[b])+R.randrange(-60,61),d=R.randrange(1,4),r=R.choice(RAW),a=t0+R.randrange(0,2500),z=0,kind=R.choice('steady steady flicker turn jump ramp'.split()))); sigs[-1]['z']=sigs[-1]['a']+R.randrange(150,4000)
            packs=R.random()<.6; step=R.choice([60,100,150,250]); tm=t0
            while tm<t0+5000:
                on=[]
                for q in sigs:
                    if not q['a']<=tm<q['z']: continue
                    if q['kind']=='flicker' and R.random()<.5: continue
                    if q['kind']=='turn' and R.random()<.15: q['d']=R.randrange(1,4)
                    if q['kind']=='jump' and R.random()<.2: q['r']=R.choice(RAW)
                    if q['kind']=='ramp': q['r']=min(255,max(0x30,q['r']+R.randrange(-6,14)))
                    on.append((q['b'],q['d'],q['r'],q['f']))
                R.shuffle(on)
                if packs and on: ev.append((tm,packframe(on[:3])))
                for i,o in enumerate(on if not packs else on[:1]): ev.append((tm+i*3,frame(KIND[o[0]],*o[1:])))
                tm+=step
            las=[t0+R.randrange(4500)] if R.random()<.25 else []; mute=R.randrange(400,4000) if R.random()<.3 else 0; z=[]
            for fw in('stock','ours'):
                c=Car(fw,cfg=CFGS[R.choice(['none']) if 0 else ['none','automute','voiceoff','levels'][n%4]]); c.run(700); [c.send(*e) for e in ev]; [c.laser(x+k*90,n%13) for x in las for k in range(3)]
                if mute: c.tap(t0+mute,'mute',120)
                c.run(5600); c.until(9000,lambda: c.rh(0x20000030)==0); c.run(300); z.append(c)
            T.check((part,n,[(q['b'],q['kind']) for q in sigs],'laser' if las else '','mute' if mute else ''),*z,1100)
    if kind=='gps':         # PART = seed: GPS found and lost, cameras coming closer, speed limits, overspeed, radar on top
        for n in range(parts):
            R=random.Random(part*1000+n+7); t0=1100; ev=[]; start=R.random()<.35; found=t0+R.randrange(500,4000); lost=t0+R.randrange(4500,7000) if R.random()<.3 else 0; what=R.choice(['message','fixed','limit','over','none']); at=t0+R.randrange(1500,4000)
            rad=[(R.choice(['X','K','Ka']),R.randrange(1,4),R.choice(RAW),t0+R.randrange(500,6000),R.randrange(300,2500)) for _ in range(R.choice([0,1,2]))]; z=[]; typ=R.randrange(1,4); mute=R.random()<.25
            for fw in('stock','ours'):
                c=Car(fw,cfg={0xc8:1,0xc1:0,5:n%4!=3,**({0xc3:55} if what=='over' else {})}); G=0x200005be; c.w8(0x2000008b,1)
                def beat(c=c,k=[0]):          # the GPS chip's message, once a second
                    k[0]+=1; ok=(not start or c.now>=found) and not(lost and c.now>=lost)
                    if ok:
                        c.w8(G,1); c.w16(0x2000008c,30000); left=max(0,900-(c.now-at)//10)
                        if what=='message' and c.now>=at and left: c.w8(0x20000051,1+typ); c.w16(0x20000052,left)
                        if what=='fixed' and at<=c.now<at+4000: c.w8(G+9,typ); c.w16(G+12,left)
                        elif what=='limit' and at<=c.now<at+4000: c.w8(G+5,55)
                        else: c.w8(G+9,0x7f); c.w8(G+5,0)
                    elif lost and c.now>=lost and c.rh(0x2000008c)>50: c.w16(0x2000008c,30)          # the last bit of stock's half minute without a message
                    c.at(c.now+1000,beat)
                if start: c.w8(G,0); c.w8(0x2000008a,0)
                c.at(20,beat); [c.radar(a+k*100,b,d,r,FREQ[b][0]) for b,d,r,a,l in rad for k in range(l//100)]
                if mute: c.tap(at+900,'mute',120)
                c.run(9500); z.append(c)
            T.check((part,n,what,typ,'starts without GPS' if start else '','loses GPS' if lost else '',[(q[0],q[3],q[4]) for q in rad],'mute' if mute else ''),*z,100)
    T.report(); print('%.0f s'%(time.time()-t))
