# midbeep.py TREE PART PARTS [N] : a radar signal arrives at a random moment of a home picture, visitor or not. ms until the picture stops and the main loop is free to see it (33,500 instructions = 1 ms).
# TREE: a folder with theme/ui_j7.bin and theme/shark.elf. every second picture in a hard turn, one in four with snow, every background, day, dusk and night
import sys,os,random; os.environ['LIGHT']='1'; T,part,parts=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]); N=int(sys.argv[4]) if len(sys.argv)>4 else 300; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from fast import *
S=syms(T+'/theme/shark.elf'); z=R7(T+'/theme/ui_j7.bin'); K=33500.; e0=z.e; at=[1<<62]; hit=[0]
class E:
    def __getattr__(s,n): return s.run if n=='run' else getattr(e0,n)
    def run(s,k,skip):
        d=at[0]-z.n; r=e0.run(max(1,min(k,d)) if 0<d else k,skip)
        if z.n+e0.g_n()>=at[0]: z.w8(0x200007c4,3,0,0x83); z.w8(0x200007c4+0x84,0); hit[0]=z.n+e0.g_n(); at[0]=1<<62
        return r
z.e=E(); z.w8(0x200008ec+0xd1,1); z.w8(0x200008ec+0xc0,1); z.w8(0x20001f01,22); z.w8(0x200005be,1,9,30,1,62,0,78,3,0)
def pic(ev,ex,bg,ph,u,bank,snow,when):
    z.w8(0x200007c4,0,0,0); z.w8(0x200007c4+0x84,255); z.w8(0x20001f02,128|bg<<4); z.w8(0x20000570,0,27,1 if snow else 9,10,18,0); z.w8(0x20001fcf,0); z.w16(0x20001f04,(720 if snow else 3600)+u-1); z.w16(0x20001fca,ph); z.w8(0x20001f03,ex); z.w8(0x20001fc4,64|(ev or 32)); z.w8(0x20001f0c,0); z.w8(0x20001f08,0); z.w8(0x20001fc8,0); z.w8(0x20001fdc,bank&255,bank&255)
    n0=z.n; at[0]=n0+when if when else 1<<62; hit[0]=0; z.call(S['my_scan'],0); at[0]=1<<62; return (z.n-n0), (z.n-hit[0])/K if hit[0] else None
for i in range(5): pic(0,0,1,300,100,0,0,0)
al=[]
for ev in [0,1,2,3,5,6,7,8,11,12,14,16,17,19,23,24,26,27,28,30,129,138,148,4,9,10,13,18,20,21,25,29][part::parts]:
    R=random.Random(ev); r=[]
    for k in range(N):
        q=(R.randrange(128),R.randrange(4),R.choice([300,4400,1130,2400,3700]) if ev<128 else 300 if ev==138 else 2400,R.randrange(3,357),R.choice([0,0,30,-30]),k%4==0); n,_=pic(ev,*q,0); _,w=pic(ev,*q,R.randrange(1,n)); r+=[w] if w is not None else []
    r.sort(); al+=r; print('ev %3d  signals %d  typical %.2f  slowest %.2f ms'%(ev,len(r),r[len(r)//2],r[-1]),flush=True)
al.sort(); print('ALL %d typical %.2f, 99 in 100 under %.2f, slowest %.2f ms'%(len(al),al[len(al)//2],al[len(al)*99//100],al[-1]))
