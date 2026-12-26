# make_theme.py : the installer's theme file from the finished build. holds only bytes that are ours: where they go in Uniden's decoded screen program and what they are.
#   python3 installer/make_theme.py NUMBER PUBLIC BUILD.bin SHARK.elf   writes installer/out/theme.json and the file the installer must give back, byte for byte (installer/out/EXPECTED.bin, never in the page)
# the installer's edition = the build with another number. that is a change of stored text only: no instruction differs from the build (checked below)
import sys,os,json,struct,hashlib,base64,subprocess,re,math; H=os.path.dirname(os.path.abspath(__file__)); os.chdir(H); sys.path[:0]=['../theme',H]
from r7file import decode as dec,encode as enc,stock as stock_file; from letters import L as LET
VER=int(sys.argv[1]); PUB=sys.argv[2]; sha=lambda b:hashlib.sha256(bytes(b)).hexdigest()
b=stock_file(); new=open(sys.argv[3],'rb').read()
L=195072; stock=dec(182,b[24:24+L]); XL=len(new)-len(b); base=dec(182,new[24:24+L+XL]); u=bytearray(base)
# ---- where the options are
sy={l.split()[-1]:int(l.split()[0],16) for l in subprocess.check_output(['llvm-nm',sys.argv[4]],text=True).splitlines()}          # small tables sit inside the function that uses them, without a size of their own: what they hold is checked below
def table(name,file): t=re.search(r'\b%s\[[^=]*=\s*(\{[^;]*\});'%name,open('../theme/'+file).read())[1]; return [int(x) for x in re.findall(r'-?\d+',t)]
col={m[1]:int(m[2]) for m in re.finditer(r'#define (G1|G2|G3|G4|PAN|WHT) (\d+)',open('../theme/assets.h').read())}
M={k:sy[n] for k,n in dict(opt='opt',txt='v_bann.txt',ltr='ltr',lo='lo',lx='lx',wd='wd',pal='pal',keys='keys',sunt='sunt',sky='skytarget.P').items()}; M['colours']=col
for k,f,q in(('ltr','boom.h','B'),('lo','boom.h','H'),('lx','boom.h','b'),('wd','boom.h','B'),('pal','assets.h','H'),('keys','assets.h','B'),('sunt','assets.h','B')): v=struct.pack('<%d%s'%(len(table(k,f)),q),*table(k,f)); assert u[M[k]:M[k]+len(v)]==v and len(v)=={'ltr':360,'lo':18,'lx':9,'wd':9,'pal':474,'keys':240,'sunt':76}[k] and bytes(u).count(v)==1,k
assert u[M['opt']:M['opt']+4]==b'OPT1' and struct.unpack_from('<10H',u,M['sky'])==(0,900,1300,1750,2650,3000,3450,3560,3900,4800) and struct.unpack_from('<H',u,M['pal']+col['G1']*2)[0]==(60>>3<<11|255>>2<<5|130>>3) and u[M['keys']+27:M['keys']+30]==bytes([3,9,10])
# ---- the banner texts
T=[b'CATCH ME IF YOU CAN',b'NOT TODAY OFFICER',b'LOOK AT THE ROAD']
u[M['txt']:M['txt']+100]=b''.join(T[k].ljust(20,b'\0') for k in(1,2,1,2,0)); u[0x400:0x402]=struct.pack('<H',7<<10|VER)
# ---- the sun: the build has the place in place.py. the installer's file has the middle of the US instead, and a person has to pick theirs. noon for the time zone's own meridian, so the page adds 4 minutes a degree. same sums as in options.js
from place import LON,ZONE; MID=(39.8,-98.6); R=math.pi/180; rnd=lambda x:math.floor(x+.5)
struct.pack_into('<H',u,M['opt']+14,(1440+rnd(4*MID[1]+.32))%1440)
for k in range(38):
    a=M['sunt']+k*2; n=1+10*k; de=23.45*R*math.sin(2*math.pi*(284+n)/365); la=MID[0]*R; c=(math.sin(-.833*R)-math.sin(la)*math.sin(de))/(math.cos(la)*math.cos(de)); u[a]-=rnd(4*(15*ZONE-LON)); u[a+1]=max(0,min(255,rnd(math.acos(max(-1,min(1,c)))/R*4)-260))
assert all(i in(0x400,0x401,M['opt']+14,M['opt']+15) or M['txt']<=i<M['txt']+100 or M['sunt']<=i<M['sunt']+76 for i in range(len(u)) if u[i]!=base[i])
os.makedirs('out',exist_ok=True)
# ---- the pieces: only where the byte differs from Uniden's, so none of Uniden's come along
seen={}
for k in range(L-15): seen.setdefault(stock[k:k+16],k)
P=[]; C=[]; D=bytearray(); i=0
while i<len(u):
    if i<L and u[i]==stock[i]: i+=1; continue
    j=i
    while j<len(u) and (j>=L or u[j]!=stock[j]): j+=1
    # a run that also stands somewhere in Uniden's program (two small routines that set the display's registers the same way) is not put in the theme file: the installer copies it from the person's own file
    k=o=i
    while k<j:
        q=bytes(u[k:k+16])
        if k+16<=j and len(set(q))>4 and q in seen:
            m=seen[q]; n=16
            while k+n<j and m+n<L and u[k+n]==stock[m+n]: n+=1
            if k>o: P.append((o,k-o)); D+=u[o:k]
            C+=[k,m,n]; k+=n; o=k
        else: k+=1
    if j>o: P.append((o,j-o)); D+=u[o:j]
    i=j
bad=[(o,k) for o,n in P for k in range(n-15) if len(set(u[o+k:o+k+16]))>4 and bytes(u[o+k:o+k+16]) in seen]; assert not bad
print('pieces',len(P),'our bytes',len(D),'copied from the person\'s file',C)
f=bytearray(new); f[24:24+L+XL]=enc(182,bytes(u)); q=0x2fa18+XL; f[q:q+2]=struct.pack('<H',7<<10|VER)
DB=2447930; ln=struct.unpack('<I',b[DB+8:DB+12])[0]; TL=DB+12+ln+7; assert b[DB:DB+4]==b'GPSD' and b[TL:TL+4]==b'STUI' and b[TL-11:TL]==b'LRDBDRSWGDB'
j={'version':PUB,'build':VER,'grow':XL,'head':struct.unpack('<I',f[:4])[0],'gps_version':129,'sound_version':131,
   'front_sha256':sha(b[:DB]),'back_size':len(b)-TL,'back_sha256':sha(b[TL:]),'ui_stock_sha256':sha(stock),'ui_sha256':sha(u),'map':M,'letters':LET,'copy':C,'where':[x for p in P for x in p],'bytes':base64.b64encode(bytes(D)).decode()}
os.makedirs('out',exist_ok=True); json.dump(j,open('out/theme.json','w'),separators=(',',':')); open('out/EXPECTED.bin','wb').write(f); open('out/ui_installer.bin','wb').write(u); print('theme.json',os.path.getsize('out/theme.json'),'EXPECTED',len(f),sha(f))
