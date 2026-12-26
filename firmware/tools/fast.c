/* fast.c : the bench's chip emulator (bench/cpu.c, generated copy with calls added by fast.py) plus watching. one log of unique events: kind, instruction, address.
   kinds: 1 stock reads our flash   2 stock jumps into our flash   3 stock touches our RAM (4 = writes)   5 we write stock RAM   6 we read memory nobody has written   7 divide by zero
   8 shift by 32 or more   9 a multiply that does not fit 32 bits   10 load/store multiple at an odd address (the real chip stops, the emulator does not)   11 beyond the RAM we use (0x20008000), or stock above 8 KB
   12 we read stock flash   13 we read our own flash (all addresses, to see which table an instruction runs through)  14 we touch our RAM (15 = writes)  16 stack pointer below the limit */
static u8 own[0x40000], ini[0x10000], cov[0x20000]; static u32 curpc, lastown, spmin=~0u, spbig=~0u, spl, oursp, irqon, irqleft, irqn, want=~0u; u8 fine[0x40000];
#define LOGN (1u<<23)
static u64 lg[LOGN]; static u32 lgn, lgfull;
static void ev(u32 k,u32 pc,u32 a){ if(!(want>>k&1)) return; u64 key=(u64)k<<56|(u64)(pc&0xffffff)<<32|a; u32 h=(u32)((key*0x9E3779B97F4A7C15ull)>>41)&(LOGN-1); while(lg[h]){ if(lg[h]==key) return; h=(h+1)&(LOGN-1); } if(lgn>LOGN/2){ lgfull=1; return; } lg[h]=key; lgn++; }
#define OURRAM(a) ((a)>=0x20001ef8u&&(a)<0x20002000u)
#ifdef LIGHT      /* the same chip without the watching, twice as fast (live.py) */
static u32 gap,gapmax,gapat; X void s_feed(void){ if(gap>gapmax){ gapmax=gap; gapat=curpc; } gap=0; } X u32 g_gap(void){ return gapmax; } X u32 g_gapat(void){ return gapat; } X void c_gap(void){ gap=gapmax=0; }
static inline void trr(u32 a,u32 n){} static inline void trw(u32 a,u32 n){ if(a==0x40040000u) s_feed(); } static inline void tru(u32 a){ if(a&3) ev(10,curpc,a); } static inline void trx(u32 pc){ curpc=pc; gap++; u32 sp=R[13]; if(sp<spmin) spmin=sp; if(sp>=0x20002000u&&sp<spbig) spbig=sp; }
#else
static inline void trr(u32 a,u32 n){ u32 pc=curpc, o=own[pc&0x3ffff]; if(a<0x40000){ if(own[a]){ if(!o) ev(1,pc,a); else ev(13,pc,a); } else if(o) ev(12,pc,a); return; }
  if(a-0x20000000u<0x10000){ if(a+n>0x20008000u||(!o&&a>=0x20002000u&&R[13]<0x20002000u)) ev(11,pc,a); if(OURRAM(a)) ev(o?14:3,pc,a); if(o){ for(u32 i=0;i<n;i++) if(!ini[(a+i-0x20000000u)&0xffff]) { ev(6,pc,a); break; } } } }
static u32 gap,gapmax,gapat; X void s_feed(void){ if(gap>gapmax){ gapmax=gap; gapat=curpc; } gap=0; } X u32 g_gap(void){ return gapmax; } X u32 g_gapat(void){ return gapat; } X void c_gap(void){ gap=gapmax=0; }   /* watchdog: most instructions between two resets of its timer */
static inline void trw(u32 a,u32 n){ if(a==0x40040000u) s_feed(); u32 pc=curpc, o=own[pc&0x3ffff]; if(a-0x20000000u<0x10000){ if(a+n>0x20008000u||(!o&&a>=0x20002000u&&R[13]<0x20002000u)) ev(11,pc,a); if(OURRAM(a)) ev(o?15:4,pc,a); else if(o&&a<0x20000ef8u) ev(5,pc,a); for(u32 i=0;i<n;i++) ini[(a+i-0x20000000u)&0xffff]=1; } }
static inline void tru(u32 a){ if(a&3) ev(10,curpc,a); }
static inline void trx(u32 pc){ curpc=pc; gap++; cov[pc>>1&0x1ffff]=1; u32 o=own[pc]; if(o&&!lastown) ev(2,pc,0); lastown=o; u32 sp=R[13]; if(sp!=spl){ if(sp>spl&&sp-spl<0x2000){ for(u32 i=spl-0x20000000u;i<sp-0x20000000u&&i<0x10000;i++) ini[i]=0; } spl=sp; if(sp<spmin) spmin=sp; if(sp>=0x20002000u&&sp<spbig) spbig=sp; } }
#endif
X u8*p_own(void){return own;} X u8*p_ini(void){return ini;} X u8*p_cov(void){return cov;} X u64*p_log(void){return lg;} X u32 g_logn(void){return lgfull?~0u:lgn;} X u32 g_spmin(void){return spmin;} X u32 g_spbig(void){return spbig;} X void s_spmin(void){spmin=~0u;} X void s_want(u32 w){want=w;} X void logclear(void){ for(u32 i=0;i<LOGN;i++)lg[i]=0; lgn=lgfull=0; } X u32 g_cur(void){return curpc;} X void s_fault(void){fault=0;}
u32 run(u32 max,u32 skip);
/* one interrupt: the chip's own 8-word frame, the handler, and back. returns how run() ended */
X u32 irq(u32 vec){ u32 s[16],n=N,z=Z,c=C,v=V,q=Qf,g=GE,t=it,ny=ncyc,lo=lastown,cp=curpc; for(int i=0;i<16;i++)s[i]=R[i]; u32 f=(R[13]-32)&~7u; u32 w[8]={R[0],R[1],R[2],R[3],R[12],R[14],R[15],g_psr()}; for(int i=0;i<8;i++){ wr(f+4*i,w[i],4); } R[13]=f; R[14]=0xFFFFFFF9u; R[15]=vec&~1u; it=0; u32 k=run(4000000,0); u32 used=ncyc;
  if(k==1){ for(int i=0;i<8;i++) if(rd32(f+4*i)!=w[i]) k=9; for(int i=0;i<16;i++)R[i]=s[i]; spl=R[13]; N=n;Z=z;C=c;V=v;Qf=q;GE=g;it=t; lastown=lo; curpc=cp; ncyc=ny; irqn++; (void)used; } return k; }
X u32 irqs(u32 vec,u32 n){ while(n--){ u32 k=irq(vec); if(k!=1) return k; } return 1; }
