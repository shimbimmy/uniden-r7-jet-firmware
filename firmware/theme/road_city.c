/* road_city.c: what moves in the city set. RL_CITY: one case per thing that is LIVE in road_city.py */
/* the crane's load, up and down on its cable */
HF_ void rl_crane(Road*r,int t){ int h=101+Q(t*4)*3/16, w=r->hw; if(r->v0>=212||r->v1<=h-11)return; if(r->v0>=h) rdput(r,-77*w/120,-75*w/120,rc_STL); else rdput(r,-88*w/120,-64*w/120,rc_ROCKL); }
/* the faces of the sign and the billboard shine back in the headlights: again in the colours of the day, at any hour. all but the first two shapes, their legs */
HF_ void rl_face(Road*r,int id){ const u8*A=r->A,*B=r->B; r->A=r->B=rd_col[0]; rdshapes(r,rd_sh+rd_ob[id].at+10); r->A=A; r->B=B; }
#define RL_CITY case RD_CRANE: rl_crane(r,t); break; case RD_BILLBOARD: case RD_HIGHWAY_SIGN: rl_face(r,o->id); break;
