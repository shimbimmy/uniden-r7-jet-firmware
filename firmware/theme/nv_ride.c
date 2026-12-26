/* ------------------------------------------------------------------ the airliner as a solid model (nv_mesh.c). what they looked like before: git, v221 */
/* the airliner passes high up, seen from a little below, and turns gently away: first more of its nose, then more of its tail. windows, lamps, two vapour trails that hang where they were made.
   it moves by whole dots and turns every eighth picture: drawn at a new fraction of a dot each time, its edges and windows flicker. on the canvas (nv_cv.c) */
HF void c_liner(World*w){ int u=w->eu, nt=w->night, fl=w->ex&1, g=fl?1:-1, lx=(fl?u*3/4-22:210-u*3/4), ly=20-u/60+3-(w->ex>>4), v=u&~7, a=(fl?1024:512)-g*(clampi(v-140,-150,150)*3/5), s=Q(a), C=Q(a+256), nr=C>0, rol=-g*(clampi(v-60,0,40)-20)*5/8, x, y;
  const u8 m[16]={0,nt?T1:WHT,nt?E3:T2,hu[w->ex>>1&7],(C<0)!=(s>0)?nt?E3:STEEL:nt?E4:T1,nt?E3:STEEL,GLS,GLL,nt?F0:GLL,RED,T2,INK,nt?E4:T1,INK,E5,WHT}; u8 ct[16][4]; for(int i=0;i<16;i++){ ct[i][0]=ct[i][1]=ct[i][2]=m[i]; ct[i][3]=0; }
  for(int k=0;k<2;k++) for(int i=16;i<100;i++){ int X=lx-g*i, q=ly*16+(k?40:24)+(Q(X*14+k*512)*i>>9), h=6+i/6; for(int z=(q-h>>4);z<=q+h>>4;z++){ int d=ab(z*16+8-q); if(d<h) cm(X,z,(22-i/5)*(h-d)/h+(noise[X*7+k*90&255]>>5),nt?i<40?E4:E3:i<50?WHT:T1); } }
  Pose p; p.x=lx*16+8; p.y=ly*16-8; p.s=168; int*R=p.R; R[0]=C; R[1]=s/5; R[2]=-s; R[6]=0; R[7]=-100; R[8]=-26; R[3]=-s; R[4]=C/5-100*rol/256; R[5]=-C-26*rol/256;
  Solid S; s_set(&S,CV,CZ,CW,(const u8(*)[4])ct,0); S.sh=4; s_wipe(CZ,CW*CH); p_draw(&S,&p,a_v,AV,a_p,AP);
  for(int k=0;k<15;k++) if(k!=4&&k!=10){ p_at(&p,92-k*11,nr?-15:15,5,&x,&y); cp(x>>4,y>>4,nt?F0:GLS); }          /* windows along our side, the door gaps left out */
  if((u&31)<3) c_line(lx*16-16,ly*16-72,lx*16+16,ly*16-72,16,RED); if((u&31)-16u<2) c_dot(lx*16-g*32+8,ly*16+72,20,WHT); }          /* beacon, strobe */
