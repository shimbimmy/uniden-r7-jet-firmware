/* ---- city (bg_city.py). colour numbers: 1 far row, 2 near row, 3 its lit edge, 4-7 windows, 8 far window, 9 far mast, 10 lit crown, 11 lines of light, 12 cables, 14 lit side of the landmark; live: 15 red, 16 snow, 17 haze */
/* snow on the roofs, up to 3 dots deep on the near row, 1 on the far row, the bridge and its deck. none on masts, their houses, cables and lights */
static inline int bgc_snow(int q,int h,int k,int u,int o,int s){ unsigned X=o&255, n=o-bgc_LM; int d=h-q;
  if(k-9u<4)return k;
  if(k==1||k==8){ if(d>1)return k; }
  else if(n<bgc_LN){ if(n==2)return k; if(n>12) d=u&&u<15?9:1; }
  else { n=X-bgc_NR0; if(n<bgc_NR1-bgc_NR0){ int v=bgc_nr[n>>1]>>(n&1)*4&15; if(v<15)d=v-q; } if(d>3||bgc_BARE>>X/11&1)return k; }
  return d<4&&s>d*28-24+(o*7&15)?16:k; }
HF void bgc_live(World*w,int y){ int t=w->t, tr=w->tr, d=w->hy-88*tr-(y<<8), e=d+175*tr, a=(tr<0?e:d)>>8, b=(tr<0?d:e)>>8, p=w->ph; u32 B=BG0-1;      /* a, b: lowest and highest dot of the strip in this row */
  if(b<0||a>24||w->still>1)return;
  for(int i=0;i<3;i++){ static const u8 HI_ at[]={37,147,21,4,24}; unsigned x=i<2?at[i]-w->adr&255:landmark(w)+2; if(x<176&&(d+(int)x*tr)>>8==at[i+2]&&(i<2?t+i*24+12&31:t&63)<(i<2?14:26)) LINE[x]=B+15; }      /* beacons on two roofs, a slow one on the landmark's spire */
  if(a<14&&(p<1750||p>3000)) for(int i=0;i<(int)sizeof bgc_sx;i++){ int q=bgc_sq[i]; if(q>b)break; if(q<a)continue; unsigned x=bgc_sx[i]-w->adr&255; if(x<176&&(d+(int)x*tr)>>8==q&&LINE[x]-(B+4)<4u){      /* windows that go on and off, never through snow or the landmark */
      LINE[x]=B+4+((u32)(i*37+t/64)*0x9E3779B1u>>30); } }
  int f=(32-dusk(w))*(40-w->sv)/40; if(f>0&&a<14){ int l=0, r=176; if(tr){ int g=tr<0?3584:0, m=(g-d)/tr, n=(3584-g-d)/tr; if(m>l)l=m&~3; if(n<r)r=n+1; } if(l<w->box&&y-14u<33u) l=w->box&~3;      /* haze between the houses, lit from below. steps back for sky visitors, f is below 0 all day. l, r: where the strip's lowest 14 dots are in this row */
    for(int j=0;j<4;j++){ int z=(by(j,y)*32+31+f)/f-1; if(z>6)continue; z=(14-2*z)<<8;
      for(int x=l+j,c=d+x*tr;x<r;x+=4,c+=4*tr) if((unsigned)c<(unsigned)z&&(LINE[x]-BGS<6u||issky(x))) LINE[x]=B+17; } } }
