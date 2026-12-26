/* road_mountains.c: what moves in the mountains set. RL_MOUNTAINS: one case per thing that is LIVE in road_mountains.py */
/* three blades, 5 turns in 256 ticks. never thinner than the row that is drawn */
HF void rl_turbine(Road*r,int t){ u8 q[10]; for(int i=0;i<3;i++){ int a=t*20+i*341; rdline(q,rc_WHT,0,168,Q(a)*27>>5,168+(Q(a+256)*9>>4),1+r->v1-r->v0>>1); rdshapes(r,q); } }
/* the head hangs down to graze, then comes up: 3 times in 256 ticks. the list of the head is drawn as it stands when grazing, on rows moved by h */
HI const u8 rd_deer[]={S4(rc_TRKL,-70,64,-64,64,-42,108,-50,108),S4(rc_TRKL,-74,64,-68,64,-84,108,-92,108),S1(rc_WOOD,-77,58,19,13),S1(rc_BLK,-93,55,8,8),0};
HF void rl_deer(Road*r,int t){ u8 q[10]; int h=clampi(Q(t*12)*2+60,0,132); rdline(q,rc_WOOD,-27,125,-67,h+62,11); rdshapes(r,q); r->v0-=h; r->v1-=h; rdshapes(r,rd_deer); r->v0+=h; r->v1+=h; }
#define RL_MOUNTAINS case RD_WIND_TURBINE: rl_turbine(r,t); break; case RD_DEER: rl_deer(r,t); break;
