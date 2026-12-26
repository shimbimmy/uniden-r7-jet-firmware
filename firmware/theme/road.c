/* ------------------------------------------------------------------ what stands beside the road on the four backgrounds: 27 things, each a short list of simple shapes (road.h, made by road_gen.py), scaled as they come closer. in the extra flash.
   where: the road is cut into places 2048 long, counted with the same number that moves the green grid (SWM), so everything is locked to the ground and tilts with it. one thing per place, which one, which side and how far out comes from the number of the place and the shuffle RDS.
   what it remembers (at home only, PACK is cleared by an alert, then a new shuffle starts): RDS the shuffle, RDN the number of the place we are in, RDF which of the three places ahead stay empty, because a visitor on the ground had the road when they came up */
#include "road.h"
#define RDS PACK[9]
#define RDN PACK[10]
#define RDF PACK[11]
typedef struct{ s16 x,gy,H; u8 id,fl; s16 d; } Ob;          /* where it stands (16ths of a dot), the row of its foot, how tall in dots, how deep below the horizon (16ths) */
typedef struct{ Ob o[3]; u8 rf[6],k; const u8*A,*B; u8 f,lit,sn,t; int cx,hw,v0,v1,y; u32*m; } Road;          /* A, B, f: the colours of two times of day and how far from one to the other, 0-16. lit: how far the lamps are on, 0-16. sn: snow, 0-16 */
static inline __attribute__((always_inline)) int rdhot(int c){ return 1u<<c&(1u<<rc_RED|1u<<rc_WIN|1u<<rc_NEO1|1u<<rc_NEO2|1u<<rc_NEO3|1u<<rc_LAVA|1u<<rc_LAVB); }
/* the columns a to b in 16ths: painted, and with m also noted, to find what faces up. m only: k = 0 */
HQ void rdput(Road*r,int a,int b,int c){ if(a>b){ int q=a; a=b; b=q; } a=r->cx+a+8>>4; b=r->cx+b+8>>4; if(b<=a)b=a+1; if(a<0)a=0; if(b>176)b=176; if(a>=b)return;
  if(r->m){ u32*m=r->m+(a>>5); int hot=rdhot(c), e=b-(a&~31), i=a&31; for(;e>0;m++,e-=32,i=0){ u32 q=~0u<<i; if(e<32) q&=(1u<<e)-1; if(hot) *m&=~q; else *m|=q; } if(!r->k)return; }
  int p=r->A[c], q=r->B[c]; if(!r->f||p==q){ span(a,b-a,p); return; } for(;a<b;a++) LINE[a]=by(a,r->y)<r->f?q:p; }
/* one row of a shape list */
HQ void rdshapes(Road*r,const u8*p){ int hw=r->hw, v0=r->v0, v1=r->v1, v=v0+v1>>1, h; for(;(h=*p++);){ int n=h>>5, c=h&31, any=n==7; if(any)n=4; else if(n>2){ int top=*p++; if(v<p[1]||v>=top){ p+=n*2; continue; } } const s8*x=(const s8*)p; const u8*y=p+1;
    if(!n){ if((r->t>>3&3)!=c-1){ n=*p>>5; p+=n<3?5:n>6?9:2+n*2; } continue; }
    if(n==2){ p+=4; if(y[0]<v1&&y[2]>v0) rdput(r,x[0]*hw/120,x[2]*hw/120,c); }
    else if(n==1){ p+=4; int e=v-y[0], R=y[2]; if(e<0)e=-e; if(e<R){ int k=e*32/R, q=0; k=1024-k*k; while((q+1)*(q+1)<=k)q++; k=x[2]*hw/120*q>>5; e=x[0]*hw/120; rdput(r,e-k,e+k,c); } }
    else { int a=1<<20, b=-a; p+=n*2; for(int i=0,j=n-1;i<n;j=i++){ int y0=y[i*2], y1=y[j*2]; if((y0>v)==(y1>v))continue; int q=x[i*2]*16+(x[j*2]-x[i*2])*16*(v-y0)/(y1-y0); if(q<a)a=q; if(q>b)b=q; } if(a<=b) rdput(r,a*hw/1920,b*hw/1920,c); } } }
/* what moves: road_*.c draw into the same rows with small shape lists of their own */
#define S1(c,x,y,rx,ry) 1<<5|(c),(u8)(x),(u8)(y),(u8)(rx),(u8)(ry)
#define S2(c,x0,y0,x1,y1) 2<<5|(c),(u8)(x0),(u8)(y0),(u8)(x1),(u8)(y1)
#define S4(c,x0,y0,x1,y1,x2,y2,x3,y3) 7<<5|(c),(u8)(x0),(u8)(y0),(u8)(x1),(u8)(y1),(u8)(x2),(u8)(y2),(u8)(x3),(u8)(y3)
/* a line of width w (120ths of the half width), as a shape at q. gives back what follows it */
HF u8*rdline(u8*q,int c,int x0,int y0,int x1,int y1,int w){ int dx=x1-x0, dy=y1-y0; if(dx<0)dx=-dx; if(dy<0)dy=-dy; int a=dx>dy?0:w, b=dx>dy?w:0; q[0]=7<<5|c; q[1]=x0-a; q[2]=clampi(y0-b,0,255); q[3]=x0+a; q[4]=clampi(y0+b,0,255); q[5]=x1+a; q[6]=clampi(y1+b,0,255); q[7]=x1-a; q[8]=clampi(y1-b,0,255); q[9]=0; return q+9; }
#include "road_any.c"
#include "road_mountains.c"
#include "road_city.c"
#include "road_neon.c"
#include "road_volcano.c"
HF void rdall(Road*r,const Ob*o){ rdshapes(r,rd_sh+rd_ob[o->id].at); if(o->fl&2){ int t=r->t; (void)t; switch(o->id){ RL_ANY RL_MOUNTAINS RL_CITY RL_NEON RL_VOLCANO } } }
HF void rdrow(Road*r,int y,const Ob*o){ int H=o->H, k=o->gy-y;
  if(o->fl&16) k-=o->d>>3; if(k<-1-H/8||k>H+9)return; r->cx=o->x; r->y=y; r->hw=(o->fl&64?-1:1)*(H*rd_ob[o->id].w>>2); int hw=r->hw<0?-r->hw:r->hw;
  if(r->cx+hw<0||r->cx-hw>176*16)return;
  const u8*l=rd_sh+rd_ob[o->id].la;          /* a 0, then the lamps */
  if(k<=1+H/16&&!(o->fl&4)&&r->lit<12) for(int i=-(hw>>4);i<=hw>>4;i++){ int e=k<0?-k:k, x=(r->cx>>4)+i; if((unsigned)x<176) mist(x,y,(16-r->lit)*2/3-e*3-(i*i*12)/((hw>>4)*(hw>>4)+1),INK); }          /* its shadow by day */
  if(r->lit&&k<=1) for(const u8*q=l+1;*q!=255;q+=4) if(q[3]>>5==2){ int R=clampi(q[2]*H/160,2,24), c=rd_col[2][q[3]&31], x=(r->cx+(s8)q[0]*r->hw/120>>4); for(int i=-R;i<=R;i++) mist(x+i,y,r->lit*10/16-(i*i*10)/(R*R)-(k*k*40)/(H+8),c); }          /* a pool of light on the ground */
  if(k<0)return; if(k<=H){ r->v0=k*240/(H+1); r->v1=(k+1)*240/(H+1); u32 a[6],b[6]; int snow=r->sn&&!(o->fl&1); if(snow) for(int i=0;i<6;i++) a[i]=b[i]=0; r->m=snow?a:0; r->k=1; rdall(r,o);
  if(snow){ int d=1+(H>30); r->m=b; r->k=0; r->v0+=d*240/(H+1); r->v1+=d*240/(H+1); rdall(r,o); r->m=0; for(int x=clampi(r->cx-hw>>4,0,175), e=clampi((r->cx+hw>>4)+1,0,175);x<=e;x++) if((a[x>>5]&~b[x>>5])>>(x&31)&1&&by(x,y)<r->sn) LINE[x]=r->A[rc_SNW]; } }
  if(r->lit) for(const u8*q=l+1;*q!=255;q+=4){ int m=q[3]>>5, c=q[3]&31; if(m==1&&r->t&8)continue; int R=clampi(q[2]*H/240,1,9), cy=o->gy-(o->fl&16?o->d>>3:0)-q[1]*H/240; if(y>=cy-R&&y<=cy+R) glow(r->cx+(s8)q[0]*r->hw/120>>4,cy,R,r->lit*7>>4,y,rd_col[2][c]); } }
/* once per picture: which places are in sight and what stands there */
#define GROUNDERS (1u<<7|1u<<18|1u<<19|1u<<21|1u<<22|1u<<23|1u<<24|1u<<26|1u<<27|1u<<28|1u<<29|1u<<30|1u<<31)
HF int rdground(World*w){ int e=w->ev; return e==33||e==31?1:e==19?!w->night:e<32&&GROUNDERS>>e&1; }          /* a visitor that runs, stands or lands on the ground */
HF void rdset(World*w,Road*r){ int s=w->scr, n=s>>11, g=(n-RDN)&31, F=RDF&7, S=RDS; if(!S) RDS=S=dice()&255|1; if(g){ RDN+=g; F=g<3?F>>g:0; if(rdground(w)) F|=4; }
  int k=0, N=RDN; for(int i=0;i<3;i++){ int M=N+i&255; u32 h=(u32)M*0x9E3779B1u+S*0x85EBCA6Bu; h^=h>>15; h*=0x2C1B3C6Du; h^=h>>13; Ob*o=r->o+i; o->H=0; int z=i*2048+(h>>4&511)+64-(s&2047);
    if(z>3000&&rdground(w)) F|=1<<i; if(z<40||z>3000||F>>i&1)continue;
    int p=w->bg-1; if((h>>9&3)==0)p=4; int j=(((u32)M*0x9E37u+S*77u&0xffff)*rd_n[p])>>16, id=rd_set[p][j], fl=rd_ob[id].fl, d=55296/z, side=((M^S)&1)^(((u32)(M>>1)*0x9E3779B1u+S*0x1234567u)>>27&1);
    if(id==RD_CRASHED_PLANE&&h>>11&1) id=RD_DEAD_TREE, fl=rd_ob[id].fl;
    int out=side?36+(h>>12&15)+(fl&8?14:0):13+(rd_ob[id].h*rd_ob[id].w>>8)+(h>>12&3);          /* 16ths of the depth. on the left closer to the road: the speed box covers the rest */
    if(fl&16) out=side?14:12;
    o->d=d; o->x=(88*16)+(side?1:-1)*(d*out/16+96); o->gy=horz(w,o->x>>4)+(d>>4); o->H=d*rd_ob[id].h>>10; o->id=id; o->fl=(fl&31)|(side||fl&32?0:64); if(o->H<2)o->H=0; k++; }
  RDF=F; (void)k; for(int i=0;i<6;i++){ int z=i*512+80-(s&511), d=z<80?0:3456/z; r->rf[i]=d<3||d>31?0:d; }
  static const u16 HI_ at[8]={0,900,1300,1750,2300,3000,3450,3900}; static const u8 HI_ kk[9]={2,2,1,0,0,0,1,2,2}; int p=w->ph, i=0; while(i<7&&p>=at[i+1])i++; int f=(p-at[i])*16/((i<7?at[i+1]:4800)-at[i]), a=kk[i], b=kk[i+1];
  r->A=rd_col[a]; r->B=rd_col[b]; r->f=a==b?0:f; r->lit=(a*(16-f)+b*f)/2; int e=w->eu, q=!rdground(w)?16:e<180?16-e:e-343; r->sn=clampi(snowing()/4,0,q<0?0:q>16?16:q);          /* while a ground visitor is on, no caps of snow: they cost a second drawing */
  r->t=w->t; }
/* flat things in the middle of the road: reflectors in pairs, on the volcano glowing cracks. every 512 */
HF void rdflat(World*w,Road*r,int y){ int e=y-(w->hy>>8); if(e<-9||e>34)return; for(int i=0;i<6;i++){ int d=r->rf[i], n=(w->scr>>9)+i&127; if(!d)continue;
    if(w->bg==4){ if(n&1)continue; for(int x=-d;x<d;x++){ int k=y-horz(w,88+x)-d+d/10; if((unsigned)k>d/10*2)continue; int z=(noise[(x*24/d+n*37)&255]>>6)+d/10; if(k==z||(k==z+1&&d>14)) mist(88+x,y,r->lit/2+8-(x<0?-x:x)*6/d,k==z?r->A[rc_LAVA]:F4); } }
    else for(int g=-1;g<2;g+=2){ int x=88+g*(d*5/8+3), h=horz(w,x)+d; if(y<=h&&y>=h-d/12) span(x-d/16,1+d/8,r->lit>3?w->bg==3?r->A[rc_NEO2]:AM:E4); } } }
/* one row of all that is further (near 0) or closer (near 1) than D rows below the horizon, far ones first */
HF void rddraw(World*w,Road*r,int y,int D,int near){ for(int i=3;i--;){ const Ob*o=r->o+i; if(o->H&&(o->d>D*16)==near) rdrow(r,y,o); } }
/* how many rows below the horizon the visitor of this moment has its feet: closer things stand in front of it. in the sky: 0 */
HF_ int rddepth(World*w){ int e=w->ev; return e==31?99:!rdground(w)?0:e==24?9:e==22||e==21||e==28?5:e==30?16:13; }
