/* ------------------------------------------------------------------ the helicopters and the flight of five, and what the wingman and the dogfight got: the jets of those two are still the flat ones of 3.4, v_wing and v_dog in shark.c draw them over the picture made here.
   approved mockups of Dec 25, 2026. only with the extra memory */
#include "heli.h"
HI const u8 h_ct[2][7][4]={{{E4,STEEL,E3,0},{T2,E4,E3,0},{E3,E2,E1,0},{WHT,CY,CYD,2},{E1,INK,INK,1},{E5,T2,E3,0},{RED,RED,RDD,1}},{{SM4,LN1,HC13,0},{LW3,LW2,LN1,0},{LN1,HC13,HC13,0},{F1,AM,AMD,2},{E1,INK,INK,1},{E5,T2,E3,0},{RED,RED,RDD,1}}};
HI const u8 lampc[4]={SN3,HC11,HC3,F0}, beamc[5]={T1,HS0,HS0,STEEL,STEEL};
/* EX: 0 to the right, 1: attack helicopter. by night a searchlight sweeps the ground ahead, by day it throws a shadow. the attack helicopter fires at the ground, at the moments it always did */
HF void c_heli(World*w){ int u=w->eu, nt=w->night, fl=w->ex&1, ap=w->ex>>1&1, dr=fl?1:-1, x=(fl?u*12-608:3424-u*12)+8, y=360+Q(u*7)/4+48-(w->ex>>4)*16, sw=Q(u*6), lx, ly, X, Y; Pose p; p_set(&p,x,y,122+Q(u*8)*3/127,dr*(214-sw*20/127)&1023,-7-Q(u*11)*5/127,dr*(21+Q(u*8)*11/127)&1023);
  p_at(&p,44,0,-16,&lx,&ly); 
  Rp r[6]; if(nt){ int gx=lx+dr*(320+sw*3/2+Q(u*3+160)), dd=176+Q(u*7)*56/127, G=hzn(gx)+dd, rx=160+ab(gx-lx)/10; for(int i=0;i<6;i++){ r[i].x=lx+(gx-lx)*i/5; r[i].y=ly+(G-ly)*i/5; r[i].r=14+(rx-20)*i/5; r[i].q=i*45; } c_rib(r,6,beamc,210,cutn);
    c_light((gx*3+lx)/4,hzn(gx)-40,rx,110,110,0,10); c_pool(gx,dd,rx*3/2,64,150,0,0); c_pool(gx,dd,rx,48,300,lampc,0); }
  else { c_pool(x-dr*64,152,176,27,230,ink4,0); c_pool(x-dr*210,152,140,14,170,ink4,0); }
  int b=u&31, f3=(u>>5)%3, shot=ap&&f3==1, fla=shot&&b*2%4<3, mx, my; p_at(&p,62,0,-19,&mx,&my); if(ap&&(shot||(f3==2&&b<14))){ int tx=mx+dr*1024, ty=hzn(tx)+96, age=shot?b:b+32;
    for(int i=0;i<14;i++){ int z=(age*5-i*11)*27, v=(z-1024)/135, hx=tx+h1(i)-128, hd=96+(h1(i+40)-128)/5; if(z<0||v>10)continue; if(z<1024){ for(int j=0;j<4;j++){ int q=z-(3-j)*53; if(q<0)q=0; r[j].x=mx+dr*q; r[j].y=my+(ty-my)*q/1024-q*(1024-q)/11000; r[j].r=9; r[j].q=(3-j)*70; } c_rib(r,4,fire5,256,cutn); if(nt) c_pool(r[3].x,96,128,40,100,0,0); }
      else { c_pool(hx,hd,144,42,256-v*85,0,0); c_lamp(hx,hzn(hx)+hd-v*6,44+v*4,200-v*18,v<3?F0:STEEL,v<3?F2:nt?STEEL:HC21); } } }
  Solid S; s_set(&S,CV,CZ,CW,h_ct[ap],0); s_wipe(CZ,CW*CH); p_draw(&S,&p,ap?ha_v:hg_v,ap?haV:hgV,ap?ha_p:hg_p,ap?haP:hgP); c_rim(0,CW);
  p_at(&p,-99,4,20,&X,&Y); for(int i=0;i<3;i++) for(int r=20;r<41;r+=18) cp(X+Q(u*310+i*341)*r/127>>4,Y+Q(u*310+i*341+256)*r/127>>4,i?E4:T1);          /* tail rotor */
  int hx, hy; p_at(&p,0,0,32,&hx,&hy); for(int a=0;a<1024;a+=20){ p_at(&p,Q(a)*72/127,Q(a+256)*72/127,32,&X,&Y); c_line(hx,hy,X,Y,4,nt?E4:T2); } for(int k=4;k>=0;k--) for(int i=0;i<4;i++){ int a=u*187+i*256-k*13; p_at(&p,Q(a)*72/127,Q(a+256)*72/127,32,&X,&Y); c_line(hx,hy,X,Y,16-k*3,k>1?nt?E4:STEEL:nt?E5:E1); }
  if(fla){ c_lamp(mx+dr*16,my,60,nt?200:100,F0,F2); c_cross(mx+dr*16,my,1,2,F1); }
  if(u%14<3){ p_at(&p,-3,0,-18,&X,&Y); c_lamp(X,Y,56,nt?150:50,RED,RDD); } if(nt) c_lamp(lx,ly,44,230,WHT,HC3); }
/* the flight of five: small solid jets, three routines, out and back. they bank into every turn, white smoke hangs behind each. v: 1/4 picture. gives the angle it turns away with */
HF int f5(int md,int b,int k,int v,int*x,int*y){ static const s8 o[20]={0,0,-11,4,-11,-4,-22,8,-22,-8,0,-4,-11,0,-11,-8,0,6,-11,10}; const s8*p=(md==1?o+10:o)+k*2; int s=b, w=0, X=v*6-160+p[0]*24, h=p[1]*22; if(md==1){ if(b)h=-h; if(k>2){ s=!b; X-=b?0:912; } }
  else { w=b?240-v:v-336; if(!md) w+=b*56-(p[1]+8)*7; if(w>0) h+=md?w*w/16*p[1]*22/(p[1]>0?1500:720):w<80?-w*w/40:160-w*4; } *x=s?2944-X:X; *y=408+h-v/6; return s?-w-9999:w; }
HF void c_five(World*w){ int u=w->eu, md=w->ex%3, b=u>195, v=(b?u-196:u)*4, od[5]={3,4,1,2,0}, X, Y, x, y; if(md==1){ od[0]=4; od[1]=3; od[2]=0; od[3]=1; od[4]=2; }
  for(int k=0;k<5;k++){ Rp r[19]; int L=46+k*2; for(int i=0;i<19;i++){ int q=L*4*(18-i)/18, z=v-q-9; f5(md,b,k,z,&X,&Y); r[i].x=X; r[i].y=Y+48-(w->ex>>4)*16+(nz(z*2+k*70)-64)*q/420+q/12; r[i].r=8+q*21/(L*4); r[i].q=10+q*240/(L*4); } c_rib(r,19,air5,ends(u)*6,cutn); }
  for(int j=0;j<5;j++){ int k=od[j], W=f5(md,b,k,v,&x,&y), s=W<-5000; Pose p; y+=48-(w->ex>>4)*16; if(s)W=-W-9999; if(x<-224||x>3040||y<-144)continue; int a,c,d,e; f5(md,b,k,v+2,&a,&c); f5(md,b,k,v-2,&d,&e); a=ab(a-d); int q=clampi((e-c)*256/(a+!a),-128,360), dr=s?-1:1, pull=md!=1?clampi(W*18/4,0,256):64+(v>136&&v<376?Q((v-136)*2)*3/4:0);
    p_set(&p,x,y,54,dr*220&1023,q*163/(256+q*q/900),dr*(57+pull*155/256)&1023); c_jet(&p,1,10,0,w->t+k*3); } }
/* the wingman: where it is at moment u, how big and how far it leans. out: x, y (dots), size, roll */
HI const u8 w_nz[4]={3,0,2,3};          /* how far its burners are apart */
HF int wpos(int u,int ex,int*o){ int go=u>=300, v=u-300, x=u<40?200-u*2:go?120-v:120+(Q(u*9)*3>>7), y=go?24-v/2:24+(Q(u*7)*2>>7), ro=u<40?u*2-80:(Q(u*6)*30>>7)+BNK, q, p=clampi((u-150)*14,0,1024); if(ex&4){ q=ab(Q(p)); ro+=Q(p)*7/4; x+=(127-Q(p+256))/8; } else { q=Q(clampi((u-130)*5,0,512)); p=508-4*Q(p/2+256); if(p>1015)p=0; x+=(q*14-Q(p)*14)>>7; y+=(q*6+Q(p+256)*7>>7)-6; ro+=p; } o[0]=x; o[1]=y; o[2]=go?116-v*5/2:116; o[3]=ro; return q; }          /* gives back how far it lies over, 0-127 */
HF void c_wing(World*w){ int u=w->eu, v=u-300, o[4], nz_=w_nz[w->ex&3]; wpos(u,w->ex,o); if(o[2]<9)return; Rp r[18];
  if(v>=0){ int k=clampi(v*40+60,0,256)*clampi((43-v)*20,0,256)>>8, x=o[0]*16+8, y=o[1]*16+8, s=o[2]; k=k*(225+(h1(u)>>3))>>8; { int X=clampi(o[0],0,CW-1); c_light(x,CSK[X]*16+40,150+s*2,110,clampi(v*20-240,0,k)*(w->night?5:3)/6,0,2); }          /* the hills light up once it is far enough away to be over them */ if(w->night) c_pool(x,48+s,96+s*3,24+s/2,k*3/4,0,0);
    int al=clampi((44-v)*30,0,330); for(int g=-1;g<2;g+=2){ int n=0; for(int b=v>17?v-17:0;b<=v;b++,n++){ int z[4], q=v-b; wpos(300+b,w->ex,z); int d=g*nz_*z[2]*16/116; r[n].x=z[0]*16+8+d*Q(z[3]+256)/127; r[n].y=z[1]*16+8+q; r[n].r=(26*z[2]/116+4)*(48-q)/48; r[n].q=q*15; } c_rib(r,n,fire5,al,cutn); if(!nz_)break; } }
  else { int a=o[3]&1023; if(a>512)a=1024-a; if(a>120&&u>45) for(int g=-1;g<2;g+=2){ int n=0; for(int b=9;b>=0;b--,n++){ int z[4]; wpos(u-b,w->ex,z); int d=g*160*z[2]/116; r[n].x=z[0]*16+8+(d*Q(z[3]+256)-48*Q(z[3]))/127; r[n].y=z[1]*16+8+(d*Q(z[3])+48*Q(z[3]+256))/127; r[n].r=9; r[n].q=b*28; } c_rib(r,n,air5,220,cutn); } } }
/* the dogfight by day: hot trails, tracers from the nose of the second one, flares in pairs that light hills and ground */
HF int d_x(int v,int b){ return b?3304-v*112/5:v*20-408; }
HF int d_y5(int v){ return 408+Q(v*8)*96/127; }
HF void c_dog(World*w){ static const u8 fs[5]={F1,F2,E5,E4,STEEL}; int u=w->eu; Rp r[24]; for(int b=0;b<2;b++){ int v0=u-b*192, g=b?-1:1;
  for(int j=0;j<8;j++){ int q=v0-58-(j>>1)*8-(j&1), s=j&1?1:-1, n=0, V=v0-q; if(q<0||q>44)continue; int X=d_x(V,b)+8, Y=d_y5(V)+32+s*19, fd=q>30?(44-q)*18:256, x, y;
    for(int z=q>22?q-22:0;z<=q;z+=2,n++){ int a=q-z; x=X+g*96*z/(z+6)+s*z*7/2; y=Y+z*z/5+z; r[n].x=x+Q(z*98+j*163)*a/254; r[n].y=y-a; r[n].r=10+a; r[n].q=a*11; } c_rib(r,n,fs,fd*7/8,cuth);
    if(q<34){ int f=(160+nz(w->t*37+j*80))*fd>>8; x=X+g*96*q/(q+6)+s*q*7/2; y=Y+q*q/5+q; c_lamp(x,y,70,f*3/4,F0,F2); c_dot(x,y,f*28>>8,F1); cp(x>>4,y>>4,WHT); if((w->t*2+j)%3==0) c_cross(x,y,2,4,F0); } }
  for(int k=0;k<2;k++){ int v=v0-k*28, x=d_x(v,b), n=0; if(v<0||x<-800||x>3560)continue; for(int q=v>22?22:v;q>=0;q-=2,n++){ r[n].x=d_x(v-q,b)+8; r[n].y=d_y5(v-q)+8; r[n].r=22-q/4; r[n].q=q*11; } c_rib(r,n,fire5,250,cuth);
    int a=Q(v*8+256)*90/127*g; if(ab(a)>40) for(int s=-1;s<2;s+=2){ n=0; for(int q=v>10?10:v;q>=0;q-=2,n++){ int e=Q((v-q)*8+256)*90/127*g; r[n].x=d_x(v-q,b)+8+s*Q(e+256)*140/127; r[n].y=d_y5(v-q)+8+s*Q(e)*140/127; r[n].r=9; r[n].q=q*23; } c_rib(r,n,air5,220,cutn); }
    if(k){ int q=v+28, len=ab(d_x(q,b)-x)-240, dy=d_y5(q)-d_y5(v), bt=v&31;          /* the guns: from its nose straight at the other one, and the hits */
#define AT(z) x+8+g*((z)+100), d_y5(v)+8+dy*((z)+100)/(len+240)
      for(int i=0;i<6;i++){ int z=bt*120-i*170; if(z<0)continue; if(z>len){ if(z<len+240&&bt<26) c_lamp(AT(len+(i&1)*48),60,256,WHT,F1), c_cross(AT(len+(i&1)*48),1,3,F0); continue; } int e=z>110?z-110:0; c_line(AT(e),AT(z),16,F1); c_line(AT((e+z)/2),AT(z),16,WHT); }
      if(bt<10&&bt&1) c_lamp(AT(0),60,256,WHT,F1); } } } }
