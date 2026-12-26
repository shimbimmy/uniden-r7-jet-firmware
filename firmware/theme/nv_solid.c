/* ------------------------------------------------------------------ solid models with a depth buffer, drawn once per picture into a picture of colour numbers in the extra memory. the rows then copy it.
   the jets of the alerts when they turn, the race cars, the formula car. only where the extra memory works */
#include "solids.h"
#define SOLB 0x20008000u          /* the depth buffer first, then the pictures */
#define SZ_ 6144                  /* bytes a picture may have */
#define ZB ((u8*)SOLB)
#define PICT(k) ((u8*)(SOLB+SZ_*((k)+1)))
#define SV 128
#include "canvas.h"
/* n: a multiple of 32 */
HF void s_wipe(u8*p,int n){ __asm__ volatile("mov.w r2,#0\n mov.w r3,r2\n mov.w r4,r2\n mov.w r5,r2\n mov.w r6,r2\n mov.w r8,r2\n mov.w r9,r2\n mov.w r10,r2\n1: stmia.w %0!,{r2-r6,r8-r10}\n subs.w %1,%1,#32\n bgt.n 1b":"+r"(p),"+r"(n)::"r2","r3","r4","r5","r6","r8","r9","r10","cc","memory"); }
/* one panel of four corners, the whole of it or, where it is thinner than a dot, its middle */
HQ void s_panel(Solid*S,const Pt*const*A,int col,int near){ look(); int lo=9999, hi=-9999; for(int i=0;i<4;i++){ if(A[i]->y<lo)lo=A[i]->y; if(A[i]->y>hi)hi=A[i]->y; }
  int y0=lo+7>>4, y1=hi+7>>4, thin=0; if(y1<=y0){ y0=lo+hi>>5; y1=y0+1; thin=1; } if(y0<0)y0=0; if(y1>S->H)y1=S->H;
  for(int y=y0;y<y1;y++){ int Y=thin?lo+hi>>1:y*16+8, l=32767, r=-32768, zl=0, zr=0;
    if(thin){ for(int i=0;i<4;i++){ if(A[i]->x<l){ l=A[i]->x; zl=A[i]->z; } if(A[i]->x>r){ r=A[i]->x; zr=A[i]->z; } } }
    else for(int a=3,b=0;b<4;a=b++){ const Pt*p=A[a],*q=A[b]; if((p->y>Y)==(q->y>Y))continue; if(p->y>q->y){ const Pt*t=p; p=q; q=t; } int d=q->y-p->y, k=Y-p->y, x=p->x+(q->x-p->x)*k/d, z=p->z+(q->z-p->z)*k/d; if(x<l){ l=x; zl=z; } if(x>r){ r=x; zr=z; } }
    if(l>r)continue; int a=l+7>>4, b=r+7>>4; if(b<=a){ a=l+r>>5; b=a+1; } int dz=r>l?((zr-zl)<<12)/(r-l):0, z=(zl+near<<8)+(((a*16+8-l)*dz)>>4); if(a<0){ z-=a*dz; a=0; } if(b>S->W)b=S->W;
    u8*p=S->px+y*S->W+a, *q=S->zb+y*S->W+a; for(;a<b;a++,p++,q++,z+=dz){ int v=z>>8; if(v>255)v=255; if(v>=*q){ *q=v<1?1:v; *p=col; } } } }
/* all panels of a model. T: its corners, two each (this side, the other) */
HQ void s_mesh(Solid*S,const u8(*f)[5],int n){ for(;n--;f++) for(int m=0;m<=f[0][4]>>S->sh;m++){ const Pt*A[4]; for(int i=0;i<4;i++) A[m?3-i:i]=S->T+((f[0][i]&127)*2+(f[0][i]>>7^m));
    int ax=A[2]->x-A[0]->x, ay=A[2]->y-A[0]->y, bx=A[3]->x-A[1]->x, by_=A[3]->y-A[1]->y; { int c=ax*by_-ay*bx; if((c>0)!=S->flip&&(c>600||c<-600)) continue; }          /* its back. one seen edge-on is a line, always drawn */
    const s8*p[4]; int g[4]; for(int i=0;i<4;i++){ int k=m?3-i:i; p[i]=S->v[f[0][k]&127]; g[i]=(f[0][k]>>7^m)?-1:1; }
    int ux=p[2][0]-p[0][0], uy=p[2][1]*g[2]-p[0][1]*g[0], uz=p[2][2]-p[0][2], vx=p[3][0]-p[1][0], vy=p[3][1]*g[3]-p[1][1]*g[1], vz=p[3][2]-p[1][2];
    int nx=uy*vz-uz*vy, ny=uz*vx-ux*vz, nz=ux*vy-uy*vx, d; while((nx>511||nx<-511)||(ny>511||ny<-511)||(nz>511||nz<-511)){ nx/=2; ny/=2; nz/=2; }
    d=nx*S->lx+ny*S->ly+nz*S->lz; int len=nx*nx+ny*ny+nz*nz, t=d<=0?2:(d>>7)*(d>>7)>len*S->th/8?0:1; const u8*c=S->ct[f[0][4]&(1<<S->sh)-1]; s_panel(S,A,c[t],c[3]); } }
