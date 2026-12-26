/* ------------------------------------------------------------------ stampede. u 0-300. sixteen animals of eight kinds, small fast ones first, the elephant last */
/* the eight drawings, packed by nv_herd_gen.py: every bit is guessed from its neighbours, only the surprises are kept */
static const u8 HB[]={0,25,54,196,155,120,209,72,166,95,159,162,160,117,123,129,29,220,83,214,106,108,224,127,153,251,11,78,90,247,148,92,170,127,148,23,39,47,23,23,126,128,143,248,217,203,154,73,118,90,235,191,226,135,250,84,58,11,110,155,125,11,87,55,43,9,224,101,205,252,235,189,103,103,216,192,164,83,73,168,111,73,119,181,217,19,189,49,14,75,142,228,27,254,96,125,108,226,58,237,233,142,18,205,35,245,69,170,37,243,187,51,244,252,188,25,224,0,28,163,152,23,134,241,5,157,223,111,235,250,169,55,42,59,80,150,103,209,71,208,57,162,9,135,68,115,91,192,166,134,75,178,145,122,37,173,142,171,244,96,221,140,213,176,210,56,99,147,161,31,10,1,117,170,219,7,171,210,137,158,87,146,170,170,166,91,66,2,241,212,171,67,21,212,45,41,45,178,162,45,13,47,9,214,183,122,29,139,205,132,174,27,232,133,164,220,199,154,74,230,144,199,147,242,95,106,229,32,155,60,0,224};
/* width, front hip, back hip, leg length, reach */
static const u8 HM[8][5]={{23,8,16,4,5},{23,10,16,5,6},{24,11,18,5,3},{24,10,18,4,4},{24,7,16,5,6},{18,8,12,6,7},{20,10,15,8,5},{22,10,16,6,6}};
/* unpacks them once per picture: 184 columns of 16 dots, 2 bits a dot (0 nothing, 1 light 2 dark 3 main), bottom dot in the low bits */
MZ static void unherd(int*p){ const u8*s=HB; u16 n[64]; u32 r=1,v=0,h=0; int i=64; do n[--i]=1<<15; while(i);
  i=184*32; do{ i--; while(!(r>>24)){ r<<=8; v=v<<8|*s++; } u16*q=n+((h>>28|h<<4)&62|i&1); int g=*q; u32 m=(r>>16)*g; h*=2; if(v<m) r=m, g+=(65536-g)>>3; else { v-=m; r-=m; h++; g-=g>>3; } *q=g; p[i>>5]=h; }while(i); }
MZ static void v_herd(World*w,int y){ int u=w->eu; if(u>330||y<18)return; if(y==18) unherd(w->pre);
  for(int j=0;j<18;j++){ int i=j%9, k="\5\7\4\6\7\0\1\3\2\5\7\1\0\4\6\5\3\2"[j], hv=i==8, x=194+(j<9?14:0)+i*32-(u*(38-i)>>4); const u8*m=HM[k]; if((unsigned)(x+30)>210)continue;
    int ph=u*(hv?17:22)+j*57, up=0, rock=Q(ph*8)>>1, c=HC0+k*3, d=(j<9?46:55)+rise(w,x+12)-y; if(!hv){ up=Q(ph*4+500)*3>>7; if(up<0)up=0; rock=Q(ph*4+130); } int L=m[3]+up, t=L-d;
    /* dust thrown up and left behind */
    d+=2; if(d>=0&&d<9) for(int a=0;a<34;a++) if(noise[(a*5+x+y*9+j*40)&255]>d*7-20+a) mist(x+m[0]-10+a,y,11-a/4-d/2,d>3?SD1:SD2);
    /* one leg at moment p of its stride (256 a stride): on the ground it goes straight back, then it folds and swings forward. t: row below the hip, A: reach, long legs are thin */
    if(t>=0) for(int q=0;q<4;q++){ int A=m[4], D=48, lift=0, p=ph+(hv?q*64+128:"\x1e\x96\0\x76"[q])&255; if(p>95){ p-=96; D=80; lift=Q(p*16/5)*(L*5/8)>>7; } int s=p*A/D-A; if(D<50) s=-s;
      int fy=L-lift, ky=L/2-lift/4, kx=s/2+(q&1?lift*2/3:-1-lift/2), z=0, r=t, W=10-A>>1; if(t>fy)continue; if(t>ky){ z=kx*4; kx=s-kx; r-=ky; ky=fy-ky; W=12-A>>2; } span(x+m[2-(q&1)]+(q<2?2:0)-(z+kx*r*4/ky>>2),W,c+1+q/2); }
    /* the body rocks as it runs: each stretch of four columns a little higher or lower */
    for(int a=0;a<m[0];a++){ u32 v=w->pre[(k*93>>2)+a]; __asm__("lsr %0,%1":"+r"(v):"r"((((a&~3)-10)*rock>>10)-t<<1)); v&=3; if(v) dab(x+a,c+v-1); } } }
