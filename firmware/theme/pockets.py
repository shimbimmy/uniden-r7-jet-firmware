# pockets.py : the one list of flash areas the theme lives in. fit.py fills them, patch.py copies them, the tools check them.
# name=(first address, bytes). every area is stock code or art that nothing can reach any more (tools/reach.py proves it on each build)
import struct
P=dict(rxi=(0x50e8,856),rxf=(0x56e0,72),rxl=(0x5728,136),rxe=(0x58e0,124),rxn=(0x5d54,92),rx5=(0x5eac,1144),rx7=(0x6328,940),rxo=(0x6a74,144),rxc=(0x6dd8,144),rxj=(0x748c,236),rxk=(0x7618,3152),rx2=(0x8328,1072),rx8=(0x8760,520),
 rxd=(0x91f0,120),rxg=(0x926c,84),rxb=(0x97ec,346),rx9=(0x40c4,348),rxa=(0x4754,348),rxp=(0xa104,592),rxq=(0x2037c,294),rx1=(0x21170,5277),rx6=(0x22610,3598),extra=(0x2d528,2638),rxh=(0x2f8d8,296))
TEXT=(0x2372c,33630)          # the main area. stock's digit fonts start right after it, and some stock screens can still reach them
ALL=dict(P,text=TEXT,high=(0x2fa00,0xfe00-4))          # high: past the end of stock's part of the file (AUDIT.md, extra flash). 0x3f800 on is stock's own page
q=sorted(ALL.values()); assert all(a+n<=b for (a,n),(b,_) in zip(q,q[1:])),'two flash areas overlap'
def parts(elf):
    """what the linker put where: name -> (address, bytes). stops if anything sits outside its area, or in none"""
    e=open(elf,'rb').read(); so,=struct.unpack_from('<I',e,0x20); n,sx=struct.unpack_from('<HH',e,0x30); H=[struct.unpack_from('<10I',e,so+40*i) for i in range(n)]; names=H[sx][4]; r={}
    for h in H:
        if not h[2]&2 or not h[5]: continue
        k=e[names+h[0]:e.index(b'\0',names+h[0])].decode().lstrip('.'); assert k in ALL and h[1]==1,(k,'is not one of our areas'); a,m=ALL[k]; assert a<=h[3] and h[3]+h[5]<=a+m,'%s needs %d bytes, there are %d'%(k,h[3]+h[5]-a,m); r[k]=(h[3],e[h[4]:h[4]+h[5]])
    return r
if __name__=='__main__':
    r=parts('shark.elf'); t=len(r['text'][1]); print('%d of %d, %d free. all areas: %d free'%(t,TEXT[1],TEXT[1]-t,sum(n for _,n in ALL.values())-sum(ALL[k][1] and len(b) for k,(_,b) in r.items()))); print(' '.join('%s %d/%d'%(k,len(r[k][1]) if k in r else 0,ALL[k][1]) for k in ALL))
