# statecheck.py: my_state against the stock routine at 0x77e0 it replaces. random flags, every alert kind: all of RAM must end the same (the stack aside)
import sys,os,struct,subprocess,random; os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../theme')); sys.path.insert(0,'.')
from lcd import *
mine=next(int(l.split()[0],16)&~1 for l in subprocess.check_output(['nm','shark.elf'],text=True).splitlines() if l.split()[-1]=='my_state')
A=R7('../ref/ui.bin',6); B=R7('ui_j7.bin',6); R=random.Random(1); bad=0; N=int(sys.argv[1]) if len(sys.argv)>1 else 1500; seen=set()
RAM=0x20000000; base=bytes(A.m.mem_read(RAM,0x2000)); own=0x1ef8
for n in range(N):
    m=bytearray(base)
    for a,v in ((0x364,R.choice([0,1,2,3,4,5,7,8,10,11,12])),(0x1e2,R.randrange(10)),(0x36d,R.randrange(2)),(0x370,R.randrange(5)),(0x363,R.randrange(2)),(0x362,R.randrange(6)),(0x1b0,R.randrange(2)),(0x1b2,R.randrange(256)),(0x365,R.randrange(2)),(0x397,R.randrange(3)),(0x1ab,R.randrange(2)),(0x1e0,R.randrange(8)),(0x8ec+0xdb,R.randrange(2)),(0x8ec+0xea,R.randrange(2)),(0x8ec+0xd1,1),(0x1fdf,0),(0x1f01,22)): m[a]=v
    k=R.choice([0,1,2,3,4,5,6,7,8,9,10,11,12,13,20]); seen.add(k); m[0xabc:0xabc+16]=struct.pack('<BxxxIII',k,R.choice([0,1,2,3,8]),R.randrange(10000,30000),R.choice([0,1,2,3])); out=[]
    r7=R.randrange(2); lv=R.choice([0xffffffff,0,3])
    for z,f in((A,0x77e0),(B,mine)):
        z.m.mem_write(RAM,bytes(m)); z.m.mem_write(0x20001fc6,struct.pack('<H',0xA55A)); z.call(f,0x20000abc,r7,lv); out.append(bytes(z.m.mem_read(RAM,own)))
    d=[i for i in range(own) if out[0][i]!=out[1][i] and not 0xef8<=i]
    if d:
        bad+=1
        if bad<6: print('kind',k,'r7',r7,'lvl',lv,[(hex(i),m[i],out[0][i],out[1][i]) for i in d[:8]])
print(N,'random states, kinds',sorted(seen),':',bad,'differ')
