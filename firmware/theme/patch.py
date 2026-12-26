import sys,struct,subprocess,re;
from r7file import decode as decode_old_model,encode as encode_old_model,stock as stock_file
from pockets import parts
CARDN=7      # 50 ms steps a card takes
VER=238
b=stock_file(); O,L=0x18,195072; stock=bytes(decode_old_model(182,b[O:O+L])); u=bytearray(stock)+b'\xff'*0xfe00; W=[]
def put(o,d): u[o:o+len(d)]=d; W.append((o,o+len(d)))
sym={l.split()[2]:int(l.split()[0],16)&~1 for l in subprocess.check_output(['nm','shark.elf'],text=True).splitlines()}
for a_,q_ in parts('shark.elf').values(): put(a_,q_)
def br(src,dst,link=0):
    o=dst-(src+4); s=(o>>24)&1;i1=(o>>23)&1;i2=(o>>22)&1;j1=(~i1^s)&1;j2=(~i2^s)&1
    return struct.pack('<HH',0xf000|s<<10|(o>>12)&0x3ff,(0xd000 if link else 0x9000)|j1<<13|j2<<11|(o>>1)&0x7ff)
def hook(a,name,expect,link=0):
    assert stock[a:a+len(expect)//2].hex()==expect,(hex(a),stock[a:a+4].hex()); put(a,br(a,sym[name],link))
hook(0x505e,'boot_anim',stock[0x505e:0x5062].hex(),1)
for a in(0x17870,0x17880): hook(a,'lcd_x','15214ff0')
for a in(0x17890,0x178a0): hook(a,'lcd_y','75214ff0')
for a in(0x17932,0x1793e): hook(a,'lcd_px','01124ff0')
put(0x8324,b'\x70\x47')
hook(0x7340,'my_alert','70b50446'); put(0x875c,b'\x70\x47')                     # old arc meter code space is reused
assert stock[0x8ec2:0x8ec6]==br(0x8ec2,0x93c0,1) and stock[0x902e:0x9032]==br(0x902e,0x9a90,1)
put(0x8ec2,br(0x8ec2,sym['my_frame'],1)); assert stock[0x8e60:0x8e64]==br(0x8e60,0x8cf8,1); put(0x8e60,br(0x8e60,sym['my_home'],1)); put(0x902e,br(0x902e,sym['my_flag'],1))
# the self test is mine (my_self in shark.c). the stock routine's 860 bytes, entered only from 0x5088, become a pocket
S1=0x50e4; assert stock[0x5088:0x508c]==br(0x5088,S1,1) and stock[S1:S1+4]==bytes.fromhex('2de9f05f'); put(S1,br(S1,sym['my_self']))
assert stock[0x507a:0x507e]==br(0x507a,0x5bb4,1); put(0x507a,b'\xaf\xf3\x00\x80')      # no black between film and title
hook(0x9268,'my_tick',stock[0x9268:0x926c].hex()); 
assert stock[0x6fe4:0x6fe8]==br(0x6fe4,0x8268,1)
# marked spots: the message that announces one (kind in r0, stock stores it at 0x20000051) and the end of each GPS message pass by my_spot and my_fix. both sites: two whole instructions, nothing jumps between them, r0 and r1 come back as stock had them
assert stock[0xfb36:0xfb3a]==bytes.fromhex('08708a48') and stock[0xfc56:0xfc5a]==bytes.fromhex('01204b49'),(stock[0xfb36:0xfb3a].hex(),stock[0xfc56:0xfc5a].hex()); put(0xfb36,br(0xfb36,sym['my_spot'],1)); put(0xfc56,br(0xfc56,sym['my_fix'],1))
# stock's alert drawing (0x77e0) and everything only it calls: it only ever ran with the display shut off. my_state keeps its flags; the space is pockets now. the laser gun names at 0x7578 stay, my laser page reads them
PM_=stock[0x2e904:0x2ea04]      # the boot film reads this stock data as its random numbers; checked at the end
assert stock[0x744a:0x744e]==br(0x744a,0x77e0,1); put(0x744a,br(0x744a,sym['my_state'],1))
# and the three little rows it drew for further signals (0x5d54 to 0x66d3, 0x6a74, 0x7ec4, 0xa104 and their art): 0x57e4 goes straight to its last step, which puts the colours back
assert stock[0x5856:0x585a]==bytes.fromhex('08d0022c') and stock[0x589c:0x58a0]==br(0x589c,0x5d30,1); put(0x5856,struct.pack('<H',0xe000|0x589c-0x585a>>1)); put(0x5858,b'\0\xbf'*5); put(0x586a,b'\0\xbf'*25)      # what it jumps over does nothing
put(0x6fe4,b'\xaf\xf3\x00\x80')                              # frequency is drawn by my mute-memory page
for a in(0x349e,0x34b0): assert stock[a:a+4]==br(a,0x8268,1); put(a,b'\xaf\xf3\x00\x80')      # and the same writer after a save by hand (MRCD, all others): it stamped its number over SILENCED (found on the road, v217)
hook(0x58dc,'my_scan','2de9f843'); hook(0x56dc,'my_bg','2de9f04f'); hook(0x5bb4,'t_clr','10b50020')
hook(0xc6d8,'my_item',stock[0xc6d8:0xc6dc].hex()); hook(0x97e6,'t_menu',stock[0x97e6:0x97ea].hex()); hook(0x4750,'t_vol',stock[0x4750:0x4754].hex()); hook(0x40c0,'t_tvol',stock[0x40c0:0x40c4].hex()); hook(0x9668,'t_left','70b50546')
put(0x91ca,br(0x91ca,sym['my_scan'],1))                         # paint my home at once, no flash of the old one
put(0x91ec,b'\x70\x47')                                             # stock blue caret: gone
for a in (0x8f06,0x8f22): put(a,b'\xaf\xf3\x00\x80')                # stock label flip on home: gone
assert stock[0x5062:0x5064]==b'\x00\x24'; put(0x5062,b'\x14\x24')            # drop the 1 s freeze after the film
assert stock[0x95a4:0x95a6]==b'\x00\x68'; put(0x95a4,b'\x00\x20')            # mode label: no coloured slab
assert stock[0xee0:0xee2]==b'\x50\x28'; put(0xee0,b'\x32\x28')   # swim tick 80 -> 50 ms
# after "Mute On" and "Mute Off" stock waits 40 x 50 ms for a second press (mute memory), after "Del Mute Memory?" 50 x 50. my card uses up the first CARDN of those and watches the button itself.
# it also sets "still held" (0x2000037c), so stock no longer does afterwards. the delete question keeps its count from 0, which its voice needs, and ends earlier instead
for a_ in(0x2e9c,0x3342,0x2fd8,0x2dd2,0x3224): assert stock[a_:a_+2]==b'\x08\x70' and stock[(a_+2&~3)+stock[a_-2]*4:][:4]==struct.pack('<I',0x2000037c),hex(a_); put(a_,b'\0\xbf')
for a_ in(0x2e9e,0x3344,0x2dd4,0x3226): assert stock[a_:a_+2]==b'\x00\x24'; put(a_,bytes([CARDN,0x24]))
assert stock[0x3596:0x3598]==b'\x28\x2c'; put(0x3596,bytes([0x28-CARDN,0x2c]))          # "Mute Memory" (or "GPS Not Connected"): 40 steps with the card's own. their voices are 23 and 35 steps and still end by themselves
assert stock[0x3900:0x3902]==b'\x28\x2d'; put(0x3900,bytes([0x28-CARDN,0x2d]))          # the same after a press of mark
assert stock[0x14bd2:0x14bd4]==b'\x28\x2c'; put(0x14bd2,bytes([0x28-CARDN,0x2c]))          # and when the menu is left
assert stock[0x50d4:0x50d6]==b'\xc8\x20'; hook(0x50d6,'boot_wait',stock[0x50d6:0x50da].hex(),1)          # the wait after the film ends when a signal comes
assert stock[0x305e:0x3060]==b'\x32\x2c'; put(0x305e,bytes([0x32-CARDN,0x2c]))
# "Delete Completed" for a mute memory: the page (0x30a4) is ours and drawn when the voice has begun; then stock's wait at 0x3146
assert stock[0x309e:0x30a8]==bytes.fromhex('fef763fc022006f0 76fb'.replace(' ','')) and stock[0x30c8:0x30ce]==bytes.fromhex('fff748fe0fe0'); assert '#define CARDN %d '%CARDN in open('shark.c').read(); put(0x30a4,b'\xaf\xf3\x00\x80'); put(0x30c8,br(0x30c8,sym['t_del']))
v=struct.pack('<H',7<<10|VER); assert stock[0x400:0x402]==b'\x99\x1c'; put(0x400,v)
out=bytearray(b); out[O:O+L]=encode_old_model(182,bytes(u[:L])); out[0x2fa18:0x2fa1a]=v

# ---- GPS chip: Uniden's own code, byte for byte. only the version is new: v196-v199 put a changed one (128) on the chip, and the updater skips a part whose version it already has or thinks older
GO,GL_=0x4ba2a,40960; GV=struct.pack('<H',7<<10|129)
gs=bytes(decode_old_model(183,b[GO:GO+GL_])); assert gs==open('../ref/gps.bin','rb').read() and gs[0x400:0x402]==b'\x7f\0' and b[GO+GL_:GO+GL_+2]==struct.pack('<H',7<<10|127)      # inside the code the version stands alone, in the footer it carries the model
gn=gs[:0x400]+b'\x81\0'+gs[0x402:]; out[GO:GO+GL_]=encode_old_model(183,gn); out[GO+GL_:GO+GL_+2]=GV; assert bytes(decode_old_model(183,bytes(out[GO:GO+GL_])))==gn and [i for i in range(GL_) if gn[i]!=gs[i]]==[0x400]
NAME=f'R7_Shimradar_JET_v{VER}_UNTESTED.bin'
# ---- sound: exact stock bank; version FROZEN at 131 (what v190 installed) so the updater skips the 2 MB. never bump this again unless sounds change
SO,SL,SK=0x55a33,2097140,225; foot0=bytes(decode_old_model(SK,b[SO+SL:SO+SL+12])); assert foot0==b'\x7d\0\0\0UNIDENFR'
out[SO+SL:SO+SL+12]=encode_old_model(SK,bytes([131])+foot0[1:]); assert out[SO:SO+SL]==b[SO:SO+SL]
ok=[(O,O+L),(0x2fa18,0x2fa1a),(GO,GO+GL_+2),(SO+SL,SO+SL+12)]; pos=0
for x,y in ok: assert out[pos:x]==b[pos:x]; pos=y
assert out[pos:]==b[pos:] and len(out)==len(b)
assert set(stock[0x2f8d8:0x2fa00])=={255}      # rxh sits in blank flash
d=bytes(decode_old_model(182,bytes(out[O:O+L]))); assert d==bytes(u[:L])
assert not [i for i in range(L) if d[i]!=stock[i] and not any(x<=i<y for x,y in W)]
assert bytes(u[0x2e904:0x2ea04])==PM_; 
# the screen part gets longer by whole blocks of 512 bytes, everything after it only moves along
import subprocess; HN=max([int(l.split()[3],16)+int(l.split()[5],16)-0x2fa00 for l in subprocess.check_output(['llvm-readelf','-SW','shark.elf'],text=True).replace('[ ','[').splitlines() if ' .high ' in l]+[0]); HN+=-HN%4; XL=(HN//512+1)*512; u=u[:L+XL]; s_=0
assert u[0x2fa00:0x2fa08]==bytes(8)
for v_ in struct.unpack('<%dI'%(HN//4-2),u[0x2fa08:0x2fa00+HN]): s_=(s_*33+v_)&0xffffffff
assert 2<HN//4<=16256; u[0x2fa00:0x2fa08]=struct.pack('<II',HN//4,s_)          # highok() in shark.c
w0,=struct.unpack_from('<I',b); assert w0&0xffffff==0x2f8d8 and L+XL<=0x3f800
new=struct.pack('<I',w0&0xff000000|0x2fa00+HN if HN else w0)+bytes(out[4:O+L])+encode_old_model(182,bytes(u[L:]))+bytes(out[O+L:]); assert len(new)==len(b)+XL
n_=lambda o:o if o<O+L else o+XL          # every other part is the stock file's
assert bytes(decode_old_model(182,new[O:O+L+XL]))==bytes(u)
k_=[(4,O),(O+L,0x2fa18),(0x2fa1a,GO),(GO+GL_+2,SO+SL),(SO+SL+12,len(b))]
for x,y in k_: assert new[n_(x):n_(x)+y-x]==b[x:y],hex(x)
assert bytes(decode_old_model(183,new[GO+XL:GO+XL+GL_]))==gn
print('extra flash: %d bytes, file %d longer'%(HN,XL)); open('ui_j7.bin','wb').write(u); open(NAME,'wb').write(new); print('ok, version',VER)
