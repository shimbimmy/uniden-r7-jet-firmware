/* ------------------------------------------------------------------ sandstorm. u 0-300. nothing but grains, all of them moving: first sand snakes over the ground, then the air fills, then it whips past and is gone */
MZ static void v_sand(World*w,int y){ int u=w->eu; if(u>330)return; int gr=(y<<8)-w->hy, F=200-u*3+noise[(y*3+u*2)&255]+(gr<0?50-y:0), B=230-(u-150)*3+noise[(y*3+u)&255]*2-y, sp=u*(4+(y*5&3));      /* F, B: ragged front and back edge */
  for(int x=0;x<176;x++){ if(u>150&&x>B)break; int d=x-F, k=d<0?0:d>150?140:d*15/16;                                                                          /* k: how many of 256 spots hold a grain. it builds up slowly behind the front */
    k+=k*noise[(x+u*6+noise[(y*4+u)&255])&255]>>6;                                                                                                            /* gusts */
    if(gr>0&&x>190-u*5){ int s=noise[(y*13+(x>>2)+u*2)&255]+noise[(y*29+x+u*7)&255]; if(s>28) k+=90; }                                                        /* sand snakes on the ground */
    int g=(x+sp>>1)+y*61, h=hs(g*g+(g>>3)*y); if(h<k) LINE[x]=h&1?h&6?SD1:SD2:h&2?SD0:h<k/3?SD3:SD1; }
  /* grains close to the glass, stretched by speed */
  for(int j=0;j<4;j++){ int v=9+j*3, p=hs(y*4+j)*2-u*v, x=p&511; if(x<200&&x>F-90&&(u<150||x<B+20)&&hs((p>>9)*5+y+j*77)<60+u) span(x,3+j*2,j&1?SD3:SD2); } }

