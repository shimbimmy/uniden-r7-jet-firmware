# build_page.py SHOTS.raw (from shots.py) : puts the core, the theme file and three emulator pictures into one page, installer/out/SHIMRADAR_installer.html. stops if anything of Uniden's got in
import sys,os,io,json,base64; import numpy as np; from PIL import Image
H=os.path.dirname(os.path.abspath(__file__)); rd=lambda f:open(os.path.join(H,f),encoding='utf-8').read(); s=rd('page.html'); T=json.loads(rd('out/theme.json'))
a=np.fromfile(sys.argv[1],np.uint16).reshape(-1,60,176)
def png(k):
    p=a[k]; im=Image.fromarray(np.stack([(p>>11)*255//31,(p>>5&63)*255//63,(p&31)*255//31],-1).astype(np.uint8)); f=io.BytesIO(); im.save(f,'PNG'); return base64.b64encode(f.getvalue()).decode()
for i,k in enumerate((0,1,2)): s=s.replace('@@IMG%d@@'%i,png(k))
s=s.replace('@@VERSION@@',T['version']).replace('@@BUILD@@',str(T['build'])).replace('@@CPU@@',rd('../bench/cpu.js')).replace('@@ENGINE@@',rd('../bench/engine.js')).replace('@@OPTIONS@@',rd('options.js')).replace('@@CORE@@',rd('core.js')).replace('@@APP@@',rd('app.js')).replace('@@THEME@@',rd('out/theme.json')); assert '@@' not in s
own=base64.b64decode(T['bytes']); sys.path.insert(0,H+'/../theme'); from r7file import stock; b=stock(); st={b[k:k+16] for k in range(len(b)-15) if len(set(b[k:k+16]))>4}
assert not [k for k in range(len(own)-15) if len(set(own[k:k+16]))>4 and own[k:k+16] in st]
o=os.path.join(H,'out/SHIMRADAR_installer.html'); open(o,'w',encoding='utf-8').write(s); print(o,len(s))
