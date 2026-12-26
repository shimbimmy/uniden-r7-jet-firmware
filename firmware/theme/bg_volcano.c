/* the volcano. three rivers of lava run down the cone, smoke leans to the right, once in every visitor's slot (18 s) it throws fire for three seconds. after dark: glow over the crater and on the flanks, cracks between the foothills.
   colours (bg_volcano.py): 1-3 rock, 4 snow, 5 and 6 white-hot and orange, 7 red, 8 glow, 9 dim glow, 10 and 11 smoke */
#define VC(n) (BG0-1+(n))
#define VSKY(x) (LINE[x]<BG0||LINE[x]-NB0<6u)
HF int ab(int a);
HF int bgv_hs(u32 n){ return n*0x9E3779B1u>>24; }
HF int bgv_h2(int a,int b){ u32 n=a*73+b*151; n^=n>>3; return bgv_hs(n*n+a); }
/* foothills: a ragged edge that creeps down from the crest. cone: from the crater down, not on the rim, and the low flanks stay bare */
static inline int bgv_snow(int q,int h,int k,int u,int o,int s){ int a=(h-1-q)*32+3; if((unsigned)(o-bgv_LM)<bgv_LN) a=(unsigned)(o-114)>12?207-q*11+noise[o*3&255]/2:99; return a+(o*7&15)<s?4:k; }
/* one row of the smoke, from its left edge to its right one, wherever the row meets it. d: the row's height at X0, the middle of the cone. hot: how far up the fire lights it, times 16 */
HQ_ void bgv_smoke(int y,int t,int tr,int d,int X0,int hot){ int l=-1, e=0, W=0, k=0, th=0, h=0, x=X0-10; if(x<0)x=0; d+=(x-X0)*tr;
  u32 a=0, b=0;
  for(;x<176;x++,d+=tr,e++,a+=3,b-=5){ int z=(d>>8)-19;
    if(z<0){ if(x>X0+6)return; continue; }
    if(z!=l){ l=z; int i=x-X0, R=3+z*3/5; e=i-z*z/26-z/2-(Q(z*40-t*7)*(z+4)>>10); W=R*11/8; k=65535/(R*R); a=z*9-t*2+i*3; b=z*17-t*3-i*5; th=4-z/6; h=hot-z*16; }
    if(e<-W)continue; if(e>W)return; if(!VSKY(x))continue;
    int n=noise[a&255]+noise[b&255], s=16-(e*e*k>>12)+(n>>3), c=dit[y&3]>>(x&3)*4&15; if(s>0&&c<s+th) LINE[x]=c*16<h?z<4?VC(6):VC(9):n-e*4>8?VC(11):VC(10); } }
HI const signed char bgv_r[3][3]={{-3,-21,5},{2,8,7},{4,30,3}};          /* a river: where it starts, how it leans (24ths), its lowest row (foothills stand before the rest) */
/* the eruption: from tick 40 of a visitor's slot, all of it inside the slot, and none while the visitor is one of the sky */
HF void bgv_live(World*w,int y){ int tr=w->tr, d=w->hy-88*tr-(y<<8), x, i, j; if((d&d+175*tr)<0)return;          /* nothing below the horizon */
  int t=w->still>1?8:w->t>>w->still, er=w->bigsky|w->still?99:w->eu-40, up=clampi(34-ab(er-30),0,4), g=clampi(ab(w->ph-2650)-512>>4,0,16), X0=landmark(w)+30;          /* g, the glow: 0 by day, 16 from sunset to sunrise. up: 4 in an eruption */
  if(g&&w->still<2&&between(d,tr,0,768,&x,&i)){ j=266-g*11+snowing()*3; for(;x<i;x++){ int o=x+w->adr&255; if(noise[o*3&255]>26&&bgv_h2(o,d+x*tr>>8)>j) LINE[x]=bgv_h2(o,t>>3)>120?VC(7):VC(9); } }          /* cracks: on the three lowest rows. none under snow */
  d+=X0*tr; if(X0+111u>331)return;                                                                                  /* d from here on: the row's height over the horizon in the middle of the cone */
  if(!up&&!(t>>2&3)&&!w->still) for(x=X0-4;x<X0+5;x++) if(LINE[x]==VC(5)) dab(x,VC(6));                                                      /* the crater flickers */
  for(j=0;j<3;j++){ const signed char*r=bgv_r[j]; int L=21-(d+(r[0]+r[1]*7/8)*tr)/(256+r[1]*tr/24); if(L-1u<21u-r[2]){           /* 21-L: the row of the river that this row of the screen meets */
      int q=21-L, wd=1+(L>13), f=bgv_hs((q+(t>>2)>>1)*7+j*50); f=VC(5)+(f<151)+(f<51); x=X0+r[0]+L*r[1]/24+(Q(q*90+j*300)*(1+L/9)>>7);
      for(x-=wd+2,i=-wd-2;i<wd+3;i++,x++) if((unsigned)x<176&&LINE[x]-BG0<BGN+0u){ int a=(i<0?-i:i)-wd; if(a<0) LINE[x]=f; else if(by(x,y)<(9-a*3)*g>>4) LINE[x]=VC(9); } } }
  if(w->still>1)return;          /* behind an alert only the lava stands, frozen */
  if((unsigned)er<50) for(j=0;j<14;j++){ int v=er-(j*3&15); if((unsigned)v>34)continue; int Y=(26+(bgv_hs(j*9)&15))*v/14-v*v/12; x=(bgv_hs(j*5+1)-128)*v>>8; if(Y>=0&&(d+x*tr>>8)-19==Y) for(i=0;i<2;i++) air(X0+x+i,y,16,VC(5)+(v>11)+(v>21)); }
  if(d>14<<8) bgv_smoke(y,t,tr,d,X0,(8+up*3/2)*g);
  /* the glow over the crater and beside the flanks: for each step of the dither a walk to the right and one to the left, until it is too weak. gives way to a visitor in the sky */
  g=g*(40-w->sv)/40; if(g) for(j=0;j<4;j++){ int n=5+up-(by(X0+j,y)*16+15+g)/g, m=n>0?4:-8; for(;m>-5;m-=8) for(i=m>0?j:j-4;;i+=m){ x=X0+i; int z=(d+i*tr>>8)-19; if(z<-19||z>11||(z<0?ab(i)>=(n-(z>-3)*2)*6:i*i+z*z*6>=(n+1)*84))break; if((unsigned)x<176&&VSKY(x)) LINE[x]=VC(8); } } }          /* n: how much stronger the glow is than this step */
