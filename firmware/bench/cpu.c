/* Cortex-M4 (integer + DSP) interpreter with the R7's display port. freestanding: builds to WebAssembly or a native .so */
#include <stdint.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; typedef int64_t s64; typedef int8_t s8; typedef int16_t s16;
#define X __attribute__((visibility("default"),used))
u8 flash[0x40000], ram[0x10000], per[0x100000]; u16 fb[176*60];
u32 R[16]; static u32 N,Z,C,V,Qf,GE; static u32 it; u32 fault,faultpc,ncyc; 
u32 hooks[16]; u32 nhook; u8 hookmap[0x8000]; /* one bit per halfword */
static u32 cmd,hi,hv,lx,ly,lx0,narg; u32 oob,npx;
X u8*p_flash(void){return flash;} X u8*p_ram(void){return ram;} X u8*p_per(void){return per;} X u16*p_fb(void){return fb;} X u32*p_reg(void){return R;} X u32 g_fault(void){return fault;} X u32 g_faultpc(void){return faultpc;} X u32 g_n(void){return ncyc;} X u32 g_oob(void){return oob;} X u32 g_npx(void){return npx;}
X void hook(u32 a){ hookmap[a>>4]|=1<<(a>>1&7); }
X void reset(void){ for(u32 i=0;i<sizeof ram;i++)ram[i]=0; for(u32 i=0;i<sizeof per;i++)per[i]=0; for(u32 i=0;i<176*60;i++)fb[i]=0; for(u32 i=0;i<sizeof hookmap;i++)hookmap[i]=0; for(int i=0;i<16;i++)R[i]=0; N=Z=C=V=Qf=GE=it=fault=0; cmd=hi=0; oob=npx=0; }
X u32 g_psr(void){ return N<<31|Z<<30|C<<29|V<<28; }
static void lcd(u32 a,u32 v){ v&=255; if(!(a&1)){ cmd=v; narg=0; hi=0; return; } if(cmd==0x15){ if(!narg++) lx=lx0=v; } else if(cmd==0x75){ if(!narg++) ly=v; } else if(cmd==0x5c){ if(!hi){ hi=1; hv=v; } else { hi=0; if(lx<176&&ly<60) fb[ly*176+lx]=hv<<8|v; else oob++; lx++; npx++; } } }
static void bad(u32 k){ if(!fault){ fault=k; faultpc=R[15]; } }
static inline u8*map(u32 a,u32 n){ if(a<0x40000-n+1) return flash+a; if(a-0x20000000u<0x10000-n+1) return ram+(a-0x20000000u); if(a-0x40000000u<0x100000-n+1) return per+(a-0x40000000u); return 0; }
static inline u32 rd32(u32 a){ u8*p=map(a,4); if(!p){ if(a>=0xE0000000u||(a>=0x60000000u&&a<0x60001000u))return 0; bad(1); return 0; } return *(u32 __attribute__((aligned(1)))*)p; }
static inline u32 rd16(u32 a){ u8*p=map(a,2); if(!p){ if(a>=0xE0000000u||(a>=0x60000000u&&a<0x60001000u))return 0; bad(1); return 0; } return *(u16 __attribute__((aligned(1)))*)p; }
static inline u32 rd8(u32 a){ u8*p=map(a,1); if(!p){ if(a>=0xE0000000u||(a>=0x60000000u&&a<0x60001000u))return 0; bad(1); return 0; } return *p; }
static inline void wr(u32 a,u32 v,u32 n){ if(a-0x60000000u<0x1000){ lcd(a,v); return; } if(a<0x40000){ bad(2); return; } u8*p=map(a,n); if(!p){ if(a>=0xE0000000u)return; bad(1); return; } if(n==4)*(u32 __attribute__((aligned(1)))*)p=v; else if(n==2)*(u16 __attribute__((aligned(1)))*)p=v; else *p=v; }
static inline void nz(u32 r){ N=r>>31; Z=r==0; }
static inline u32 adc(u32 a,u32 b,u32 c,int s){ u64 u=(u64)a+b+c; u32 r=u; if(s){ nz(r); C=u>>32; V=(~(a^b)&(a^r))>>31; } return r; }
static inline int cond(u32 c){ int r; switch(c>>1){ case 0:r=Z;break; case 1:r=C;break; case 2:r=N;break; case 3:r=V;break; case 4:r=C&&!Z;break; case 5:r=N==V;break; case 6:r=N==V&&!Z;break; default:return 1; } return (c&1)?!r:r; }
static u32 shc; /* shifter carry */
static u32 sh(u32 v,u32 ty,u32 n){ shc=C; switch(ty){ case 0: if(n){ if(n<32){ shc=v>>(32-n)&1; v<<=n; } else { shc=n==32?v&1:0; v=0; } } return v; case 1: if(n){ if(n<32){ shc=v>>(n-1)&1; v>>=n; } else { shc=n==32?v>>31:0; v=0; } } return v; case 2: if(n){ if(n>31){ shc=v>>31; v=(s32)v>>31; } else { shc=v>>(n-1)&1; v=(s32)v>>n; } } return v; default: if(n){ n&=31; if(n) v=v>>n|v<<(32-n); shc=v>>31; } return v; } }
static u32 shi(u32 v,u32 ty,u32 imm){ if(ty==0) return sh(v,0,imm); if(ty==1) return sh(v,1,imm?imm:32); if(ty==2) return sh(v,2,imm?imm:32); if(!imm){ u32 c=C; shc=v&1; return c<<31|v>>1; } return sh(v,3,imm); }
static u32 thimm(u32 i12){ shc=C; if(!(i12>>10)){ u32 b=i12&255; switch(i12>>8&3){ case 0:return b; case 1:return b|b<<16; case 2:return b<<8|b<<24; default:return b*0x01010101u; } } u32 v=128|(i12&127), n=i12>>7; v=v>>n|v<<(32-n); shc=v>>31; return v; }
static inline s32 ssat(s64 v,u32 n){ s64 mx=((s64)1<<(n-1))-1, mn=-((s64)1<<(n-1)); if(v>mx){Qf=1;return mx;} if(v<mn){Qf=1;return mn;} return v; }
static inline u32 usat(s64 v,u32 n){ s64 mx=((s64)1<<n)-1; if(v>mx){Qf=1;return mx;} if(v<0){Qf=1;return 0;} return v; }
static inline u32 ror(u32 v,u32 n){ return n?v>>n|v<<(32-n):v; }
static void bxw(u32 t){ if(!(t&1)&&t<0xF0000000u) { bad(5); } R[15]=t&~1u; }
static void par(u32 op,u32 pre,u32 rd,u32 n,u32 m){ /* parallel add/sub. op: 0 add8 1 add16 2 asx 4 sub8 5 sub16 6 sax; pre 0 s 1 q 2 sh 4 u 5 uq 6 uh */
  u32 r=0; if(op==0||op==4){ u32 ge=0; for(int i=0;i<4;i++){ int a=pre&4?(int)(n>>i*8&255):(s8)(n>>i*8), b=pre&4?(int)(m>>i*8&255):(s8)(m>>i*8), v=op?a-b:a+b; if((pre&3)==0){ if(pre&4?(op?v>=0:v>255):v>=0) ge|=1<<i; } else if((pre&3)==1) v=pre&4?(v<0?0:v>255?255:v):(v<-128?-128:v>127?127:v); else v>>=1; r|=(u32)(v&255)<<i*8; } if(!(pre&3))GE=ge; }
  else { u32 ge=0; for(int i=0;i<2;i++){ int j=(op==2||op==6)?1-i:i, su=op==5?1:op==1?0:op==2?i==0:i==1; int a=pre&4?(int)(n>>i*16&65535):(s16)(n>>i*16), b=pre&4?(int)(m>>j*16&65535):(s16)(m>>j*16), v=su?a-b:a+b; if((pre&3)==0){ if(pre&4?(su?v>=0:v>65535):v>=0) ge|=3<<i*2; } else if((pre&3)==1) v=pre&4?(v<0?0:v>65535?65535:v):(v<-32768?-32768:v>32767?32767:v); else v>>=1; r|=(u32)(v&65535)<<i*16; } if(!(pre&3))GE=ge; }
  R[rd]=r; }
static void t32(u32 h,u32 l){ u32 pc=R[15]; /* already past the instruction */
  u32 rn=h&15, rt=l>>12, rd=l>>8&15, rm=l&15; u32 o1=h>>11&3, o2=h>>4&127;
  if(o1==1){
    if((o2&0x64)==0){ u32 L=h>>4&1,W=h>>5&1,w=h>>7&3; u32 cnt=0; for(u32 i=0;i<16;i++)cnt+=l>>i&1; u32 a=w==1?R[rn]:R[rn]-4*cnt, nb=w==1?R[rn]+4*cnt:a; if(w==0||w==3){ bad(3); return; }
      if(L){ u32 rnv=R[rn]; (void)rnv; u32 tmp[16]; for(u32 i=0;i<16;i++) if(l>>i&1){ tmp[i]=rd32(a); a+=4; } if(W)R[rn]=nb; for(u32 i=0;i<15;i++) if(l>>i&1)R[i]=tmp[i]; if(l>>15)bxw(tmp[15]); } else { for(u32 i=0;i<15;i++) if(l>>i&1){ wr(a,R[i],4); a+=4; } if(W)R[rn]=nb; } return; }
    if((o2&0x64)==4){ u32 P=h>>8&1,U=h>>7&1,W=h>>5&1,L=h>>4&1; if(!P&&!W){ /* exclusive, tbb */
        u32 op3=l>>4&15; if(!U){ u32 a=R[rn]+(l&255)*4; if(L)R[rt]=rd32(a); else { wr(a,R[rt],4); R[rd]=0; } return; }
        if(L&&(op3==0||op3==1)){ u32 b=rn==15?pc:R[rn]; u32 v=op3?rd16(b+R[rm]*2):rd8(b+R[rm]); R[15]=pc+2*v; return; }
        if(op3==4){ if(L)R[rt]=rd8(R[rn]); else { wr(R[rn],R[rt],1); R[rm]=0; } return; } if(op3==5){ if(L)R[rt]=rd16(R[rn]); else { wr(R[rn],R[rt],2); R[rm]=0; } return; } bad(3); return; }
      u32 b=rn==15?pc&~3u:R[rn], off=(l&255)*4, x=U?b+off:b-off, a=P?x:b; if(L){ u32 v=rd32(a),q=rd32(a+4); if(W)R[rn]=x; R[rt]=v; R[rd]=q; } else { wr(a,R[rt],4); wr(a+4,R[rd],4); if(W)R[rn]=x; } return; }
    if((o2&0x60)==0x20){ u32 op=h>>5&15,S=h>>4&1, imm=(l>>10&28)|(l>>6&3), v=shi(R[rm],l>>4&3,imm), n=R[rn], r; int w=1;
      switch(op){ case 0: r=n&v; if(rd==15)w=0; break; case 1: r=n&~v; break; case 2: r=rn==15?v:n|v; break; case 3: r=rn==15?~v:n|~v; break; case 4: r=n^v; if(rd==15)w=0; break;
        case 6: { u32 q=v; r=(l>>5&1)?(n&0xffff0000u)|(q&0xffff):(n&0xffff)|(q&0xffff0000u); R[rd]=r; return; }
        case 8: r=adc(n,v,0,S); if(rd!=15)R[rd]=r; return; case 10: r=adc(n,v,C,S); R[rd]=r; return; case 11: r=adc(n,~v,C,S); R[rd]=r; return; case 13: r=adc(n,~v,1,S); if(rd!=15)R[rd]=r; return; case 14: r=adc(~n,v,1,S); R[rd]=r; return; default: bad(3); return; }
      if(w)R[rd]=r; if(S){ nz(r); C=shc; } return; }
    bad(4); return; }
  if(o1==2){
    if(l>>15){ /* branches, misc control */
      if(l&0x4000||(l&0x1000)){ u32 S=h>>10&1,j1=l>>13&1,j2=l>>11&1; u32 i1=!(j1^S),i2=!(j2^S); s32 off=(s32)((S?0xFF000000u:0)|i1<<23|i2<<22|(h&0x3ff)<<12|(l&0x7ff)<<1); if((l&0x5000)==0x5000){ R[14]=pc|1; } else if(l&0x4000){ if(!(l&0x1000)){ bad(3); return; } } R[15]=pc+off; return; }
      if((h>>6&14)==14){ if((h&0xfff0)==0xf3e0){ u32 s=l&255; R[rd]=s<8?g_psr():0; return; } return; /* msr, barriers, nop */ }
      { u32 S=h>>10&1; s32 off=(s32)((S?0xFFF00000u:0)|(l>>11&1)<<19|(l>>13&1)<<18|(h&63)<<12|(l&0x7ff)<<1); if(cond(h>>6&15))R[15]=pc+off; return; } }
    u32 i12=(h&0x400)<<1|(l>>4&0x700)|(l&255);
    if(!(h&0x200)){ u32 op=h>>5&15,S=h>>4&1,v=thimm(i12),n=R[rn],r; int w=1;
      switch(op){ case 0:r=n&v; if(rd==15)w=0; break; case 1:r=n&~v;break; case 2:r=rn==15?v:n|v;break; case 3:r=rn==15?~v:n|~v;break; case 4:r=n^v; if(rd==15)w=0; break; case 8:r=adc(n,v,0,S); if(rd!=15)R[rd]=r; return; case 10:R[rd]=adc(n,v,C,S);return; case 11:R[rd]=adc(n,~v,C,S);return; case 13:r=adc(n,~v,1,S); if(rd!=15)R[rd]=r; return; case 14:R[rd]=adc(~n,v,1,S);return; default:bad(3);return; }
      if(w)R[rd]=r; if(S){ nz(r); C=shc; } return; }
    { u32 op=h>>4&31, lsb=(l>>10&28)|(l>>6&3), wd=l&31; switch(op){ case 0:R[rd]=(rn==15?pc&~3u:R[rn])+i12;return; case 10:R[rd]=(rn==15?pc&~3u:R[rn])-i12;return; case 4:R[rd]=rn<<12|i12;return; case 12:R[rd]=(R[rd]&0xffff)|(rn<<12|i12)<<16;return;
        case 16:case 18:{ if(op==18&&!lsb){ R[rd]=(ssat((s16)R[rn],wd+1)&0xffff)|(u32)ssat((s16)(R[rn]>>16),wd+1)<<16; return; } s32 v=op==16?(s32)(R[rn]<<lsb):(s32)R[rn]>>lsb; R[rd]=ssat(v,wd+1); return; }
        case 24:case 26:{ if(op==26&&!lsb){ R[rd]=usat((s16)R[rn],wd)|usat((s16)(R[rn]>>16),wd)<<16; return; } s32 v=op==24?(s32)(R[rn]<<lsb):(s32)R[rn]>>lsb; R[rd]=usat(v,wd); return; }
        case 20: R[rd]=(u32)((s32)(R[rn]<<(31-lsb-wd))>>(31-wd)); return; case 28: R[rd]=(R[rn]>>lsb)&(wd==31?~0u:(1u<<(wd+1))-1); return;
        case 22:{ u32 n=wd-lsb+1, m=(n>=32?~0u:(1u<<n)-1)<<lsb; R[rd]=(R[rd]&~m)|((rn==15?0:R[rn])<<lsb&m); return; } default:bad(3);return; } } }
  /* o1==3 */
  if(o2<0x20){ /* load/store single: h = 1111 100x xxxx */
    u32 sg=h>>8&1, sz=h>>5&3, L=h>>4&1; u32 a,b,wb=0; if(sz==3){ bad(3); return; }
    if(rn==15&&L){ u32 im=l&0xfff; a=(pc&~3u)+(h>>7&1?im:-im); b=a; }
    else { b=R[rn]; if(h>>7&1) a=b+(l&0xfff); else if(l>>11&1){ u32 P=l>>10&1,U=l>>9&1,W=l>>8&1,im=l&255,x=U?b+im:b-im; a=P?x:b; if(W)wb=1,b=x; } else a=b+(R[rm]<<(l>>4&3)); }
    if(L){ if(rt==15&&sz!=2){ if(wb)R[rn]=b; return; } u32 v=sz==0?rd8(a):sz==1?rd16(a):rd32(a); if(sg)v=sz==0?(u32)(s8)v:(u32)(s16)v; if(wb)R[rn]=b; if(rt==15)bxw(v); else R[rt]=v; } else { wr(a,R[rt],1<<sz); if(wb)R[rn]=b; } return; }
  if((o2&0x70)==0x20){ /* register ops: h=1111 1010 */
    if(!(l&0x80)&&(l&0xf0)==0&&(h&0x80)==0){ u32 r=sh(R[rn],h>>5&3,R[rm]&255); R[rd]=r; if(h>>4&1){ nz(r); C=shc; } return; }
    if((h&0x80)==0){ u32 op=h>>4&7, v=ror(R[rm],(l>>4&3)*8), b=rn==15?0:R[rn]; switch(op){ case 0:R[rd]=b+(u32)(s16)v;return; case 1:R[rd]=b+(v&0xffff);return; case 4:R[rd]=b+(u32)(s8)v;return; case 5:R[rd]=b+(v&255);return; case 2:R[rd]=(((b&0xffff)+(u32)(s8)v)&0xffff)|(((b>>16)+(u32)(s8)(v>>16))<<16);return; case 3:R[rd]=(((b&0xffff)+(v&255))&0xffff)|(((b>>16)+(v>>16&255))<<16);return; default:bad(3);return; } }
    if(!(l&0x80)){ par(h>>4&7,l>>4&7,rd,R[rn],R[rm]); return; }
    { u32 op=h>>4&3, q=l>>4&3, m=R[rm], n=R[rn]; if(op==0){ s32 a=(s32)m,b=(s32)n; s64 d=q&1?ssat((s64)b*2,32):b; R[rd]=q&2?(u32)ssat((s64)a-d,32):(u32)ssat((s64)a+d,32); return; } if(op==1){ u32 r=m>>24|(m>>8&0xff00)|(m<<8&0xff0000)|m<<24; if(q==0)R[rd]=r; else if(q==1)R[rd]=ror(r,16); else if(q==2){ u32 x=0; for(int i=0;i<32;i++)x|=(m>>i&1)<<(31-i); R[rd]=x; } else R[rd]=(u32)(s16)((m&255)<<8|(m>>8&255)); return; }
      if(op==2){ u32 r=0; for(int i=0;i<4;i++)r|=((GE>>i&1)?n:m)&(255u<<i*8); R[rd]=r; return; } R[rd]=m?__builtin_clz(m):32; return; } }
  if((o2&0x78)==0x30){ /* multiply */
    u32 op=h>>4&7, q=l>>4&3, a=R[rn], b=R[rm], ac=rt==15?0:R[rt]; switch(op){ case 0: R[rd]=q==1?R[rt]-a*b:a*b+ac; return; case 1:{ s32 x=(q&2)?(s16)(a>>16):(s16)a,y=(q&1)?(s16)(b>>16):(s16)b; s64 r=(s64)x*y+(s32)ac; if(r!=(s32)r)Qf=1; R[rd]=r; return; } case 2:case 4:{ if(q&1)b=ror(b,16); s64 p=(s64)(s16)a*(s16)b, z=(s64)(s16)(a>>16)*(s16)(b>>16); s64 r=(op==2?p+z:p-z)+(s32)ac; if(r!=(s32)r)Qf=1; R[rd]=r; return; } case 3:{ s64 r=(((s64)(s32)a*((q&1)?(s16)(b>>16):(s16)b))>>16)+(s32)ac; if(r!=(s32)r)Qf=1; R[rd]=r; return; } case 5:{ s64 r=(s64)(s32)a*(s32)b+(rt==15?0:(s64)((u64)ac<<32))+(q&1?0x80000000ll:0); R[rd]=(u64)r>>32; return; } case 6:{ s64 r=(s64)((u64)R[rt]<<32)-(s64)(s32)a*(s32)b+(q&1?0x80000000ll:0); R[rd]=(u64)r>>32; return; }
      default:{ u32 r=0; for(int i=0;i<4;i++){ int d=(int)(a>>i*8&255)-(int)(b>>i*8&255); r+=d<0?-d:d; } R[rd]=r+ac; return; } } }
  if((o2&0x78)==0x38){ u32 op=h>>4&7,q=l>>4&15; u32 a=R[rn],b=R[rm]; u64 ac=(u64)R[rd]<<32|R[rt],r; switch(op){ case 0:r=(u64)((s64)(s32)a*(s32)b);break; case 2:r=(u64)a*b;break; case 1:R[rd]=b?(a==0x80000000u&&b==~0u?a:(u32)((s32)a/(s32)b)):0;return; case 3:R[rd]=b?a/b:0;return; case 4: if(q==0)r=ac+(u64)((s64)(s32)a*(s32)b); else if((q&12)==8)r=ac+(u64)(s64)((s32)((q&2)?(s16)(a>>16):(s16)a)*((q&1)?(s16)(b>>16):(s16)b)); else { if(q&1)b=ror(b,16); r=ac+(u64)((s64)(s16)a*(s16)b+(s64)(s16)(a>>16)*(s16)(b>>16)); } break; case 6: r=q==6?(u64)a*b+R[rd]+R[rt]:ac+(u64)a*b; break; default:bad(3);return; } R[rt]=r; R[rd]=r>>32; return; }
  bad(4); }
/* run until the return address 0xFFFFFFF0 (1), a hook (2), the budget (0) or a fault (3) */
X u32 run(u32 max,u32 skip){ u32 n=0; ncyc=0;
  while(n<max){ u32 pc=R[15]; if(pc>=0xFFFFFFF0u){ ncyc=n; return 1; } if(pc>=0x40000){ bad(6); ncyc=n; return 3; } if((hookmap[pc>>4]>>(pc>>1&7)&1)&&!skip){ ncyc=n; return 2; } skip=0; n++;
    u32 h=*(u16*)(flash+pc); R[15]=pc+2; u32 inIT=it&15, go=1; if(inIT){ go=cond(it>>4); it=(it&7)?(it&0xe0)|(it<<1&31):0; }
    if(h>=0xE800){ u32 l=*(u16*)(flash+pc+2); R[15]=pc+4; if(go){ t32(h,l); if(fault){ faultpc=pc; ncyc=n; return 3; } } continue; }
    if(!go)continue; u32 a=h&7,b=h>>3&7,c=h>>6&7; int S=!inIT;
    switch(h>>11){
      case 0: case 1: case 2:{ u32 r=shi(R[b],h>>11,h>>6&31); if(!(h>>6&31)&&!(h>>11))shc=C; R[a]=r; if(S){ nz(r); C=shc; } break; }
      case 3: switch(h>>9&3){ case 0:R[a]=adc(R[b],R[c],0,S);break; case 1:R[a]=adc(R[b],~R[c],1,S);break; case 2:R[a]=adc(R[b],c,0,S);break; default:R[a]=adc(R[b],~c,1,S); } break;
      case 4: R[h>>8&7]=h&255; if(S)nz(h&255); break; case 5: adc(R[h>>8&7],~(h&255),1,1); break; case 6:{ u32 d=h>>8&7; R[d]=adc(R[d],h&255,0,S); break; } case 7:{ u32 d=h>>8&7; R[d]=adc(R[d],~(h&255),1,S); break; }
      case 8: if(!(h&0x400)){ u32 r; switch(h>>6&15){ case 0:r=R[a]&=R[b]; if(S)nz(r); break; case 1:r=R[a]^=R[b]; if(S)nz(r); break; case 2:case 3:case 4:case 7:{ u32 op=h>>6&15; r=sh(R[a],op==7?3:op-2,R[b]&255); R[a]=r; if(S){ nz(r); C=shc; } break; } case 5:R[a]=adc(R[a],R[b],C,S);break; case 6:R[a]=adc(R[a],~R[b],C,S);break; case 8:nz(R[a]&R[b]);break; case 9:R[a]=adc(~R[b],0,1,S);break; case 10:adc(R[a],~R[b],1,1);break; case 11:adc(R[a],R[b],0,1);break; case 12:r=R[a]|=R[b]; if(S)nz(r); break; case 13:r=R[a]=R[a]*R[b]; if(S)nz(r); break; case 14:r=R[a]&=~R[b]; if(S)nz(r); break; default:r=R[a]=~R[b]; if(S)nz(r); } }
        else { u32 d=a|(h>>4&8),m=h>>3&15,v=m==15?pc+4:R[m]; switch(h>>8&3){ case 0:{ u32 r=(d==15?pc+4:R[d])+v; if(d==15)R[15]=r&~1u; else R[d]=r; break; } case 1:adc(R[d],~v,1,1);break; case 2: if(d==15)R[15]=v&~1u; else R[d]=v; break; default: if(h&0x80)R[14]=(pc+2)|1; if(v>=0xFFFFFFF0u)R[15]=v&~1u; else bxw(v); } } break;
      case 9: R[h>>8&7]=rd32(((pc+4)&~3u)+(h&255)*4); break;
      case 10: case 11:{ u32 ad=R[b]+R[c]; switch(h>>9&7){ case 0:wr(ad,R[a],4);break; case 1:wr(ad,R[a],2);break; case 2:wr(ad,R[a],1);break; case 3:R[a]=(u32)(s8)rd8(ad);break; case 4:R[a]=rd32(ad);break; case 5:R[a]=rd16(ad);break; case 6:R[a]=rd8(ad);break; default:R[a]=(u32)(s16)rd16(ad); } break; }
      case 12: wr(R[b]+(h>>4&124),R[a],4); break; case 13: R[a]=rd32(R[b]+(h>>4&124)); break; case 14: wr(R[b]+(h>>6&31),R[a],1); break; case 15: R[a]=rd8(R[b]+(h>>6&31)); break; case 16: wr(R[b]+(h>>5&62),R[a],2); break; case 17: R[a]=rd16(R[b]+(h>>5&62)); break;
      case 18: wr(R[13]+(h&255)*4,R[h>>8&7],4); break; case 19: R[h>>8&7]=rd32(R[13]+(h&255)*4); break; case 20: R[h>>8&7]=((pc+4)&~3u)+(h&255)*4; break; case 21: R[h>>8&7]=R[13]+(h&255)*4; break;
      case 22: case 23: switch(h>>8&15){ case 0: if(h&128)R[13]-=(h&127)*4; else R[13]+=(h&127)*4; break; case 1:case 3:case 9:case 11:{ int z=R[a]==0; if(z!=(h>>11&1)) R[15]=pc+4+((h>>3&64)|(h>>2&62)); break; } case 2:{ u32 v=R[b]; R[a]=c==0||c==1?((h>>6&3)==0?(u32)(s16)v:(u32)(s8)v):(h>>6&3)==2?v&0xffff:v&255; break; }
          case 4: case 5:{ u32 L=h&0x1ff,k=0; for(int i=0;i<9;i++)k+=L>>i&1; u32 p=R[13]-4*k; R[13]=p; for(int i=0;i<8;i++) if(L>>i&1){ wr(p,R[i],4); p+=4; } if(L>>8)wr(p,R[14],4); break; } case 12: case 13:{ u32 p=R[13]; for(int i=0;i<8;i++) if(h>>i&1){ R[i]=rd32(p); p+=4; } if(h&256){ u32 v=rd32(p); p+=4; R[13]=p; if(v>=0xFFFFFFF0u)R[15]=v&~1u; else bxw(v); } else R[13]=p; break; }
          case 10:{ u32 v=R[b]; switch(h>>6&3){ case 0:R[a]=v>>24|(v>>8&0xff00)|(v<<8&0xff0000)|v<<24;break; case 1:R[a]=(v>>8&0xff00ff)|(v<<8&0xff00ff00u);break; case 3:R[a]=(u32)(s16)((v&255)<<8|(v>>8&255));break; default:bad(4); } break; } case 15: if(h&15)it=h&255; break; case 6: break; default: bad(4); } break;
      case 24:{ u32 r=h>>8&7,p=R[r]; for(int i=0;i<8;i++) if(h>>i&1){ wr(p,R[i],4); p+=4; } R[r]=p; break; } case 25:{ u32 r=h>>8&7,p=R[r]; for(int i=0;i<8;i++) if(h>>i&1){ R[i]=rd32(p); p+=4; } if(!(h>>r&1))R[r]=p; break; }
      case 26: case 27:{ u32 k=h>>8&15; if(k>=14){ bad(7); break; } if(cond(k))R[15]=pc+4+(u32)((s32)(s8)(h&255)*2); break; }
      case 28: R[15]=pc+4+(u32)(((s32)(h<<21))>>20); break; default: bad(4); }
    if(fault){ faultpc=pc; ncyc=n; return 3; } }
  ncyc=n; return 0; }
