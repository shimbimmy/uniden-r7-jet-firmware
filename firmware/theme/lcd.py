import struct,sys
from unicorn import *; from unicorn.arm_const import *
from PIL import Image
class R7:
    def __init__(s,fn,theme=6):
        s.u=open(fn,'rb').read(); m=s.m=Uc(UC_ARCH_ARM,UC_MODE_THUMB|UC_MODE_MCLASS)
        m.mem_map(0,0x40000,UC_PROT_READ|UC_PROT_EXEC); m.mem_write(0,s.u+b'\0'*0)
        m.mem_map(0x20000000,0x10000)
        m.mem_map(0x20010000,0x1000)   # emulator-only call stack
        m.mem_map(0x40000000,0x100000); m.mem_write(0x40004800,b'\1\0\0\0'*64); m.mem_map(0x60000000,0x1000); m.mem_write(0x40000000,struct.pack('<I',0 if __import__('os').environ.get('NOBIG') else 0x44209))
        s.fb=[0]*(176*60); s.x=s.y=s.x0=0; s.cmd=0; s.arg=[]; s.hi=None; s.delay=0; s.frames=[]; s.oob=0; s.n=0
        m.hook_add(UC_HOOK_MEM_WRITE,s.w,begin=0x60000000,end=0x60000fff)
        m.hook_add(UC_HOOK_CODE,s.d,begin=0xf570,end=0xf571)
        for k in range(2):
            a=struct.unpack_from('<4I',s.u,0x2f78c+16*k); s.call(a[3]&~1,a[0],a[1],a[2])
        s.m.mem_write(0x200008ec+0xb7,bytes([theme])); s.m.mem_write(0x20001f00,b'\xa5'*256)
        s.m.mem_write(0x200008ec+0xb7,bytes([theme])); s.m.mem_write(0x200001a4,struct.pack('<I',0x20000aac)); s.m.mem_write(0x20000aac,struct.pack('<IIBBHHH',0,0xffff,16,0,175,59,0))
        s.call(0x9980,theme)
    def w(s,m,ac,a,sz,v,d):
        v&=255
        if a&1==0: s.cmd=v; s.arg=[]; s.hi=None; return
        if s.cmd==0x15:
            s.arg.append(v)
            if len(s.arg)==1: s.x=s.x0=v
        elif s.cmd==0x75:
            s.arg.append(v)
            if len(s.arg)==1: s.y=v
        elif s.cmd==0x5c:
            if s.hi is None: s.hi=v
            else:
                if s.x<176 and s.y<60: s.fb[s.y*176+s.x]=s.hi<<8|v
                else: s.oob+=1
                s.hi=None; s.x+=1; s.n+=1
    def d(s,m,a,sz,x): s.delay+=m.reg_read(UC_ARM_REG_R0); s.frames.append(s.img()); m.reg_write(UC_ARM_REG_PC,m.reg_read(UC_ARM_REG_LR)|1)
    def call(s,f,*a,sp=0x20010f00):
        m=s.m; m.reg_write(UC_ARM_REG_SP,sp)
        for i,v in enumerate(a[:4]): m.reg_write(UC_ARM_REG_R0+i,v)
        for i,v in enumerate(a[4:]): m.mem_write(sp+4*i,struct.pack('<I',v))
        keep=[0x11111111*i for i in range(4,12)]
        for i,v in enumerate(keep): m.reg_write(UC_ARM_REG_R4+i if i<8 else 0,v&0xffffffff)
        m.reg_write(UC_ARM_REG_LR,0x3fff1); m.emu_start(f|1,0x3fff0,count=4000000000)
        assert m.reg_read(UC_ARM_REG_PC)&~1==0x3fff0,(hex(f),hex(m.reg_read(UC_ARM_REG_PC)))
        assert m.reg_read(UC_ARM_REG_SP)==sp and all(m.reg_read(UC_ARM_REG_R4+i)==(v&0xffffffff) for i,v in enumerate(keep)),'regs '+hex(f)
    def img(s,k=4):
        i=Image.new("RGB",(176,60)); i.putdata([((v>>11)*255//31,(v>>5&63)*255//63,(v&31)*255//31) for v in s.fb]); return i.resize((176*k,60*k),0)
