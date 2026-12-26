# fit.py: spreads shark.o's functions over the free pockets of flash and writes l.ld. biggest first, each into the pocket it fills best; what is left goes in the main area
import subprocess
from pockets import P,TEXT,ALL
def secs(o):
    r=[]
    for l in subprocess.check_output(['llvm-readelf','-SW',o],text=True).splitlines():
        p=l.replace('[ ','[').split()
        if len(p)>7 and p[0].startswith('[') and p[2]=='PROGBITS' and 'A' in p[7]: r.append((p[1],int(p[5],16),max(4,int(p[10])) if len(p)>10 and p[10].isdigit() else 4))
    return r
up=lambda n:(n+3)&~3
sh,bo=secs('shark.o'),secs('boom.o'); use={k:0 for k in P}; use['rx1']=sum(up(n) for s,n,_ in bo if s.startswith('.text'))
def room(k): a,n=ALL[k]; return n-(-a%4)&~3
mv=[]; use.update(text=0,high=0)          # what can go anywhere, and (hi) also into the extra flash. what can go only there stays in use['high']
for s,n,_ in sh+bo+secs('hot.o'):
    k=s.split('.')[1]
    if k in P: use[k]+=up(n)
    elif s.startswith('.high'):
        if s.count('.')>2: mv.append((up(n),s,True))
        else: use['high']+=up(n)
    elif s.startswith(('.text.','.rodata.')) and (s,n,_) in sh and '.str' not in s and '.cst' not in s: mv.append((up(n),s,False))
    elif s.startswith(('.text','.rodata','.data')) and (s,n,_) in sh or s.startswith('.rodata'): use['text']+=up(n)
mv=[m for m in mv if m[0]]; free={k:room(k)-use[k] for k in ALL}; print('to place %d, room %d'%(sum(m[0] for m in mv),sum(free.values())))
assert min(free.values())>=0,free
def fill(c,want):          # which of c add up to want, or as near under it as they can. bigger ones first, so the small ones are left for later
    at={0:None}
    for i,m in enumerate(c):
        for v in sorted(at,reverse=True):
            if v+m[0]<=want and v+m[0] not in at: at[v+m[0]]=(i,v)
        if want in at: break
    v=max(at); r=[]
    while at[v]: i,v=at[v]; r.append(c[i])
    return r
import random
for seed in range(200):          # the pockets first, from small to big, the main area, and the extra flash takes the rest
    R=random.Random(seed); left=sorted(mv,key=lambda m:(-m[0]*(1+R.random()*(seed>0)*.5),m[1])); put={}
    for k in sorted(P,key=lambda k:free[k])+['text']:
        c=left if k!='text' else [m for m in left if not m[2]]+[m for m in left if m[2]]
        if k=='text': low=[m for m in left if not m[2]]; w=free[k]-sum(m[0] for m in low); put[k]=low+(fill([m for m in left if m[2]],w) if w>=0 else [])
        else: put[k]=fill(sorted(c,key=lambda m:m[2]),free[k])
        for m in put[k]: left.remove(m)
    over=max(sum(m[0] for m in left)-free['high'],sum(m[0] for m in put['text'])-free['text']); assert seed<199 or over<=0,'%d bytes do not fit'%over
    if over<=0 and not any(not m[2] for m in left): break
put={k:[m[1] for m in v] for k,v in put.items()}; rest=put.pop('text')
# named one by one: a catch-all here would swallow what was picked for the pocket after it
L='SECTIONS{ clr_resume = 0x5bb8; menu_end = 0x9946; del_end = 0x3146; vol_end = 0x48b0; tvol_end = 0x4220; left_resume = 0x966c; alert_resume = 0x7344; frame_entry = 0x93c0; flag_entry = 0x9a90;\n'
for k,(a,n) in sorted(P.items(),key=lambda z:z[1][0]):
    if k=='extra': L+=' .text %#x : { '%TEXT[0]+' '.join(f'shark.o({s})' for s in rest)+' *(.text) *(.rodata) *(.rodata.str*) *(.rodata.cst*) *(.data*) }\n'
    L+=f' .{k} {a:#x} : {{ '+('boom.o(.text*) ' if k=='rx1' else '')+f'*(.{k}*) '+' '.join(f'shark.o({s})' for s in put[k])+' }\n'
L+=' .high 0x2fa00 : { KEEP(*(.high.a*)) *(.high*) }\n'
open('l.ld','w').write(L+' /DISCARD/ : { *(.ARM*) *(.comment) *(.bss*) *(.note*) } .symtab : { *(.symtab) } .shstrtab : { *(.shstrtab) } .strtab : { *(.strtab) } }\n')
