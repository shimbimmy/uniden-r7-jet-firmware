/* ------------------------------------------------------------------ the canvas: visitors of build 235 on. once per picture a visitor is drawn, whole, into a picture of its own in the extra memory (colour numbers, 0 is see-through); the rows then lay it over the world.
   so it may draw in any order, look at what it drew, and use a depth buffer. only where the extra memory passed its test: without it cv_draw() says no and the visitors of before (shark.c, nv_hole.c) come, or none (pick()). in the extra flash.
   an alert has nothing to clean up: nothing here is kept from one picture to the next.
   places in 1/16 dot, the middle of dot n is n*16+8. ground: see Cam */
#include "nv_solid.c"
_Static_assert(CW*CH*3+CW*4<=BIGE-0x20008000u,"the canvas does not fit");
void c_light(int cx,int cy,int rx,int ry,int k,const u8*c,int m); void c_rim(int x0,int x1); void c_bend(int u,int cx,int cy,int R,int d0,int ro,int ho); void c_puff(int cx,int cy,int r,int k); void c_smoke(int hi,int mid,int lo,int u,int gain,int below); void c_under(const Cam*m,int wd,const u8*g,int beam); void c_mirror(int u);          /* hot.c */
HQ void cp(int x,int y,int c){ if((unsigned)x<CW&&(unsigned)y<CH) CV[y*CW+x]=c; }
/* a dot of a solid thing: c_rim() goes round it */
HF void cs(int x,int y,int c){ if((unsigned)x<CW&&(unsigned)y<CH){ CV[y*CW+x]=c; CZ[y*CW+x]=1; } }
HQ void cm(int x,int y,int k,int c){ if((unsigned)x<CW&&(unsigned)y<CH&&by(x,y)<k) CV[y*CW+x]=c; }          /* through the dither, k 0-16 */
HF int nz(int a){ return noise[a&255]+64; }          /* 0-127, smooth */
HF int h1(int a){ return hs(a*7+3); }
/* where light may fall. m: 0 anywhere, 1 the ground, 2 what stands on the horizon, 3 the sky, 4 the ground and what stands on it, 5 anywhere */
/* strength v (256 = 1) of a light of four colours at one dot, stepped through the dither: 0 nothing, 1-4 */
/* soft light, an oval. k 0-256: how strong. c: four colours from faint to bright, drawn as they are; or 0: light that falls on what is there, m then is the mask and 8 times the tint (0 fire, 1 blue, 2 green, 3 red).
   such a dot is kept as LT + tint*4 + 0-3, and cv_row() looks up what the dot under it becomes, so the road's lines and the shapes of the hills stay */
#define SKYDN 238           /* the sky one step darker, one step lighter */
#define SKYUP 239
_Static_assert(PALN<=SKYDN,"the palette runs into the light");
#define MODEL 0x20003400u          /* the corners of the solid model being drawn, 2 KB. home has its stack above it (it goes down to 0x20004690), alerts keep their list below it (nv_turn.c) */
/* a lamp: a hot dot and its halo */
HF void c_lamp(int x,int y,int r,int k,int c1,int c2){ int X=x>>4,Y=y>>4; for(int j=-5;j<6;j++) for(int i=-5;i<6;i++){ int a=(X+i)*16+8-x, b=((Y+j)*16+8-y)*5/4, e=a*a+b*b; if(e<r*r) cm(X+i,Y+j,(16-e*16/(r*r))*k>>8,c2); } cp(X,Y,c1); }
/* a filled round, r: 1/16 dot */
HF void c_dot(int x,int y,int r,int c){ for(int j=y-r>>4;j<=y+r>>4;j++) for(int i=x-r>>4;i<=x+r>>4;i++){ int a=i*16+8-x, b=j*16+8-y; if(a*a+b*b<=r*r) cp(i,j,c); } }
/* a line of single dots, k: dither */
HF void c_line(int x0,int y0,int x1,int y1,int k,int c){ int dx=x1-x0, dy=y1-y0, n=(ab(dx)>ab(dy)?ab(dx):ab(dy))+15>>4; if(n>300)return; if(!n)n=1; for(int i=0;i<=n;i++) cm(x0+dx*i/n>>4,y0+dy*i/n>>4,k,c); }
/* a filled round, for bodies made of rounds: lit from the back (nx, ny: which way its back is, 127), t: four tones from the back to the belly */
HQ void c_ball(int cx,int cy,int r,int nx,int ny,const u8*t){ look(); int x0=cx-r>>4,x1=cx+r>>4,y0=cy-r>>4,y1=cy+r>>4; for(int y=y0;y<=y1;y++) for(int x=x0;x<=x1;x++){ int a=x*16+8-cx, b=y*16+8-cy; if(a*a+b*b>r*r+40)continue; int v=(a*nx+b*ny)/(r+1); cs(x,y,t[v>57?0:v>-32?1:v>-76?2:3]); } }
/* a dark rim round all that has been drawn as a solid since the last wipe */
/* smoke: rounds melt into one cloud, then it is drawn in up to three tones, the lightest where it catches the light from the upper left */
HF void c_nosmoke(void){ s_wipe(CD,CW*CH); }
/* ---- things on the road, seen with the eye that sees the green grid, 82 car units above it. x: where the thing stands, 1/16 dot. dy: how far below the horizon, 1/256 dot. s, c: which way it points */
HF void c_cam(Cam*m,World*w,int x,int dy,int s,int c){ m->x=x; m->s=s; m->c=c; m->Z=FOC*EYE*4096/dy; m->h0=w->hy+128; m->tr=w->tr; }
__attribute__((section(".high.t"),minsize,noinline)) int c_pt(const Cam*m,int X,int Y,int Z,Pt*p){ int xr=(X*m->c-Y*m->s)>>3, yr=(X*m->s+Y*m->c)>>3, D=m->Z+yr; if(D<1500)D=1500; int k=(FOC<<20)/D, x=1408+(m->x-1408)*m->Z/D+(xr*k>>16); p->x=x; p->y=(m->h0>>4)+((x-1408)*m->tr>>8)+((EYE-Z)*16*k>>16); p->z=128-(yr*7>>7); return k; }          /* gives back the scale, 65536: a dot a unit */
/* its shadow, and by night the glow under it (g: three colours, dark to bright) and the light of its headlamps (beam) */
/* a wheel standing at X, Y (Y: its outer face, signed), R big. st: steered (1024 to a turn), ph: turned this far, hot: the brakes glow. thick: how wide the tyre is when seen from the front */
HQ void c_wheel(const Cam*m,int X,int Y,int R,int st,int ph,int hot,int band,int bias){ look(); Pt p; int k=c_pt(m,X,Y,R-1,&p), a0=(m->c*Q(256+st)-m->s*Q(st))>>7, sl=(m->s*Q(256+st)+m->c*Q(st))>>7, h=ab(a0), z=p.z+bias, iv=(1<<24)/k, n=(k*(R+4)>>16)+1, RR=R*R, cs=Q(ph+256), sn=Q(ph); if(a0<0)sl=-sl; if(h<36)h=36; int ih=iv*127/h;
  for(int j=-n;j<=n;j++) for(int i=-n;i<=n;i++){ int x=(p.x>>4)+i, y=(p.y>>4)+j; if((unsigned)x>=CW||(unsigned)y>=CH)continue; int o=y*CW+x, a=(x*16+8-p.x)*ih>>12, b=((p.y-y*16-8)*iv>>12)-(a*sl*27>>15), e=a*a+b*b; if(e>RR){ if(e<RR+190&&b>-4&&CZ[o]&&z>=CZ[o]&&bias<20) CV[o]=INK; continue; } if(z<CZ[o])continue; CZ[o]=z>255?255:z;
    int c=E1, f=e*441/RR; if(f<235){ c=RM0; int u=ab(a*cs+b*sn>>7), v=ab(b*cs-a*sn>>7); if(f<165&&f>14&&u>3&&v>3) c=hot&&f<130?F2:INK; } else if(band&&f>300&&f<390) c=band; CV[o]=c; } }
/* the corners of a model on the road. the two small models of nv_mesh.h and those of solids.h */
HF_ void c_turn(const Cam*m,Pt*T,const s8(*v)[3],int n,int pit,int rol){ for(int i=0;i<n*2;i++){ int X=v[i>>1][0], Y=v[i>>1][1], Z=v[i>>1][2]; if(i&1)Y=-Y; c_pt(m,X,Y,Z+(X*pit+Y*rol>>8),T+i); } }
HF_ void c_solid(const Cam*m,const Pt*T,const s8(*v)[3],const u8(*f)[5],int n,const u8(*ct)[4],int sh){ Solid S={CV,CZ,CW,CH,(Pt*)T,v,0,0,0,ct,0,sh,3}; S.lx=(-44*m->c-38*m->s)/127; S.ly=(44*m->s-38*m->c)/127; S.lz=112; s_mesh(&S,f,n); }
/* the car in the wet road: mirrored, column by column, from its lowest dot. by night, under the car, over all else */


#include "nv_line.c"
#include "nv_cars.c"
#include "nv_saucer.c"
#include "nv_big.c"
#include "nv_dragon.c"
#include "nv_lens.c"
#include "nv_heaven.c"
#include "nv_fly.c"
#include "nv_train.c"
#include "nv_ride.c"
int ss(int v);
#include "nv_film.c"
/* the visitors drawn this way, by number */
#ifdef LITE          /* a look at the newest ones only, while the whole does not fit */
#define OLD_(a)
#else
#define OLD_(a) a,
#endif
HF_ int cv_draw(World*w){ static void(*const f[])(World*)={OLD_(c_race)OLD_(c_f1)OLD_(c_chase)OLD_(c_ufo)c_back,OLD_(c_rocket)OLD_(c_twist)OLD_(c_dragon)OLD_(c_hole)c_star,c_ball5,c_wing,c_heli,c_five,c_comet,c_dog,c_shower,c_bow,c_train,c_liner}; static const u8 n[]={OLD_(30)OLD_(27)OLD_(26)OLD_(7)23,OLD_(16)OLD_(28)OLD_(19)OLD_(HOLE)1,5,6,8,11,14,64|14,17,64|17,24,3}; int e0=w->ev, k=0, e=e0; if((e==14||e==17)&&!w->night)e|=64; while(n[k]!=e) if(++k==sizeof n)return 0; if(!bigok()||(w->ev==19&&!w->night))return 0; s_wipe(CV,CW*CH); for(int x=0;x<CW;x++){ int h=w->hy+(x-88)*w->tr>>8; CHZ[x]=h; CSK[x]=h-skyline(w,x); }
  if(w->first>1) f[k](w); else { guard(w,(void(*)(void*))f[k]); w->ev=e0; } return 1; }
/* what light makes of a dot. tint, what lies there (0 bare ground, 1 a line of the grid, 2 something dark, 3 something bright), how much light */
HI const u8 lit[4][4][4]={{{LW0,LW1,AMD,CITY},{LW2,LW3,Q3,F1},{LW4,SM5,CITY,SN4},{SN2,SN1,SN4,HC3}},{{T4,LC1,CYD,SM1},{CE3,CE0,HB3,WA2},{T3,SM1,B1,HB3},{HS0,B1,WA2,HB4}},{{G4,LN1,G3,G2},{G2,G1,U0,U0},{LN1,SM4,G2,G1},{G2,G1,U0,HC18}},{{F5,CARG2,GD2,GD1},{SM5,SD1,GD1,PNK},{SM3,GD2,GD1,PNK},{SM5,GD1,PNK,T1}}};
HQ void cv_row(World*w,int y){ const u32*p=(const u32*)(CV+y*CW); u32*l=(u32*)LINE; const u16*P=w->bg?w->P:DYN; for(int i=0;i<CW/4;i++){ u32 v=p[i]; if(!v)continue; u8*q=(u8*)(l+i); for(int j=0;j<4;j++,v>>=8){ int c=(u8)v; if(!c)continue; if(c>=SKYDN){ if(c<LT){ int b=q[j]+(c==SKYDN?-1:1); if(q[j]<9&&(unsigned)b<9) q[j]=b; continue; } int b=q[j], k=b==10||b==11?1:b==9||b==12?0:((b<42?P[b]:pal[b])>>5&63)>15?3:2; c=lit[c-LT>>2][k][c&3]; } q[j]=c; } } }
