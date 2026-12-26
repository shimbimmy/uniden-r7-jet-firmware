# fast.py : a fast stand-in for theme/lcd.py's R7 (the bench's emulator compiled for this computer, 50 to 100 times quicker) that also watches memory. used by touch.py, fuzz.py and others
# z=R7('ui_j7.bin'); z.call(addr,...); z.m.mem_read / mem_write; z.log(kind) -> [(pc, addr)]; z.cov() -> addresses that ran. waits and the sound chip are skipped as in the bench
import ctypes,os,re,struct,subprocess,sys,bisect,hashlib
HERE=os.path.dirname(os.path.abspath(__file__)); TH=os.environ.get('THEME',HERE+'/../theme')
LIGHT='-DLIGHT' if os.environ.get('LIGHT') else ''
def build():
    s=open(HERE+'/../bench/cpu.c').read(); f=open(HERE+'/fast.c').read(); so=HERE+'/../out/fast_%s.so'%hashlib.md5((s+f+LIGHT).encode()).hexdigest()[:10]
    if os.path.exists(so): return so
    def r(a,b,n=1):
        nonlocal s; assert s.count(a)==n,(a,s.count(a)); s=s.replace(a,b)
    r('static void bad(u32 k){','/*TRACE*/\nstatic void bad(u32 k){')
    for w in(32,16,8): r('static inline u32 rd%d(u32 a){'%w,'static inline u32 rd%d(u32 a){ trr(a,%d); '%(w,w//8))
    r('static inline void wr(u32 a,u32 v,u32 n){','static inline void wr(u32 a,u32 v,u32 n){ trw(a,n); ')
    r('u32 h=*(u16*)(flash+pc);','trx(pc); u32 h=*(u16*)(flash+pc);')
    r('case 1:R[rd]=b?(a==','case 1:if(!b)ev(7,curpc,0);R[rd]=b?(a=='); r('case 3:R[rd]=b?a/b:0;','case 3:if(!b)ev(7,curpc,0);R[rd]=b?a/b:0;')
    r('u32 r=sh(R[rn],h>>5&3,R[rm]&255);','if((R[rm]&255)>31)ev(8,curpc,0); u32 r=sh(R[rn],h>>5&3,R[rm]&255);'); r('u32 op=h>>6&15; r=sh(','u32 op=h>>6&15; if((R[b]&255)>31)ev(8,curpc,0); r=sh(')
    r('case 13:r=R[a]=R[a]*R[b];','case 13:{ s64 q=(s64)(s32)R[a]*(s32)R[b]; if(q!=(s32)q)ev(9,curpc,0); } r=R[a]=R[a]*R[b];'); r('case 0: R[rd]=q==1?','case 0: { s64 q2=(s64)(s32)a*(s32)b; if(q2!=(s32)q2)ev(9,curpc,0); } R[rd]=q==1?')
    r('if(w==0||w==3){ bad(3); return; }','if(w==0||w==3){ bad(3); return; } tru(a);'); r('a=P?x:b; if(L){ u32 v=rd32(a),q=rd32(a+4);','a=P?x:b; tru(a); if(L){ u32 v=rd32(a),q=rd32(a+4);')
    r('case 24:{ u32 r=h>>8&7,p=R[r];','case 24:{ u32 r=h>>8&7,p=R[r]; tru(p);'); r('case 25:{ u32 r=h>>8&7,p=R[r];','case 25:{ u32 r=h>>8&7,p=R[r]; tru(p);')
    a,b=f.split('u32 run(u32 max,u32 skip);\n'); s=s.replace('/*TRACE*/',a)+'\n'+b
    os.makedirs(HERE+'/../out',exist_ok=True); c=so[:-3]+'.c'; open(c,'w').write(s); subprocess.run(['clang','-O3','-march=native',*LIGHT.split(),'-w','-shared','-fPIC','-fno-strict-aliasing','-o',so+'.tmp%d'%os.getpid(),c],check=True); os.replace(so+'.tmp%d'%os.getpid(),so); return so
SO=build(); IPMS=int(os.environ.get('IPMS','33500'))          # IPMS=25000: a chip a quarter slower than we think
STUB=[0x1fa48,0x1fa68,0x1faf4,0x1fae8,0x1b280,0xe750,0xd31c,0x1b67c]          # the sound chip, and the radar chip (its answer; its settings need floating point)
class Mem:
    def __init__(s,z): s.z=z
    def mem_read(s,a,n): b,o=s.z._at(a,n); return bytearray(ctypes.string_at(b+o,n))
    def mem_write(s,a,d): d=bytes(d); b,o=s.z._at(a,len(d)); ctypes.memmove(b+o,d,len(d)); (ctypes.memset(s.z.ini+o,1,len(d)) if a>=0x20000000 and a<0x20010000 else 0)
class R7:
    def __init__(s,fn=None,theme=6,stubs=STUB,irq=False):
        import shutil,tempfile
        fd,p=tempfile.mkstemp(suffix='.so'); os.close(fd); shutil.copyfile(SO,p); e=s.e=ctypes.CDLL(p); os.unlink(p)     # its own copy: the emulator keeps its state in globals
        for n in('p_flash','p_ram','p_per','p_fb','p_reg','p_own','p_ini','p_cov','p_log'): f=getattr(e,n); f.restype=ctypes.c_void_p; setattr(s,n[2:] if n!='p_log' else 'logp',f())
        for n in('run','irq','g_fault','g_faultpc','g_n','g_oob','g_npx','g_logn','g_spmin','g_cur','g_gap','g_gapat'): getattr(e,n).restype=ctypes.c_uint32
        s.m=Mem(s); s.u=open(fn or TH+'/ui_j7.bin','rb').read(); e.reset(); ctypes.memmove(s.flash,s.u,len(s.u)); s.reg_=(ctypes.c_uint32*16).from_address(s.reg); s.stub=set(stubs); s.delay=0; s.onwait=None; s.onms=None; s.onstub=None; s.watch={}; s.ms=0; s.acc=0; s.useirq=irq; s.n=0; s.limit=400_000_000; s.div=1; s.sub=0          # div: interrupts per millisecond (10 in the real chip; 1 is enough where only the interruption matters)
        e.g_spbig.restype=ctypes.c_uint32; s.m.mem_write(0x40000000,struct.pack('<I',0 if os.environ.get('NOBIG') else 0x44209))          # the chip's own number. NOBIG=1: a chip we don't know, nothing above 8 KB is used
        for a in [0xf570,*stubs]: e.hook(a)
        ctypes.memset(s.per+0x4800,0,0); s.m.mem_write(0x40004800,b'\1\0\0\0'*64)
        for k in range(2): a=struct.unpack_from('<4I',s.u,0x2f78c+16*k); s.call(a[3]&~1,a[0],a[1],a[2])
        s.m.mem_write(0x200008ec+0xb7,[theme]); s.m.mem_write(0x200001a4,struct.pack('<I',0x20000aac)); s.m.mem_write(0x20000aac,struct.pack('<IIBBHHH',0,0xffff,16,0,175,59,0)); s.call(0x9980,theme)
    def _at(s,a,n):
        if a<0x40000: return s.flash,a
        if 0x20000000<=a and a+n<=0x20010000: return s.ram,a-0x20000000
        if 0x40000000<=a<0x40100000: return s.per,a-0x40000000
        raise ValueError(hex(a))
    def rb(s,a): return s.m.mem_read(a,1)[0]
    def rh(s,a): return struct.unpack('<H',s.m.mem_read(a,2))[0]
    def w8(s,a,*v): s.m.mem_write(a,bytes(x&255 for x in v))
    def w16(s,a,v): s.m.mem_write(a,struct.pack('<H',v&65535))
    def stubat(s,a): s.stub.add(a); s.e.hook(a)
    def watchat(s,a,f): s.watch[a]=f; s.e.hook(a)          # calls f each time the code gets to a, then goes on
    def tick(s,ms): s.w16(0x20000516,s.rh(0x20000516)+ms)
    def call(s,f,*a,sp=0x20001ee0):
        R=s.reg_; 
        for i,v in enumerate(a[:4]): R[i]=v&0xffffffff
        for i,v in enumerate(a[4:]): s.m.mem_write(sp+4*i,struct.pack('<I',v&0xffffffff))
        keep=[(0x11111111*i)&0xffffffff for i in range(4,12)]
        for i in range(8): R[4+i]=keep[i]
        R[13]=sp; R[14]=0xFFFFFFF1; R[15]=f&~1; tot=0; skip=0
        while 1:
            P=IPMS//s.div; k=s.e.run(max(P-s.acc,1),skip); skip=0; n=s.e.g_n(); tot+=n; s.acc+=n; s.n+=n
            if s.acc>=P:
                s.acc=0; s.sub+=1
                if s.useirq:
                    q=s.e.irq(0xc85); 
                    if q!=1: raise RuntimeError('interrupt ended with %d at %#x'%(q,s.e.g_cur()))
                else: s.tick(1)
                if s.sub>=s.div:
                    s.sub=0; s.ms+=1
                    if s.onms: s.onms()
            if k==1: break
            if k==2:
                pc=R[15]
                if pc in s.watch: s.watch[pc](); skip=1; continue
                if pc==0xf570:
                    s.delay+=R[0]
                    if R[0]: s.e.s_feed()          # stock's wait resets the watchdog as it goes; a wait of 0 does not
                    if s.onwait: s.onwait(R[0])
                    s.w16(0x20000516,R[0])
                elif s.onstub: ret=s.onstub(pc,R[0],R[1],R[2],R[3]) or 0; R[0]=ret; R[15]=R[14]&~1; continue
                R[0]=0; R[15]=R[14]&~1
            if k==3 and getattr(s,'skipfp',0) and s.e.g_fault()==4:          # only for tools that ask: step over stock's floating point (values are then wrong, the way through the code is not)
                pc=s.e.g_faultpc(); h1,h2=struct.unpack('<HH',s.m.mem_read(pc,4))
                if h1>>8 in(0xec,0xed,0xee) and h2>>9&7==5:
                    s.e.s_fault(); R[15]=pc+4
                    if h1&0xffbf==0xed2d: R[13]-=4*(h2&255)
                    if h1&0xffbf==0xecbd: R[13]+=4*(h2&255)
                    continue
            if k==3: q=(s.e.g_fault(),s.e.g_faultpc(),hex(R[14]),[hex(x) for x in R[:13]]); s.e.s_fault(); raise RuntimeError('fault %d at %#x from %s, registers %s'%q)
            if tot>s.limit: raise RuntimeError('never returns: %#x, now at %#x'%(f,R[15]))
        s.cost=tot
        if R[13]!=sp or [R[4+i] for i in range(8)]!=keep: raise RuntimeError('registers or stack changed by %#x'%f)
        return R[0]
    def fbuf(s): return bytes(ctypes.string_at(s.fb,21120))
    def img(s,k=1):
        from PIL import Image
        v=struct.unpack('<10560H',s.fbuf()); i=Image.new('RGB',(176,60)); i.putdata([((x>>11)*255//31,(x>>5&63)*255//63,(x&31)*255//31) for x in v]); return i.resize((176*k,60*k),0)
    def own_areas(s,areas):
        for a,n in areas: ctypes.memset(s.own+a,1,n)
    def log(s,*kinds):
        import numpy as np; assert s.e.g_logn()!=0xffffffff,'log full'; q=np.frombuffer((ctypes.c_uint64*(1<<23)).from_address(s.logp),dtype=np.uint64); q=q[q!=0]; k=(q>>np.uint64(56)).astype(int); o=[]
        for x in kinds: r=q[k==x]; o.append(sorted(zip(((r>>np.uint64(32))&np.uint64(0xffffff)).astype(int).tolist(),(r&np.uint64(0xffffffff)).astype(np.int64).tolist())))
        return o if len(kinds)>1 else o[0]
    def covered(s): return [i*2 for i,b in enumerate(ctypes.string_at(s.cov,0x20000)) if b]
def areas(theme=TH):
    g={}; f=theme+'/pockets.py'; exec(open(f).read(),g) if os.path.exists(f) else g.update(ALL=dict(eval('dict('+re.search(r'P=dict\((.*)\)\n',open(theme+'/fit.py').read()).group(1)+')'),text=(0x2372c,33630))); return sorted(g['ALL'].values())          # v208 kept its list in fit.py
def syms(elf=TH+'/shark.elf'): return {p[-1]:int(p[0],16)&~1 for p in (l.split() for l in subprocess.check_output(['nm',elf],text=True).splitlines()) if len(p)==3 and not p[2].startswith('$')}
class Names:
    def __init__(s,elf=TH+'/shark.elf'): q=sorted((v,k) for k,v in syms(elf).items() if v<0x40000); s.a=[x for x,_ in q]; s.n=[y for _,y in q]
    def __call__(s,a): i=bisect.bisect_right(s.a,a)-1; return s.n[i] if i>=0 else hex(a)
