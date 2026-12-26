/* ------------------------------------------------------------------ what the second batch shares (approved Dec 25, 2026): trails, light that lies on the ground, solid models at any angle. included by nv_cv.c */
HI const u8 fire5[5]={F0,F1,F2,F3,F4}, blue5[5]={WHT,B0,B1,B2,NB5}, air5[5]={T0,FNS,E5,T2,STEEL}, viol5[5]={WHT,CB2,HS0,CA2,NB2};
/* a trail: points from the old end to the new one, 1/16 dot. r: half its width, q: how old, 0-255. every stretch has one of five colours, by age (cut: up to where each goes), the rim the next one. the old end breaks up in the dither. al: how thick, 256 */
typedef struct{ s16 x,y; u8 r,q; } Rp;
HI const u8 cutn[4]={26,72,133,199}, cuth[4]={13,36,67,107}, cutg[4]={18,46,107,184}, dmf[4]={F4,F3,F3,F2}, hotf[4]={F4,F4,F3,F2}, halo[4]={B2,HB2,HB3,B0}, warm[4]={AMD,GF1,RL,F1};
HQ void c_rib(const Rp*a,int n,const u8*c,int al,const u8*cut){ for(;--n>0;a++){ look(); const Rp*b=a+1; int q=a->q+b->q>>1, w=a->r+b->r>>1, dx=b->x-a->x, dy=b->y-a->y, L=dx*dx+dy*dy, f=255-q, k=0; if(w<8)w=8; if(f<=2||L>4000000)continue; f=f*(358-(f*102>>8))>>8; f=f*al>>8; while(k<4&&q>cut[k])k++;
  int x0=(dx<0?b->x:a->x)-w>>4, x1=(dx<0?a->x:b->x)+w>>4, y0=(dy<0?b->y:a->y)-w>>4, y1=(dy<0?a->y:b->y)+w>>4, iv=L?(1<<20)/L:0, W=w*w, iw=65536/W; if(x0<0)x0=0; if(x1>=CW)x1=CW-1; if(y0<0)y0=0; if(y1>=CH)y1=CH-1; int in=c[k], ed=c[k<4?k+1:4];
  for(int y=y0;y<=y1;y++){ u32 dw=dit[y&3]; int Y=y*16+8-a->y, X=x0*16+8-a->x, h=0; u8*o=CV+y*CW; for(int x=x0;x<=x1;x++,X+=16){ int t=(X*dx+Y*dy>>4)*iv>>8; t=t<0?0:t>256?256:t; int e=X-(dx*t>>8), g=Y-(dy*t>>8), d=e*e+g*g; if(d>=W){ if(h)break; continue; } h=1; d=d*iw>>8; if((307-(d*141>>8))*f>>8>(int)(dw>>(x&3)*4&15)*16+8) o[x]=d>92?ed:in; } } } }
/* four rays, from a to b dots away */
HF void c_cross(int x,int y,int a,int b,int c){ x>>=4; y>>=4; for(;a<b;a++){ cp(x+a,y,c); cp(x-a,y,c); cp(x,y+a,c); cp(x,y-a,c); } }
/* the horizon at x, 1/16 dot */
HF int hzn(int x){ return CHZ[clampi(x>>4,0,CW-1)]*16; }
/* what is drawn so far flies behind all that stands on the horizon, and behind the ground. light stays */
HF void c_behind(void){ for(int x=0;x<CW;x++) for(int y=(look(),CSK[x]<0?0:CSK[x]);y<CH;y++) if(CV[y*CW+x]<LT) CV[y*CW+x]=0; }
/* light that lies on the ground: an oval that follows its tilt. x: 1/16 dot, d: how far under the horizon. rx, ry, k, c, t: as c_light, t is the tint */
HF void c_pool(int cx,int d,int rx,int ry,int k,const u8*c,int t){ if(rx<16||ry<8||k<9)return; t=LT+t*4-1; int x0=cx-rx*2>>4, x1=cx+rx*2>>4, ix=65536/rx, iy=65536/ry; if(x0<0)x0=0; if(x1>=CW)x1=CW-1;
  for(int x=x0;x<=x1;x++){ if(!(x&15)) look(); int a=(x*16+8-cx)*ix>>12, h=CHZ[x]; for(int j=2;j*16<d+ry*2&&h+j<CH;j++){ int b=(j*16+8-d)*iy>>12, e=1024-a*a-b*b, y=h+j; if(e<=0||y<0)continue; int q=clv((e*e>>12)*k>>8,dit[y&3]>>(x&3)*4&15); if(q<=0)continue; u8*o=CV+y*CW+x; if(c) *o=c[q-1]; else if(!*o||(*o>=LT&&*o<t+q)) *o=t+q; } } }
/* how a model lies: where it is (1/16 dot), its size, and where forward, its side and up point on the screen (x right, y down, z to us), 127 = 1 */
typedef struct{ int x,y,s; int R[9]; } Pose;
/* yaw: 0 comes at us, 256 flies to the right, 512 away. up: it climbs. bank: about its own length. 1024 = once round */
HF void p_set(Pose*p,int x,int y,int s,int yaw,int up,int bank){ int S=Q(yaw),C=Q(yaw+256),U=Q(up),V=Q(up+256),B=Q(bank),D=Q(bank+256); p->x=x; p->y=y; p->s=s; int f[3]={S*V/127,U,C*V/127}, u[3], *R=p->R; u[0]=(-S*U/127*D+C*B)/127; u[1]=V*D/127; u[2]=(-C*U/127*D-S*B)/127;
  for(int i=0;i<3;i++){ int j=i==2?0:i+1, k=i?i-1:2, g=i==1?-1:1; R[i]=g*f[i]; R[6+i]=g*u[i]; R[3+i]=g*(f[j]*u[k]-f[k]*u[j])/127; } }
HF void p_at(const Pose*p,int X,int Y,int Z,int*x,int*y){ const int*R=p->R; *x=p->x+(X*R[0]+Y*R[3]+Z*R[6]>>7)*p->s/48; *y=p->y+(X*R[1]+Y*R[4]+Z*R[7]>>7)*p->s/48; }
/* where the burners sit (forward -100): g -1, 1. kind 1 has one */
HF void p_nz(const Pose*p,int kind,int g,int*x,int*y){ p_at(p,-100,kind==1?0:g*(kind?10:15),kind==1?0:2,x,y); }
HF_ void s_set(Solid*S,u8*px,u8*zb,int W,const u8(*ct)[4],int flip){ S->px=px; S->zb=zb; S->W=W; S->H=60; S->ct=ct; S->flip=flip; S->sh=7; S->th=2; }
HF void p_draw(Solid*S,const Pose*p,const s8(*q)[3],int nv,const u8(*f)[5],int np){ const int*R=p->R; Pt*T=(Pt*)MODEL; S->T=T; S->v=q; for(int i=0;i<nv*2;i++){ int a=q[i>>1][0], b=q[i>>1][1], c=q[i>>1][2], x, y; if(i&1)b=-b; p_at(p,a,b,c,&x,&y); T[i].x=x; T[i].y=y; T[i].z=128+((a*R[2]+b*R[5]+c*R[8])*3>>9); }
  static const s8 L[3]={-51,-96,66}; int*l=&S->lx; for(int i=0;i<3;i++) l[i]=(R[i*3]*L[0]+R[i*3+1]*L[1]+R[i*3+2]*L[2])/127; s_mesh(S,f,np); }          /* the light: from above, a little left and in front */
HI const u8 t_ct[9][4]={{E4,E3,E3,0},{E5,E4,E3,0},{E3,E3,E2,0},{E2,E2,E1,0},{RED,RED,RED,3},{F0,AM,AMD,2},{WHT,E5,E4,0},{RED,RDD,RDD,3},{F2,F2,F2,3}};
HI const u8 f_ct[9][4]={{WHT,T1,T2,0},{WHT,T1,T2,0},{T1,T2,E5,0},{E2,E2,E1,0},{RED,RED,RDD,3},{F0,AM,AMD,2},{WHT,WHT,T1,0},{RED,RED,RDD,3},{F2,F2,F2,3}};          /* the flight of five: white, to stand out against sky and hills */
/* a jet of the alerts on the canvas, with a dark rim. lit: 0-16, its burners */
HF void c_jet(const Pose*p,int kind,int lit,int kick,int T){ static const s8(*const mv[3])[3]={j0_v,j1_v,j2_v}; static const u8(*const mp[3])[5]={j0_p,j1_p,j2_p}; static const u8 nv[3]={j0V,j1V,j2V}, np[3]={j0P,j1P,j2P}, er[3]={15,20,12};
  Solid S; s_set(&S,CV,CZ,CW,kind==1?f_ct:t_ct,1); s_wipe(CZ,CW*CH); p_draw(&S,p,mv[kind],nv[kind],mp[kind],np[kind]); if(p->s>(kind==1?50:60)) c_rim(0,CW);
  for(int g=-1;g<2&&lit;g+=2){ Rp r[5]; int x,y, n=(95+kick*7+(hs(T*2+g)>>4))*lit/16, w=er[kind]*p->s/64; p_nz(p,kind,g,&x,&y); for(int i=0;i<5;i++){ int a=n*(4-i)*p->s>>12; r[i].x=x-p->R[0]*a/127; r[i].y=y-p->R[1]*a/127; r[i].r=w*(6+i)/10; r[i].q=(4-i)*40; } if(p->s>30) c_rib(r,5,fire5,400,cuth); if(p->R[2]<-20){ if(w>24) c_light(x,y,w*2,w*2,lit*12,dmf,0); for(int i=0;i<4;i++) c_dot(x,y,w*(4-i)/4,F3-i); } else if(p->s<=30) cp(x>>4,y>>4,F1); if(kind==1)break; } }
