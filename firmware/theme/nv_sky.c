/* ------------------------------------------------------------------ bats. the other things of the sky: nv_heaven.c */
HF int ab(int a){ return a<0?-a:a; }
/* bats. each wing has a wrist: it leads, the tip follows; the wing opens wide on the way down and folds on the way up, and the body rides against the beat */
HF_ void sk_bat(int cx,int cy,int ph,int s,int dr,int y){ int k=ph+(Q(ph)*3>>2), f=Q(k), g=Q(k-170), op=Q(k+300);          /* f: wrist up, g: tip up, a little later, op: how far open. s: about its half span. heights in 1/16 px */
  int wx=s*(48+(op>>3))>>7, tx=s*(100+(op>>2))>>7, wy=-f*s*15>>8, ty=wy-(g*s*11>>8)+s*2, r=(y-cy)*16+(f*s>>5), hip=s*7; if(r<-s*15||r>s*18)return; int m=(wx+tx)/2;
  for(int i=-tx;i<=tx;i++){ int n=ab(i), top=n<wx?wy*n/wx-s:wy+(ty-wy)*(n-wx)/(tx-wx), bot=hip+(ty-hip)*n/tx, a=n<m?n*(m-n)*4*s/(m*m):(n-m)*(tx-n)*4*s/((tx-m)*(tx-m)+1); bot-=a*3/2; { int g=n<m?40:24; if(bot<top+g)bot=top+g; } int q=r-top; if(q>=0&&r<bot) dab(cx+i,q<16?(n==wx?T2:E4):n==wx||n==m?E3:E2); }
  int d=r>>4, b=s>10?2:1; if(d>=-1&&d<=b+1) span(cx-(b>1&&d>=0&&d<=b),1+2*(b>1&&d>=0&&d<=b),d<1?E4:E3); if(d==-2||(b>1&&d==-3)) dab(cx-1,E4),dab(cx+1,E4); if(!d) dab(cx+dr,RED); }
HF_ void sk_bats(World*w,int u,int fl,int dr,int y){ HI_ static const s8 o[7][3]={{57,-6,8},{41,10,10},{36,-5,11},{20,9,13},{17,-7,10},{76,2,9},{0,1,16}};
  for(int k=0;k<7;k++){ int h=k*230, t=u*(136-o[k][2]*4)+k*330; sk_bat((fl?u*3/4-14:190-u*3/4)+dr*o[k][0]+(Q(u*9+k*150)*4>>7)+(Q(u*23+h)*2>>7), 25+o[k][1]+(Q(u*11+h)*3>>7)+(Q(u*31+k*90)>>6), t, o[k][2], dr, y); } }
