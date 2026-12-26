/* ------------------------------------------------------------------ the black hole, build 235: the sky behind it is drawn once, moon and stars and all, and that picture is bent. approved mockup of Dec 25, 2026. without the extra memory it is never dealt.
   CZ holds the world behind it, rows 0 to 45: world() takes them from there, so nothing is drawn twice */
#define LENS ((s16(*)[2])CD)          /* for each half dot from the middle: how the place is scaled and turned, 256 */
HF void c_hole(World*w){ int u=w->eu, ho=w->ex&1?HB0:HO0, s=sm(20,95,u)*(256-sm(305,338,u))>>8, R=s*118>>8, d0=u-333, ro=d0*53;
  int cx=2400-(544*sm(10,330,u)>>8), cy=clampi((w->hy+((cx>>4)-88)*w->tr>>4)-268,272,360)+(Q(u*6)*13>>7), RK=R*R*58>>4;
  w->ev=0; for(int y=46;y--;){ look(); world(w,y); u32*q=(u32*)(CZ+y*CW); for(int i=0;i<44;i++) q[i]=((u32*)LINE)[i]; } w->ev=HOLE;
  for(int i=0;i<200;i++){ if(!(i&31)) look(); int r=i*8+4, f=clampi((1600-r)*48>>8,0,256), k=f*(f+256)>>9, a=0; k=RK*k/(r*r); if(k>1000)k=1000; if(R>8){ int t=r*171/R; a=s*244/(256+t+(t*t>>9)+(t*t>>9)*t/768); }
    if(d0>=0&&d0<26){ int e=ab(r-ro); if(e<144) k-=(144-e)*(26-d0)*5/12*16/r/4; } k=256-k; LENS[i][0]=k*Q(a+256)/127; LENS[i][1]=k*Q(a)/127; }
  c_bend(u,cx,cy,R,d0,ro,ho);
  int t=(w->ex&1)*8, X=cx>>4, hz=w->hy+(X-88)*w->tr>>4; c_light(cx,hz-40,560,160,s*70>>8,0,2|t); c_light(cx,hz+96,470,128,s*110>>8,0,1|t);
  for(int x=X-50;x<X+50;x++) if((unsigned)x<CW){ int k=(50-ab(x-X))*s/1000; cm(x,CSK[x],k,LT+3+t/2); cm(x,CSK[x]+1,k-4,LT+2+t/2); }          /* its light on the peaks */
  if(R>=24) for(int i=0;i<12;i++) for(int q=(u*(9+(i&3)*3)+i*297)&1023, j=q>61?15:-1;j>=0;j--){ int p=q-j*11; if(p<0)p=0; int p2=p*p>>10, rr=R*(1203-(870*(p*2+p2*3)/5>>10))>>8, a=i*342+p2*1222/1024, x=cx+(Q(a+256)*rr>>7)>>4, y=cy+((Q(a)*159+Q(a+256)*56>>8)*rr>>7)>>4;          /* light falling in */
    if((unsigned)x<CW&&(unsigned)y<46&&y<CSK[x]&&(j<5||(i+j&1))&&CV[y*CW+x]!=INK) CV[y*CW+x]=ho+(j<1?5:j<5?4:j<10?3:2); }
  if(d0>=0&&d0<7) for(int i=-18;i<19;i++){ int a=ab(i); if(a*10<180-d0*26) cp(X+i,cy>>4,WHT); if(a*10<90-d0*14) cp(X,(cy>>4)+i,WHT); if(a<3-d0/3) cp(X+i,(cy>>4)+1,WHT), cp(X+i,(cy>>4)-1,WHT); }          /* the snap */
}
