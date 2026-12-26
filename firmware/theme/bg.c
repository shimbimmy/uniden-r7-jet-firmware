/* ------------------------------------------------------------------ what stands on the horizon at home: mountains, city, neon city or volcano, one of them for a whole drive (BANR, see boot_anim). in the extra flash.
   each is a baked strip (bgbake.py) of 256 columns that slides by with the road and the heading. it comes round every 512: the second time ordinary ridge or houses stand in the landmark's place.
   colours: BG0 on, mixed for the time of day once per picture (bgpal). 1-14 in the strip are BG0..BG0+13, 15-20 are for what moves. BGS on: the sky's own lowest six, for the sky seen through a gap: looks like sky, but nothing shows in it.
   w->bg: 0 none (alerts, menus, power-on: the old hills), 1 mountains, 2 city, 3 neon city, 4 volcano. w->adr: how far the strip has slid, 0-511
   far to near: stars, Milky Way, northern lights, moon, black hole; space station, comet, meteors, balloons, rocket; the skyline with all that moves in it; aircraft, birds, dragon; the ground visitors.
   w->sv: 0-40, how much a visitor in the sky has the stage: haze, searchlights, glow and traffic step back by it.
   w->box: home shows the speed: columns 16 up to here, rows 14 to 46, lie under its box and are not drawn (what is left of 9 lies under the scale)
   w->still: 0 home, 1 menus and cards: darker, only what moves slowly. 2 alerts: darker still, nothing in it moves (the same lava and halo, but frozen)
   BANR&8, w->hold: the landmark waits. while a sky visitor is on none may arrive. it is only ever let go, or moved to the other half of the loop, where nobody can see it */
#define HI_ __attribute__((section(".high.d")))
#define HI __attribute__((section(".high.d"))) static
#define HF __attribute__((section(".high.t"),minsize,noinline)) static
#define HQ __attribute__((section(".high.t"),noinline)) static
#define HF_ __attribute__((section(".high.t"),minsize)) static          /* the same two, but the compiler may put them into their caller: shorter for these */
#define HQ_ __attribute__((section(".high.t"))) static
#define BGN 20
#define BGS (BG0+BGN)
#define BGH 32          /* no skyline is this high */
#define isbg(c) ((unsigned)(c)-BG0<BGN+6u)
typedef struct{ const u16*col; const u8*px,*pal; u8 lm,ln,nc,top; } Bg;
#include "bg_mountains.h"
#include "bg_city.h"
#include "bg_neon.h"
#include "bg_volcano.h"
#define B_(n) {n##_col,n##_px,n##_pal,n##_LM,n##_LN,n##_NC,n##_TOP}
HI const Bg bgs[4]={B_(bgm),B_(bgc),B_(bgn),B_(bgv)};
/* the column of the strip at o (any number) */
static inline __attribute__((always_inline)) int bgcol(const Bg*b,int o,int hold){ o&=511; if(o>255||hold){ o|=256; o-=256; unsigned k=o-b->lm; if(k<b->ln)o=256+k; } return o; }
/* how high the skyline stands at x, in rows above the horizon. the one place that knows, for the old hills too */
__attribute__((noinline)) static int skyline(World*w,int x){ if(!w->bg) return 3+((noise[(x+w->adr)&255]+40)>>4); const Bg*b=bgs+w->bg-1; return b->col[bgcol(b,x+w->adr,w->hold)]&31; }
/* sky or not at x, y: for what is far away. at home all that belongs to the background is in its own colours */
static int clear(World*w,int x,int y){ int q=horz(w,x)-y; return !((unsigned)x<176&&isbg(LINE[x]))&&(q>=BGH||q>=skyline(w,x)); }
/* where on the screen column lm of the landmark is, -300 to 211, or 999: not in this pass */
static int landmark(World*w){ int p=(bgs[w->bg-1].lm-w->adr+300&511)-300; return w->hold?999:p; }
static const u8 HI_ bgm_[4]={3,3,24,40};          /* smoke and halo reach this far past the landmark's own columns */
/* once per picture, before anything is drawn */
HF_ void bghold(World*w){ const Bg*b=bgs+w->bg-1; int BGM=bgm_[w->bg-1], p[2], off[2]; for(int i=0;i<2;i++){ p[i]=(b->lm-w->adr-i*256+BGM+b->ln&511)-BGM-b->ln; off[i]=p[i]>=176+BGM; }          /* where its place is in either half: on the screen, or so many columns until it comes */
  int h=BANR>>3&1; if(w->sv){ if(off[0]&&(p[0]<200+BGM||p[0]>487-BGM-b->ln)) h=1; }          /* only when it is about to come in, from the right or, in a turn, from the left */
  else if(h){ int i=off[1]&&(!off[0]||p[1]<p[0]); if(off[i]){ h=0; if(i){ BANR^=64; w->adr^=256; } } }
  BANR=(BANR&~8)|h<<3; w->hold=h; }
/* the live colours of this picture: P[BG0..] mixed like the sky (day, sunset and sunrise, night), then danger red, lightning, eclipse */
HF void bgpal(World*w){ u16*P=w->P; static const u16 HI_ at[8]={0,900,1300,1750,2300,3000,3450,3900}; static const u8 HI_ kk[9]={2,2,1,0,0,0,1,2,2}; const Bg*b=bgs+w->bg-1; int p=w->ph, i=0, n=b->nc; while(i<7&&p>=at[i+1])i++; int f=(p-at[i])*64/((i<7?at[i+1]:4800)-at[i]); const u8*A=b->pal+kk[i]*n*3,*B=b->pal+kk[i+1]*n*3;
  int dim=w->still>1?40:w->still?48:64, e=w->eu%116, bolt=(w->ev==4&&w->eu>44&&(w->eu%45<2||w->eu%45==4))||(w->ev==28&&e>80&&(e<83||e==85)); if(w->ev==4||w->ev==28) dim=dim*(64-ends(w->eu)*26/40)>>6; if(w->ev==15){ int u=w->eu, q=u<180?u:359-u; q=q<110?0:q>158?64:(q-110)*4/3; dim=dim*(64-q*44/64)>>6; }
  for(int j=0;j<n;j++){ int v[3], l=0; for(int c=0;c<3;c++){ v[c]=(A[j*3+c]*(64-f)+B[j*3+c]*f)>>6; if(bolt) v[c]=(v[c]*3+210)>>2; v[c]=v[c]*dim>>6; l+=v[c]; } if(w->red){ l/=3; v[0]=(v[0]*(64-w->red)+(l*3/4+16)*w->red)>>6; v[1]=(v[1]*(64-w->red)+l/6*w->red)>>6; v[2]=(v[2]*(64-w->red)+l/6*w->red)>>6; } P[BG0+j]=rgb(v); }
  for(int j=0;j<6;j++) P[BGS+j]=P[j]; }
/* the columns, from *a up to but not including *e, where lo <= d+x*tr < hi */
static inline __attribute__((always_inline)) int between(int d,int tr,int lo,int hi,int*a,int*e){ int x0=0, x1=176; if(!tr){ if(d<lo||d>=hi)return 0; }
  else { if(tr<0){ int t=lo; lo=1-hi; hi=1-t; d=-d; tr=-tr; } x0=lo-d<=0?0:(lo-d+tr-1)/tr; x1=hi-d<=0?0:(hi-d+tr-1)/tr; if(x1>176)x1=176; } *a=x0; *e=x1; return x0<x1; }
/* one row of sky and ground at home, the same dots as the loop in world(), but fast: a dot at a time, down the slope of the horizon. nb: how bright the Milky Way is, 0 by day: then thin cloud */
HI const u8 band9[]={0,0,0,1,1,1,2,2,2,3,3,3,3,3,4,4,4,4,4,4,5,5,5,5,5,5,5,6,6,6,6,6,6,6,6,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7};
void q_sky(u8*l,int a,int e,int g,int tr,int odd,const u8*bp,const u8*gt); void q_milky(u8*l,int x,int e,int d,int tr,int nb,int sa,int box,u32 dw);          /* hot.c */
HQ void homesky(World*w,int y,int nb,int cl){ int tr=w->tr, d=w->hy-88*tr-(y<<8), a=0, e=176; u8*l=LINE; const u8*gt=w->gt;
  if(!between(d,tr,0,1<<20,&a,&e)) a=e=176;          /* a to e: the stretch of sky, the rest is ground */
  q_sky(l,a,e,d,tr,y&1,band9,gt);
  if(a>=e)return;
  int box=y-14u<33u?w->box:0;
  if(nb) q_milky(l,box&&a<8?8:a,e,d,tr,nb,ANG>>8,box,dit[y&3]);
  else for(int k=0;k<2;k++) if(between(d,tr,k?18<<8:11<<8,k?20<<8:13<<8,&a,&e)) for(int x=a,g=d+a*tr;x<e;x++,g+=tr){ int q=g>>8, m=noise[(x+cl+q*37)&255]+noise[(x*3+cl+q*11)&255]/3; if(m>(q<15?30:42)&&((x^y)&1||m>46)) l[x]=14; } }
/* the last part of begin(): which background, its colours, the ground's lines */
HF_ void bgset(World*w){ for(int i=0;i<16;i++) w->P[i]=DYN[i]; for(int q=0;q<96;q++) w->gt[q]=q<32&&w->m1>>q&1?11:q<32&&w->m0>>q&1?10:q<2?12:9; w->bg=1+(BANR>>4&3); w->hold=BANR>>3&1;
  if(!w->still){ if(w->ev==32||(w->ev==19&&w->night)||0x1293fffeu>>w->ev&(w->ev<32)) w->bigsky=1, w->sv=ends(w->eu); bghold(w); } bgpal(w); }
/* one row of the strip. d: height above the horizon in 256ths. s: how deep the snow lies, 0-99 */
#include "bg_mountains.c"
#include "bg_city.c"
#include "bg_neon.c"
#include "bg_volcano.c"
HQ void bgrow(World*w,int y,int s){ const Bg*b=bgs+w->bg-1; int d=w->hy-88*w->tr-(y<<8), tr=w->tr, kind=w->bg; const u16*C=b->col; const u8*px=b->px;
  int x0,x1, box=y-14u<33u?w->box:0; if(!between(d,tr,0,b->top<<8,&x0,&x1))return; if(box&&x0<9)x0=9; d+=x0*tr;
  for(int x=x0;x<x1;){ if(box){ if(x-16u<box-16u){ d+=(box-x)*tr; x=box; continue; } } int o=(x+w->adr)&511|w->hold<<8, c=bgcol(b,o,w->hold), n=(box&&x<16&&x1>16?16:x1)-x, r=c>255?256+b->ln-c:o<256&&!w->hold?256-o:c<b->lm?b->lm-c:256-c; if(r<n)n=r; const u16*q0=C+c, *qe=q0+n; u8*l=LINE+x; x+=n;
    for(;;q0++,l++,o++,d+=tr){ while(q0<qe&&d>>8>=(*q0&31)) q0++, l++, o++, d+=tr; if(q0>=qe)break; unsigned q=d>>8; int v=*q0, h=v&31; const u8*p=px+(v>>5); int k=p[q>>1]>>(q&1)*4&15;
      if(k==15){ int g=(int)q+2*((int)(l-LINE)+y&1); *l=BGS+(g<3?0:g<6?1:g<9?2:g<14?3:g<20?4:5); continue; }
      if(s){ int u=q+1<(unsigned)h?p[(q+1)>>1]>>((q+1)&1)*4&15:0; k=kind==1?bgm_snow(q,h,k,u,o,s):kind==2?bgc_snow(q,h,k,u,o,s):kind==3?bgn_snow(q,h,k,u,o,s):bgv_snow(q,h,k,u,o,s); }
      *l=BG0-1+k; } } }
/* sun and moon: in front of the sky and of thin haze, behind all else */
static int faraway(World*w,int x,int y){ static const u8 hz[4]={9,17,15,8}; return issky(x)||((unsigned)x<176&&w->bg&&LINE[x]==BG0-1+hz[w->bg-1]&&horz(w,x)-y>=skyline(w,x)); }
/* what moves, lights up or smokes, row by row, right after the strip and before sun, moon, stars and visitors */
HF void bglive(World*w,int y){ int k=w->bg; if(k==1) bgm_live(w,y); else if(k==2) bgc_live(w,y); else if(k==3) bgn_live(w,y); else bgv_live(w,y); }
