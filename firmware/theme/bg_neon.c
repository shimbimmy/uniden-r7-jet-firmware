/* ------------------------------------------------------------------ neon city. the towers are baked (bg_neon.py); here: snow on the roofs, and all that glows, turns and flies */
enum { nFAR=BG0,nMID,nLIT,nW1,nW2,nBAND,nRD,nE1,nE2,nE3,nGLS,nGRN,nFARL,nSNW,nGL,nH1,nH2,nH3,nHULL };
/* two dots deep: the first comes with little snow, the second with much, each column in its own time. a dot is under snow when there is only air or the far row that far above it.
   while the landmark waits other houses stand in its place: their height tells, no column has the same in both (bg_neon.py checks that) */
static inline __attribute__((always_inline)) int bgn_snow(int q,int h,int k,int u,int o,int s){ int far=1<<nFAR-BG0+1|1<<nFARL-BG0+1|1<<15, e=(o*7&15)*2; if(q<2||k==nRD-BG0+1||s<5+e)return k; if(far>>k&1)far=1<<15;
  if(q+1<h&&!(far>>u&1)){ if(s<46+e)return k; if(q+2<h){ int c=bgn_col[bgcol(bgs+2,o,0)]; if((c&31)!=h) c=bgn_col[bgcol(bgs+2,o,1)]; if(!(far>>(bgn_px[(c>>5)+(q+2>>1)]>>(q&1)*4&15)&1))return k; } } return nSNW-BG0+1; }
/* nothing there but sky, or sky behind the skyline. never asked below the horizon */
static inline __attribute__((always_inline)) int bgn_open(int c){ return (unsigned)c-BG0>=BGN; }
/* k laps in the 46080 moments the clock takes to come round, g dots each: nothing jumps then */
static inline __attribute__((always_inline)) int bgn_lap(int t,int k,int g){ return t*k%46080*g/46080; }
static inline __attribute__((always_inline)) int bgn_ab(int a){ return a<0?-a:a; }
#define AT(c,m) (((c)-adr+40&(m))-40)          /* where on the screen a column of the strip stands, -40 and up */
#define UP(x) (d+(x)*tr>>8)
#define IN(x) ((unsigned)(x)<176)
HQ_ void bgn_live(World*w,int y){ HI_ static const u8 L[3][4]={{12,47,0},{16,61,41},{20,83,40}}, G[4][4]={{9,8,nH1},{192,9,nH2},{92,6,nH3},{245,8,nH1}}, O[3][4]={{62,14,nH2},{222,12,nH1},{158,18,nH3}}; HI_ static const u16 V[3]={2157,1209,1610};
  int st=w->still, tr=w->tr, d=w->hy-88*tr-(y<<8), t=st>1?TK:st?w->t&~31:w->t, adr=w->adr, p=w->ph, lo=d>>8, hi=d+175*tr>>8, x, q, i, k, c; if(lo>hi){ x=lo; lo=hi; hi=x; }
  if(hi<0||(st&&lo>24))return;          /* behind a menu only the signs change, now and then. behind an alert just the towers' ring and rungs, as they were: the scenery's clock stands still there */
  int nf=st?0:(p<2400?1100-p:p-3850)>>2, sv=w->sv; if(nf>56)nf=56; nf=nf*(40-sv)/40; if(lo>24&&lo>=nf)return;          /* nf: how far up the searchlights reach. sv: a visitor in the sky, haze and lights sink back into the city */
  /* the twin towers: a ring between the horns with bright beads running round it, rungs of light that climb. nothing far away shows between them */
  int sl=bgn_ab(tr); x=landmark(w)+10; if(lo<25&&x<195&&x>-19){ k=UP(x)-18; c=t>>3&3;
    if(k<3) for(i=-8;i<6;i+=13) if((UP(x+i)&3)==c||(UP(x+i+3)&3)==c) for(int X=x+i;X<x+i+4;X++) if(IN(X)&&(q=UP(X))>=0&&q<20&&(q&3)==c) LINE[X]=nE3;
    if(st<2&&(unsigned)k+7<9) for(i=-2;i<3;i++) if(IN(x+i)&&bgn_open(LINE[x+i])&&(q=UP(x+i))>11&&q<20) LINE[x+i]=BGS+(q<14?3:4);
    q=(sl>>4)+7; if((unsigned)(k+q)<2*q-1) for(i=-18;i<19;i++){ if(i==-10&&k>(sl>>4)-4)i=11; if(!IN(x+i))continue; q=UP(x+i)-18; c=q*q*9+i*i; if((unsigned)c-231<99&&!(q>4&&bgn_ab(i)<11)) LINE[x+i]=!st&&(i*8+t*3&63)<20?nHULL:nE2; } }
  if(st>1)return;
  int eve=(p<2400?1750-p:p-3000)/75; if(eve<0)eve=0; if(eve>6)eve=6;          /* 0 by day, 6 from sunset to sunrise */
  /* signs, the pattern crawls upward */
  if(lo<15) for(int n=0;n<4;n++){ x=AT(G[n][0],255); if(x<176&&(unsigned)UP(x)-G[n][1]+1<8) for(i=0;i<4;i++) if(IN(x+i)&&(unsigned)(k=UP(x+i)-G[n][1])<6) LINE[x+i]=((i*5+(k*2-(t>>2)&15)*3+G[n][0])*0x9E3779B1u>>24)>120?G[n][2]:nMID; }
  /* three lanes of traffic, each its own way and speed; the middle one behind the towers. the upper two fade for a visitor in the sky. body, glass, engine, and after dark its glow */
  sl*=3; if(!st) for(int n=0;n<3-2*(sv>39);n++){ int ql=L[n][0], g=L[n][1], m=n==1; if(hi<ql||lo>ql+1)continue; int f=(bgn_lap(t,V[n],g)+(m?g*2-L[n][2]:L[n][2]))%g; for(x=m?f-g:-f;x<176;x+=g) if((unsigned)(d+(x+3)*tr-(ql<<8)+sl)<512+2*sl)
    for(i=0;i<6;i++){ int X=x+(m?5-i:i); if(!IN(X)||(n&&by(X,y)*5<sv*2)||(m&&!bgn_open(c=LINE[X])&&c!=nFAR&&c!=nFARL))continue; q=UP(X)-ql; c=q==1&&i==1?nW2:q?0:i<3?nHULL:i==3?nH3:i==4||by(X,y)*3<eve*4?nRD:0; if(c) LINE[X]=c; } }
  /* holograms over the roofs: they turn, so they get narrow and wide */
  if(!st&&lo<24) for(int n=0;n<3;n++){ x=AT(O[n][0],255); k=UP(x)-O[n][1]; if((unsigned)(k+7)>13||x>180)continue; int s=bgn_ab(Q(t*57/5+O[n][0]*163)); s=1270/(s<23?23:s); for(i=-4;i<5;i++) if(IN(x+i)&&bgn_open(LINE[x+i])){ k=UP(x+i)-O[n][1]; q=bgn_ab(k)*9+bgn_ab(i)*s; if((q>27&&q<46)||(!i&&k<-4&&k>-7&&!(y+(t>>1)&1))) LINE[x+i]=O[n][2]; } }
  /* a freighter, slow, high and behind everything */
  if(!st&&hi>20&&lo<24&&sv<40){ x=(bgn_lap(t,52,310)+221)%310; if(x>290)x-=310; if((unsigned)UP(x+9)-19<6) for(i=0;i<18&&x<176;i++,x++) if(x>=0&&bgn_open(LINE[x])&&by(x,y)*5>=sv*2){ q=UP(x)-21; c=!q?i<2?nH3:nMID:q==1?i<17?nHULL:t%20<10?nH3:nRD:q==2&&i>9&&i<14?nGLS:0; if(c) LINE[x]=c; } }
  /* light in the haze */
  if(lo<17) for(c=(12+eve)*(40-sv)/40,i=0;i<4;i++){ q=c-by(i,y)*2; if(q>17)q=17; if(q<=lo||q<=0||!between(d,tr,0,q<<8,&x,&k))continue; if(x<w->box&&y-14u<33u)x=w->box;
    u8*l=LINE+(x-i+3&~3)+i, *z=LINE+k; if(l<z) do{ int v=*l; l+=4; if(bgn_open(v)) l[-4]=nGL; }while(l<z); }
  /* two searchlights, they grow out of the city when it is dark */
  if(!(y&1)&&nf>0&&nf>lo) for(int n=0;n<2;n++){ int s=Q(t*44/15+n*228)*(n?-29:29), X=AT(n?205:46,255); x=X; for(i=0;i<3;i++) x=X+(UP(x)*s>>12); q=UP(x); if(q<0||q>=nf)continue; k=q/7+1; for(i=x-k+1&~1;i<=x+k;i+=2) if(IN(i)&&(q=UP(i))>=0&&by(i,y)*14+q<nf&&bgn_open(LINE[i])) LINE[i]=nGL; }
}
#undef AT
#undef UP
#undef IN
