/* ---- mountains. what stands in the strip: 1 far ridge, 2 its edge, 3 half shade, 4 sunny rock, 5 shade, 6 forest, 7 its lighter tips, 8 snow, 13 snow in the sun. moving: 9 mist, 10 and 14 waterfall, 11 lamp, 12 smoke, 15 its glow */
#define M_(n) (BG0-1+(n))
/* snow: on the high ground first, then lower and deeper, five to seven rows at most, with a ragged edge. at last on the trees. k 1-4: rock, 7: tips of the trees */
static inline int bgm_snow(int q,int h,int k,int u,int o,int s){ int a=k==7?72:k<5&&q>3?38+11*h-13*q:99; return a+(o*7&15)>=s?k:10>>k&1?8:13; }
/* t runs to 65535: every step is a whole number times t, so nothing jumps when it starts over.
   mist in the valleys: two slow waves make it thick and thin, one of them lifts it. and haze low in the sky, thinner the higher. four columns at a time */
HF_ void bgm_mist(World*w,int y,int e){ int t=w->t, x=w->adr, b=dit[y&3], sv=w->sv>>2, bx=y-14u<33u?w->box&~3:0; x+=bx; e+=bx*w->tr;
  for(u8*l=LINE+bx;l<LINE+176;l+=4,x+=4,e+=4*w->tr){ int q=(e>>8)-3, s=0, h=0; if(q-0u>9)continue;
    if(q<5){ int p=Q(x*12+t*2); if((unsigned)(q*127-p-52)<405) s=(p+Q(x*20+163-t*3))*4+127; }
    if(q>2&&!(y&1)) h=57-5*q; if(s>0||h) for(int i=0;i<4;i+=s>0?1:2){ int k=b>>i*4&15; if(!isbg(l[i])){ k+=sv; if(k*12<h)goto on; } if(k*127<s) on: l[i]=M_(9); } } }          /* gone from the sky while a visitor is in it */
HF void bgm_live(World*w,int y){ static const u8 HI_ X[4]={56,206,166,163}; static const u32 HI_ hut[4]={0xFFF0,0x5B50,0x55555,0x5550}; int t=w->still>1?16:w->t, tr=w->tr, d=w->hy-88*tr-(y<<8), e=d+175*tr; if((d&e)<0||((5119-d)&(5119-e))<0)return; if(w->still<2) bgm_mist(w,y,d);
  for(int j=0;j<5;j++){ int x=j>3?landmark(w)+128-bgm_LM:((X[j]-w->adr+16)&255)-16, q=(d+(x+2)*tr)>>8, z=16-q; u32 a=0; if(q-1u>18)continue;          /* a: a row of dots, a colour in every four bits, from x on. z: how thick */
    if(j<2){ if(q<5){ x--; a=hut[q-1]; z=q<2?6:16; if(q==4&&snowing()>60) a|=0x8880; }                                    /* two cabins, dark by day. at dusk the window lights up, then its glow */
      else { x+=(q*8-12+(Q(t*10+q*130)>>3))>>4; a=q<9?0xCC:0xCCC; } }                                                     /* smoke from the chimney */
    else if(j>3){ if(q==19&&w->night&&(t&31)<12) a=11, z=16; }                                                             /* a light on the big summit */
    else if(q>1&&q<9){ if(j>2){ z=7; if(q<4) a=0x9999999; } else { z=16; q=q*3+t; a=0xAA|(q&4)|(q+5&4)<<4; } }              /* the waterfall and its spray. rock behind every dot of it: columns 166 and 167 are 10 and 11 high */
    for(;a;a>>=4,x++) if(a&15) mist(x,y,z,M_(a&15)); } }
