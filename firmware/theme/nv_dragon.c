/* ------------------------------------------------------------------ the dragons: one with wings, one that swims through the air without. approved mockups of Dec 25, 2026; without the extra memory: v_beast() in shark.c
   ex&1: which way. ex>>1&3: bronze, red, ice, green. ex&8: no wings */
HI const u8 drg[4][9]={{HC17,HC2,HC4,HC20,HC19,HC16,HC1,HC0,F1},{GD0,GD1,GD2,CARG,GD2,RDD,HO0,HC0,F1},{WHT,E5,T2,T0,STEEL,T3,NB4,WHT,WHT},{GE0,G2,G3,GE1,G3,GE2,G4,HC0,U2}};          /* back in the light, body, its shade, belly, wing: three, horns, eye */
HI const u8 flm[3][4]={{F3,F2,F1,WHT},{HB2,HB3,HB4,WHT},{G2,GE0,U2,WHT}};
HF void d_tri(int x0,int y0,int x1,int y1,int x2,int y2,int c){ Pt p[3]={{x0,y0,2,0},{x1,y1,2,0},{x2,y2,2,0}}; const Pt*A[4]={p,p+1,p+2,p+2}; Solid S; S.px=CV; S.zb=CZ; S.W=CW; S.H=CH; s_panel(&S,A,c,0); }
/* fire: first what it lights, then the tongues, white at the mouth, wide and dark at the end. x, y: the mouth. b: how hard it breathes, 256. S: size */
HF void d_fire(World*w,int x,int y,int dr,int b,int S,int kd){ if(b<8)return; const u8*c=flm[kd]; int u=w->eu, n=(400+(h1(u)>>2))*b/256*S/256, ex=x+dr*n*4/5, ey=y+n*3/5, h=(w->hy>>4)+((ex-1408)*w->tr>>8), k=b*(220+(h1(u+9)>>3))>>8, t=kd*8;
  c_light(ex+dr*48,h+112,432,120,k,0,1|t); c_light(ex,ey,540,240,k,0,2|t); c_light((x+ex)/2,(y+ey)/2,350,160,k/3,0,3|t); c_light(ex+dr*48,h+112,160,40,k*3/4,c,1);
  for(int i=25;i>=0;i--){ int q=n*i/25, h2=(noise[i*23-u*22&255]*(16+i*5)*S>>13), r=11+((2+i*3/2)*S*(180+(h1(i+u*3)>>2))>>16); c_light(x+dr*q*4/5-h2*3/5,y+q*3/5+dr*h2*4/5-i*i/20,r,r,(440-i*10)*b>>8,c,0); }
  if(b>128) for(int i=0;i<9;i++){ int q=(u*23+i*95)&255, d=n*(90+q*3/5)/256; cp(x+dr*d*4/5+dr*h1(i)/2>>4,y+d*3/5+q*q/450>>4,q<154?c[1]:c[0]); } }
/* the head: long jaws that open, mane, horns that sweep back, an eye. S: size, 256 as in the mockup of the one without wings */
HF void d_head(int x,int y,int dr,int b,int S,const u8*c,int t){
  #define DT(a,b_,d,e,f,g,k) d_tri(x+dr*(a)*S/256,y-(b_)*S/256,x+dr*(d)*S/256,y-(e)*S/256,x+dr*(f)*S/256,y-(g)*S/256,k)
  int s=Q(t*49)/10, j=20+b*88/256; for(int i=0;i<5;i++) DT(-16,40-i*21,-48,-6-i*11,-136-(i&1)*24,58-i*34+s,i&1?c[3]:c[4]);
  DT(0,42,-35,32,-140,118,c[2]); DT(0,42,-35,32,-120,118,c[7]); DT(-48,-6,-24,-42,-24+Q(j+256)*144/127,-22-Q(j)*144/127,c[3]); DT(-48,42,-48,-13,64,32,c[0]); DT(-48,-13,64,32,136,3,c[1]); DT(64,32,141,26,136,-3,c[0]);
  cp(x+dr*35*S/256>>4,y-26*S/256>>4,c[8]); }
HF int d_breath(int u){ int f=(u-42)%104; return u>42?clampi((f-6)*43,0,256)*clampi((58-f)*32,0,256)>>8:0; }
/* without wings. the wave runs down its body as fast as it flies, so every part goes where the head went: that is what makes it swim (v233 and before moved so) */
HF int d_y(int p,int u){ return 360+(Q(p*13/16-u*17)*(64+p/16)>>7); }          /* p: 1/16 dot behind the head */
HF_ void c_serp(World*w,const u8*c,int kd){ int u=w->eu, dr=w->ex&1?1:-1, hx=dr>0?(u-24)*16:(200-u)*16, b=d_breath(u); static const u8 rr[8]={40,37,57,59,50,40,28,16}; s_wipe(CZ,CW*CH);
  d_fire(w,hx+dr*136,d_y(0,u)+19,dr,b,250,kd);
  for(int p=82;p>0;p--){ int x=hx-dr*p*16, y=d_y(p*16,u), i=p/12, r=p<8?40:rr[i]+(rr[i+1]-rr[i])*(p%12)/12, m=(d_y(p*16+16,u)-d_y(p*16-16,u)), n=root(m*m+1024), nx=-dr*m*127/n, ny=-32*127/n; if(i==6) r=28-(p-72)*2; if(x<-200||x>3000)continue;
    if(p==82) for(int k=-2;k<3;k++) d_tri(x+dr*8,y,x+dr*8,y+12,x-dr*88,y+k*34+Q(u*49+k*90)/9,k&1?c[3]:c[4]);
    if(p==20||p==24||p==50||p==54){ int s=Q(u*41+p*163)/6, z=p==24||p==54?2:1; d_tri(x+8,y+r-16,x-24,y+r-16,x-dr*50+s,y+r+66,c[z]); for(int k=-1;k<3;k++) cp(x-dr*54+s+k*16>>4,y+r+72>>4,c[7]); }          /* short legs, claws */
    if(!(p&3)&&p>5&&p<79) d_tri(x+nx*r/127+16,y+ny*r/127,x+nx*r/127-16,y+ny*r/127,x+nx*(r+44)/127-dr*24,y+ny*(r+44)/127,c[3]);
    u8 t[4]={c[0],p&2?c[1]:c[2],c[3],c[2]}; c_ball(x,y,r,nx,ny,t); }
  d_head(hx,d_y(0,u),dr,b,256,c,u); c_rim(0,CW); for(int g=0;g<2;g++) for(int q=0;q<11;q++){ int X=hx+dr*(128-q*18), Y=d_y(0,u)+8+g*26+q*(g?6:-3)+Q(q*98-u*49+g*326)*q/57; cp(X>>4,Y>>4,c[3]); } }
/* with wings. a place on it: x forward, y towards us, z up. S: size, 256: a dot a unit */
typedef struct{ int x,y,S,dr; } Dgn;
HF void d_at(const Dgn*d,int x,int y,int z,Pt*p){ p->x=d->x+d->dr*((x*48+y*34)*d->S>>10); p->y=d->y-((z*58-x*15+y*21)*d->S>>10); }
HF void d_wing(const Dgn*d,int ph,int g,const u8*c){ int a1=52+Q(ph)*130/127, a2=a1-33+Q(ph-187)*101/127, fo=Q(ph+256), W[6][3]; static const s8 w[6][2]={{20,0},{27,30},{6,76},{-20,66},{-36,44},{-26,3}}; Pt p[6], o; fo=256-(fo>0?fo*72/127:0);
  for(int i=0;i<6;i++){ int r=w[i][1]*fo>>8, l=30*fo>>8, q=r>l?r-l:0; r-=q; W[i][0]=w[i][0]; W[i][1]=g*(4+(r*Q(a1+256)+q*Q(a2+256))/127); W[i][2]=5+(r*Q(a1)+q*Q(a2))/127; d_at(d,W[i][0],W[i][1],W[i][2],p+i); }
  #define PP(i) p[i].x,p[i].y
  d_tri(PP(0),PP(1),PP(5),c[4]); for(int i=2;i<5;i++){ int m[3]; for(int k=0;k<3;k++) m[k]=(W[i][k]+W[i+1][k])*92+W[1][k]*72>>8; d_at(d,m[0],m[1],m[2],&o); d_tri(PP(1),PP(i),o.x,o.y,c[g>0?4:5]); d_tri(PP(1),o.x,o.y,PP(i+1),c[g>0?5:6]); }
  c_line(PP(0),PP(1),16,c[3]); c_line(p[0].x,p[0].y+16,p[1].x,p[1].y+16,16,c[g>0?0:1]); for(int i=2;i<5;i++) c_line(PP(1),PP(i),16,c[g>0?3:1]); }
HF void c_dragon(World*w){ int u=w->eu, kd=w->ex>>1&3, b=d_breath(u); const u8*c=drg[kd]; kd=kd>1?kd-1:0; if(w->ex&8){ c_serp(w,c,kd); return; }
  int ph=u*39, sn_=Q(clampi(u*17/11,0,512)); Dgn d={0,344-Q(ph)/5+Q(u*5)*3/16,69+sn_*26/127,w->ex&1?1:-1}; d.x=d.dr>0?u*23/2-544:3360-u*23/2; if(d.x<-900||d.x>3700)return;
  HI_ static const s8 kn[9][3]={{60,10,26},{49,14,34},{36,13,34},{20,3,48},{-7,0,76},{-34,2,52},{-58,1,24},{-78,0,10},{-92,1,3}}; Pt p; s_wipe(CZ,CW*CH);
  d_at(&d,49,0,14-b*3/256,&p); int hx=p.x, hy=p.y, S=d.S*11/4; d_fire(w,hx+d.dr*34*S/64,hy+S/12,d.dr,b,d.S*11/4,kd); d_wing(&d,ph,-1,c);
  for(int i=63;i>5;i--){ int k=i>>3, f=i&7, s=i*4, v[3]; for(int j=0;j<3;j++) v[j]=(kn[k][j]*(8-f)+kn[k+1][j]*f)/8; int zz=v[1]+(s>115?Q(i*23-ph)*(s-115)/2960:0)-(i<16?b*(16-i)/400:0), yy=s>128?Q(i*18-ph*7/10)*(s-128)/3250:0, r=v[2]*d.S/128; d_at(&d,v[0],yy,zz,&p);
    if(i==60) d_tri(p.x+d.dr*16,p.y,p.x-d.dr*56,p.y-44,p.x-d.dr*80,p.y+30,c[3]); if(!(i&3)) d_tri(p.x+20,p.y-r+4,p.x-20,p.y-r+4,p.x-d.dr*26,p.y-r-34,c[3]);
    if(i==27||i==29||i==42||i==40) d_tri(p.x+16,p.y+r-20,p.x-20,p.y+r-20,p.x-d.dr*64,p.y+r+44,c[i&1||i==40?2:1]);
    u8 t[4]={c[0],i&2?c[1]:c[2],c[3],c[2]}; c_ball(p.x,p.y,r<9?9:r,-d.dr*30,-123,t); }
  d_wing(&d,ph,1,c); d_head(hx,hy,d.dr,b,S,c,u); c_rim(0,CW); }
