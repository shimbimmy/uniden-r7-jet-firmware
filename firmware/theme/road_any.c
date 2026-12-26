/* road_any.c: what moves in the any set. RL_ANY: one case per thing that is LIVE in road_any.py */
/* the bowl of the radar dish, once round in 128 ticks: drawn full wide, squeezed by turning. front: white with the red feed on its arm, which swings from one side to the other. back: a rib and the hub */
HI const u8 rl_front[]={ S1(rc_STLL,0,158,120,74), S1(rc_WHT,0,158,101,62), S1(rc_ROCKL,0,154,72,43), 0, S4(rc_STL,-72,196,-72,186,66,157,66,169), S4(rc_RED,56,164,66,155,76,164,66,173), 0 },
  rl_back[]={ S1(rc_STL,0,158,120,74), S2(rc_STLL,-96,154,96,162), S2(rc_STLL,-6,96,6,221), S1(rc_ROCK,0,144,24,17), 0 };
HF void rl_dish(Road*r,int t){ int s=Q(t*8+256), h=r->hw; r->hw=h*((s<0?-s:s)+20)/160; if(Q(t*8)<0) rdshapes(r,rl_back); else { rdshapes(r,rl_front); if(s<0) r->hw=-r->hw; rdshapes(r,rl_front+16); } r->hw=h; }
#define RL_ANY case RD_RADAR_DISH: rl_dish(r,t); break;
