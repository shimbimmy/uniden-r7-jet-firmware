# live.py : a whole detector. runs the real main loop (0x1112a: buttons, animation beat, radar and GPS messages, sounds, pictures) with the real timer interrupt (ten a millisecond),
# and feeds it the messages the radar board really sends (serial port 5, 115200 baud, 128 byte buffer) and the buttons as pins. stock and ours can be given the same drive.
# c=Car('ours'|'stock'|path); c.radar(ms,kind,dir,strength,freq) ; c.run(ms); c.log = [(ms,'sound'|'hush'|'show',...)]
import sys,os,struct,random; os.environ.setdefault('LIGHT','1'); sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from fast import *
KIND=dict(X=1,K=2,Ka=3,MRCD=5,GatsoR3=8,GatsoR4=9,Kq=6); FLAG=dict(X=4,K=2,Ka=1,Laser=8,MRCD=0x40,GatsoR3=0x100,GatsoR4=0x80,Kq=0x10); LISTCODE=dict(X=1,K=2,Ka=3,MRCD=6,GatsoR3=7,GatsoR4=8,Kq=4)
def frame(kind,d,st,f):
    if kind==5: f-=5000
    b=bytes([0x80|kind])+b'%X'%{0:0,1:2,2:4,3:6}[d]+b'%02X%04X'%(st,f); x=0
    for c in b: x^=c
    return b+b'%02X'%x
def packframe(items):               # up to three threats, (kind,dir,strength,freq)
    b=bytes([0x87])
    for i in range(3):
        if i<len(items): k,d,st,f=items[i]; f-=5000*(k=='MRCD'); b+=b'%X%02X%04X%X'%(LISTCODE[k],st,f,{0:0,1:2,2:4,3:6}[d])
        else: b+=b'00000000'
    x=0
    for c in b: x^=c
    return b+b'%02X'%x
PINS=dict(mute=0x40004860,mark=0x40004864,vol_up=0x40004870,menu=0x40004874,vol_dn=0x40004878,plug=0x40004924,power=0x40004934)          # plug: the mute button on the cable. it and power are pressed when high
class Car(R7):
    IDLE=2; made=0
    def __init__(s,fw='ours',seed=None,boot=False,cfg=None):
        if seed is None: seed=Car.made; Car.made+=1
        fn={'ours':TH+'/ui_j7.bin','stock':HERE+'/../ref/ui.bin'}.get(fw,fw); R7.__init__(s,fn,5 if fw=='stock' else 6,stubs=[],irq=True); s.div=10; s.stock=fw=='stock'; s.log=[]; s.q=[]; s.now=0; s.tx=bytearray(); s.lost=0; s.rec=None; s.shots=[]; s.wdog=0; s.raw=s.st=None; s.adc=1935; s.pend=None
        for a in(0x1f324,0x1fae8,0xbb8,0xb7c,0xf964,0xf5f4,0xf4cc,0x2b88,0xd31c,0xd330,0xe750,0x4b24): s.stubat(a)          # the last five: GPS messages and the radar board setup (floating point, which this emulator lacks) and saving a setting to the flash chip
        s.stops={struct.unpack('<I',s.m.mem_read(0x200000e4,4))[0]&~1}; [s.stubat(a) for a in s.stops if a]
        s.onstub=s.heard; s.onms=s.tickms; s.onwait=s.sleep; [s.m.mem_write(a,b'\0\0\0\x10') for a in(0x40070018,0x40074018,0x40075018)]; C=0x200008ec
        if os.environ.get('GPSMS'):          # the same chip, answering after this many ms (byte 0xd5 in stock's answer box)
            D=int(os.environ['GPSMS']); s.gpsq=None; s.watchat(0x1b890,lambda: setattr(s,'gpsq',s.now)); old=s.onms
            def ms(*a):
                if s.gpsq is not None and s.now-s.gpsq>=D: s.gpsq=None; s.w8(0x20000618,0xd5)
                return old(*a)
            s.onms=ms
        if os.environ.get('GPSACK'): s.stubat(0xffe0)          # the question to the GPS chip at every X and K message (mute memory). nobody answers here, so stock waits 60 ms each time; with GPSACK=1 it is answered at once
        s.stubat(0x18010); s.stubat(0x103ec); s.call(0x1cf48); s.w8(C+0xcd,0)          # stock's own factory settings
        s.w8(C+0xd1,1); s.w8(C+0xc8,0); s.w8(0x20000349,1); s.w16(0x200003b4,0xffff); s.w16(0x200003b6,0xffff); s.w8(0x200005be+9,0x7f); s.w8(C+0x10c,0); s.w8(C+0xc7,1); s.w8(C+0xc6,1); s.w8(C+2,1); s.w8(C+6,0); s.w8(0x2000001e,1); s.w16(0x2000008c,30000); s.m.mem_write(0x20000064,struct.pack('<I',3600000)); s.w16(0x20000024,10000); s.w16(0x20000026,1500); s.w16(0x20000028,10000); s.w16(0x2000002a,1500)          # +6: 0 = X band on (factory setting is off). +2: a GPS board answers (stock copies +1 there when it starts)
        for k,v in(cfg or{}).items(): s.w8(C+k,v)
        s.w8(0x200001c4,1 if 0 else 2,0,1); s.gps(67,1,12,30); s.w8(0x200001ab,1); s.w8(0x200001d4,1)
        s.watchat(0x7340,lambda: s.drew()); s.watchat(0x6e68,lambda: s.page('gps',s.reg_[0])); s.watchat(0x6efc,lambda: s.page('camera',s.reg_[0])); s.watchat(0x8e58,lambda: s.page('home')); s.lastpage=None
        for p in PINS: s.press(p,0)
        if not s.stock: s.m.mem_write(0x20001ef8,bytes(0x108)); s.w8(0x20001f01,22); s.w16(0x20001fca,2300)
        if not s.stock and not boot and s.m.mem_read(0x2fa00,4)!=b'\xff'*4:          # without the boot film nobody picks a background: the four in turn, or by the seed, or env BG=0-3, BG=old for the old hills
            g=os.environ.get('BG',str(seed%4)); s.bg=g; s.w8(0x20001f02,0 if g=='old' else 128|int(g)<<4)
    def gps(s,speed=None,head=None,h=None,m=None,fix=1,alt=840):
        G=0x200005be; s.w8(G,fix); 
        if speed is not None: s.w8(G+4,speed)
        if head is not None: s.w8(G+3,head)
        if h is not None: s.w8(G+1,h,m or 0)
        s.w8(G+6,alt&255,alt>>8,0); s.w8(0x20000570,fix,26,6,21,((h or 12)+5)%24,m or 0); s.w8(0x2000008a,fix)
    def page(s,*p):
        if p!=s.lastpage: s.lastpage=p; s.log.append((s.now,'page')+p); s.pend=(s.now,)+p
    def drew(s):
        k,v,f,d=(int.from_bytes(s.m.mem_read(0x20000abc+4*i,4),'little') for i in range(4)); s.page('alert',k,v,f,d)
    def laser(s,t,gun=0): s.q.append((t,gun)); s.q.sort(key=lambda x:x[0])          # nine light pulses, timed as the pulse interrupt leaves them
    def heard(s,pc,a,b,*_):
        if pc==0x1f324: s.log.append((s.now,'sound',a,b)); s.w16(0x200003bc,a)
        elif pc==0x1fae8: s.log.append((s.now,'hush')); s.w16(0x200003bc,0)
        elif pc in s.stops: s.log.append((s.now,'stop'))
        elif pc==0xbb8: s.e.s_feed()
        elif pc==0x4b24: return s.adc          # the car's voltage
        elif pc==0xe750: s.asked=getattr(s,'asked',0)+1; return 1          # the radar board says 'got it'
    def tickms(s):
        s.now+=1
        while s.q and s.q[0][0]<=s.now:
            x=s.q.pop(0)[1]
            if isinstance(x,bytes): s.tx+=x; continue
            if callable(x): x(); continue
            if s.rb(0x20000e8d)<9:
                t=struct.unpack_from('<I',s.u,0x2dfa8+16*x+8)[0]*12//5; [s.m.mem_write(0x20000e90+4*i,struct.pack('<I',t if i else 0)) for i in range(9)]; s.w8(0x20000e8d,9)
        n=11+(s.now%2)          # 11.5 characters a millisecond
        while n and s.tx:
            B=0x200007c4; w,r=s.m.mem_read(B,2); c=s.tx.pop(0); n-=1; nw=(w+1)&0x7f
            if nw==r%0x80: s.lost+=1; continue
            s.w8(B+2+w,c); s.w8(B,nw)
        if s.rec: s.rec(s)
        raw=ctypes.string_at(s.ram+0x30,16),ctypes.string_at(s.ram+0x349,1),ctypes.string_at(s.ram+0x1e2,1)
        if raw!=s.raw:
            s.raw=raw; r,m,e=raw; st=(r[0]|r[1]<<8,m[0],e[0],r[12],r[14],r[8]|r[9]<<8)          # flags, page shown, main/other, strength, direction, frequency
            if st!=s.st: s.st=st; s.log.append((s.now,'state')+st)
    def send(s,t,b): s.q.append((t,b)); s.q.sort(key=lambda x:x[0])
    def radar(s,t,kind,d,st,f): s.send(t,frame(KIND[kind],d,st,f))
    def press(s,name,down=1): s.m.mem_write(PINS[name],bytes([int(bool(down))^(name not in('plug','power')),0,0,0]))
    def at(s,t,f): s.q.append((t,f)); s.q.sort(key=lambda x:x[0])
    def tap(s,t,name,ms=120): s.at(t,lambda: s.press(name)); s.at(t+ms,lambda: s.press(name,0))
    def sleep(s,n):         # the quick way through a wait: the interrupt still runs ten times a millisecond
        for _ in range(n):
            if s.e.irqs(0xc85,10)!=1: raise RuntimeError('interrupt')
            s.ms+=1; s.tickms()
    def turn(s):
        for f in(0x24d8,0x1c1a0,0x5654,0x1c1ac): s.call(f)
        if s.pend: s.log.append((s.now,'shown')+s.pend); s.pend=None          # that page is now finished on the glass
        s.e.s_feed(); s.w8(0x2000007c,0)
    def until(s,ms,f,step=50):          # at most ms, stops once f() holds
        e=s.now+ms
        while s.now<e and not f(): s.run(step)
    def run(s,ms):
        e=s.now+ms
        while s.now<e:
            a=s.now; s.turn()
            if s.now-a<s.IDLE: s.sleep(s.IDLE-(s.now-a))
if __name__=='__main__':
    import time
    for fw in('stock','ours'):
        c=Car(fw); t=time.time(); c.run(1000); print(fw,'1 s took',round(time.time()-t,2)); 
        [c.radar(c.now+5+i*100,'Ka',1,0x60+i*8,34712) for i in range(12)]; [c.laser(c.now+3000+i*100,0) for i in range(8)]
        c.run(6000); print([x for x in c.log if x[0]>990][:70]); c.img(3).save('/tmp/live_%s.png'%fw)
