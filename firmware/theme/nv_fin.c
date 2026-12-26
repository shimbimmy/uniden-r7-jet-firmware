/* ------------------------------------------------------------------ shark fin. u 0-250, then nothing
   comes in at the right, cuts across to the left, turns, heads back closer to you and sinks. the ground round it is water */
static const u32 FT[]={0,0x200016a,0x4800138,0x1204916,0x12048f5,0x12048e4,0x1204a1,0x148000a3,0xc4,0x10100a3,0x404093,0x4050,0x40473,0x40474,0x65,0x56};
MZ static void v_fin(World*w,int y){ int u=w->eu, X, D, m, A; (void)A;  int k=clampi(500-u*2,0,64); if(k>u*3)k=u*3;
  for(int v=u-48;v<=u;v+=6){ int t=u-v; if(v<0)continue; int a=(v*11>>2)+30; X=134+(Q(a+256)*7>>4); D=(v+252)/28+clampi(horz(w,X),33,39)-y; m=Q(a); 
    int r=(7+(t?t:24)/4)*k>>6; if(D*4>=r)continue; for(int x=X+r;x>X-r;x--){ int i=x-X, q=(256-((D*4)*(D*4)+i*i)*256/(r*r))*(60-t)/60;
      if(q-10u<246&&(y<<8)-w->hy>=(x-88)*w->tr){ int l=Q(x*13+y*150-u*17)+Q(x*31-y*90+u*11);
        mist(x,y,q>>2,l>105&&!w->night?WA2:l>10?WA1:WA0); } } }
  m=m>0?m<30?30:m:m>-30?-30:m;
  
#define N1 w->night
  
#define N2 nt
  if(u>262||D<0)return; u32 up=D+15+(-15*k>>6); if(up>15)return; int nt=w->night;(void)nt;
  u32 p=FT[up]; int i=p&15; for(u32 n=p>>4&31;n--;i--,p>>=2) { int c=p&1<<10?FNS+N1:p&1<<9?INK:n<3?FN0:n*4+up>32?FN2:FN1+N1; dab(X+(i*m>>7),c); }
  if(D<5&&k>24) for(int i=11;i>-13;i--) if(noise[(u8)(u*13-i*9)]>(i<-6?7+9*D:4+26*D)) dab(X+(i*m>>7),w->night||D!=1?WA2:WHT); }
