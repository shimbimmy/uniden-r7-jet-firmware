/* road_neon.c: what moves in the neon set. RL_NEON: one case per thing that is LIVE in road_neon.py */
/* a sine of size k */
HF int rl_q(int a,int k){ return Q(a)*k>>7; }
/* one box or ellipse */
HF void rl_one(Road*r,int c,int x0,int y0,int x1,int y1){ u8 b[]={c,x0,y0,x1,y1,0}; rdshapes(r,b); }
/* a fixed shape list, e higher (240ths) */
HF void rl_up(Road*r,const u8*q,int e){ r->v0-=e; r->v1-=e; rdshapes(r,q); r->v0+=e; r->v1+=e; }
/* three programmes, 2 s each: rings, bars, a turning diamond. then the scan line */
HF void rl_holo(Road*r,int t){ u8 b[10]; int k=t*6, p=k&255; k=(k>>8)%3;
  for(int i=0;i<6;i++){ int h=Q(t*20+i*147); if(h<0)h=-h;
    if(k==1) rl_one(r,2<<5|rc_NEO3,i*34-95,101,i*34-75,139+(h*5>>3));
    if(!k&&i<4){ int R=(p*3>>4)+48-(i>>1)*48-(i&1)*10; if(R>0) rl_one(r,1<<5|(i&1?rc_OBS:rc_NEO1),0,161,R*5/8,R*3/4); }
    if(k==2&&i<4){ int a=t*16+i*256, x=rl_q(a+256,60), y=161+rl_q(a,24), u=rl_q(a+512,60), z=161+rl_q(a+256,24), top=r->v0>=y, e=top?221:101, p0=x*(e-r->v0)/(e-y), p1=x*(e-r->v1)/(e-y);
      if(r->v1>101&&r->v0<221&&p0*x>=0&&p1*x>=0) rdput(r,(p0<p1?p0-2:p1-2)*r->hw/120,(p0<p1?p1+2:p0+2)*r->hw/120,rc_NEO2); if(r->v1>133&&r->v0<189){ rdline(b,rc_NEO2,x,y,u,z,3); rdshapes(r,b); } } }
  p=86+(p*9>>4); rl_one(r,2<<5|rc_NEO2,-106,p,106,p+1); }
/* two of the six rings are pink, they run up */
HF void rl_pylon(Road*r,int t){ for(int i=0;i<6;i++){ int y=24+i*34, w=75-i*6; rl_one(r,(i*256+17152-t*66>>8)%6<2?2<<5|rc_NEO1:2<<5|rc_NEO2,-w,y,w,y+11); } }
/* the car, waiting in the air */
HF_ void rl_charge(Road*r,int t){ static const u8 HI_ q[]={ S4(rc_NEO1,-109,36,-14,36,-6,60,-114,60), S4(rc_NEO1,-114,60,-6,60,-47,103,-78,103), S4(rc_GLS,-50,77,-50,98,-77,98,-89,74), S2(rc_NEO2,-103,24,-20,32), 0 }; rl_up(r,q,rl_q(t*32,4)); }
/* all of the drone goes up and down. the wide rotors only in every second picture */
HF_ void rl_drone(Road*r,int t){ static const u8 HI_ q[]={ S2(rc_STLL,-106,190,-38,194), S2(rc_STLL,38,190,106,194), S2(rc_STLL,-94,190,-50,194), S2(rc_STLL,50,190,94,194), S2(rc_STL,-72,176,72,183), S4(rc_WHT,-34,173,-19,185,19,185,34,173), S4(rc_WHT,-34,173,-24,161,24,161,34,173), S1(rc_NEO1,0,170,12,8), S2(rc_YEL,-22,125,22,156), S2(rc_TRK,-5,125,5,156), 0 };
  rl_up(r,q+(t&1)*10,rl_q(t*28,12)); }
/* the robot looks left and right and waves */
HF void rl_robot(Road*r,int t){ u8 b[19]; int e=rl_q(t*16,17), a=179+rl_q(t*44,57), x=61+rl_q(a+256,52), y=149+rl_q(a,58); rl_one(r,2<<5|rc_NEO2,e-11,192,e+11,209); rdline(rdline(b,rc_STLL,61,154,x,y,7),rc_NEO1,x,y,x+rl_q(a+305,44),y+rl_q(a+49,40),5); rdshapes(r,b); }
#define RL_NEON case RD_HOLO_BILLBOARD: rl_holo(r,t); break; case RD_PYLON: rl_pylon(r,t); break; case RD_CHARGING_STATION: rl_charge(r,t); break; case RD_CARGO_DRONE: rl_drone(r,t); break; case RD_ROAD_ROBOT: rl_robot(r,t); break;
