/* ------------------------------------------------------------------ the street race, the formula car and the police chase, scaled to the road: they stand on the green ground, near parts bigger than far ones, no roof above the horizon. approved mockups of Dec 25, 2026.
   without the extra memory no race and no formula car is dealt (pick()), and the police chase is the one in shark.c */
typedef u8 Tone[4];
#define HOLD 235          /* the picture the formula car is let go */
/* the colours of a car. p: top, side, shade, skirt, stripe. the numbers are those of nv_mesh.c */
HF void c_paint(Tone*t,int top,int side,int shade,int skirt,int stripe,int nt){ const u8 q[16][4]={{0},{top,side,shade,0},{skirt,skirt,skirt,0},{stripe,stripe,stripe,2},{top,side,shade,0},{shade,shade,shade,0},{GLL,GLS,GLS,1},{GLL,GLL,GLS,1},{LMP,nt?LMP:T1,nt?LMP:T1,3},{TLL,TLL,TLL,3},{RM0,RM0,RM0,0},{E1,E1,INK,0},{F2,F2,F2,0},{INK,INK,INK,0},{T1,T1,T2,2},{B0,B0,B0,0}}; for(int i=0;i<64;i++) t[0][i]=q[0][i]; }
/* a dot at a place of the car */
HF void c_at(const Cam*m,int X,int Y,int Z,int c){ Pt p; c_pt(m,X,Y,Z,&p); cp(p.x>>4,p.y>>4,c); }
/* the solid body. the race car's model comes with two roofs, w: the second one */
HF void c_body(const Cam*m,const s8(*v)[3],int n,const u8(*f)[5],int fn,const Tone*ct,int sh,int pit,int rol){ Pt T[128*2]; s_wipe(CZ,CW*CH); c_turn(m,T,v,n,pit,rol); c_solid(m,T,v,f,fn,ct,sh); }
HF void r_body(const Cam*m,int w,const Tone*ct,int pit,int rol){ s8 v[RV][3]; for(int i=0;i<RV*3;i++) v[0][i]=r_v[0][w&&i>=RCB*3?i+(RV-RCB)*3:i]; c_body(m,v,RV,r_p,RP,ct,4,pit,rol); }
/* the smoke of a car that drifts. b: when a puff was made */
HF int race_at(World*w,int u,int car,int spin,Cam*m){ short q[5]; r_at(u,car,spin,q); int p=sm(0,118,u); c_cam(m,w,q[0]-(spin?0:car*128),spin?3994+(461*p>>8):3379+car*717+(922*p>>8),q[2],q[3]); return q[4]; }
HF_ void c_race1(World*w,int i){ int u=w->eu, spin=w->ex&1, nt=w->night, n=(w->ex>>1)%3*2+(spin?w->ex>>3&1:i), g=GA0+n*3, c0=CA0+n*5; Cam m; int d=race_at(w,u,i,spin,&m), br=d>-34&&d<0&&!spin, s=m.s; if(m.x<-960||m.x>4000)return; Pt p,o;
  const u8 gl[3]={g+2,g+1,g}; c_nosmoke();
  for(int j=0;j<17;j++){ int b=u-u%3-j*3, a=u-b; if(b<0||a>47)continue; Cam q; int e=race_at(w,b,i,spin,&q), k=clampi(spin?e+44<40-e?e+44:40-e:e+48>>1<44-e?e+48>>1:44-e,0,26); if(!k)continue; int h=h1(b+i*40), h2=h1(b*3+90), z=c_pt(&q,-68,(h-128)*70>>8,4,&p), r=(256+h/2+a*15)*(z>>4)>>12;
    c_puff(p.x+((h2-128)*a>>5)*4/5+a*6,p.y-r*7/16-a*(13+h2*18/256)/16,r,k*20*(a<5?a+1:5)/5*(48-a)/48); }
  c_smoke(nt?SMK:SMD1,nt?SMK:SMD1,nt?SM0+n:SMD,u,nt?190:260,0);
  c_under(&m,60,nt?gl:0,nt);
  if(nt) for(int k=0;k<4;k++){ int f=k>1, side=k&1?28:-28, on=0, X=f?116:-112; for(int a=0;a<22&&a<=u;a++){ Cam q; race_at(w,u-a,i,spin,&q); int see=f?q.s<-15:q.s>15; c_pt(&q,X,side,f?21:34,&p); if(on&&see&&ab(p.x-o.x)<400){ int v=22-a, z=(v*v*(f?11:16))/484; c_line(o.x,o.y,p.x,p.y,z,f?a<6?LMP:HLT:a<8?TLL:RDD); } o=p; on=see; } }          /* ribbons of light behind the lamps that face us */
  int rol,pit,st; if(spin){ rol=-Q(clampi((d+40)*13,0,512))*18>>7; pit=Q(clampi((d-26)*20,0,512))*14>>7; st=Q(clampi((d+42)*13,0,512))*88>>7; } else { rol=Q(clampi(d*24+128,-256,384))*20>>7; pit=(Q(clampi((d-8)*14,0,512))*18>>7)-(Q(clampi((d+36)*18,0,512))*16>>7); st=-Q(clampi((d+5)*26,-256,256))*(d>0?56-(d>40?40:d):56)>>7; }
  { Tone ct[16]; c_paint(ct,c0,c0+3,c0+4,c0+2,c0+2,nt); r_body(&m,n&1,ct,pit,rol);
    for(int k=0;k<4;k++){ int Y=k&2?-1:1; if(Y*m.c<16) c_wheel(&m,k&1?68:-66,Y*(k&1?46:49),21,k&1?st:0,-u*(br?49:k&1?155:204),d>-34&&d<4&&!spin,0,14); } }
  if(nt) c_mirror(u);
  for(int k=-1;k<2;k+=2){ if(nt&&s<-15){ c_pt(&m,116,30*k,21,&p); c_lamp(p.x,p.y,54,-s*3,LMP,HLT); } if(nt&&s>15){ c_pt(&m,-112,26*k,34,&p); c_lamp(p.x,p.y,42,br?256:s*2,TLL,RD3); }
    if(d>30||(!spin&&d>=0&&d<6)) for(int q=0;q<6;q++) if(hs(u*9+q*5+k)>76)c_at(&m,-116-q*8,24*k,14,q<2?WHT:q<4?F1:F3); }
  int t=spin?d+20:d>28?d-30:d+2; if(t>=0&&t<12) for(int q=0;q<12;q++){ int h=h1(q+(d>28)*50), h2=h1(q*9+4), v=t*8-(h2*40>>8); if(v>0&&v<56){ c_pt(&m,-100,20,4,&p); cp(p.x+(h-102)*v/32+v*2>>4,p.y-v*2*(230+h2)/256+v*v/20>>4,v<24?F0:F2); } } }
HF void c_race(World*w){ if(w->eu<179) for(int i=0;i<2-(w->ex&1);i++) c_race1(w,i); }
/* the formula car */
HF int f_x(int u){ return u<60?1888-(60-u)*(60-u)*2/3:u<HOLD?1888:1888+(u-HOLD)*(u-HOLD)*32/3; }          /* 1/16 dot */
HF void c_f1(World*w){ int u=w->eu, nt=w->night, sp=u>60&&u<HOLD, x=f_x(u), a,pit=0,rol=0; HI_ static const u8 cs[4][5]={{GD0,GD1,GD2,GD2,WHT},{CE0,CE3,CE4,CE4,CE2},{CC0,CC3,CC4,CC1,CC2},{CB0,CB3,CB4,CB1,CB2}}; const u8*k=cs[w->ex>>1&3]; Cam m; Pt p;
  if(sp){ int q=u<90?u-60:30; a=-60+(Q(u*17)*q*2>>7); rol=Q(u*17+200)*8>>7; pit=8+(u&2); } else if(u<=60){ a=-70; pit=-Q(clampi((u-20)*12,0,512))*12>>7; } else { a=-60+clampi((u-HOLD)*3,0,60); pit=Q(clampi((u-HOLD)*12+128,0,512))*16>>7; }
  int s=Q(a)*9/10; c_cam(&m,w,x,3277+clampi(u*12,0,717)+(u>HOLD?(u-HOLD)*23:0),s,root(16129-s*s));
  /* the lights: one more red every second, all out: go */
  if(u>40&&u<300){ int g=(w->hy>>8)+13+(70*w->tr>>8); for(int q=0;q<23;q++){ cp(157,g-q,E4); cp(158,g-q,E2); } for(int q=0;q<4;q++) for(int i=150;i<165;i++) cp(i,g-24+q,INK); for(int i=0;i<5;i++) for(int q=0;q<4;q++) cp(151+i*3-(i>3)+(q&1),g-23+(q>>1),u<HOLD&&u>100+i*27?q>1?TLL:RED:RD3); }
  if(x<3700){ c_under(&m,60,0,0); Tone ct[16]; c_paint(ct,k[0],k[1],k[2],k[3],k[4],nt); c_body(&m,f_v,FV,f_p,FP,ct,4,pit,rol); int band=w->ex>>1&1?AM:RED;
    for(int q=0;q<4;q++) c_wheel(&m,q&1?78:-84,q&2?-50:50,22,q&1&&sp?Q(u*17)*40>>7:0,q&1?(sp?0:-u*147):-u*245,q&1&&u>20&&u<62,band,q&2?18:-6);
    c_pt(&m,12,0,45,&p); int X=p.x>>4, Y=p.y>>4; for(int i=-1;i<2;i++) for(int j=-1;j<1;j++) cp(X+i,Y+j,i>0&&j?GLS:k[4]==CC2?WHT:AM); for(int i=-2;i<6;i++) cp(X+i,Y-2+(i>4),i<4?E3:E1);          /* helmet and halo */
    if(u>HOLD-4&&u<HOLD+40) for(int q=0;q<9;q++) if(hs(u*9+q)>64){ c_pt(&m,-120-q*8,0,20,&p); cp(p.x>>4,p.y>>4,q<2?F0:q<5?F1:F3); if(q<4) cp(p.x>>4,(p.y>>4)+1,F2); } }
  /* the smoke: a new puff every one and a half pictures, it stays where the tyres made it */
  if(u>66&&u<326){ c_nosmoke(); Cam q; c_cam(&q,w,1888,3994,-58,113); c_pt(&q,-84,-20,6,&p); for(int j=0;j<118;j++){ int v2=u*2-132-j*3, v=v2>>1; if(v2<0)break; if(v>83)continue; int h=h1(j+7), h2=h1(j*3+40), r=32+v2*(205+(h2>>1))/256, X=p.x-v2*77/16+(h*5>>4)-v2*v2/80, z=clampi(j*3/2+6,0,20)*(84-v)*(v<2?v+2:4)/20; if(X>400) c_puff(X,p.y-16-v2*8/9-h2*v2/512,r,z*2/3); }
    c_smoke(nt?E5:SMD1,nt?SMK:SMD1,nt?E3:SMD,u*2,240,0); } }
static void shimmer(World*w,int y,int cx,int cy,int rx,int ry,int A);
/* the air behind it, while the tyres burn and as it goes */
HF_ void c_heat(World*w,int y){ int u=w->eu, x=(f_x(u)>>4)-30, k=clampi((u-62)*37/16,0,32); if(k>0&&u<HOLD+30&&x<228) shimmer(w,y,x,w->hy+(x-88)*w->tr>>8,26,12,k); }
/* the police chase: there with one police car, back with three. v: since this pass began */
HF void ch_at(World*w,int v,int k,int b,Cam*m){ static const u16 row[2][4]={{3379,3942},{3584,3174,3994,3430}}; int g=b?-1:1, x=((b?222-v*2:v*2-46)-g*k*(b?46:52))*16+(k?Q(v*7+k*300)*5/8:0), a=v*(k?7:9)+k*260, s=Q(a)*(k?33:51)>>8; c_cam(m,w,x,row[b][k]+Q(a+200)*(k?102:230)/127,s*g,g*root(16129-s*s)); }
HF void c_chase(World*w){ int u=w->eu, nt=w->night, b=u>=165, v=b?u-165:u, t=w->t, ph=t/3&1; static const u8 od[2][4]={{0,1},{1,3,0,2}}, hc[7][3]={{CARG,CARG1,CARG2},{GD0,GD1,GD2},{GB0,GB1,GB2},{CC0,CC3,CC4},{B1,CB0,CB3},{T1,E5,T2},{GE0,GE1,GE2}}, rd[4]={RD3,RDD,GD1,RED}, bl[4]={HB0,HB1,CB3,HB2}; Cam M[4]; int n=b?4:2; Pt p; const u8*hue=hc[(w->ex>>1&7)%7];
  for(int k=0;k<n;k++) ch_at(w,v,k,b,M+k);
  /* the beams that turn round on the road */
  for(int k=1;k<n;k++){ Cam*m=M+k; if(m->x<-1200||m->x>4000)continue; int a=t*68+k*212, bx=Q(a+256), by_=Q(a), cz=(m->x-1408)*m->Z, y0=(CHZ[0]<CHZ[CW-1]?CHZ[0]:CHZ[CW-1])&~1; for(int y=y0<20?20:y0;y<CH;y+=2) for(int X=0,A1,B1_,ok1=(look(),c_un(m,0,y,cz,&A1,&B1_));X<CW;X+=8){ int A=A1,B=B1_,ok=ok1; ok1=c_un(m,X+8,y,cz,&A1,&B1_); int az=A1,bz=B1_; if(!ok||!ok1||(A>460&&az>460)||(A<-460&&az<-460)||(B>460&&bz>460)||(B<-460&&bz<-460))continue; { int o0=A*by_-B*bx, o1=az*by_-bz*bx; if((o0^o1)>=0&&ab(o0)*8>(ab(A*bx+B*by_)+400)*5&&ab(o1)*8>(ab(az*bx+bz*by_)+400)*5)continue; }          /* the whole stretch lies beside the beam */ az-=A; bz-=B; int aa=A*4, ba=B*4; for(int x=X;x<X+8;x+=2,aa+=az,ba+=bz){ A=aa>>2; B=ba>>2; if(y<=CHZ[x])continue; int f=(A*bx+B*by_)/127, o=(A*by_-B*bx)/127, r=ab(f); if(r<40||ab(o)*8>r*5)continue; int q=(256-o*o*625/(r*r))*(460-r)/(nt?380:640); if(q<20)continue; const u8*c=f>0?rd:bl; for(int j=0;j<2;j++) for(int i=0;i<2;i++){ int z=clv(q,dit[y+j&3]>>(x+i&3)*4&15); if(z>0) CV[(y+j)*CW+x+i]=c[z-1]; } } } }
  for(int i=0;i<n;i++){ int k=od[b][i]; Cam*m=M+k; if(m->x<-1100||m->x>4000)continue; const u8*lc=ph?rd:bl; int a=v*(k?7:9)+k*260;
    c_nosmoke(); for(int j=0;j<10;j++){ int bb=v-v%3-j*3, g=v-bb; if(bb<0||g>29)continue; Cam q; ch_at(w,bb,k,b,&q); int h=h1(bb+k*9), z=c_pt(&q,-104,(h-128)>>2,3,&p), y0=ab(Q(bb*(k?7:9)+k*260)); c_puff(p.x-(b?-1:1)*g*5/2,p.y-g,(144+h/3+g*12)*(z>>4)>>12,(90+y0*(k?3:6)/2)*(30-g)*(g<3?g+1:3)/50); }
    c_smoke(nt?SMK:HC21,nt?SMK:HC21,nt?SM2:HC10,u,200,3);
    c_under(m,60,0,nt); Tone ct[16]; int pk=!k&&w->ex&16;
    if(k){ c_paint(ct,E3,E2,E1,E1,WHT,nt); int q=(ph+k)&1; ct[14][0]=WHT; ct[14][1]=nt?T1:WHT; ct[14][2]=T2; for(int z=0;z<3;z++){ ct[3][z]=q?HB1:B1; ct[11][z]=q?RED:RDD; } } else c_paint(ct,hue[0],hue[1],hue[2],INK,INK,nt);
    int pit=Q(v*31+k*90)>>6, rol=-Q(a+180)*(k?6:12)>>7;
    if(k||pk) c_body(m,k?cop_v:pick_v,k?copV:pickV,k?cop_p:pick_p,k?copP:pickP,ct,7,pit,rol);
    else r_body(m,1,ct,pit,rol);
    for(int q=0;q<4;q++){ int Y=q&2?-1:1; if(Y*m->c<16) c_wheel(m,q&1?70:-70,Y*51,pk?23:21,q&1?Q(a+100)/4:0,-v*147,0,0,14); }
    { int X=m->x>>4, r=240000/m->Z+2; c_rim(X-r,X+r); }
    if(k){ int q=(ph+k)&1; c_pt(m,-12,q?-16:16,71,&p); c_lamp(p.x,p.y,nt?67:48,256,WHT,q?RED:B1); }
    if(nt) for(int z=-33;z<34;z+=66){ c_pt(m,118,z,24,&p); c_lamp(p.x,p.y,48,200,LMP,HLT); }
    if(!k&&v%31<9) for(int q=0;q<7;q++) if(hs(u*3+q)>102)c_at(m,-118-q*8,20,8+(hs(q+v)>>5),q<2?WHT:q<4?F1:F3); } }
