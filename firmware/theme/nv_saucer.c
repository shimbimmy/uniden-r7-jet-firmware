/* ------------------------------------------------------------------ the saucer that takes the cow, and the one that brings it back. approved mockups of Dec 25, 2026; without the extra memory: ufo() and cowback() in shark.c */
/* light tones, faint to bright. the beam is always blue, whatever colour the cow comes back in */
HI const u8 hueb[4]={HB1,HB2,HB3,HB4};
HI const u8 dmh[4]={HB2,HB3,HB4,HB5}, ink4[4]={INK,INK,INK,INK};
static int min_(int a,int b){ return a<b?a:b; }
/* the cow, turned by a (1024 to a turn) about its middle, x, y in 1/16 dot. cut: nothing above this row. odd: 0 or 1 + its colour */
HF void c_cow(int x,int y,int a,int kick,int odd,int cut){ HI_ static const u8 gl[4][3]={{G1,G4,G3},{PNK,RD3,RED},{B0,B2,B1},{F1,AMD,F2}}; const u8*g=gl[odd-1&3]; int co=Q(a+256), si=Q(a); const u16*W=kick?s_cowL:s_cowW,*K=s_cowK; s_wipe(CZ,CW*CH);
  for(int j=-11;j<12;j++) for(int i=-11;i<12;i++){ int X=(x>>4)+i, Y=(y>>4)+j, p=X*16+8-x, q=Y*16+8-y, u=(p*co+q*si>>7)+104>>4, v=(q*co-p*si>>7)+64>>4, c=0; if(Y<cut)continue; int b=odd?u:12-u;
    if((unsigned)b<16&&(unsigned)v<8){ if(W[v]<<b&32768) c=odd?g[0]:WHT; if(v<6&&K[v]<<b&32768) c=odd?g[1]:INK; } if(odd){ if(((v==3||v==4)&&u-7u<2)||(v==5&&u-2u<2)) c=g[1]; if(v<0&&v>-4&&((v==-3?u==8||u==13:u==9||u==12))) c=v==-3?WHT:g[0]; } else if(v==4&&u-1u<2) c=PNK;
    if(c) cs(X,Y,c); } c_rim(0,CW); }
/* a lens of brushed metal with a glass dome, lamps that run round the rim. k: size, 256 = 1. tl: how it leans */
HF void c_saucer(int x,int y,int u,int k,int tl,int flash){ static const u8 dm[4]={HB0,CYD,HB3,HB4}, hl[5]={E2,STEEL,HC8,T1,WHT}, lo[3]={E1,E2,E3}; if(k<41){ cp(x>>4,y>>4,WHT); return; } int co=Q(tl+256), si=Q(tl), n=(15*k>>8)+1, tk=clampi(2048/k,50,200); s_wipe(CZ,CW*CH);
  for(int j=-n;j<=n;j++) for(int i=-n;i<=n;i++){ if(i==-n) look(); int X=(x>>4)+i, Y=(y>>4)+j, a=(X*16+8-x)*256/k, b=(Y*16+8-y)*256/k, p=a*co+b*si>>7, q=b*co-a*si>>7, c=0; if(ab(p)>220||ab(q)>220)continue; int d=by(X,Y), z=q+35;
    if(p*p*83/8+z*z*12<83000&&q<-16) c=flash?WHT:dm[clampi(140-p/2-q*5/8+d*4-32>>6,0,3)];
    if(!c||q>-29){ if(p*p*(tk*tk/64)/729+q*q<tk*tk&&q<=(tk>50?tk/2:10)) c=hl[clampi((159-p*7/16-q*2+(ab(p+64)<20)*76+d*3-24)*5>>8,0,4)]; else if(q>9&&p*p*99/1000+(q-6)*(q-6)<2960) c=lo[clampi(128-q*5/2+d*6-48,0,255)*3>>8]; }
    if(c) cs(X,Y,c); }
  c_rim(0,CW); int m=k>180?11:k>100?7:4; for(int i=0;i<m;i++){ int a=i*1024/m+u*14, z=Q(a); if(z<-19)continue; int lx=Q(a+256)*(197*k>>8)>>7, ly=(14+z*14/127)*k>>8, X=x+(lx*co-ly*si>>7)>>4, Y=y+(lx*si+ly*co>>7)>>4, on=!((i+u/3)%3); if(on&&k>180){ cp(X-1,Y,CY); cp(X+1,Y,CY); } cp(X,Y,on?WHT:HB3); } }
/* the way out, e pictures (1/16) after it began: a dip back, then off to a point over the hills, smaller and smaller. gives its size */
HF int c_away(int e,int x0,int y0,int hz,int*x,int*y,int*tl){ int r=clampi(e*16/9,0,256), f=clampi((e-144)*256/672,0,256), g=(f*f*4/5>>8)+f/5, k=65536/(256+9*g), vy=hz-18<15?(hz-18)*16:248, b=Q(r)*clampi(272-e,0,128)>>7; if(e<=0)k=256; *x=1216+((x0-1216)*k>>8)+b/2; *y=vy+((y0-vy)*k>>8)+b/4; *tl=b*20/127-clampi(e-112,0,128)*59/128*clampi(832-e,77,256)/256; return k; }
/* the trail first: it starts at the back of the saucer and lies along the way it came, towards us */
HF void c_leave(int e,int x0,int y0,int hz,int u,int flash){ int x,y,tl,k=c_away(e*16,x0,y0,hz,&x,&y,&tl); if(e>51){ int q=e-51, n=4-q/2; if(q<7) for(int i=-n;i<=n;i++){ cp((x>>4)+i,y>>4,ab(i)<2?WHT:HB3); cp(x>>4,(y>>4)+i*3/4,ab(i)<2?WHT:HB3); } return; }
  for(int g=min_(288,e*16-144);g>=0;g-=8){ int X,Y,t,K=c_away(e*16-g,x0,y0,hz,&X,&Y,&t), r=clampi(K*86*(533-g)/136448,10,90); c_light(X,Y+K/10,r,r*5/8+3,(288-g)*(g<112?5:3)/4,g<112?dmh:hueb,0); }
  c_saucer(x,y,u,k,tl&1023,flash); }
/* the cone of light with bars that climb, and a lit pool where it meets the ground. */
HF void c_beam(int x,int y0,int yg,int u,int k){ if(k<=0)return; const u8*c=hueb; int X=x>>4, Y=y0>>4, G=yg>>4; c_light(x,yg,232,58,k*7/8,0,9); c_light(x,yg,480,128,k/3,0,12);
  for(int y=Y;y<=G+1;y++){ look(); int n=(y-Y)*256/(G-Y+1), h=58+(150*n>>8); for(int i=-13;i<14;i++){ int q=(i*16+8-(x&15))*256/h, a=256-ab(q); if(a<=0||(y>G&&a<150))continue; a=a*2>256?256:a*2; int b=Q(y*171+(q*q>>7)*3+u*90)+127, v=a*(100+(b*b>>10)+nz(q/3+y*5+u*3))>>8, d=by(X+i,y); v=(v*(256-n/4)>>8)*k>>8; int z=clv(v,d); if(z>0) cp(X+i,y,v+d*3>250?HB5:c[z-1]); } }
  for(int a=0;a<1024;a+=13) cm(x+Q(a+256)*232/127>>4,yg+Q(a)*58/127>>4,12*k>>8,c[3]); if(k>150) for(int i=0;i<16;i++){ int p=(u*(11+i%3*4)+i*370)%1000; cp(x+(h1(i)-128)*(1000-p*2/3)*11/8000+Q(u*16+i*163)/7>>4,yg-(yg-y0)*p/1000>>4,i%3?WHT:c[3]); } }
/* where it hangs, 1/16 dot */
HF void c_hang(int u,int sh,int*x,int*y){ int d=u<76?76-u:0, dx=d*d/5; *x=2048+dx+Q(u*9)*3/8; *y=328+(dx>1024?64:dx/16)+Q(u*13)*19/127+sh; }
HF void c_shadow(int x,int y,int k){ c_light(x,y,100,22,k,ink4,1); }
HF void c_ufo(World*w){ int u=w->eu, sh=(30*w->tr>>4)+(w->hy>>4)-528, e=u>264?u-264:0, x, y, up=u<150?0:(u-150)*(u-150)*16/215, k=clampi((u-106)*21,0,256)*clampi((240-u)*26,0,256)>>8, yg=752+sh, cy=656+sh-up, fl=u>232&&u<256&&w->t&2; c_hang(u<264?u:264,sh,&x,&y);
  c_light(x,y+160,352,192,(256-k)*(e<8?8-e:0)/27,0,12); c_beam(x,y+48,yg,u,k*(238+Q(u*147)/7)>>8);
  if(cy>y+80){ int wk=u<64?64-u:0, X=1952+wk*16+(up?Q(u*40)/7:0); c_shadow(X+8,yg+10,up<350?280-up*4/5:0); c_cow(X+8,cy+64,up?Q((u-150)*12)*(u<170?u-150:20)/28:0,(up||wk)&&w->t&2,0,(y>>4)+3); }
  if(e) c_leave(e,x,y,(w->hy>>8)-(12*w->tr>>8),u,0); else c_saucer(x,y,u,256,0,fl); }
/* it brings the cow back: down the beam out of its belly, and as the light goes the parachute on the cow's back opens. the two hang on their cords and swing as one until they are down */
HF void c_back(World*w){ int u=w->eu, sh=(32*w->tr>>4)+(w->hy>>4)-528, e=u>112?u-112:0, x, y, o=1+(w->ex&3), f=u-76, dn=u>=166, fall=dn?656:416+f*8/3, yg=768+sh, k=clampi((u-56)*26,0,256)*clampi((112-u)*18,0,256)>>8, s=dn?u-166:0, wk=s>30?(s-30)*12:0, t=8*(o>2?4-o:o+1); c_hang(u<112?u:112,sh,&x,&y);
  c_beam(x,y+48,yg,u,k); if(e) c_leave(e,x,y,(w->hy>>8)-(12*w->tr>>8),u,0);
  if(u>=62){ int op=clampi((u-106)*20,0,256), am=op*clampi((166-u)*12,0,256)>>8, a=(Q(u*18)*am>>8)*52/127, X=2016+wk, Y=fall+sh, X0=u<112?x+(X-x)*clampi((u-62)*5,0,256)/256:X, hg=clampi((fall-384)*15/16,0,256), pul=(220+Q(u*41)/4)*(256-k)>>8;          /* a: how far they swing. pul: the glow in the cow's own colour, only once it is out of the beam */
    int px=X0, py=Y-144, cx=px+(Q(a)*216>>7), cy=py+64+(Q(a+256)*144>>7); if(X0<3100){ c_light(cx,yg,304,72,hg*pul*3/1024,0,1|t); c_light(cx,cy,192,144,pul/4,0,5|t); c_shadow(cx,yg+6,hg);
    if(u>106&&s<22){ int cw=op*200*(22-s*3/5)/5632, ch=op*136*(22-s)/5632, qx=px+s*8, qy=py+s*12, t=dn?0:a; if(cw>8&&ch>8){ if(!dn&&cw>90) for(int g=-3;g<4;g+=2) c_line(qx+cw*g*10/32,qy+8,cx+g*5,cy-60,16,E5);          /* cords from the rim, together on the cow's back */
      s_wipe(CZ,CW*CH); int co=Q(t+256), si=Q(t); for(int j=-(ch>>4)-3;j<4;j++) for(int i=-14;i<15;i++){ if(i==-14) look(); int A=((qx>>4)+i)*16+8-qx, B=((qy>>4)+j)*16+8-qy, p=(A*co-B*si>>7)*256/cw, q=(B*co+A*si>>7)*256/ch, l=65536-q*q; if(ab(p)>256||q>20+ab(Q(p*2))/3||p*p>=l)continue; l=root(l); int g=p*224/(l>40?l:40)+512>>6, v=clampi(200-A*5/16-(B+ch)/3+by((qx>>4)+i,(qy>>4)+j)*4-32,0,255)>>6, x1=(qx>>4)+i, y1=(qy>>4)+j; static const u8 pc[2][4]={{T2,E5,T1,WHT},{RDD,GD1,GD0,PNK}}; cs(x1,y1,pc[g&1][v]); } c_rim(0,CW); } }
    c_cow(cx,cy,-a&1023,(!dn||wk)&&w->t&4,o,u<112?(y>>4)+3:0);
    if(u<176){ int S=Q(a), C=Q(a+256); for(int q=-56;q<40;q+=16) cp(cx-(S*q>>7)>>4,cy+(C*q>>7)>>4,q<-40?WHT:RED); } } }          /* the belt round its belly */
  if(!e) c_saucer(x,y,u,256,0,0); }
