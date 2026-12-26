/* ------------------------------------------------------------------ the jet of an alert turns away and back, 16 steps each way, one a picture. approved mockup of Dec 25, 2026.
   in the extra flash, and it works only with the extra memory: without either, scene() draws the turn it had before (v233). none of it decides anything: TURN, AWAY and the word do not know of it */
#include "jetturn.h"
#define JT ((volatile u8*)BIGA)          /* kept from picture to picture. 0 the step shown, 0 nose on to 16 tail on. 1 pictures since this turn away began. 2 how far the way back has made it smaller, 0-4. 3 flares fall in this turn. 4 the extra flash was checked */
#define ITEMS ((Item*)(BIGA+16))
#define ITEMN 420
#define TX 68                            /* nothing of the turn is drawn from this column on: the scope begins there */
#define BACK 16                          /* of 64: how much smaller the jet is half way back. a quarter looked best */
typedef struct{ s8 y0,y1; u8 kind,c; s16 x,y; u16 r; s16 a; } Item;          /* kind 0 a disc, 1 a soft disc (a: 0-256), 2 a dot, 3 a dot through the dither. x, y, r in 1/16 px */
typedef struct{ Item*p; int mid,n; } List;
_Static_assert(BIGA+16+ITEMN*sizeof(Item)<=MODEL,"the list does not fit");
HF void t_put(List*l,int kind,int x,int y,int r,int c,int a){ if(l->n>=ITEMN)return; int y0=(y-r+7)>>4, y1=(y+r-8)>>4; if(kind>1||y1<y0) y0=y1=y>>4; if(y1<0||y0>59||x+r<0||x-r>TX*16)return; Item*i=l->p+l->n++; i->y0=y0<0?0:y0; i->y1=y1>59?59:y1; i->kind=kind; i->c=c; i->x=x; i->y=y; i->r=r; i->a=a; }
HQ void t_row(const Item*i,int n,int y){ for(;n>0;n--,i++){ if(y<i->y0||y>i->y1)continue; int X=i->x>>4; if(i->kind>1){ if((unsigned)X<TX&&(i->kind==2||by(X,y)<i->a)) LINE[X]=i->c; continue; }
    int r=i->r, d=y*16+8-i->y, rr=r*r, v=rr-d*d; if(v<=0){ if((unsigned)X<TX&&i->kind==0)LINE[X]=i->c; continue; } int a=(i->x-r+7)>>4, b=(i->x+r-8)>>4; if(a<0)a=0; if(b>=TX)b=TX-1;
    if(i->kind==0){ int f=0; for(int x=a;x<=b;x++){ int e=x*16+8-i->x; if(e*e<=v){ LINE[x]=i->c; f=1; } } if(!f&&(unsigned)X<TX) LINE[X]=i->c; }
    else { int k=i->a*16; for(int x=a;x<=b;x++){ int e=x*16+8-i->x, q=v-e*e; if(q>0&&by(x,y)*rr<(q*k>>8)) LINE[x]=i->c; } } } }
/* the jet at one step, turned with the world: a solid model in a little picture of TW x 60 dots. m: where forward, to the side and up point on the screen (x right, y down, z to us), 127 = 1 */
#define TW 72
HF void t_pose(Pose*p,int v,int cx,int cy,int s,int roll){ const s8*m=jtm[v]; int co=Q(roll+256), si=Q(roll); p->x=cx*16+8; p->y=cy*16+8; p->s=s; for(int i=0;i<9;i+=3){ int x=m[i], y=m[i+1]; p->R[i]=x*co-y*si>>7; p->R[i+1]=x*si+y*co>>7; p->R[i+2]=m[i+2]; } }
HF_ void t_solid(int kind,const Pose*p,int tint){ static const s8(*const mv[3])[3]={j0_v,j1_v,j2_v}; static const u8(*const mp[3])[5]={j0_p,j1_p,j2_p}; static const u8 nv[3]={j0V,j1V,j2V}, np[3]={j0P,j1P,j2P};
  Solid S; s_set(&S,PICT(0),ZB,TW,t_ct,1);
  u8 one[9][4]; if(tint){ for(int i=0;i<9;i++){ one[i][0]=one[i][1]=one[i][2]=tint; one[i][3]=0; } S.ct=(const u8(*)[4])one; }
  s_wipe(ZB,TW*60); s_wipe(PICT(0),TW*60); p_draw(&S,p,mv[kind],nv[kind],mp[kind],np[kind]); }
/* a row of that picture, with a dark rim round it */
HQ_ void t_jet(int y){ const u8*p=PICT(0)+y*TW, *u=y?p-TW:0, *d=y<59?p+TW:0; for(int x=0;x<TX;x++){ int c=p[x]; if(c) LINE[x]=c; else if((x&&p[x-1])||p[x+1]||(u&&u[x])||(d&&d[x])) LINE[x]=INK; } }
/* by step: how far round it is (sine, 64), how far the burners are lit (16) */
HI const s8 t_sin[17]={0,0,3,13,28,45,58,64,61,50,35,20,10,6,3,1,0}, t_lit[17]={0,0,0,0,2,6,10,14,16,16,16,16,16,16,16,16,16};
/* flares: when each pair falls. sideways and down speed, 1/16 px a picture. how hard it is pulled down. how far it has got after n pictures, slowing down, 64 = one picture at full speed */
HI const u8 t_t0[4]={0,2,4,6}; HI const s8 t_vx[8]={54,-55,46,-47,42,-43,36,-35}, t_vy[8]={-20,-20,-15,-15,-7,-7,-1,-1}; HI const u16 t_e[23]={0,60,113,160,201,238,270,299,324,346,365,383,398,411,423,433,443,451,458,464,470,475,480};
HF void t_flares(List*l,int t,int cx,int cy,int s,int front){ for(int i=0;i<8;i++){ int q=t-t_t0[i>>1]-1, g=i&1?-3:3; if(q<=0||q>20)continue;
    #define FX(a) ((cx+g)*16+8+t_vx[i]*(int)t_e[a]/64*s/230)
    #define FY(a) ((cy+3)*16+8+(t_vy[i]*(int)t_e[a]/64+(a)*(a)*(26-3*(i>>1))/16)*s/230)
    if(!front){ int a=q>13?q-13:0; for(;a<q;a++){ int age=q-a, w=(13-age)*13*(q>14?20-q:6)/6; t_put(l,1,FX(a)+(Q(age*179+i*163)*age>>7),FY(a)-age*8/5,11+age*2,age<2?AM:age<6?E5:E4,w<<0); } }
    else if(q<15){ int x=FX(q), y=FY(q), b=q>9?15-q:6, f=48+hs(t*9+i)/8; t_put(l,1,x,y,56*f/64*b/6+16,F2,218*b/6); t_put(l,1,x,y,32*f/64*b/6+11,F1,256*b/6); for(int k=0;k<(q<9?4:1);k++) t_put(l,2,x+(k&1)*16,y+(k>>1)*16,0,WHT,0);
      if(q<7&&(t*2+i)%3==0) for(int k=2;k<4;k++) for(int e=0;e<4;e++) t_put(l,2,x+(e&1?0:e?k*16:-k*16),y+(e&1?e>1?k*16:-k*16:0),0,F1,0); } } }
/* a burner: a flame with bright rings behind each engine, a hot disc and its glow when we look into it. k: 0-16 how far it is lit. kick: 0-10, the surge as it lights */
HF void t_burn(List*l,int kind,const Pose*p,int k,int T,int kick){ static const u8 er[3]={15,20,12}; int s=p->s, dx=-p->R[0], dy=-p->R[1], face=-p->R[2], len=ab(dx)+ab(dy)/2;
  for(int g=0;g<(kind==1?1:2);g++){ int x, y; p_nz(p,kind,g*2-1,&x,&y); int ln=(95+7*kick+(hs(T*2+g)>>4))*s/1024*k, R=er[kind]*s/64, n=(ln>>4)+1, m=n*len/110+2;          /* ln, R: 1/16 px */
    if(m>n)m=n; for(int i=m;i>=0;i--){ int q=ln*i/m, t=i*64/m, r=R*(67-t*3/4)/64; r+=r*Q(q*15-T*147)/720; if(i&&ln*len<127*20)continue; t_put(l,0,x+q*dx/127,y+q*dy/127,r<9?9:r,t<12?F0:t<27?F1:t<46?F2:F3,0); }
    if(face>12){ int r=R+R*kick/28; if(r<18)r=18; t_put(l,1,x,y,r*2+32,F3,190*k/16*face/127); for(int j=0;j<4;j++) t_put(l,0,x,y,r*(4-j)/4,F3-j,0); } } }
/* once per picture. gives back the jet to draw, or 0 for one of the theme's own (step 0 and 16). lists: before the jet, after it */
HF int t_step(int out,int live,int cd,int demo,int tn){ volatile u8*q=JT; int v=q[0], a=q[1], w=q[2]; if(demo){ if(tn>16)tn=16; if(tn&&!v){ a=0; q[3]=live; } v=tn; if(a<255)a++; } else { if(out){ if(!v){ a=0; q[3]=live&&!cd; } if(v<16)v++; if(w)w--; } else { if(v)v--; if(w<4)w++; } if(a<255)a++; } q[0]=v; q[1]=a; q[2]=w; return v; }
HF_ int t_size(int v,int s){ int k=t_sin[v]; s=s*(320-k)/320; return s*(1024-k*BACK*JT[2]/16)/1024; }          /* side on it is a fifth smaller, on the way back a quarter more */
HF_ void t_draw(List*l,int kind,int v,int out,int cx,int cy,int s,int roll,int live,int tint,int T){ int t=JT[1], k=t_sin[v], fl=live&&JT[3]&&t<32; Pose p; l->p=ITEMS; l->n=0; s=t_size(v,s); int X=cx+k*s*4/(64*230), Y=cy-k*3/64; t_pose(&p,v,X,Y,s,roll);
  if(fl){ t_flares(l,t,cx,cy,s,0); if(v<10&&out) t_flares(l,t,cx,cy,s,1); }
  if(v>3&&v<12) for(int g=0;g<2;g++){ int px=0,py=0,m=out?v-3:12-v; if(m>7)m=7; for(int b=0;b<=m;b++){ int u=out?v-b:v+b; Pose q; int x, y; t_pose(&q,u,cx,cy,s,roll); q.x+=t_sin[u]*s*16/(64*230)*7; q.y-=t_sin[u]*3/4; p_at(&q,-41,g?-84:84,0,&x,&y); if(b) for(int i=0;i<4;i++) t_put(l,3,px+(x-px)*i/4,py+(y-py)*i/4,0,b<3?E5:E4,18-(b*4+i)*16/28); px=x; py=y; } }
  int lit=live?t_lit[v]:0, kick=out&&t>4&&t<15?10-ab(t*2-19):0, back=p.R[2]<0; if(lit&&!back) t_burn(l,kind,&p,lit,T,kick); l->mid=l->n;
  if(v&&v<16) t_solid(kind,&p,tint);
  if(lit&&back) t_burn(l,kind,&p,lit,T,kick); if(fl&&(v>9||!out)) t_flares(l,t,cx,cy,s,1); }
