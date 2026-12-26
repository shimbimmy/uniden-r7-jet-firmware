# pick.py OUT CFLAGS.. -- LLVMFLAGS..: compiles shark.c once up to the last step before machine code, then makes the machine code several times with other settings and keeps the shortest form of every function.
# the C and all rules of the language are done with by then, so every form does the same thing; only length (and a little speed) differs
import sys,subprocess,re
from concurrent.futures import ThreadPoolExecutor as E
out=sys.argv[1]; a=sys.argv[2:]; i=a.index('--'); cf,lf=a[:i],a[i+1:]; T='/tmp/pick_'+out.replace('/','_')
S,F,I,A,C,M,G,H,P='-pre-RA-sched=source','-pre-RA-sched=fast','-pre-RA-sched=list-ilp','-disable-shifter-op','-disable-constant-hoisting','-disable-machine-cse','-greedy-reverse-local-assignment','-consthoist-with-block-frequency=false','-regalloc-csr-first-time-cost=10'
FORMS=[[],[S,A,C,M],[F,H,A],[S,H,G,P],[A,C],[A,F,'-disable-cgp',G],[H,G,P],[A,C,I],[S,A,G,P],[H,A,M],[I],[F,G],[M,G],[A,C,F],[A,C,G,P],[C],[S,H,C,M],[A,F,M],[S,M,H],[S,A,C],[A,M,G,P],[S],[S,A],[F],['-disable-cgp',G],['-disable-peephole']]
def run(*c): return subprocess.run(c,check=True,capture_output=True,text=True).stdout
subprocess.run(['clang',*cf,*sum((['-mllvm',x] for x in lf),[]),'-S','-emit-llvm',out[:-1]+'c','-o',T+'.ll'],check=True)
LL=['llc-18','-O2','-float-abi=soft','-relocation-model=static','-function-sections','-data-sections',*lf]
def form(k):
    f=FORMS[k]; m=[x for x in LL if x.split('=')[0] not in {y.split('=')[0] for y in f}]+f+['-enable-machine-outliner=never']*(k>0)          # the first form also shares pieces between functions; one that beats it does without
    for t in('obj','asm'): run(*m,'-filetype='+t,T+'.ll','-o',f'{T}_{k}.{t}')
    size={p[3]:int(p[1],16) for p in (l.split() for l in run('llvm-nm','-S',f'{T}_{k}.obj').splitlines()) if len(p)==4 and p[2] in 'tT'}
    s=open(f'{T}_{k}.asm').read(); b={m[1]:m for m in re.finditer(r'^\t\.type\t(\S+),%function\n.*?^\t\.size\t\1, .*?\n',s,re.M|re.S)}; return size,s,b
with E(4) as e: R=list(e.map(form,range(len(FORMS))))
z0,s,b0=R[0]; got=0; o=[]; at=0
for n,m in b0.items():
    k=min(range(len(R)),key=lambda k:(R[k][0].get(n,1<<30),k)); o.append(s[at:m.start()]); at=m.end(); x=(R[k][2][n] if k else m)[0]; got+=z0[n]-R[k][0].get(n,0)
    for l in set(re.findall(r'^(\.L[\w.$]+):',x,re.M)) if k else (): x=re.sub(re.escape(l)+r'(?![\w.$])',l+'_f%d'%k,x)          # its own labels, so that two forms never share one
    o.append(x)
o.append(s[at:])
# what may live in the extra flash gets a section for each function and table too, so that fit.py can fill the other areas with it
cur=''; z=[]; kind={m[1]:m[2] for x in o for m in re.finditer(r'\.type\t(\S+),%(\w+)',x)}
for l in ''.join(o).split('\n'):
    m=re.match(r'\t\.section\t([^,\s]+)',l); cur=m[1] if m else '.text' if l=='\t.text' else cur
    f=re.match(r'\t\.type\t(\S+),%function',l); n=f[1] if f else l[:-1] if l.endswith(':') and kind.get(l[:-1])=='object' else None
    if n and cur in('.high.t','.high.d') and f: z.append('\t.section\t.high.t.%s,"ax",%%progbits\n\t.p2align\t2'%n)
    if n and cur=='.high.d' and not f: z.append('\t.section\t.high.d.%s,"a",%%progbits\n\t.p2align\t2'%n)
    z.append(l)
    if cur=='.high.d' and l.startswith('\t.size') : z.append('\t.section\t.high.d,"a",%progbits')
    if cur=='.high.t' and l.startswith('\t.fnend'): z.append('\t.section\t.high.t,"ax",%progbits')
open(T+'.s','w').write('\n'.join(z)); subprocess.run(['clang','--target=thumbv7em-none-eabi','-mcpu=cortex-m4','-mfloat-abi=soft','-c',T+'.s','-o',out],check=True); print('shortest forms: %d bytes less'%got)
