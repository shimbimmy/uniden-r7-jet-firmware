# cycles.py CASE... : drawing time worked out from ARM's published Cortex-M4 cycle costs, instruction by instruction, instead of a flat guess.
# loads 2 (back to back 1 more each), stores 1, taken branch 3, divide 2-12 by size of the answer, push/pop 1+n. no flash wait states and no slow display bus are counted, so the real chip can only be slower
import sys,os,struct,collections; os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../theme')); sys.path.insert(0,'.')
from sim import *
from capstone import *
md=Cs(CS_ARCH_ARM,CS_MODE_THUMB|CS_MODE_MCLASS); info={}
def cls(m,a):
    b=bytes(m.mem_read(a,4)); i=next(md.disasm(b,a,1),None)
    if i is None: return (4,1,'?',())
    n=i.mnemonic.split('.')[0]; ops=i.op_str; r=ops.count(',')+1
    if n.startswith(('push','pop','stm','ldm')): return (i.size,1+r+(3 if 'pc' in ops else 0),'m',())
    if n.startswith(('ldrd','strd')): return (i.size,3,'l',())
    if n.startswith('ldr') : return (i.size,2,'l',())
    if n.startswith('str'): return (i.size,1,'s',())
    if n.startswith(('sdiv','udiv')): return (i.size,0,'d',i.op_str)
    return (i.size,1,'o',())
REG={f'r{k}':UC_ARM_REG_R0+k for k in range(8)}; REG.update({'r8':UC_ARM_REG_R8,'sb':UC_ARM_REG_R9,'r9':UC_ARM_REG_R9,'sl':UC_ARM_REG_R10,'r10':UC_ARM_REG_R10,'fp':UC_ARM_REG_R11,'r11':UC_ARM_REG_R11,'ip':UC_ARM_REG_R12,'r12':UC_ARM_REG_R12,'lr':UC_ARM_REG_LR})
class C:
    def __init__(s): s.cy=s.n=s.half=0; s.nx=None; s.pl=False
    def hook(s,m,a,sz,u):
        k=info.get(a)
        if k is None: k=info[a]=cls(m,a)
        if s.nx is not None and a!=s.nx: s.cy+=2      # the one before was a taken branch
        size,c,t,x=k
        if t=='d':
            p=[q.strip() for q in x.split(',')][-2:]; g=lambda r:m.reg_read(REG[r]); p0,p1=g(p[0]),g(p[1]); sg=lambda v:v-(1<<32) if v>>31 else v; q=abs(sg(p0))//max(1,abs(sg(p1))); c=min(12,2+q.bit_length()//3)
        if t=='l' and s.pl: c-=1                      # pipelined loads
        s.pl=t=='l'; s.cy+=c; s.n+=1; s.half+=sz//2; s.nx=a+size
if __name__=='__main__':
    want=sys.argv[1:] or ['home','aurora','f1','chase','pack8','laser']
    for w in want:
        z=mk('ui_j7.bin'); s=Sim({1:1}); z=s.z; s.step(n=3)
        def vis(k,u,ex,bank,ph): z.m.mem_write(0x20001fca,struct.pack('<H',ph)); M(z,0x20001fc4,[64|k]); M(z,0x20001f03,[ex]); z.m.mem_write(0x20001f04,struct.pack('<H',3600+u)); M(z,0x20000349,[1]); M(z,0x20001fdc,[bank&255,bank&255])
        if w=='home': vis(0,100,0,0,4300); M(z,0x20001fc4,[96])
        elif w=='aurora': vis(2,86,54,20,4300)
        elif w=='f1': vis(27,186,113,-15,4300)
        elif w=='chase': vis(26,264,28,18,4300)
        elif w=='worm': vis(18,155,1,-11,2400)
        elif w=='pack8': s.step(flag=2,freq=24150,lv=8,d=2,items=[(3,8,1),(2,8,3),(1,8,2)],n=12)
        elif w=='laser': s.step(flag=8,gun=2,n=9)
        c=C(); h=z.m.hook_add(UC_HOOK_CODE,c.hook); z.m.ctl_flush_tb(); M(z,0x20001fc8,[0]) if w in('pack8','laser') else 0; beat(z); z.m.hook_del(h)
        print('%-8s instructions %7d  | flat guess in bench %.1f ms | code-size guess in vis2/profa %.1f ms | ARM cycle table %.1f ms = %.2f clocks each'%(w,c.n,c.n/40000,c.half/40000,c.cy/50190,c.cy/c.n))
