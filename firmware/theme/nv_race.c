/* ------------------------------------------------------------------ street race: where its cars are. nv_cars.c draws them. about 6 seconds, then the road is empty
   ex&1: 0 two cars in, one hard flick, out. 1 one car, one donut on its way through.  (ex>>1)%3: which pair.  ex>>3&1: which of the two spins.
   by night: glow under the cars, headlights, tinted smoke. BY DAY: NO GLOW, no headlights, only a shadow, plain smoke. the race before build 235: git, tag v233 */
/* where a car is at moment u: q: x, y (1/16 px), s, c, d (0 = the middle of the drift) */
HF_ void r_at(int u,int car,int spin,short*q){ int d=u-58-car*6, a;
  if(spin){ a=clampi((d+38)*27>>1,0,1024); a-=Q(a)*3>>2; } else a=(Q(clampi(d*20,-256,256))*118>>7)-(Q(clampi((d+34)*20,0,512))*(d<0?20:-10)>>7);
  int s=Q(512-a), c=Q(768-a), e=d<0?-d:d; q[0]=1792+car*(545+(e>40?40:e)*4)-d*(spin?5:14)-(d*d*d*21>>12); q[1]=728+car*88; if(spin){ q[0]+=s; q[1]-=s>>2; if(u<20) q[0]+=(20-u)*(20-u)*3; } q[2]=s; q[3]=c; q[4]=d; }
