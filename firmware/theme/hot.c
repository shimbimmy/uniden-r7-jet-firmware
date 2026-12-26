/* ------------------------------------------------------------------ the loops that run for thousands of dots a picture. the rest of the theme is made as short as possible (-Oz), these few are made fast (-O2): they decide how long the slowest pictures take.
   a file of its own, because that choice is made per file. all of it lives in the extra flash: only for code that is there itself, or that has looked at highok() */
#include <stdint.h>
typedef uint8_t u8; typedef int8_t s8; typedef uint16_t u16; typedef int16_t s16; typedef uint32_t u32;
#include "assets.h"
#define BIGE 0x20010000u
#define Q_ __attribute__((section(".high.q"),noinline))
extern void look(void); extern const signed char sn_[65], noise_[256]; int c_pt(const void*m,int X,int Y,int Z,void*p); int Q(int a);          /* shark.c */
#define sn sn_
#define noise noise_
static const u16 __attribute__((section(".high.r"))) dit[4]={0xA280,0x6E4C,0x91B3,0x5D7F};
static inline int clampi(int v,int a,int b){ return v<a?a:v>b?b:v; }
static inline int by(int x,int y){ return dit[y&3]>>((x&3)*4)&15; }
static inline int ab(int v){ return v<0?-v:v; }
#include "canvas.h"
#define LENS ((s16(*)[2])CD)          /* for each half dot from the middle: how the place is scaled and turned, 256 */
#define FQ(a) ({ int a_=(a), i_=a_>>4&63; sn[i_]+((sn[i_+1]-sn[i_])*(a_&15)>>4); })                              /* Q and by, written out where they are used thousands of times a picture */
/* one row of sky and ground: a dot at a time, down the slope. a to e is sky. odd: which half of the dither. bp: the step of each height above the horizon */
Q_ void q_sky(u8*l,int a,int e,int g,int tr,int odd,const u8*bp,const u8*gt){ int x=0; for(;x<a;x++,g+=tr) l[x]=gt[-g>>8]; const u8*b0=bp+((x^odd)&1)*2, *b1=bp+((x^odd^1)&1)*2; u8*p=l+x, *q=l+e;
  while(q-p>3){ p[0]=b0[g>>8]; g+=tr; p[1]=b1[g>>8]; g+=tr; p[2]=b0[g>>8]; g+=tr; p[3]=b1[g>>8]; g+=tr; p+=4; } while(p<q){ *p++=b0[g>>8]; g+=tr; const u8*t=b0; b0=b1; b1=t; } for(x=e>a?e:a;x<176;x++,g+=tr) l[x]=gt[-g>>8]; }
/* one row of the Milky Way, four dots at a time, over the sky from x to e. box: nothing from 16 up to there, a multiple of 4. how bright: 35, 61 and 89 are the steps */
Q_ void q_milky(u8*l,int x,int e,int d,int tr,int nb,int sa,int box,u32 dw){ u32 D=(dw&15)<<1|(dw&0xf0)<<5|(dw&0xf00)<<9|(dw&0xf000)<<13; d+=(x&~3)*tr; 
  for(int X=x&~3;X<e;X+=4,d+=tr*4){ if(box&&X>=16&&X+4<=box)continue; int q=d>>8, o=X+sa, m=q-24-(noise[o&255]>>3); if(m<0)m=-m; if(nb-m*3<=4-48)continue; int v=nb-m*3+(noise[(o*2+q*5)&255]>>1)+(noise[(o-q*9)&255]>>2); if(v<=4)continue;
    u32 k=D+v*0x01010101u, t=(k+0x5d5d5d5d)&0x80808080; if(!t)continue; t=(t<<1)-(t>>7); if(X<x) t&=~0u<<(x-X)*8; if(e-X<4) t&=~(~0u<<(e-X)*8);
    u32 c=(noise[(o+q)&255]>12?NB3:NB0)*0x01010101u+((k+0x43434343)>>7&0x01010101)+((k+0x27272727)>>7&0x01010101); u32*w=(u32*)(l+X); *w=(*w&~t)|(c&t); } }
/* soft light, see nv_cv.c */
Q_ void c_light(int cx,int cy,int rx,int ry,int k,const u8*c,int m){ if(k<=8||rx<16||ry<8)return; int X=rx*7/4, Y=ry*7/4, st=rx>160?2:1, x0=(cx-X>>4)&-st, x1=cx+X>>4, y0=cy-Y>>4, y1=cy+Y>>4; if(x0<0)x0=0; if(x1>=CW)x1=CW-1; if(y0<0)y0=0; if(y1>=CH)y1=CH-1; int ix=65536/rx, iy=65536/ry, da=st*ix>>4, t=LT+(m>>3)*4, far=768; m&=7;
#define LIT(e) ({ int e_=256-((u32)(e)*43691>>17); e_=e_*e_>>8; (e_*e_>>8)*k>>8; })
  for(int s=512;s;s>>=1) if(far-s>=0&&LIT(far-s)<6) far-=s;          /* from there on out nothing is bright enough */
  for(int y=y0;y<=y1;y++){ look(); int b=(y*16+8-cy)*iy>>8, bb=b*b>>8, a=(x0*16+st*8-cx)*ix>>8; u32 dw=dit[y&3]; u8*o=CV+y*CW; if(bb>=far)continue; for(int x=x0;x<=x1;x+=st,a+=da){ int e=(a*a>>8)+bb; if(e>=far){ if(a>0)break; continue; } e=LIT(e)*4-5;
    for(int z=x;z<x+st;z++){ int q=e+(dw>>(z&3)*4&15)*16; if(q>=256&&cmask(m,z,y)){ q>>=8; if(q>4)q=4; if(c) o[z]=c[q-1]; else { q+=t-1; if(o[z]<q) o[z]=q; } } } } } }
Q_ void c_rim(int x0,int x1){ x0=x0<4?1:x0>>2;          /* never in the first four columns: the dot before them is the end of the row above */  x1=x1>=CW?CW/4:(x1>>2)+1; u32*q=(u32*)CZ, a=0, b=0; for(int y=0;y<CH;y++,q+=CW/4){ look(); u32 c=0; if(y<CH-1) for(int i=x0;i<x1&&!c;i++) c=q[i+CW/4]; if(y&&y<CH-1&&(a|b|c)) for(int i=x0;i<x1;i++) if((q[i]-0x01010101&~q[i]&0x80808080)&&(q[i]|q[i-CW/4]|q[i+CW/4]|(q[i-1]>>24)|(q[i+1]&255))) for(int o=(u8*)(q+i)-CZ, e=o+4;o<e;o++) if(!CZ[o]&&(CZ[o-1]|CZ[o+1]|CZ[o-CW]|CZ[o+CW])) CV[o]=INK; a=b; b=c; } }
Q_ void c_bend(int u,int cx,int cy,int R,int d0,int ro,int ho){
  const s16*T=LENS[199]; int r=1500, e=600, iR=R>8?16384/R:0;
  for(int y=0;y<46;y++){ look(); int dy=y*16+8-cy, dx=-8-cx, dd=dy*dy, X=dy*76+dx*245, Y=dy*245-dx*76; u32 dw=dit[y&3]; u8*o=CV+y*CW; for(int x=0;x<CW;x++){ dx+=16; X+=245*16; Y-=76*16; if(y>=CSK[x])continue;
    int rr=dx*dx+dd; if(!(x&1)||r<R*4+16||d0>=0){ if(rr>=1590*1590)continue; r=(r+rr/r)/2; if(r<4)r=4; if(r>1599)r=1599; T=LENS[r>>3]; } int sx=cx+(dx*T[0]-dy*T[1]>>8)>>4, sy=cy+(dx*T[1]+dy*T[0]>>8)>>4;
    if(sx<0)sx=~sx; if(sx>175)sx=351-sx; if(sy<0)sy=~sy; if(sy>40)sy=81-sy; if((unsigned)sx>175)continue; if(sy>=CSK[sx])sy=CSK[sx]-2; if(sy<0)sy=0; int c=CZ[sy*CW+sx];
    if(R>8&&r<R*4){ int hr=r*iR>>8, L=0, ax=X>>8, ay=Y>>8, dop=256-clampi(ax*61*iR>>14,-158,158);          /* hr: 64 is the edge of the dark. the side that comes at you is brighter */
      if(hr>=65){ int d=hr-(ay<0?104:94), g=256-(d*d*7>>5), a=clampi(159-ay*159/r,0,256); if(g>0) L=(g*a>>8)*((258+(FQ(ax*4+u*20+hr*13)*30+FQ(ax*7-hr*29+u*27)*26>>7))*dop>>8)>>8; d=hr-69; g=(256-d*d*14)*(204+(dop>>2))>>8; if(g>L)L=g; } else c=INK;
      if(ay<R*5/8&&ay>-R/20){ int q=ax*ax+ay*ay*27; if(e<16)e=16; e=(e+q/e)/2+1; e=(e+q/e)/2; int h=e*iR>>8, b=h<96?(h-80)*16:256-(h>141?(h-141)*4:0); if(b>0){ b=(b*(282+(FQ(h*24-u*8)*34+FQ(ax*4-u*24+h*13)*34>>7))>>8)*dop>>8; if(b>L)L=b; } }
      L=(L>302?302:L)*90+(dw>>(x&3)*4&15)*240-5530; if(L>0) c=ho+(L>20480?5:L>>12); }
    if(d0>=0&&d0<26){ int e=ab(r-ro); if(e<40&&(40-e)*(26-d0)>(int)(dw>>(x&3)*4&15)*44) c=ho+4; }
    o[x]=c; } } }
/* one round of a cloud: how thick, and from which side it is lit */
Q_ void c_puff(int cx,int cy,int r,int k){ if(k<=0||r<8)return; look(); int x0=cx-r>>5, x1=cx+r>>5, y0=cy-r>>4, y1=cy+r>>4; if(x0<0)x0=0; if(x1>=CW/2)x1=CW/2-1; if(y0<0)y0=0; if(y1>=CH)y1=CH-1; int iv=65536/r, a0=x0*32+16-cx;
  for(int y=y0;y<=y1;y++){ int b=(y*16+8-cy)*iv>>8, bb=65536-b*b, L=141-(b*39>>6); u8*p=CD+y*(CW/2)+x0; for(int n=x1-x0,q=a0*iv;n>=0;n--,p++,q+=iv*32){ int a=q>>8, v=bb-a*a; if(v<=0){ if(a>0)break; continue; } int f=(v>>8)*k>>8; if(!f)continue; int l=L-(a*22>>6), d=*p+f; *p=d>255?255:d; l=l<0?0:l>255?255:l; l=p[CL_-CD]+(f*l>>8); p[CL_-CD]=l>255?255:l; } } }
Q_ int c_un(const Cam*m,int x,int y,int cz,int*A,int*B){ int dy=(y<<8)+128-m->h0-(x-88)*m->tr; if(dy<400)return 0; int z=FOC*EYE*4096/dy, yr=z-m->Z, xr=((x*16-1400)*z-cz)/1520; *A=(xr*m->c+yr*m->s)>>11; *B=(yr*m->c-xr*m->s)>>11; return 1; }
/* smoke */
Q_ void c_smoke(int hi,int mid,int lo,int u,int gain,int below){ int top=(CHZ[0]<CHZ[CW-1]?CHZ[0]:CHZ[CW-1])-below; for(int y=top<0?0:top;y<CH;y++){ look(); u32 dw=dit[y&3]; int o=y*(CW/2); for(int X=0;X<CW/2;X++,o++){ if(!(X&3)&&!*(u32*)(CD+o)){ X+=3; o+=3; continue; } int d=CD[o]; if(!d||y<CHZ[X*2]-below)continue; int n=(noise[(X*5+y*9-u)&255]*3+noise[(X*11-y*23+u*2+90)&255]*2>>2)+92, a=(d*gain>>7)*(n<20?20:n)>>7; if(a>150&&gain<280)a=150+(a-150>>2); int l=(CL_[o]*200)/d+(n-92>>1);
    for(int x=X*2;x<X*2+2;x++){ int q=dw>>(x&3)*4&15; if(q*16+6<a){ int v=l+q*5-37; CV[y*CW+x]=v>142?hi:v>92?mid:lo; } } } } }
/* the shadow under a car */
Q_ void c_under(const Cam*m,int wd,const u8*g,int beam){ static const s16 __attribute__((section(".high.r"))) q[6][2]={{165,105},{165,-105},{-165,105},{-165,-105},{420,130},{420,-130}}; int x0=9999,x1=-9999,y0=9999,y1=-9999; Pt p; for(int i=0;i<(beam?6:4);i++){ c_pt(m,q[i][0],q[i][1],0,&p); if(p.x<x0)x0=p.x; if(p.x>x1)x1=p.x; if(p.y<y0)y0=p.y; if(p.y>y1)y1=p.y; }
  x0>>=4; x1>>=4; y0=(y0>>4)-1; y1=(y1>>4)+2; if(x0<0)x0=0; if(x1>=CW)x1=CW-1; if(y0<0)y0=0; if(y1>=CH)y1=CH-1; int cz=(m->x-1408)*m->Z, iw=65536/(wd*wd), gw=65536/((wd+24)*(wd+24));
  for(int y=y0;y<=y1;y++){ look(); u32 dw=dit[y&3]; u8*o=CV+y*CW; int A1,B1_,Ae=0,Be=0,ok1=c_un(m,x0&~7,y,cz,&A1,&B1_); for(int x=x0&~7;x<=x1;x+=4){ int A=A1,B=B1_,ok=ok1; if(x&4) A1=Ae, B1_=Be; else { ok1=c_un(m,x+8,y,cz,&Ae,&Be); if(!ok||!ok1||(A>560&&Ae>560)||(A<-260&&Ae<-260)||(B>260&&Be>260)||(B<-260&&Be<-260)){ A1=Ae; B1_=Be; x+=4; continue; } A1=A+Ae>>1; B1_=B+Be>>1; } int az=A1,bz=B1_;
      int dark, n=ab(B), k=ab(bz), M=A>az?A:az, r0=(A*A*4>>8)+(B*B*iw>>8), r1=(az*az*4>>8)+(bz*bz*iw>>8); if(r0<216&&r1<216){ *(u32*)(o+x)=INK*0x01010101u; continue; }          /* four dots at a time where all are dark, or none is touched */
      if(k<n)n=k; n=(B^bz)<0?0:n-1; k=ab(az); if(ab(A)<k)k=ab(A); dark=g||(n*n*iw>>8<316&&((A^az)<0||k<144)); if(!dark&&(!beam||M<109||n*8>(34+((M-100)*3>>3))*9))continue;
      az-=A; bz-=B; int aa=A*4, ba=B*4; for(int j=0;j<4&&x+j<CW;j++,aa+=az,ba+=bz){ A=aa>>2; B=ba>>2; int d=dw>>j*4&15; if(dark){ int r=(A*A*4>>8)+(B*B*iw>>8), v=(321-r)*39+d*240-1900;
      if(v>2048){ o[x+j]=INK; continue; } if(g){ r=(A*A*935>>16)+(B*B*gw>>8); v=(381-r)*14+d*68-990; if(v>=0){ o[x+j]=g[v>2047?2:v>>10]; continue; } } }
      if(beam&&A>108){ int h=30+((A-100)*3>>3), b=B*B*16/(h*h); if(b<20&&d*20<(16-b)*(440-A)*(A<138?A-108:30)>>9) o[x+j]=HLT; } } } } }
/* the car in the wet road */
Q_ void c_mirror(int u){ for(int x=0;x<CW;x++){ if(!(x&3)){ look(); const u32*q=(u32*)(CZ+(CH-1)*CW+x); int n=CH-21; while(n&&!*q) q-=CW/4, n--; if(!n){ x+=3; continue; } } int y=CH-1; while(y>20&&!CZ[y*CW+x])y--; if(y<=20)continue; for(int r=0;r<16&&y+1+r<CH&&y-r>0;r++){ int o=(y-r)*CW+x; if(!CZ[o])continue; int X=x+(Q(r*310+u*81)*(30+r*7)+6350)/12700, d=(y+1+r)*CW+X; if((unsigned)X<CW&&!CZ[d]&&by(X,y+1+r)*16<184-r*11) CV[d]=CV[o]; } } }
