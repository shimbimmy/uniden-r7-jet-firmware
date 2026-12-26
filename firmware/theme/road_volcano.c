/* road_volcano.c: what moves in the volcano set. RL_VOLCANO: one case per thing that is LIVE in road_volcano.py */
/* the vent's steam: 6 puffs rise in 2 seconds, grow and drift off. or the lava pool: two plates of crust and a bright spot drift, a bubble (the last) swells and bursts */
HF void rl_hot(Road*r,int t,int pool){ u8 b[31],*q=b; for(int i=pool?4:6;i--;q+=5){ int k=t*6+i*43&255, c=k<90?rc_WHT:i&1?rc_ROCKL:rc_STLL, x=(Q(k*4+i*160)>>3)+(k*k>>11), y=54+(k*25>>5), w=16+(k*41>>8), h=w*5>>3;
    if(pool){ k=t&31; c=i>1?rc_CRUST:rc_LAVB; x=i?Q(t*4+i*400)>>1:-27; y=i?101+(Q(t*8+i*300)>>2):108+k; w=i>1?24:14; h=i?20:12+k; if(!i&&k>25) c=rc_LAVA; }
    q[0]=1<<5|c; q[1]=x; q[2]=y; q[3]=w; q[4]=h; } *q=0; rdshapes(r,b); }
#define RL_VOLCANO case RD_STEAM_VENT: case RD_LAVA_POOL: rl_hot(r,t,o->id==RD_LAVA_POOL); break;
