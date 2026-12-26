# build_bench.py : puts the bench's page, its emulator and its buttons into one file that works offline, R7_bench.html. to change the emulator itself, compile cpu.c to WebAssembly and put it in cpu.js as base64
import os
H=os.path.dirname(os.path.abspath(__file__))+'/'; R=lambda f:open(H+f,encoding='utf-8').read(); h=R('index.html')
for n in('cpu.js','engine.js','app.js'):
    s=R(n); t=f'<script src="{n}"></script>'; assert '</script' not in s and h.count(t)==1; h=h.replace(t,'<script>\n'+s+'\n</script>\n')
h=h.replace('<!DOCTYPE html>','<!DOCTYPE html>\n<!-- R7 firmware bench, part of SHIMRADAR JET. MIT license. Holds no firmware: load your own file. Works offline. -->',1); assert 'http://' not in h and 'https://' not in h
open(H+'R7_bench.html','w',encoding='utf-8').write(h); print('R7_bench.html',len(h))
