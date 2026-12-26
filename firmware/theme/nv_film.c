/* ------------------------------------------------------------------ the jet of the start-up film: solid, its burners light runway and grass, steam rolls away, two trails stay where they were made. approved mockup of Dec 25, 2026.
   called by film1() in shark.c, which keeps the time. only if the extra memory and the extra flash both passed; else the flat jet of before */
typedef struct{ Pose p; int k,pan,s; } Shot;
HF void f_at(Shot*f,int u){ int v=u<350?0:u-350, k=ss(v*256/1250), r=Q(k*2); f->k=k; f->pan=100-(ss((u-500)*256/1080)*100>>8); f->s=300*160/(160+(v*v>>10))-v/70; p_set(&f->p,1416+k*5/2,648-k*27/16-r/2,f->s,512,16+(sm(0,90,k)*55-sm(141,256,k)*26>>8),-(r*101>>7)); }
HF void c_film(World*w){ int u=w->eu; Shot f,z; f_at(&f,u); int s=f.s, x=f.p.x, lit=sm(60,330,u), kick=clampi(10-ab(u-380)/17,0,10), hy=w->hy>>8, a, X, Y; Rp r[27]; s_wipe(CV,CW*CH); for(int i=0;i<CW;i++) CHZ[i]=CSK[i]=hy; w->first=-1; if(u>=1500)return;
  if(u<350) f.p.x+=(u/35&1)*32-16;
  if(hy<62){ int k=(lit*(205+(h1(u/50)>>3))>>8)*(20+kick)/20*(s+90)/390; c_pool(x,256+(300-s)/2,256+s*2,176,k*5/4,0,0); c_pool(x,384,80+s*2/3,192,k,warm,0);
    c_nosmoke(); for(int j=0;j<26;j++){ a=u-120-j*26; if(a<=0||a>=700)continue; int g=j&1?1:-1, n=h1(j); c_puff(1416+g*(256+a*(67+n*48/256)/50),hy*16+336-n*5/16+a/12,51+a*15/50+n/8,(700-a)*min_(a,75)*3/800); } c_smoke(HS0,NB5,NB4,u/12,250,-3); }
  if(u>380) for(int g=-1;g<2;g+=2){ int n=0; for(int b=u-26*24;b<=u;b+=24){ if(b<350)continue; f_at(&z,b); if(z.s<5)continue; a=(u-b)*256/624; p_nz(&z.p,0,g,&X,&Y); r[n].x=X+Q(b*4+g*170)*a/1300; r[n].y=Y+(z.pan-f.pan)*16+a/6; r[n].r=6+z.s*(853-a)/6000; r[n++].q=a>254?254:a; } c_rib(r,n,fire5,clampi((1500-u)*3/2,0,280),cutg); }
  if(s>=9) c_jet(&f.p,0,4+lit*12/256,kick,u/50);
  if(s>40&&f.k>40&&u>450) for(int g=-1;g<2;g+=2){ int n=0; for(int b=u-190;b<=u;b+=19){ if(b<420)continue; f_at(&z,b); p_at(&z.p,-41,g*84,0,&X,&Y); r[n].x=X; r[n].y=Y+(z.pan-f.pan)*16; r[n].r=9; r[n++].q=(u-b)*5/4; } c_rib(r,n,air5,180,cutn); }
  if(u>1270) c_light(w->mk*16+8,w->sy*16+8,100,100,clampi((u-1270)*4,0,256)*clampi((1480-u)*2,0,256)>>8,warm,0); }
