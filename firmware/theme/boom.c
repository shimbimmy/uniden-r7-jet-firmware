/* the boot film in full colour: one shot. the sky is worked out on a half-size grid and smoothed up, the ground, the jet and the name go in front */
#include <stdint.h>
typedef uint8_t u8; typedef uint16_t u16; typedef int16_t s16; typedef int8_t s8; typedef uint32_t u32;
#include "boom.h"
#define pm ((const u8*)0x2e904)      /* 256 bytes of stock data that are as good as random: same spread, no pattern */
#define LINE ((u8*)0x20001f10)
#define DYN ((u16*)0x20001fe0)
#define lcd_go ((void(*)(void))0x1785d)
int cut(void); void lcd_x(int); void lcd_y(int); u32 noi(int X,int Y); int Q(int a);
#define IN static inline __attribute__((always_inline))
IN int sat(int v){ int r; __asm__("usat %0,#8,%1":"=r"(r):"r"(v)); return r; }
static __attribute__((noinline)) int c8(int v){ return v<0?0:v>256?256:v; }
__attribute__((noinline)) int ss(int v){ v=c8(v); return v*v*(768-2*v)>>16; }
IN int ab(int v){ return v<0?-v:v; }
IN u32 hadd(u32 a,u32 b){ u32 r; __asm__("uhadd8 %0,%1,%2":"=r"(r):"r"(a),"r"(b)); return r; }
IN u32 qadd(u32 a,u32 b){ u32 r; __asm__("uqadd8 %0,%1,%2":"=r"(r):"r"(a),"r"(b)); return r; }
#define PK(r,g,b) ((u32)(r)|(u32)(g)<<8|(u32)(b)<<16)
#define PS(r,g,b) PK(sat(r),sat(g),sat(b))
static __attribute__((noinline)) u32 lerp(u32 a,u32 b,int k){ int q=256-k; return (((a&0xff00ff)*q+(b&0xff00ff)*k)>>8&0xff00ff)|(((a>>8&0xff00ff)*q+(b>>8&0xff00ff)*k)&0xff00ff00); }     /* all four channels */
IN int hsh(int i,int j){ u32 n=(u32)i*374761393u+(u32)j*668265263u; n=(n^n>>13)*1274126177u; return n>>24; }
IN int vn(int X,int Y){ int i=X>>8,f=X&255,g=Y&255; const u8*p=pm; int A=p[(u8)(Y>>8)]+i,C=p[(u8)((Y>>8)+1)]+i; f=f*f*(768-2*f)>>16; g=g*g*(768-2*g)>>16; int a=p[(u8)A],c=p[(u8)C]; a=a*256+(p[(u8)(A+1)]-a)*f; c=c*256+(p[(u8)(C+1)]-c)*f; return (a+((c-a)>>8)*g)>>8; }
static __attribute__((noinline)) int f3(int X,int Y){ return (vn(X,Y)*4+vn(2*X+4400,2*Y+2300)*2+vn(4*X+8800,4*Y+4600))*37>>8; }      /* 0-255 */
static __attribute__((noinline)) int f2(int X,int Y){ return (vn(X,Y)*2+vn(2*X+4400,2*Y+2300))*85>>8; }
#define NAME 1700      /* when the name starts to light up */
#define TY 34
#define BGC(q) PK((q)>>8&0xf8,(q)>>3&0xfc,(q)<<3&0xf8)
IN void px(volatile u8*d,u32 F,int x,int y){ static const u32 dit[4]={0,0x040204,0x060306,0x020102}; F=qadd(F,dit[(x&1)+(y&1)*2]); unsigned c=(F&0xf8)<<8|(F>>5&0x7e0)|(F>>19&31); *d=c>>8; *d=c; }
/* the name, from its outlines, at any size: how much of each pixel in this row is letter */
__attribute__((section(".rx8"),noinline,minsize)) static void ras(u8*m,int y,int sc,int cy){ for(int i=0;i<176;i++)m[i]=0; int is=65536/sc; for(int s=0;s<4;s++){ int bq=((y*256+32+s*64-cy)*is>>8)+7*256; if(bq<0||bq>14*256)continue; int Y=bq>>4;           /* 1/16 px, half a pixel of margin */
    for(int l=0;l<9;l++){ const u8*p=ltr+lo[(int)wd[l]]; int hit[12],h=0; for(int n;(n=*p++);p+=2*n) for(int k=0,j=n-1;k<n;j=k++){ int y0=p[2*j+1],y1=p[2*k+1]; if((y0<=Y)!=(y1<=Y)&&h<12){ int x0=p[2*j],x1=p[2*k]; hit[h++]=x0*16+(Y-y0)*(x1-x0)*16/(y1-y0); } }
      for(int i=1;i<h;i++) for(int j=i;j&&hit[j-1]>hit[j];j--){int z=hit[j];hit[j]=hit[j-1];hit[j-1]=z;}
      for(int i=0;i+1<h;i+=2){ int a=88*256+((lx[l]*256-128+hit[i])*sc>>8), b=88*256+((lx[l]*256-128+hit[i+1])*sc>>8); if(a<0)a=0; if(b>176*256-1)b=176*256-1; for(int x=a>>8;x<=b>>8;x++){ int e=x*256,A=a>e?a:e,Z=b<e+256?b:e+256; if(Z>A)m[x]+=(Z-A)*63>>8; } } } } }
#define BGC(q) PK((q)>>8&0xf8,(q)>>3&0xfc,(q)<<3&0xf8)
/* one cell of deep space, 8 bits a colour. x and y in picture dots, the last view starts at y 0 */
static u32 deep(int x,int y){ int X=x*256, Y=y*256;
  int m=f2(X/30+7000,Y/24), w=m-128, n=f3(X/38+w*2,Y/30-w+3000), l=f2(X/20-w*3+2500,Y/18+9000);
  int d=ab((x-88)*76+(y-32)*190+w*48)>>6;                    /* how far from the middle of the milky way */
  int b=ss(300-d*2), h=ss(270-ab(x-122)*3-ab(y-18)*5);                   /* the band, and its bright heart */
  int lane=256-(ss(256-ab(l-122)*9)*(b+60)>>9), q=ss((m-96)*2), u=256-q;
  int i=(ss((n-50)*3/2)*(120+(b*150>>8))>>8)*lane>>8, r=14+(i*(70+(q*185>>8))>>8), g=8+(i*(26+(u*70>>8))>>8), z=34+(i*(190+(u*40>>8)-(q*40>>8))>>8);
  i=(h*(100+n)>>8)*lane>>8; return PS(r+(i*230>>8),g+(i*140>>8),z+(i*60>>8)); }

/* one picture. pan: dots the camera still has to rise, u: milliseconds. bg draws a row of the ground and the jet, 255 where the sky shows. the jet ends as a spark at gx, gy, gl bright.
   the sky is worked out for every second dot of every fourth row, and smoothed. n: every how many-th row away from the name, once the camera stands still */
void galaxy(int u,int pan,int gx,int gy,int gl,const u16*pal,void*w,void(*bg)(void*,int)){ u32 row[2][90], sk[90]; int have[2]={-1,-1}; u8 tm[5][176]; int S0=(u-NAME)*346/620-31;
  for(int y=0;y<60&&!cut();y++){ int Y=y+pan, tx=S0>-55&&y>=TY-9&&y<=TY+9, sky=0; if(S0>-55&&(S0>450?tx||(y^u>>5)&7:!tx)) continue;          /* what stands still is left alone. the name lights up, then a few rows at a time twinkle */
    bg(w,y); for(int x=0;x<176&&!sky;x++) sky=LINE[x]==255;
    if(sky){ int k=Y>>2; for(int j=k;j<=k+1;j++) if(have[j&1]!=j){ have[j&1]=j; for(int i=0;i<90;i++) row[j&1][i]=deep(i*2,j*4); }
      const u32*A=row[k&1],*C=row[~k&1]; for(int i=0;i<90;i++){ u32 a=A[i], c=C[i], h=hadd(a,c); sk[i]=Y&2?Y&1?hadd(h,c):h:Y&1?hadd(a,h):a; } }
    if(tx) for(int r=y==TY-9?y-2:y+2;r<=y+2;r++) ras(tm[(r+5)%5],r,256,TY*256);
    for(int k=0;k<3;k++){ int x=hsh(Y,k)*11/16; if(LINE[x]==255) LINE[x]=252+k; }          /* stars: three to a row */
    lcd_x(0); lcd_y(y); lcd_go(); volatile u8*d=(volatile u8*)0x60000001; int j=ab(y-gy);
    const u8*r0=tm[(y+3)%5],*r1=tm[(y+4)%5],*r2=tm[y%5],*r3=tm[(y+1)%5],*r4=tm[(y+2)%5]; int run=0;
    #define CG(i) ((unsigned)(i)<176?r0[i]+r1[i]+r2[i]+r3[i]+r4[i]:0)
    #define CS(i) ((unsigned)(i)<176?r1[i]+2*r2[i]+r3[i]:0)
    int c=0,c1=0,c2=0; if(tx){ for(int x=-3;x<3;x++)run+=CG(x); c1=CS(0); }
    for(int x=0;x<176;x++){ int l=LINE[x]; u32 F; if(l<252) { unsigned q=l<16?DYN[l]:pal[l]; F=BGC(q); }
      else { F=sk[x>>1]; if(x&1)F=hadd(F,sk[(x>>1)+1]); if(l<255){ int h=(l&1?150:90)+(hsh(x+(u>>7),Y)>>2); if(l==254&&(Y&7)==3)h=255; F=qadd(F,PK(h*7>>3,h*15>>4,h)); } }
      if(gl&&j<14){ int k=ab(x-gx); if(k<14){ int a=gl/(1+k*k+j*j)+(k&&j?0:gl/(3+(k+j)*2)); F=qadd(F,PS(a,a*15>>4,a)); } }
      if(tx){ run+=CG(x+3); int wide=run*3>>7, mk=r2[x]*260>>8, bl; c2=CS(x+1); bl=(c+2*c1+c2)>>4; c=c1; c1=c2; run-=CG(x-3); if(mk>256)mk=256;
        if(wide){ int e=S0-(x-14)*256/148; int S=e<-54?0:e>76?256:ss((e+((f2(x*51,y*85+u)-128)*107>>8))*11);
          if(S){ int hot=S*(256-S)>>6; if(hot>255)hot=255; F=lerp(F,PK(4,5,8),(bl+wide)*S*75>>16); if(hot){ int g=wide*hot>>8; F=qadd(F,PS(g*67>>8,g*124>>8,g*169>>8)); }
            int k=mk*S>>8; if(k) F=lerp(F,hot?lerp(PK(238,240,242),PK(150,225,255),hot*230>>8):PK(238,240,242),k); } } }
      px(d,F,x,y); } } }
