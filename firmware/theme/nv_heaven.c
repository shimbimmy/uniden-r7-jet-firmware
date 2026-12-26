/* ------------------------------------------------------------------ what burns and shines in the sky: shooting stars, meteor shower, fireball, comet, and the rainbow by day. approved mockups of Dec 25, 2026. only with the extra memory */
/* one meteor, v pictures after it lights up. dx, dy: 1/16 dot a picture. big: 0-2. a tapering streak, hottest at the head, and a faint trail that hangs, bends and breaks up. the big ones end in sparks. s: 1 only the sky, 2 only the light on hills and ground */
HF void c_met(World*w,int x0,int y0,int v,int dx,int dy,int life,int big,const u8*c,int s){ int e=v<life?v:life, hx=x0*16+8+e*dx, hy=y0*16+8+e*dy, f=v-life; Rp r[30];
  if(s==2){ if(big>1&&f<4){ int k=f<0?min_(v*40,256):256-f*64; c_light(hx,hy,384,416,k*3/8,0,2|(c==fire5?0:8)); c_pool(hx,96,352,80,k*2/7,0,c!=fire5); } return; }
  int a=(v*20-life*9)*256/(20*(8+big*7)); if(a>0&&a<256){ int n=0; for(int z=life/8;z<=e&&z<life;z++,n++){ r[n].x=x0*16+8+z*dx+Q(z*163+x0*9)*a/1700; r[n].y=y0*16+8+z*dy+Q(z*212+x0*7)*a/2000; r[n].r=8+big*3+a/32; r[n].q=140+a*7/16; } c_rib(r,n,c,140+big*30,cutn); }
  if(f<3){ int n=0, L=min_(v*2,10+big*5); if(L<1)L=1; for(int i=min_(L,e*2);i>=0;i--,n++){ r[n].x=hx-i*dx/2; r[n].y=hy-i*dy/2; r[n].r=(8+big*12)*(L*4-i*3)/(L*4); int q=i*240/L+(f>0?f*64:0); r[n].q=q>254?254:q; } c_rib(r,n,c,270,cutn); if(f<=0) c_lamp(hx,hy,48+big*20,160,c[0],c[1]); }
  if(big>1&&f>=0&&f<9) for(int j=0;j<6;j++){ int q=j*171+x0*163; if(h1(j+f)>f*26) cp(hx+dx*f/3+Q(q+256)*f/9>>4,hy+dy*f*2/5+Q(q)*f/11+f*f*3/4>>4,c[f<4?1:2]); } }
HF void c_star(World*w){ for(int s=1;s<3;s++){ for(int k=0;k<11;k++){ int v=w->eu-k*31-(k*w->ex&15), big=k%4==1?2:k&1; if(v>=0&&v<40) c_met(w,72+((w->ex+k*37)&47),11+(k*5&7),v,80,24,10+big*2+(k&1),big,k%5==3?fire5:blue5,s); } if(s<2) c_behind(); } }
HF void c_shower(World*w){ for(int s=1;s<3;s++){ int k=(w->eu-25)/5; if(k<0)k=0; for(;k<70&&k*5<=w->eu;k++){ int big=k%5?k&1:2; c_met(w,66+(k*53+w->ex)%88,8+(k*7&15),w->eu-k*5,64,24,big>1?11:9,big,k%7==3?fire5:k%3?viol5:blue5,s); } if(s<2) c_behind(); } }
/* the fireball: a white stone in a sheath of flame, pieces with trails of their own, a burst, and smoke that hangs and twists. it lights hills and ground */
HF void b_at(int q,int y0,int u,Rp*r){ int a=u-q; if(a>70)a=70; r->x=2664-q*32+Q(q*81+u*3)*a/254; r->y=y0+8+q*59/16+Q(q*54+u*7)*a/145; }
HF void c_ball5(World*w){ int u=w->eu, y0=176; if(u>=190){ u-=190; y0=232; } int p=min_(u,46), fl=u-40, fk, n=0; Rp r[24], c; b_at(p,y0,p,&c); int x=c.x, y=c.y; fk=(fl<0?min_(u*43,256):(fl<13?(13-fl)*37:0)+(u<90?(90-u)*7/10:0))*(225+(h1(u)>>3))>>8;
  c_nosmoke(); for(int q=0;q<p&&q<44;q+=2){ int a=u-q; b_at(q,y0,u,r); if(a<105) c_puff(r->x+a/3,r->y-a/5,21+a*5/8,(105-a)*min_(a,3)*3/4); } c_smoke(T2,STEEL,T3,u,250,60); if(fl<13) c_light(x,y,150,120,fk/3,hotf,3);
  for(int j=0;j<6;j++){ int q0=14+j*24/5, a=u-q0, n1=h1(j), n2=h1(j+9)-115; if(a<0||a>30)continue; n=0; for(int z=a>9?a-9:0;z<=a;z++,n++){ b_at(q0,y0,q0,r+n); r[n].x-=z*28-z*n1/45-z*z*(48+n1/5)/256; r[n].y+=z*4+n2*z/36+z*z/6; r[n].r=8+(j<2)*clampi(z-a+7,0,7); r[n].q=min_((a-z)*24+(a>14?(a-14)*12:0),254); } c_rib(r,n,fire5,256,cutn); if(a<16) c_dot(r[n-1].x,r[n-1].y,9,F0); }
  n=0; for(int q=u>20?u-20:0;q<=u&&q<43;q++,n++){ int a=u-q; b_at(q,y0,u,r+n); r[n].r=a<16&&u<44?clampi(64-a*3+(nz(a*19-u*48)-64)*(a+2)/32,12,70):14; r[n].q=a*10; } c_rib(r,n,fire5,330,cuth); if(u<44) c_dot(x,y,37,WHT);
  if(fl>=0&&fl<16){ int R=200*fl/(fl+3); c_nosmoke(); for(int j=0;j<9;j++) c_puff(x+(j?Q(j*128+fl*20)*R/200:0),y+(j?Q(j*128+fl*20+256)*R/260:0),40+R/2+h1(j)/9,(256-fl*16)*(j?1:2)); c_smoke(F0,F1+(fl>3)+(fl>8),F2+(fl>5)+(fl>11),u*9,300,99); if(fl<3) c_cross(x,y,1,14-fl*3,WHT);
    for(int j=0;j<12;j++) for(int i=0;i<5;i++){ int an=j*85+h1(j)/2, z=fl*4-i*3, d=(160+h1(j+20)*5/8)*z/(z+20); if(z>0) cm(x-z*3+Q(an)*d/160>>4,y+Q(an+256)*d/240+z*z/50>>4,18-fl-i,F0+i); } }
  c_behind(); c_light(x+64,y,432,384,fk*5/8,0,2); c_pool(x,112,416,96,fk*2/5,0,0); }
/* the comet: a white head with a blue halo, a broad streaked dust tail that bends from white to rose to violet, a thin blue one with knots running out. behind the moon and all that stands on the horizon */
HF void c_comet(World*w){ static const u8 du[5]={F0,HC3,HC21,HS0,SM2}; int u=w->eu, cx=132-u/9, cy=21+u/60, en=ends(u)*256/40, n=0; Rp r[18];
  c_light(cx*16+8,cy*16+8,170,170,en*5/8,halo,3);
  for(int i=1;i<84&&cx+i<CW;i++){ look(); int m=-i*49-i*i*256/300, h=410+i*40; for(int y=0;y<CH;y++){ int X=cx+i, e=(y-cy)*256-m, d=by(X,y), f=ab(e)*256/h; if(f<256){ int k=((65536-f*f>>8)*(287-i*3)>>8)*(115+nz(e*80/h+i*3-u)*5/2+nz(e/9+i*8-u*2)*3/2)>>8; if((k*en>>8)>d*17+30) CV[y*CW+X]=du[clampi((i*15+f+(d-7)*14)/256,0,4)]; } } }
  for(int i=68;i>=0;i-=4,n++){ r[n].x=(cx+i)*16+8; r[n].y=cy*16+8-i*7+(i>20?Q(i*20-u*11)*(i-20)/352:0); r[n].r=9+i/6+((i*2-u&31)<6)*6; r[n].q=30+i*3; } c_rib(r,n,blue5,en*9/8,cutn);
  for(int j=0;j<9;j++){ int q=(u*3+j*29)&255, i=6+q/4; if(en>128&&hs(u/2*9+j)>133) cp(cx+i,cy+((-i*49-i*i*256/300+(h1(j)-128)*(3+q/15))>>8),q<128?WHT:HC3); }
  cx=cx*16+8; cy=cy*16+8; c_lamp(cx,cy,90,en*5/4,WHT,B0); c_dot(cx,cy,en/9,WHT); if(en>150) c_cross(cx,cy,2,4+(Q(u*57)>0),B0);
  c_behind(); if(w->sc) c_dot(w->sx*16+8,((w->hy>>8)-w->sy)*16+8,88,0); }
/* a shower passes from left to right, and the bow stands where it has been: a bright one, a second faint one outside it the other way round, the sky darker between them and brighter inside. colour spills on hills and ground at its feet */
HF void c_bow(World*w){ static const u8 rb[7]={CA2,CB0,GB0,Q0,Q3,AM,RED}; int u=w->eu, fr=30+u*3/2, en=clampi((350-u)*256/46,0,256);
  /* the bow: seven clean bands where the shower has been. in front of the hills it lets every other dot through. inside, the sky is a step brighter */
  for(int x=0;x<CW;x++){ look(); int h=CHZ[x], X2=(x-114)*(x-114)*3/4, kx=clampi((fr-20-x)*8,0,256)*en>>12; if(kx) for(int y=0;y<h+1&&y<CH;y++){ int dy=h+15-y, r=X2+dy*dy, d=by(x,y), c=0, hill=y>=CSK[x]; if(hill&&d>10)continue;
      if(r<784){ if(!hill&&d<kx) c=SKYUP; } else if(r<1444){ if(d<kx) c=rb[(root(r*16)-112)*7/40]; } if(c) CV[y*CW+x]=c; } }
  for(int g=-1;g<2;g+=2){ int X=114+g*34; c_light(X*16,CHZ[X]*16+48,200,56,clampi((fr-36-X)*4,0,en/2),0,17); }          /* light where it stands */
  if(en>250&&fr>170) for(int k=0;k<3;k++){ int q=(u+k*17)%51, j=h1(u/51*3+k*7+q/99+k), a=100+j*5/2, X=114+Q(a+256)*39/127, Y=(unsigned)X<CW?CHZ[X]+15-Q(a)*35/127:99; if(q<9&&Y>12&&Y<CH) c_cross(X*16,Y*16,1,2+(q>1&&q<7),WHT), cp(X,Y,WHT); }          /* a glint now and then */
  /* the rain: short threads, all leaning the same way, in a curtain that passes */
  for(int n=0;n<52;n++){ int k=(h1(n+60)+u*6)%(CH+6), x=(u*6-k>>2)+h1(n)/4+n%4*5, y=k-4; for(int q=0;q<5;q++,y++){ int X=x-(y>>2); if((unsigned)X<CW&&(unsigned)y<CH&&y<CHZ[X]+7) CV[y*CW+X]=q<2?STEEL:T2; } } }
