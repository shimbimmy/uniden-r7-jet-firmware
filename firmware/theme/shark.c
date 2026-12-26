#include <stdint.h>
#include "assets.h"
typedef uint8_t u8; typedef uint16_t u16; typedef int8_t s8; typedef uint32_t u32; typedef int16_t s16;
#define R5 __attribute__((noinline,minsize))
#define MZ __attribute__((minsize,noinline))
#define R6 __attribute__((noinline,minsize))
#define R1 __attribute__((noinline,minsize))
#define R7 __attribute__((noinline,minsize))
#define R2 __attribute__((noinline,minsize))
#define ST ((volatile u8*)0x20001f00)
#define ALERT ST[8]                         /* 0 none, 1 radar band, 2 laser, 3 camera, 4 limit warning. +128: covered by volume, a menu or a message, so home still knows that one has ended */
static void cover(void){ int a=ST[8]; if(a) ST[8]=a|128; }
#define FREQ (*(volatile u16*)0x20001f0e)
#define SMO (*(volatile u8*)0x20001fc0)
#define DEMO (*(volatile u8*)0x20001fc1)
#define BEAT (*(volatile u16*)0x20001fc2)     /* alert frames drawn, 20 a second. t below is the old 10-a-second count */
#define QUIETN (*(volatile u8*)0x20001fc5)
#define GATE (*(volatile u16*)0x20001fc6)
#define SHUT 0xA55A
#define OUTN (*(volatile u8*)0x20001fc8)
#define OUTK (*(volatile u8*)0x20001fc9)
#define PHV (*(volatile u16*)0x20001fca)     /* sky position in the day, 0-4799 */
#define REFL (*(volatile u8*)0x20001fcc)     /* strength the trend is judged from */
#define TURN (*(volatile u8*)0x20001fcd)     /* 0 nose on ... 8 tail on */
#define AWAY (*(volatile u8*)0x20001fce)
#define SHIFT (*(volatile u8*)0x20001fcf)    /* burn-in guard */
#define EVT (*(volatile u8*)0x20001fc4)      /* visitor now on show, bit 5 = quiet, bit 6 = already chosen for this slot, bit 7 = the other visitor of that number, see begin() */
#define BANR ST[2]                          /* banner texts: low two bits the last of the four others, 4 = the fifth now. the rest: the background, see boot_anim */
#define HOLE 32                             /* w->ev while the black hole is out */
#define DECK ST[9]                          /* low five bits: visitor last dealt, 1-30, 0 = not shuffled yet. high three: which order */
#define EVX (*(volatile u8*)0x20001f03)
#define BKT (*(volatile s8*)0x20001fdc)      /* bank wanted, bank now, climb, compass slide */
#define BNK (*(volatile s8*)0x20001fdd)
#define PIT (*(volatile s8*)0x20001fde)
#define ALTS (*(volatile int*)0x20001ef8)    /* the eight bytes from here are above the stack's end, so it never reaches them */
#define ALTF (*(volatile u16*)0x20001efc)
#define ANG (*(volatile u16*)0x20001efe)     /* where the nose points, 65536 to a turn, followed smoothly */
#define DIR (*(volatile u8*)0x20001f00)      /* low four bits: last GPS direction, 0-7; 8 = none yet; 9-15 = just booted, GPS search still on show. high four: eighths of 20 ticks it has held */
#define CLP (*(volatile u8*)0x20001fdf)       /* strip being drawn, in eights */
#define CLPE (*(volatile u8*)0x20001f01)
#define MS (*(volatile u16*)0x20000516)      /* the detector's own millisecond counter */
#define RAW ((volatile u8*)0x20000570)      /* GPS: fix, year, month, day, hour, minute in UTC */
#define PACK ((volatile u8*)0x20001fd0)
#define DYN ((u16*)0x20001fe0)              /* 16 live colours */
#define ONGND (!(EVT&32)&&(1<<(EVT&31))&(1<<21|1<<24|1<<26|1<<27))
#define TK (*(volatile u16*)0x20001f04)
#define SWM (*(volatile u16*)0x20001f06)    /* distance flown */
#define LINE ((u8*)0x20001f10)
#define CFG ((volatile u8*)0x200008ec)
#define GPS ((volatile u8*)0x200005be)
/* what the installer page may set (installer/). here: this theme's own choices */
typedef struct{ char tag[4]; u32 nt,dy; u16 snow; u16 tz; u16 start; u8 bg, sp; } Opt;          /* nt, dy: which visitors may come by night and by day, a bit each. snow: its months, a bit each. tz: minutes from UTC to the local standard time of sunt[]. start: where in its day the sky is before the first fix.
   bg: 0-3 always this background, 4 any. sp: 1 ghosts at 3 am, 2 holiday fireworks, 4 the wolf under a full moon */
const volatile Opt opt={{'O','P','T','1'},0x7f0ff5fe,0x7e1fff6e,0x1006,TZMIN,4300,4,7};
#define delay ((void(*)(int))0xf571)
#define key ((int(*)(void))0x2655)
void lcd_x(int); void lcd_y(int); void lcd_px(int);
#define lcd_go ((void(*)(void))0x1785d)
extern const signed char sn_[65] __attribute__((alias("sn"))), noise_[256] __attribute__((alias("noise")));          /* for hot.c */
int Q(int a){ int i=(a>>4)&63,f=a&15; return sn[i]+(((sn[i+1]-sn[i])*f)>>4); }   /* sine, 1024 to a turn */
static void mist(int x,int y,int k,int c);
static int mod(int a,int b){ a%=b; return a<0?a+b:a; }
static int clampi(int v,int a,int b){ return v<a?a:v>b?b:v; }
static void span(int x,int w,int c){ if(x<0){w+=x;x=0;} if(x+w>176)w=176-x; u8*p=LINE+x; for(;w>0;){ if(w>3&&!((u32)p&3)){ *(u32*)p=(c&255)*0x01010101u; p+=4; w-=4; } else { *p++=c; w--; } } }          /* four dots at a time, only where the address allows it */
static void dab(int x,int c){ if(x>=0&&x<176)LINE[x]=c; }
/* P: the live colours, 16 of the sky and, at home, 26 of the background */
static void outw(int y,const u16*dy){ if(GATE==SHUT)return; lcd_x(0); lcd_y(y); lcd_go(); int sh=SHIFT&1; const u8*p=LINE+sh,*e=LINE+176; volatile u8*d=(volatile u8*)0x60000001; if(sh){ unsigned v=LINE[0],c=v<42?dy[v]:pal[v]; *d=c>>8; *d=c; p--; e--; } while(e-p&3){ unsigned v=*p++, c=v<42?dy[v]:pal[v]; *d=c>>8; *d=c; }
  /* four dots a round, eight instructions a dot. the screen gets the same bytes in the same order */
#define PX_ "ldrb %1,[%0],#1\n cmp %1,#42\n ite lo\n ldrhlo %1,[%3,%1,lsl #1]\n ldrhhs %1,[%4,%1,lsl #1]\n lsrs %2,%1,#8\n strb %2,[%5]\n strb %1,[%5]\n"
  unsigned a,c; __asm__ volatile("1: " PX_ PX_ PX_ PX_ "cmp %0,%6\n bne 1b":"+l"(p),"=&l"(a),"=&l"(c):"l"(dy),"l"(pal),"l"(d),"r"(e):"cc","memory"); }
#undef PX_
static void out(int y){ outw(y,DYN); }
/* ---- the chip's other 56 KB (0x20002000 to 0x2000ffff). found on the real detector with v230: 64K OK, chip 44209 (Nuvoton NUC442VG8AE). stock never goes there.
   home and the boot film draw with their stack up there, so stock's 4 KB keep room to spare, and an alert keeps what it worked out about its jets there.
   asked once after every start: is the chip one of the family with 64 KB, and does all we use hold what is written to it? if not, everything stays where it was before v233.
   BIGF: stock clears it at every start, a watchdog restart too. it lies under the deepest use of the old stack */
#define BIGF (*(volatile u32*)0x20000f00)
#define ROWA 0x20007800u                      /* rows of big letters kept for the next picture, 1 KB. emptied by bigtest(), above the jets of an alert */
#define BIGOK 0x600D64B1u
#define BIGA 0x20002000u
#define BIGS 0x20006000u          /* the stack goes down from here */
#define BIGE 0x20010000u          /* the end of it. above BIGZ: pictures of solid models, see nv_solid.c */
#define BIGZ 0x20008000u          /* the jets lie from BIGS to here */
/* a visitor is drawn whole before its first row goes out, which takes up to half a picture. a signal must not wait for that: the slow parts of the drawing ask look(), and with a signal waiting it leaves the drawing at once, back to guard().
   nothing it drew is kept, so it can be left anywhere. JB: the stack where guard() stands, 0 when nobody may leave (alerts use the same drawing, and never two home pictures in a row are cut short) */
#define JB (*(volatile u32*)0x20003c00u)
static int waiting(void); static int highok(void);
__attribute__((naked,noinline)) static int guard(void*w,void(*f)(void*)){ __asm__("push {r3-r11,lr}\n movw r2,#0x3c00\n movt r2,#0x2000\n str sp,[r2]\n blx r1\n movw r2,#0x3c00\n movt r2,#0x2000\n movs r0,#0\n str r0,[r2]\n pop {r3-r11,pc}"); }
__attribute__((naked,noinline)) static void leave_(void){ __asm__("movw r2,#0x3c00\n movt r2,#0x2000\n ldr r1,[r2]\n mov sp,r1\n movs r0,#0\n str r0,[r2]\n movs r0,#1\n pop {r3-r11,pc}"); }
__attribute__((noinline)) void look(void){ if(JB&&waiting()) leave_(); }
MZ static int bigtest(void){ u32 id=*(volatile u32*)0x40000000, ok=id>>8==0x442||id>>8==0x472; BIGF=1; if(ok) for(int k=0;k<3;k++) for(u32 a=BIGA;a<BIGE;a+=4){ volatile u32*p=(volatile u32*)a; u32 v=a*2654435761u; if(k&&*p!=(k&1?v:~v)){ ok=0; k=3; break; } if(k<2) *p=k?~v:v; } if(ok){ for(int i=0;i<4;i++) ((volatile u32*)BIGA)[i]=0; for(int i=0;i<128;i++) *(volatile u32*)(ROWA+i*8)=0; JB=0; BIGF=BIGOK; } int h=highok(); if(ok) ((volatile u8*)BIGA)[4]=h; if(!h){ BANR&=127; EVT=96; } return ok; }          /* the extra flash is asked again too: after a watchdog restart there is no film to do it, and BANR and the visitor are still what they were */
MZ static int bigok(void){ u32 v=BIGF; return v?v==BIGOK:bigtest(); }
__attribute__((naked,noinline)) static void onbig(int a,void(*f)(int),u32 top){ __asm__("push {r4,lr}\n mov r4,sp\n mov sp,r2\n blx r1\n mov sp,r4\n pop {r4,pc}"); }
MZ static void big(int a,void(*f)(int)){ u32 sp; __asm__("mov %0,sp":"=r"(sp)); if(sp<BIGA&&bigok()) onbig(a,f,BIGS); else f(a); }
/* ---- text ---- */
static int gw(int c){ int g=c-45; return (unsigned)g>45?3:tiny[g][4]&7; }
static int trow(int c,int r){ unsigned g=c-45; if(g>45||(unsigned)r>6)return 0; const u8*p=tiny[g]+r*5/8; return (p[0]<<8|p[1])<<(r*5&7)>>8&0xf8; }
static int tw(const char*s){ int w=-1; for(;*s;s++)w+=gw(*s)+1; return w; }
static void text(const char*s,int x,int y0,int y,int c){ int r=y-y0; if(r<-1||r>7)return;
  for(;*s;s++){ int w=gw(*s), a=trow(*s,r), o=(a>>1|a<<1|trow(*s,r-1)|trow(*s,r+1))&~a; 
      for(int i=-1;i<=w;i++){ int m=0x80>>(i+1); if((a>>1)&m) dab(x+i,c); else if((o>>1)&m) dab(x+i,INK); } x+=w+1; } }
static void ctext(const char*s,int cx,int y0,int y,int c){ text(s,cx-tw(s)/2,y0,y,c); }
static void plain(const char*s,int x,int y0,int y,int c){ int r=y-y0; if(r<0||r>6)return; for(;*s;s++){ int w=gw(*s); for(int i=0;i<w;i++) if(trow(*s,r)&(0x80>>i)) dab(x+i,c); x+=w+1; } }
static void textv(const char*s,int x,int y0,int y,int c,int v){ if(y<y0-1||y>y0+7*v)return; for(;*s;s++){ int w=gw(*s); for(int i=0;i<w*2;i++) for(int k=-1;k<2;k++){ int q=y-y0-k; if(q<0||!(trow(*s,q/v)&(0x80>>(i>>1))))continue; if(!k)dab(x+i,c); else if(x+i>=0&&x+i<176&&LINE[x+i]!=c) LINE[x+i]=INK; } x+=w*2+2; } }
static void text2(const char*s,int x,int y0,int y,int c){ textv(s,x,y0,y,c,2); }
/* fonts are packed: rows that repeat the one above are left out (gen.py pack) */
static const u8*gly(const u8*p,int i,int h){ while(i--) p+=2+((h+7)>>3)+p[0]*p[1]; return p; }
/* one row of a glyph, leftmost dot in the top bit (none is wider than 25). st: bytes a row, 0 = packed. a minus width squeezes the big digits */
/* rows of big letters that were worked out before, only at home and only in the extra memory: which one (0: none), and its dots. bigtest() empties it */
#define ROWS ((volatile u32(*)[2])ROWA)
static u32 row(const u8*p,int st,int w,int h,int r){ if(r<0||r>=h)return 0; volatile u32*m=0; u32 id=(u32)p<<13|(w&255)<<5|r; if(BIGF==BIGOK&&!ALERT){ m=ROWS[(id>>13)+r*5&127]; if(m[0]==id)return m[1]; m[0]=id; }
  if(!st){ st=p[0]; const u8*m=p+2; p=m+((h+7)>>3)-st; for(int i=0;i<=r;i+=8) for(int c=m[i>>3]&(2<<(r-i<7?r-i:7))-1;c;c&=c-1) p+=st; } else p+=r*st;
  u32 v=0,o=0; for(int j=0;j<4;j++) v=v<<8|(j<st?p[j]:0); if(w<0){ w=-w; for(int i=0,e=n25_W/2;i<w;i++,e+=n25_W){ while(e>=w) e-=w, v<<=1; o|=v>>31<<(31-i); } v=o; } if(m) m[1]=v; return v; }
static void dot(const u8*p,int st,int w,int h,int x,int y0,int y,int c){ for(u32 v=row(p,st,w,h,y-y0);v;v<<=1,x++) if(v>>31) dab(x,c); }
static void outl(const u8*p,int w,int h,int x,int y0,int y,int c){ int r=y-y0; if(r<-1||r>h)return; u32 a=row(p,0,w,h,r)>>1,o=(a<<1|a>>1|row(p,0,w,h,r-1)>>1|row(p,0,w,h,r+1)>>1)&~a; for(int i=x-1;a|o;i++,a<<=1,o<<=1) if(a>>31)dab(i,c); else if(o>>31)dab(i,INK); }      /* outline and letter in one go */
#define GL(f,i,x,y0,y,c) outl(gly(f,i,f##_H),f##_W,f##_H,x,y0,y,c)
static char*put(char*p,int v){ char t[6]; int n=0; do{t[n++]='0'+v%10;v/=10;}while(v&&n<6); while(n)*p++=t[--n]; *p=0; return p; }
static int digits(int v){ return v>9999?5:v>999?4:v>99?3:v>9?2:1; }
/* numbers: size 0 = 25 px, 1 = 25 px narrow, 2 = 18 px, 3 = 11 px. dotat: digits before the point (more than nd: no point). gives back where the number ends */
static int num(int v,int nd,int dotat,int size,int x,int y0,int y,int c){ static const u8*const font[4]={n25,n25,n18,n11}; static const s8 wd[4]={n25_W,-n25c_W,n18_W,n11_W}; static const u8 ht[4]={25,25,18,11};
  int w=wd[size], h=ht[size], step=(w<0?-w:w)+1, r=y-y0; if(r>=-1&&r<=h) for(int j=nd;j-->0;v/=10){ int q=x+j*step+(j>=dotat)*4; outl(gly(font[size],v%10,h),w,h,q,y0,y,c); if(j==dotat&&r>=h-4){ span(q-5,5,INK); if(r>=h-3&&r<h) span(q-4,3,c); } }
  return x+nd*step+(dotat<nd)*4; }
static void nopack(void){ for(int i=0;i<12;i++)PACK[i]=0; }          /* clears the threat list, whose bytes the home screen shares */
/* ---- the world outside the canopy ---- */
typedef struct{ int t,ph,night,tr,hy,scr,red; u32 m0,m1; int sx,sy,sc; int ev,eu,ex; int mk,mw; int*pre; int first; int bg,adr,hold,sv,bigsky,still,box; u16 P[42]; u8 gt[96]; } World;          /* pre: room for what a visitor works out once per picture, only while my_scan draws */
/* snow: December to February, a minute out of every ten, thickening and thinning. 0-99 flakes */
__attribute__((noinline)) static int snowing(void){ int q=(TK-400u)/6%2000; if(q>99)q=199-q; return ALERT-1u>3&&opt.snow>>(RAW[2]&31)&1?q<0?0:q:0; }
static int rgb(const int*v);
static void sky(World*w){                      /* mix the live palette: time of day, then danger red */
  static const u16 at[9]={0,900,1300,1750,2300,3000,3450,3900,4800}; static const u8 k[9]={0,0,1,2,2,2,3,0,0};
  int p=w->ph,i=0; while(i<7&&p>=at[i+1])i++; int f=(p-at[i])*64/(at[i+1]-at[i]); const u8*a=keys[k[i]],*b=keys[k[i+1]],*h=keys[4]; int e=w->eu%116, bolt=(w->ev==4&&w->eu>44&&(w->eu%45<2||w->eu%45==4))||(w->ev==28&&e>80&&(e<83||e==85));
  for(int j=0;j<16;j++){ int v[3]; for(int c=0;c<3;c++){ int q=a[j*3+c]*(64-f)+b[j*3+c]*f; q=(q*(64-w->red)+h[j*3+c]*64*w->red)>>12; if(bolt&&(j<4||j==14)) q=(q+230-j*30)/2; v[c]=q>255?255:q; } DYN[j]=rgb(v); }
  w->night=p<1150||p>3750; }
static void jet(int kind,int cx,int cy,int s,int roll,int y,int tint);
static void ray(int x0,int y0,int x1,int y1,int y,int c);
static void disc(int cx,int cy,int r,int y,int c);
static int rgb(const int*v){ return (v[0]>>3)<<11|(v[1]>>2)<<5|v[2]>>3; }          /* 0-255 each to the screen's 16 bits */
static int doy(int m,int d){ static const u16 cm[12]={0,31,59,90,120,151,181,212,243,273,304,334}; return cm[m-1]+d; }
static int dateok(void){ return RAW[1]>=25&&RAW[1]<80&&RAW[2]>=1&&RAW[2]<=12&&RAW[3]>=1&&RAW[3]<=31&&RAW[4]<24&&RAW[5]<60; }          /* without a fix the last date and time still stand there */
static int clockok(void){ return RAW[0]==1&&dateok(); }
static int lmin(void){ return (RAW[4]*60+RAW[5]+opt.tz)%1440; }                     /* UTC to local standard time, see place.py */
__attribute__((noinline)) static void suntimes(int*r,int*s){ int n=doy(RAW[2],RAW[3])-1,k=n/10,f=n%10; int a=sunt[k][0]*(10-f)+sunt[k+1][0]*f+7000, b=sunt[k][1]*(10-f)+sunt[k+1][1]*f+2600; *r=(a-b)/10; *s=(a+b)/10; }
static int skytarget(void){ int r,s,m=lmin(); suntimes(&r,&s); int mid=(r+s)/2-720; if(m<mid)m+=1440; int T[10]={mid,r-45,r,r+60,(r+s)/2,s-60,s-12,s,s+40,mid+1440}; static const u16 P[10]={0,900,1300,1750,2650,3000,3450,3560,3900,4800};
  int i=0; while(i<8&&m>=T[i+1])i++; int v=P[i]+(m-T[i])*(P[i+1]-P[i])/(T[i+1]-T[i]); return v>=4800?0:v; }
static void skytick(void){ if(!clockok())return; int t=skytarget(),d=mod(t-PHV,4800); if(d>60&&d<4740&&t>1100&&t<3850){ if(PHV<1000||PHV>3900)EVT|=32; PHV=mod(PHV+(d>3900?-45:45),4800); } else PHV=t; }
/* first fix: at night straight to the real time. by day the sun comes up (an hour or two of dusk: goes back), and whatever night visitor was out leaves */
static int moonage(void){ int y=RAW[1]; return mod((y*365+(y+3+(RAW[2]>2))/4+doy(RAW[2],RAW[3])-1)*100+RAW[4]*100/24-576,2953); }      /* hundredths of a day since new */
static int ends(int u){ if(u>180)u=359-u; return u<40?u:40; }                 /* 0-40: eases a visitor in and out */
static int dusk(World*w){ int d=w->ph; d=d<1100?1100-d:d-3850; return d<96?(96-d)/3:0; }          /* 32 to 0 in the first half hour of the night, and back in the last: stars come out one by one, the moon rises */
static void bgset(World*w);
/* still: 0 home, 1 menus, volume and cards, 2 alerts, camera and overspeed, -1 the power-on film with its own hills */
MZ static void begin(World*w,int still,int t,int roll,int pitch,int red){ CLP=0; CLPE=22;          /* the whole width, in every picture: after a watchdog restart stock skips boot_anim, and a strip left over would hide the cars */
  w->still=still; w->t=t; w->ph=PHV; w->red=clampi(red,0,64); w->tr=(Q(roll)*66)>>5; w->hy=(37+pitch)<<8; w->scr=SWM; w->bg=w->hold=w->sv=w->bigsky=w->box=0; w->adr=(still>1?w->scr>>8<<1:w->scr>>7)+(ANG>>8)+((BANR&64)<<2);
  w->m0=w->m1=0; int fr=w->scr&255; for(int k=0;k<5;k++){ int z=k*256-fr+64; if(z<14)continue; int d=3456/z; if(d<32){ if(z<384) w->m1|=(d>12?3u:1u)<<d; else w->m0|=1u<<d; } }
  w->eu=TK%360; w->ex=EVX&127; w->ev=ALERT-1u<4?0:EVT&63; int p=w->ph, nt=p<1100||p>3850; if(w->ev>31)w->ev=0; if(w->ev&&EVT>>7) w->ev=w->ev/9+31;          /* three numbers mean another visitor on the other side of the day: 1 the sandstorm, 10 the black hole, 20 the stampede */
  w->sc=0; if(p>1150&&p<2050){ w->sx=74+(p-1150)/45; w->sy=(p-1150)/18-9; w->sc=1; } else if(p>3000&&p<3900){ w->sx=128-(p-3000)/40; w->sy=(3722-p)/18-9; w->sc=1; }
  else if(nt){ int age=350,ha=-60; if(dateok()){ age=moonage(); int r,s; suntimes(&r,&s); ha=mod(lmin()-(r+s)/2-age*1440/2953+720,1440)-720; }   /* the real moon phase */
    w->mk=Q(age*1024/2953+256); w->mw=age<1477; if(ha>-370&&ha<370&&w->mk<118){ w->sx=128+ha/26; w->sy=21-ha*ha/6500-dusk(w); w->sc=2; } }
  if(w->ev==15){ int k=ends(w->eu); if(!w->sc){ w->sx=132; w->sy=-9; w->mk=-127; } w->sx+=(132-w->sx)*k/40; w->sy+=((w->hy>>8)-16-w->sy)*k/40; if(nt){ w->mk-=(127+w->mk)*k/40; if(k==40)w->mw=1; w->sc=2; } else w->sc=1; }          /* sun or moon goes from where it stands, or from above, to its place and back */
  if(w->ev==21){ if(w->sc!=2){ w->sx=130; w->sy=-9; } w->sc=0; }
  if(w->ev==4||w->ev==28)w->sy-=ends(w->eu);
  sky(w);
  if(w->ev==15||w->ev==28||w->ev==4){ int u=w->eu, q=u<180?u:359-u, k=q<110?0:q>158?64:(q-110)*4/3; if(nt&&w->ev==15){ static const u8 a[3]={226,226,200},b[3]={150,44,26}; int v[3]; for(int i=0;i<3;i++)v[i]=a[i]+(b[i]-a[i])*k/64; DYN[13]=rgb(v); } else for(int j=0;j<16;j++) if(j!=13&&j!=15){ int c=DYN[j], m=64-(w->ev!=15?ends(u)*26/40:k*(j<2?36:52)/64); DYN[j]=((c>>11)*m>>6)<<11|((c>>5&63)*m>>6)<<5|(c&31)*m>>6; } }
  if(still>=0&&BANR&128) bgset(w); }
/* the row of the horizon at column x */
static void sk_bats(World*w,int u,int fl,int dr,int y); static int wpos(int u,int ex,int*o);
#define PX(v) (b?206-(v)*7/5:(v)*5/4-26)          /* the dogfight: where the jet is, v moments after it came in. b: on the way back */
#define PY(v) (25+(Q((v)*8)*6>>7))
__attribute__((noinline)) static int horz(World*w,int x){ return w->hy+(x-88)*w->tr>>8; }
/* scenery that slides past at your real speed */
static inline __attribute__((always_inline)) void scenery(World*w,int y){ int n=w->scr>>12, h=(n*37+11)&7, z=3300-(w->scr&4095); if(h>5||z>1500||z<70)return; int d=3456/z, side=(h&1)?1:-1, x=88+side*(d*(5+(h>>1)*2)/2+6); int gy=horz(w,x)+d; int H=d*((h>>1)==0?24:(h>>1)==1?15:11)/13, r=gy-y; if(r<0||r>H)return; int wd=d/9;
  if((h>>1)==0){ int b=(H-r)*d/(H*5+1); dab(x-b,E3);dab(x+b,E3); if(b&&(r%5)==0)span(x-b,2*b+1,E3); if(r>=H-1-d/16&&(w->t&15)<8)span(x-d/24,d/12+1,RED); }      /* radio mast */
  else { int b=(H-r)*d/(H*2+1)/2+1-(r*7/(H+1)&1)*(d/12); if(r<H/6)span(x-wd/3,wd/2+1,10); else span(x-b,2*b+1,10); }                      /* pine */ }

/* one visitor at a time, with quiet gaps between */
R7 static void spr(const void*p,int big,int n,int x,int y0,int y,int c,int flip,int w){ int r=y-y0; if(r<0||r>=n)return; u32 b=big?((const u32*)p)[r]:(u32)((const u16*)p)[r]<<16; for(int i=0;b;i++,b<<=1) if(b>>31) dab(x+(flip?w-1-i:i),c); }
R5 static void flock(int cx,int cy,int dr,int n,int W,int u,int t,int y){ static const s8 o[7][2]={{0,0},{7,-3},{6,3},{14,-6},{13,6},{21,-8},{20,8}}; if(y<cy-21||y>cy+21)return;
  for(int k=0;k<n;k++){ int bx=cx+dr*o[k][0]*2+(Q(u*5+k*150)>>7),r=y-cy-o[k][1]*4/3-(Q(u*7+k*230)>>6),a=Q(t*70+k*330); for(int i=-W;i<=W;i++){ int q=i<0?-i:i; if(q>1&&(r==(-a*q*(q>W/2?3:4)>>9)-1||(q<4&&r==(-a*q>>7)))) dab(bx+i-dr*q/3,q>4?INK:SN2); } if(!r) span(bx-3,6,SN1); if(r==1) span(bx-2,3,WHT); if(!r||r==-1) span(bx-dr*5-(dr>0),2,INK); } }
/* even 4x4 dither, 0-15: what makes light, smoke and mist look soft instead of striped */
static const u16 dit[4]={0xA280,0x6E4C,0x91B3,0x5D7F};
static int by(int x,int y){ return dit[y&3]>>((x&3)*4)&15; }
static void mist(int x,int y,int k,int c){ if(by(x,y)<k) dab(x,c); }
static int issky(int x){ return x>=0&&x<176&&(LINE[x]<8||LINE[x]==14||LINE[x]-NB0<6u); }
static void air(int x,int y,int k,int c){ if(issky(x)) mist(x,y,k,c); }      /* only ever in front of the sky, so hills stay in front */
static int clear(World*w,int x,int y);
/* soft round light */
static void glow(int cx,int cy,int R,int k,int y,int c){ int d=y-cy; for(int i=-R;i<=R;i++){ int q=i*i+d*d; if(q<=R*R) mist(cx+i,y,k-q*k/(R*R+1),c); } }
/* firework: climbs, flashes, opens, droops and burns out */
static void shell(World*w,int k,int u,int y){ static const u8 cl[6][2]={{RED,RDD},{CY,CYD},{F1,AMD},{PNK,PRP},{G1,G3},{B1,B2}}; const u8*c=cl[(k*5+w->ex)%6]; int x=72+(k*47+w->ex)%88, y0=16+(k*5&7), R; if(u<-20||u>44)return;
  if(u<0){ int h=y0+u*u/18; if(y>=h&&y<h+7) mist(x+(u>>3),y,16-(y-h)*2,y==h?F0:y<h+3?F2:F3); return; } R=u*26/(u+9); if(y<y0-R||y>y0+R+20)return; if(u<5) glow(x,y0,3+u,16-u*3,y,u<2?WHT:c[0]);
  for(int j=3;j>=0;j--){ int v=u-j; if(v<1)continue; int ZA=v*15/(v+9), ZB=v*26/(v+9), yb=y0+v*v/110, ry=ZB*3/4+1; if(y<yb-ry||y>yb+ry)continue; for(int i=0,a=k*31;i<28;i++,a+=73){ int Z=i%3?ZB:ZA, py=yb+(Q(a)*Z*3>>9); if(y==py&&(u<26||(i*7+u)%5<3-(u>36))) dab(x+(Q(a+256)*Z>>7),j==0?(u<8?F0:u<30?c[0]:c[1]):c[1]); } } }
/* a jagged line: sideways step of a lightning bolt at this height */
static int jag(int y,int k){ int n=(y>>2)*29+k,a=noise[n&255]; return (a*4+(noise[(n+29)&255]-a)*(y&3))>>5; }
/* storm clouds along the top. gx: where they hang lowest */
static void bank(int y,int u,int gx,int top,int lit){ if(y<11) for(int x=0;x<176;x++){ int q=8-y+(noise[(x*2+u)&255]>>4)-(top>>2)-(x-gx<0?gx-x:x-gx)/30; if(q>0) mist(x,y,q*4,(q>5?E1:q>3?E2:E3)+lit); } }
/* hot-air balloon, lit from the left. R 9 near, 4 far */
#include "bg.c"
static void outp(int y,World*w){ outw(y,w->bg?w->P:DYN); }
static void balloon(World*w,int cx,int cy,int R,int y,int fire,int c){ int r=y-cy; if(r<-R||r>R+R/2+4)return; int b=0; if(r<=R/2) while((b+1)*(b+1)+r*r<=R*R+R/2)b++; else b=R*7/8-(r-R/2)*2/3; if(r<=R+R/4){ for(int i=-b;i<=b;i++) if(clear(w,cx+i,y)){ int g=((i+b)*5+b)/(2*b+1), dk=i*3>b; dab(cx+i,g&1?(dk?E4:T1):c+(i*5>b*3?2:dk)); if(fire&&r>0) mist(cx+i,y,r,F1); } }
  else if(!clear(w,cx,y)) return; else if(R>5){ if(r==R+3){ dab(cx-2,E2); dab(cx+2,E2); if(fire) span(cx-1,2,F0); } else if(r>R+3) span(cx-2,5,r==R+4?AMD:E1); } else if(r==R+2) span(cx-1,2,E1); }
/* soft, see-through round thing */
R2 static void puff(int cx,int cy,int r,int y,int c,int thick){ int d=y-cy,v=r*r-d*d,a=-r,b=r; if(v<0)return; { int o=CLP*8-cx,q=CLPE*8-1-cx; if(o>a)a=o; if(q<b)b=q; } for(int i=a;i<=b;i++) if(i*i<=v&&(thick>1?by(i+cx,y)<thick:((i+cx)^y)&1||(thick&&i*i*3<v))) dab(cx+i,c); }
static const u8 hu[8]={CARG,RED,CY,F1,B0,SN1,G1,CARG};
/* one row of a wraith: two bits a dot, 16 wide, any size, v = sixteenths of a row. the dither also moves the place it is read from, so big ones get soft edges, not blocks. past s 20 the skin cracks */
static const u32 wr[44]={0xaa000,0xaaaa00,0x2abea80,0x2bffe80,0xaffefa0,0xb5ff5e0,0xb57d5e0,0xa56d5a0,0x2bd7d7e8,0x29ed7f68,0x297d7d68,0x286ff908,0x286d7928,0x202d5d28,0x28355c20,0x28355828,0x8255c28,0xa0d74a8,0x2a0be0a8,0x2a9112a8,0x2aa59aa8,0xa9b69a8,0xa6db6a8,0x26db688,0xa6db680,0x8b1b1a0,0x8b0b0a0,0xc0b020,0x8030080,0xc0302c0,0xe030308,0xb0b0b0c,0x30f0c2c,0x38d0c30,0x2cd2cb0,0xef74d0,0xbffed0,0x3eff40,0xc02fbd00,0x380ff400,0xfefb400,0x1bf9000,0xf4000,0xb0000};
R7 static void shade(int a,int n,int cx,int v,int s,int k,int y){ int m=(s<0?-s:s)/2, e=4096/s, dw=dit[y&3]; if(v>-16&&v<n*16) for(int X=cx-m<42?42:cx-m;X<=cx+m&&X<176;X++){ int i=X-cx, b=dw>>((X&3)*4)&15, r=v+15-b>>4, p=(i*e>>4)+128, c=p+b>>4; if((unsigned)r<n&&(unsigned)c<16&&b<k&&(c=wr[a+r]>>30-c*2&3)) LINE[X]=(c>1?c*2+E2-4-(c>2&&m>10&&noise[(p>>2)*37+(v>>3)*5&255]>16):INK); } }
/* three in the morning. they drift, stop dead, and come for you */
MZ static void wraiths(World*w,int y){ int u=w->eu, U=u<94?u-20:74; for(int k=0;k<2;k++){ int q=u-98-k*2; if(q<0)q=0; int f=q>11?60-q*4:(u-1-k*6)*2/3; if(f<1)continue; if(f>16)f=16;
    int s=272/(17-q), t=q>11?q-11:0, x=88+k*58+(q>>1+k*4)+(Q(U*3+k*300)>>4)+(noise[y*7&255]*t>>4), cy=11+(Q(U*7+k*400)>>5)-q/3, v=(y-cy)*256/s, r; if(v>192)v=192+(v-192)*16/(16+q); r=v>>4;
    shade(0,28,x+(Q(U*8-r*32)*r>>10),v,s,f-r*r/120,y);
    for(int g=-1;g<2;g+=2){ int d=25+(Q(U*6+(k*9-g*4)*64)>>5)-q/3, hy=cy+s*d/16, hx=x+g*s*(47-d)/32, hs=s*(8+q/2)/16, h=q>2?hs*(22-q*q/12)/16:-hs;
      ray(x+g*s/3,cy+s,hx,hy,y,E1+f/5); shade(28,16,hx,(y-hy+h)*256/h,g*hs,f,y); } } }
MZ static void newer(World*w,int y){ int u=w->eu,t=w->t,e=w->ev,hz=w->hy>>8,r;
  if(e==21){ int k=ends(u), cx=w->sx+(130-w->sx)*k/40, cy=hz-w->sy-(18-w->sy)*k/40, R=5+k/5, d=40-k; if(y<hz-1){ puff(cx,cy,R+4,y,6,0); disc(cx,cy,R,y,13); r=y-cy; if(k>30){ if(r==-7||r==-6)span(cx-6,4,E5); if(r>-5&&r<0)span(cx+6,4-(r==-1),E5); if(r==5)span(cx-9,3,E5); } }      /* a wolf, and the real full moon */
    int h=(noise[(y*9)&255]>>4), q=y-(hz-4)-d/4; if(q>=0&&y<hz+7) span(118-q*5+h,24+q*9,INK); if(q<1) spr(s_wolf,0,15,122,hz-19+d/2,y,INK,0,15); q=u%90; if(k==40&&q>20&&q<48) for(int i=0;i<2;i++){ int a=q-20-i*7; if(a>0&&a<20) puff(134+a/3,hz-20-a/3,1+a/8,y,E4,0); } }
  else if(e==22) wraiths(w,y);
  else if(e==25){ int s=80+28000/(u+28), cy=29-1180/(u+28)-(u<16?(16-u)*(16-u)/4:0), x=112+(Q(u*3)*8>>7); if(u>300)s=s*(360-u)/60; jet(7,x,cy,s,Q(u*4)*24>>7,y,s<170?E3:0); if((t&31)<3&&y==cy) span(x,s>400?3:1,RED); }                                       /* overhead, and gone */ }
/* things standing on the ground tilt with it. the line is built eight pixels at a time, each strip taken from the height the ground has there */
MZ static void ground(World*w,int y){ int e=w->ev, tr=w->tr, a=2,b=16; if(e==22||e==25){ newer(w,y); return; }
  if(e==21){ a=-36; b=8; } int hz=w->hy>>8, far=84*(tr<0?-tr:tr)/256+2; if(y-hz+far<a||y-hz-far>b)return;          /* no strip reaches this row */
  u32 bg[44],o[44],*L=(u32*)LINE; for(int i=0;i<44;i++) bg[i]=o[i]=L[i];
  for(int k=0,j;k<22;k=j){ int v=y-((k*8-84)*tr>>8); for(j=k+1;j<22&&y-((j*8-84)*tr>>8)==v;)j++; if(v-hz<a||v-hz>b)continue; for(int i=k*2;i<j*2;i++) L[i]=bg[i]; CLP=k; CLPE=j; newer(w,v); for(int i=k*2;i<j*2;i++) o[i]=L[i]; }
  CLP=0; CLPE=22; for(int i=0;i<44;i++) L[i]=o[i]; }
/* everything that can turn up. one function each, drawing one row */
#define V(n) MZ static void n(World*w,int y){ int u=w->eu,t=w->t,ex=w->ex,fl=ex&1,dr=fl?-1:1,hz=w->hy>>8,nt=w->ph<1100||w->ph>3850,x,r,cy; (void)u;(void)t;(void)ex;(void)fl;(void)dr;(void)hz;(void)nt;(void)x;(void)r;(void)cy;
/* northern lights: curtains with a bright foot, surges running along them, sparkles, and their light on the ground */
V(v_aur) int a=ends(u), p=0, h=0, q=0; for(x=0;x<176;x++){ if(!(x&1)){ q=27+(noise[(x+u/2)&255]>>3)+(noise[(x*2-u)&255]>>4)-y; if(q>=0){ p=Q(x*9-u*22)+Q(x*4+u*13); h=15+(noise[(x*7+u)&255]>>3)+p/40; } } if(q>=0&&q<h&&issky(x)){ if(a>30&&((x*37^y*101)+(t>>1)*59&255)<6) LINE[x]=WHT; else if(by(x,y)<(17-q*12/h+p/50)*a/40) LINE[x]=p+by(x*3,y)*5>150&&q<h*2/3?U0:q<h/3?ex&2?CY:G1:q<h*3/5?ex&2?B1:G2:p>0?PNK:PRP; } if(q<-12&&LINE[x]>8&&LINE[x]<13) mist(x,y,(4-q/16)*a/40,G4); } }
/* thunderstorm: rain in sheets, and bolts that reach the ground */
V(v_storm) int s=u/45, v=u%45, k=s*71, on=s&&(v<3||v==4), X=78+(s*53+ex)%76, a=X+jag(y,k), b=X+jag(y+1,k), g=horz(w,X); bank(y,u,120,40-ends(u),on);
  if(y>8) for(int i=0;i<60;i++) if(((y-u*3+noise[i*13&255])&31)<9) air(i*3+(noise[i*7&255]&3)-y/4,y,ends(u)/4,i&1?E2:E3);
  if(on&&y>5&&y<=g){ if(a>b){ x=a;a=b;b=x; } for(int i=-3;i<=3;i++) mist(a+i,y,9-(i<0?-i:i)*2,B1); span(a,b-a+1+(y<16),v<3?WHT:B0); if(y>15&&y<31) span(X+jag(15,k)+(s&1?y-15:15-y)+jag(y,k+90)-jag(15,k+90),2,y<24?B0:B1); } if(on) glow(X+jag(g,k),g+1,9,8,y,B1); }
/* geese, and more of them far off */
V(v_geese) flock(fl?u-40:216-u,25+(Q(u*6)*3>>7),dr,5,6+(ex>>2&1),u,t,y); x=fl?u*2/3:176-u*2/3; for(int k=0;k<7;k++){ int q=k<4?k:k-3; if(y==17+q+(k>3?q/3:0)+((t+k)>>2&1)) for(int i=0;i<3;i++) mist(x+dr*q*4+i,y,16,8); } }
/* one dot of the space station, of the astronaut or of the line between them: 0 nothing, 1 grey, 2 gold, 3 white, 4 the line. two bits a dot */
MZ static int orbit(int u,int i,int r){ static const u32 s[6][2]={0x38000000,0xe,0x280f038e,0xa,0x555f028a,0x5,0x28075555,0xa,0x2807028a,0xa,0x1028a,0x0}; static const u16 m[6]={0xfc,0xac,0xf5,0x3f5,0x3c,0xc3}; int c=0, a=i-21-(u+20>>6&1);
  if((unsigned)r<6&&i<18) c=s[r][i>>4]>>(i&15)*2&3; if((unsigned)(r-2)<6&&(unsigned)a<5) c=m[r-2]>>a*2&3; if(a==4&&r==5-(u>>5&1)) c=3;
  i-=10; return c?c:(unsigned)i<12&&r==5+(Q(i*512/12)*(330+Q(u*9))>>15)-i/99?4:0; }
/* by night bats, or the space station until it slips into shadow. by day a falcon or a bald eagle */
/* one rib of a bird, from f to e along the body. a: how low it is, s: how far out along the wing. v: where it is and its axes */
R5 static void rib(const int*v,int s,int a,int f,int e,int c){ s*=v[1]; ray(v[7]+(s+f*v[0]>>7),a+f*v[3]>>7,v[7]+(s+e*v[0]>>7),a+e*v[3]>>7,v[6],c); }
/* wing beats: 56 ticks of them, then a glide of 72 */
static int beats(int u,int f){ u&=127; return u<56?Q(u*f):0; }
V(v_wings) if(nt&&!(ex&2)){ sk_bats(w,u,fl,dr,y); return; }
  if(nt){            /* it comes into the sun, drifts by among the stars and fades into the earth's shadow. what is next to it is kept dark. hills stay in front */
    static const u8 g[2][7]={{0,E1,E2,E3,E4,E5,WHT},{0,F5,CARG2,AMD,CITY,F2,AM}}; r=y-12; if((unsigned)(y-11)<13) for(int k=0;k<4;k++) for(int i=0;i<27;i++){ int c=orbit(u,i,k<3?r+k-1:r), n=c%3==1?4:c==2&&r>4&&i<27?5:6, q=(ends(u)*5/2+by(i,y))>>4; if(n>q)n=q;
      x=62+i+u/30; if(c&&n&&LINE[x]-8u>4&&!isbg(LINE[x])){ if(k>2) LINE[x]=g[c==2][n]; else if(q>2&&c<4) span(x-1,3,7); } } return; }
  /* the falcon and the eagle, in three dimensions: out of the right, round towards you, and off again. the falcon folds its wings and stoops.
     a table each: span, wrist, sweep, taper, pace, size, fingers from, then colours: coverts, flight feathers, tail, and the body from back to beak (+128: thick) */
  static const u8 dd[2][22]={{21,7,14,9,128,76,99,CARG2,CARG2,SN1,SN3,INK,CARG1,SN1,SN1,SN1,SN1,SN1,SN1,CARG2,CARG2,AM},{25,12,7,2,55,88,6,SN2,SN3,E1,E1,WHT,WHT,SN3,SN3,SN3|128,SN3|128,SN3|128,SN3|128,WHT,WHT,AM}}; const u8*d=dd[ex>>1&1]; int a=(u*7>>2)-315, fo=ex&2||u<216?0:u-216, fd=fo>28?28:fo, lw=3+(fd>>3), si=Q(a+fd*4), co=Q(a+fd*4+256);
  y-=27+(fo*3>>3); int v[8]={dr*si,dr*co,(si+co>>2)+fd*3,(fd*3>>1)-(co*3>>3),16+(beats(u-fd,d[4])*3>>2),8+beats(u-fd-2,d[4]),y,118+dr*(57-(Q(a+256)*3>>2)+fo)}; for(int i=0;i<6;i++) v[i]=v[i]*(d[5]+(u>>2))>>7;
  for(int s=-d[0];s<=d[0];s++){ int n=s<0?-s:s, o=n>d[1]?n-d[1]:0, in=n-o, z=s<0?-in-(o*(32-fd)>>5):in+(o*(32-fd)>>5), l=v[2]*z, h=l-in*v[4]-o*v[5], q=y-(h>>7); if(q*q>50+fd*4)continue; int f=6+(in>>2)-(o*d[2]>>4)-(fd>>3), e=f-9+(o*d[3]>>4);
    if(o>d[6]) for(int j=0;j<4;j++){ q=f-j*2-((o-6)*j>>3); rib(v,z,h,q,q,E1); }
    else { rib(v,z,h,f-lw,e,d[n%3?9:10]); rib(v,z,h,f,f-lw,d[7+(n&1)]); }
    if(n<5-(fd>>3)) { rib(v,z,l,-5,-13,d[12]); rib(v,z,l,-11,-11,d[11]); } }
  for(int p=-6;p<11;p++){ int c=d[16+(p>>1)]; disc(v[7]+(p*v[0]>>7),p*v[3]>>7,p>8?0:1+(c>>7),y,c&127); } }
/* balloons: they lift off from behind the hills and settle again */
V(v_ballo) int k=40-ends(u), f=u%80; balloon(w,150-u/12,22+k/2+(Q(u*6)>>7),4+(ex>>4&1),y,0,hu[ex>>3&7]); balloon(w,96+(ex&15)+u/14,21+k*3/4+(Q(u*5)*2>>7),8+(ex>>5),y,f>50&&(f<64||f>70),hu[ex&7]); }
/* a wingman forms up, then lights the burners and goes */
V(v_wing) int go=u>=300, o[4], q=wpos(u,ex,o), kd=ex%4, nz=kd==1?0:kd==2?2:3, s=o[2], ro=o[3], co=Q(ro+256), si=Q(ro); x=o[0]; cy=o[1]; if(x>189||s<9)return; if(q>3) jet(8+(128-q<<4),x,cy,203,ro,y,0); jet(kd==3?6:3+kd,x,cy,s,ro,y,0);
  for(int g=-1;g<2;g+=2){ int d=g*nz*s/116, nx=x+(d*co+63>>7), ny=go?cy:cy+(d*si+63>>7), ax; d=g*10*s/116; ax=x+(d*co-3*si)/127; if(go) glow(nx,cy,s/40+1,10,y,F2); else glow(nx,ny,3,6,y,F3);          /* the burners shine on the tail and round the engines */
    if(y==ny) span(nx-(g<0),2,go?F0:t&1?F2:F1); if(y==cy+(d*si+3*co)/127) dab(ax,g<0?RED:G1); } }
/* warbird with a banner that ripples */
V(v_bann) static const char txt[5][20]={"NOT TODAY OFFICER","LOOK AT THE ROAD","NOT TODAY OFFICER","LOOK AT THE ROAD","CATCH ME IF YOU CAN"}; static const u8 hrt[7]={0x6c,0xfe,0xfe,0xfe,0x7c,0x38,0x10};          /* < is the heart, ; the exclamation mark. at night the letters are lit */
  int b=BANR; const char*q=txt[b&4?4:b&3]; int n=tw(q)+(b&4?13:9); x=196-u*(226+n)/340; r=y-24-(Q(u*9)*2>>7); spr(s_war,1,7,x,y-r-3,y,r<0?E4:r<1?E5:r<2?E3:E2,0,18); if(r==-3||r==-2) span(x+6,3,r==-3?CY:CYD); if(r==1||!r) span(x+2-!r*2,3,RED); if(r==2) span(x+5,5,E1); if(r>-5&&r<5) mist(x-1,y,t&1?11:5,E5); if(!r) span(x+18,12,E2);
  int g=-3; if(r>-9&&r<12) for(int i=0;i<n;i++,g++){ int z=x+30+i, a=i*22-u*40, v=r+5-(Q(a)*(8+i/6)>>10), h=*q=='<', lt=nt?AM:RDD; if(v>=0&&v<11) dab(z,v==0||v==10?RDD:nt?INK:Q(a+256)>50?E5:T1); if(*q&&g>(h?7:gw(*q))){ q++; g=0; h=*q=='<'; } if(g>=0&&v>1&&v<9&&*q&&((h?hrt[v-2]:trow(*q,v-2))&(128>>g))) dab(z,h?RED:lt); } }
/* dogfight by day. tracers, trails and flares: c_dog, nv_fly.c */
V(v_dog) if(nt)return;
  for(int q=0;q<4;q++){ int k=q&1, b=q>1, g=b?-1:1, v=u-b*192-k*28, X=PX(v); cy=PY(v); if(v<0||X<-18||X>194)continue; jet(k?6:4,X,cy,k?96:104,(Q(v*8+256)*90>>7)*g,y,0); glow(X,cy,3,8,y,F2); if(y==cy) span(X,1+k,F0); } }
/* the maker. most of it is under the sand it throws up; a rider stands on its back and steers with the hooks */
V(v_worm) y-=24*w->tr>>8; int b=hz+12, h0=0, h1=0; x=fl?u*7/8-14:190-u*7/8;
  h0=b-15+(Q(-u*12)*2>>7); h1=b-26+(Q(324-u*12)*2>>7); if(y<=b&&y>b-30) for(int p=120;p--;){ int l=p<40?(40-p)*(40-p)/200:0, R=p>70?11-(p-70)/6:11, g; cy=b-7-l+(Q(p*9-u*12)*2>>7); r=y-cy; g=(p+(r*r>>5))%7; if(r>=-R&&r<=R) dab(x+dr*p,!g||!((p*37^r*101)&15)?SN3:g==1&&r<5?SN1:r<-7?SN1:r<2?SN2:SN3); }
  r=y-h0; for(int i=-8;i<=8;i++){ int q=i*i*2+r*r, m=i<0?-i:i, n=r<0?-r:r; if(q<=150) dab(x+i,q>122?SN2:q<34?INK:(m>n?r*7/i+8:i*7/r)&1?q<64?SN2:T1:q<64?INK:SN3); }
  for(int p=-14;p<124;p++){ int n=noise[(p*2+u*3)&255], h=(p<8?(14+p)/2+6:7)+(n*3>>6), q=b+(n+p*7&3)-y; if(q>=0&&q<h) mist(x+dr*p,y,(q<3?9:15)-q*11/h,noise[(p*5-u*2)&255]&64?SN4:SN2); }
  r=y-h1; x+=dr*36; if(r>=0&&r<9){ span(x-(r>3),2+(r>3),r<2?E4:E1); if(r>2){ dab(x+dr*(1+r/3),E4); dab(x-dr*r,E5); } } }
/* here be dragons, by night. by day a tall hairy hitchhiker, who stops and looks at you */
V(v_beast) int v=u<150?u:u<200?150:u-50, look=u>155&&u<195; x=fl?v*2/3-10:178-v*2/3; r=y+12-horz(w,x+4); const u16*p=look||(v>>3)&1?s_fooT:s_foot; spr(p,0,14,x,y-r,y,E1,!fl,9); if(r>=0&&r<14) for(int i=0;i<9;i++) if((p[r]&~(p[r]>>1))>>(15-i)&1) dab(x+(fl?8-i:i),AMD); if(r==2&&look){ dab(x+3,F1); dab(x+5,F1); } }
V(v_show) for(int k=0;k<13;k++) shell(w,k,u-22-k*22-(k*k*5&15),y); }
#include "nv.c"
static void world(World*w,int y);
#include "nv_cv.c"
static u32 dice(void);
#include "road.c"
MZ static void visitors(World*w,int y){ int e=w->ev; if(w->first>0&&cv_draw(w)){ w->first=-1; if(e==HOLE&&!waiting())world(w,y); } if(w->first<0){ if(e==27) c_heat(w,y); cv_row(w,y); if(e!=6&&(e!=14||w->night)) return; }          /* the wingman and the dogfight: the flat jets come on top */ static void(*const f[35])(World*,int)={0,0,v_aur,0,v_storm,0,v_wing,0,0,v_geese,v_ballo,0,v_wings,v_bann,v_dog,0,0,0,v_worm,v_beast,v_show,0,0,0,0,0,0,0,0,v_fin,0,v_sand,0,v_herd}; if(1<<e&0x2200) y+=(w->ex>>4)-3; if(e-21u<8) ground(w,y), w->first=0; else if(f[e]){ u32 b[44]; int far=w->bg&&(e==10||e==20); if(far) for(int i=0;i<44;i++) b[i]=((u32*)LINE)[i]; f[e](w,y); if(w->first>0) w->first=0;          /* balloons, fireworks: far away, so whatever stands on the horizon stands in front */
    if(far) for(int x=60;x<176;x++){ int c=((u8*)b)[x]; if(LINE[x]!=c&&(isbg(c)||horz(w,x)-y<skyline(w,x))) LINE[x]=c; } } }
/* unplugged, the clocks and counters start the same every time. what differs: the last digits of the battery voltage and the light sensor (12 bits, two readings each, stock keeps them up to date), and where the fast timer 0 stands. only read, never written */
static u32 dice(void){ u32 n=*(volatile u32*)0x20000054*3266489917u+*(volatile u32*)0x200001b4*374761393u+*(volatile u32*)0x4005000c*2654435769u+(u32)MS*40503u+TK*2654435761u+SWM*668265263u+EVX*97u+*(volatile u32*)(RAW+4)*2246822519u; n=(n^n>>15)*1274126177u; return n^n>>16; }
/* deal the next visitor when a slot starts. always a quiet slot after one. 31 is a prime: multiplying by one of or[] over and over
   visits 1 to 30 once each before any comes back, in an order that depends on the number. DECK is where we are. the start and the order are drawn at power-on */
/* the extra flash (0x2fa00 on) is only entered if all of it is there: patch.py writes how many words and their sum. asked once per visitor, about half a millisecond */
__attribute__((section(".high.a"),used)) static const volatile u32 HIGH[2]={0,0};
static int highok(void){ u32 n=HIGH[0], s=0; if(n<3||n>16256)return 0; for(u32 i=2;i<n;i++) s=s*33+HIGH[i]; return s==HIGH[1]; }
R2 static void pick(void){ int u=TK%360; if(u>2){ EVT&=~64; return; } if(EVT&64)return; int last=EVT&63; u32 r=dice(); EVX=r>>24; if((last&&last<32)||(r&15)<4){ EVT=96|(last&31); return; }
  static const u8 or[4]={12,21,3,13}; int nt=PHV<1100||PHV>3850, ok=clockok(), d=DECK, k=d&31, sp=0; u32 on=nt?opt.nt:opt.dy, ok2=opt.sp;
  int cows=OUTK>>3; if(cows&&cows<31)OUTK+=8; if(cows)on&=~(1<<7); if(BIGF!=BIGOK)on&=~(1<<3|1<<7|1<<8|1<<11|1<<16|1<<17|1<<24|1<<26|1<<27|1<<28|1<<30|nt*(1<<1|1<<5|1<<10|1<<14|1<<19)); if(!(on&0x7ffffffe)){ EVT=96; return; }          /* all that is drawn on the canvas (nv_cv.c) needs the extra memory: without it it is never dealt */
           /* one cow at a time: no second one before the first is back */
  if(ok){ int a=moonage()-1477; if(nt&&ok2&4&&a>-160&&a<160)on|=1<<21; if(ok2&1&&GPS[1]==3&&GPS[2]<59)sp=22; if(nt&&ok2&2&&RAW[4]<14&&((RAW[2]==7&&RAW[3]==5)||(RAW[2]==1&&RAW[3]==1)))sp=20; }
  if((r>>8&15)) on&=~(1<<15);                      /* eclipses only one time in sixteen */
  if(cows>5) k=23;                /* five visitors after the UFO took it the cow comes back, the deck waits */
  else if(sp&&sp!=(last&31)&&(r>>12&3)<2) k=sp;         /* ghosts at 3 am and holiday fireworks push in, the deck waits */
  else { if(k-1u>29u){ k=1+(r>>4&0xffff)%30; d=r>>15; } d&=224; do{ if(k==30)d^=32; k=k*or[d>>5&3]%31; }while(!(on>>k&1));          /* every round goes through 30: there the next round gets the other order of its pair in or[]. pairs are chosen so that at least six others come between two turns of the same visitor, two between the banners by day */
    DECK=d|k; if(!nt&&(k==2||k==5))k=13; }
  if(k==7&&!cows)OUTK|=8; if(k==23)OUTK&=7; if(k==13){ int b=BANR; BANR=r&4096?b|4:(b&~7)|(b+1+(r>>16)%3&3); } if(nt?k==10:k==1||k==20)k|=128; EVT=highok()?64|k:96; }
/* the scenery clock, 20 a second. the jump back is a whole number of slots, sways and cloud widths, so nothing is seen of it. menus move it too, and must not step over the start of a slot */
__attribute__((noinline)) static int tick(int n){ int t=TK+n; if(t>65519)t-=46080; TK=t; pick(); return t; }
static int moonlit(World*w,int i,int r){ int v=30-r*r,b=0; while((b+1)*(b+1)<=v)b++; int e=w->mk*b/127; return w->mw?i>=e:i<=-e; }
/* one row of the world behind everything. d is the height above the horizon (below it: negative) in 256ths of a pixel, tr the tilt.
   the row is laid in stretches of equal height q; a stretch near the horizon gets hills, one higher up the Milky Way or a streak of cloud */
__attribute__((section(".high.t"),noinline)) static void skyrow(int y){ const u32*q=(const u32*)(0x20008000u+176*60+y*176); for(int i=0;i<44;i++) ((u32*)LINE)[i]=q[i]; }          /* nv_lens.c */
static void world(World*w,int y){ if(w->first<0&&w->ev==HOLE&&y<46){ skyrow(y); return; } int hx=w->hy-88*w->tr, tr=w->tr, d=hx-(y<<8), slope=tr<0?-tr:tr, adr=w->adr, nt=w->night&&w->red<40, sa=ANG>>8;
  if(w->bg){ int nb=!nt?-99:(w->ev==2?-ends(w->eu)*3/2:0)+clampi((w->ph<2400?1150-w->ph:w->ph-3750)/6,0,30)-w->red*3+16; homesky(w,y,nb>0?nb:0,TK/18); bgrow(w,y,snowing()); bglive(w,y); } else
  for(int x=0;x<176;){ int gnd=d<0, a=gnd?-d:d, q=a>>8, n=176-x, c, c2;
    if(tr){ int room=gnd==(tr<0)?255-(a&255):(a&255)-(gnd&&!q), m=room/slope+1; if(m<n)n=m; }
    if(gnd){ c=q<2?12:9; if(q<32){ if(w->m1>>q&1)c=11; else if(w->m0>>q&1)c=10; } c2=c; }
    else { int e=q+2; c=band[q>71?71:q]; c2=band[e>71?71:e]; if((x+y)&1){ e=c; c=c2; c2=e; } }          /* two shades, dithered */
    d+=n*tr; u8*l=LINE+x; int e=x+n; for(;n>1;n-=2){ *l++=c; *l++=c2; } if(n)*l=c;
    if(!gnd&&q<10) for(;x<e;x++) if(q<3+((noise[x+adr&255]+40)>>4)) LINE[x]=8;          /* plain hills: these only stand in when the extra flash is damaged, and in the start-up film */
    x=e; }
  int d0=y*256-w->hy; for(int k=-12;k<=12;k++){ int g=(7*256+d0*3/2); if(d0<-4000||g<=0)break; int x=88+((k*g)>>8); int dd=y*256-(w->hy+(x-88)*tr); g=7*256+dd*3/2; if(dd<700||g<=0)continue; x=88+((k*g)>>8); int n=(k<0?-k:k)*3/2+1; if(k<0)x-=n-1; for(;n>0;n--,x++) if(x>=0&&x<176&&(LINE[x]==9||LINE[x]==12)) LINE[x]=10; }
  int base=(w->hy>>8)-y;                                                                                          /* sky objects */
  if(w->sc&&w->ev!=HOLE){ int r=base-w->sy, R=w->sc==1?49:20; if(r>=-7&&r<=7) for(int i=-7;i<=7;i++){ int x=w->sx+i,q=i*i+r*r; if(x<0||x>175||!faraway(w,x,y))continue; if(w->sc==1?q<=R:q<=30&&moonlit(w,i,r)) LINE[x]=w->sc==2&&w->ev!=15&&((i+2)*(i+2)+(r-1)*(r-1)<3||(i==2&&(r==-2||r==-1)))?E5:13; } }
  if(w->ev==15){ int u=w->eu, o=(180-u)/9, r=base-w->sy, tot=u>158&&u<202; if(o>-20&&o<20&&r>=-7&&r<=7) for(int i=-7;i<=7;i++){ int x=w->sx+i, q=(i-o)*(i-o)+r*r; if(nt?q<=62&&!tot&&(i*i+r*r)<=33:q<=50&&i*i+r*r<=49) if(!isbg(LINE[x])) LINE[x]=nt?RDD:INK; }                         /* eclipse: the disc slides across */
    if(!nt&&tot&&r>-15&&r<15) for(int i=-15;i<=15;i++){ int q=i*i+r*r; if(q>49&&q<240&&clear(w,w->sx+i,y)) mist(w->sx+i,y,17-(q-49)/12+(noise[(i*9+r*23+(w->t>>2))&255]>>4),q<70?WHT:q<110?B0:E5); } { static const u8 st[7]={0,0,1,5,1,0,0}; int v=u<180?u-153:207-u; if(!nt&&v>0&&v<6&&r>-4&&r<4){ int h=v>1?st[r+3]:r?-1:1; span(w->sx+(u<180?-6:6)-h,2*h+1,WHT); } } }
  int fog=w->ev==4||w->ev==28?ends(w->eu):nt?dusk(w):0;          /* clouds coming in: sky things go out one by one */
  if(nt||(w->ev==15&&w->eu>150&&w->eu<210)) for(int k=0;k<3&&y<34&&w->ev!=HOLE;k++){ int x=(y*y*29+y*151+k*97-sa)&255; if(x<176&&(LINE[x]<8&&LINE[x]>2||LINE[x]-NB0<6u)&&((k*5+y+(w->t>>3))&15)&&(x*7&63)>=snowing()&&(x*5&31)>=fog) LINE[x]=k?15:WHT; }
  { int r=base-13; if(nt&&r*r<5) for(int i=-6;i<7;i++) if(issky(160+i)&&((i*13+r*7)&31)>=fog&&(i*i+r*r<7||(r==i/3&&i*i>9))) LINE[160+i]=i-r<1&&i*i<9?CARC:CARC1; }      /* the planet */
  }
/* ---- aircraft: outlines rotated, scaled and filled one row at a time ---- */
/* one row of an aircraft: flat shapes, filled between the places where their edges cross the row. a corner is turned by the roll (co, si) and only then scaled by s,
   so the row is first turned into T, the turned height it lies at: comparing with T costs next to nothing, and only edges that really cross get scaled. */
#define SCALED(v) (((v)>>3)*s>>10)          /* to sixteenths of a pixel */
static void jet(int kind,int cx,int cy,int s,int roll,int y,int tint){ const u8*p=jets[kind&15]; int co=Q(roll+256), si=Q(roll), z=128-(kind>>4), c2=co*z>>7, s2=si*z>>7, Y=(y-cy)*16+8, T=(int)(((unsigned)((Y<<10)+1023+(s<<18)))/s-(1<<18)+1)*8, W=(si<0?-si:si)*120;          /* no corner is further out than 120, or higher than 76 */
  if(T>76*127+W||T<=-76*127-W)return;
  while(p[0]){ int c=p[0],f=p[1],n=f&15; const s8*v=(const s8*)p+2,*e=v+2*n,*q,*o; p=(const u8*)e; int a=v[1]*c2,b=v[(f>>4&7)*2+1]*c2; if(a>b){int z=a;a=b;b=z;} if(b+W<T||a-W>=T)continue; if(tint)c=tint;
    for(int g=0;g<=f>>7;g++){ int hit[12],h=0,cg=g?-co:co,sg=g?-si:si,r,l; o=e-2; l=o[0]*sg+o[1]*c2;
      for(q=v;q<e;o=q,q+=2,l=r){ r=q[0]*sg+q[1]*c2; if((r<T)==(l<T))continue; int py=SCALED(l), px=SCALED(o[0]*cg-o[1]*s2), xx=SCALED(q[0]*cg-q[1]*s2), x=px+(Y-py)*(xx-px)/(SCALED(r)-py), j=h++; for(;j&&hit[j-1]>x;j--)hit[j]=hit[j-1]; hit[j]=x; }
      for(int i=0;i<h;i+=2){ int l=(hit[i]+8)>>4,r=(hit[i+1]+8)>>4; if(r<=l&&s>(kind==7?60:200))r=l+1; span(cx+l,r-l,c); } } } }
/* the same in two steps, for alerts: jprep turns and scales every corner once per picture and keeps them in the big memory, jrow only fills the row. dot for dot what jet() draws (tools/jets.py).
   a part: its colour and number of corners, its lowest and highest corner, then three numbers a corner */
typedef struct{ s16 cx,cy,s,lo,hi,n; s16 d[JETW]; } Jet;
_Static_assert(4*sizeof(Jet)<=BIGZ-BIGS,"four jets do not fit");
_Static_assert(BIGS+4*sizeof(Jet)<=ROWA,"the jets reach the letter-row store");
static void jprep(Jet*j,int kind,int cx,int cy,int s,int roll,int tint){ const u8*p=jets[kind]; int co=Q(roll+256), si=Q(roll), n=0, jl=32767, jh=-32768; s16*d=j->d; j->cx=cx; j->cy=cy; j->s=s;
  while(p[0]){ int c=p[0],f=p[1]; const s8*v=(const s8*)p+2,*e=v+2*(f&15),*q; p=(const u8*)e; if(tint)c=tint;
    for(int g=0;g<=f>>7;g++){ int cg=g?-co:co,sg=g?-si:si,lo=32767,hi=-32768; s16*h=d; d+=3; for(q=v;q<e;q+=2,d+=3){ int r=q[0]*sg+q[1]*co; d[0]=r; d[1]=SCALED(r); d[2]=SCALED(q[0]*cg-q[1]*si); if(r<lo)lo=r; if(r>hi)hi=r; } h[0]=c<<8|(f&15); h[1]=lo; h[2]=hi; if(lo<jl)jl=lo; if(hi>jh)jh=hi; n++; } }
  j->lo=jl; j->hi=jh; j->n=n; }
static void jrow(const Jet*j,int y){ int s=j->s, Y=(y-j->cy)*16+8, T=(int)(((unsigned)((Y<<10)+1023+(s<<18)))/s-(1<<18)+1)*8; if(T>j->hi||T<=j->lo)return; const s16*d=j->d;
  for(int k=j->n;k--;){ int m=d[0]&15, c=(u16)d[0]>>8, in=T<=d[2]&&T>d[1]; const s16*q=d+3,*e=q+3*m; d=e; if(!in)continue; int hit[12],h=0; const s16*o=e-3;
    for(int l=o[0],r;q<e;o=q,q+=3,l=r){ r=q[0]; if((r<T)==(l<T))continue; int x=o[2]+(Y-o[1])*(q[2]-o[2])/(q[1]-o[1]), i=h++; for(;i&&hit[i-1]>x;i--)hit[i]=hit[i-1]; hit[i]=x; }
    for(int i=0;i<h;i+=2){ int l=(hit[i]+8)>>4,r=(hit[i+1]+8)>>4; if(r<=l&&s>200)r=l+1; span(j->cx+l,r-l,c); } } }
static void disc(int cx,int cy,int r,int y,int c){ int d=y-cy,v=r*r-d*d; if(v<0)return; int x=0; while((x+1)*(x+1)<=v+r/2)x++; span(cx-x,2*x+1,c); }
R6 static void ringc(int cx,int cy,int r,int y,int c){ int d=y-cy; if(d*d>r*r+r)return; for(int x=0;x<=r;x++){ int q=x*x+d*d; if(q<=r*r+r&&q>r*r-r){ dab(cx+x,c); dab(cx-x,c); } } }
static void hl(int x0,int x1,int y0,int y,int c){ if(y==y0)span(x0,x1-x0+1,c); }
/* a panel with two corners cut off */
MZ static void frame(int x0,int y0,int x1,int y1,int y,int c,int fill){ if(y<y0||y>y1)return; int q=(y1-y0)/6, a=q-(y-y0), b=q-(y1-y); if(a>0)x0+=a; if(b>0)x1-=b; span(x0,x1-x0+1,y==y0||y==y1?c:fill); dab(x0,c);dab(x1,c); if(a>0)dab(x0+1,c); if(b>0)dab(x1-1,c); }
static void brk(int x0,int y0,int x1,int y1,int L,int th,int y,int c){ if(y<y0||y>y1)return; int e=y-y0<y1-y?y-y0:y1-y; if(e<th){ span(x0,L,c); span(x1-L+1,L,c); } else if(e<L){ span(x0,th,c); span(x1-th+1,th,c); } }
R5 static void ray(int x0,int y0,int x1,int y1,int y,int c){ if(y0>y1){int z=x0;x0=x1;x1=z;z=y0;y0=y1;y1=z;} if(y<y0||y>y1)return; if(y0==y1){ if(x0>x1){int z=x0;x0=x1;x1=z;} span(x0,x1-x0+1,c); return; }
  int dx=x1-x0,dy=y1-y0,a=x0+dx*(2*(y-y0)-1)/(2*dy),b=x0+dx*(2*(y-y0)+1)/(2*dy); if(y==y0)a=x0; if(y==y1)b=x1; if(a>b){int z=a;a=b;b=z;} span(a,b-a+1,c); }
/* ---- home ---- */
static const char dir[8][3]={"N","NE","E","SE","S","SW","W","NW"};
static inline __attribute__((always_inline)) void heading(int y){ if(y>15)return; int m=(ANG+2048)>>12; hl(68,138,9,y,G2); if(y==8||y==10) for(int k=(-(ANG*18>>12))%6+103-36;k<140;k+=6) if(k>67) dab(k,y==8?G3:G4); for(int k=-5;k<=5;k++){ int x=103+((s16)((m+k)*4096-ANG)*18>>12), q=x<103?103-x:x-103; if(q>40)continue; if((m+k)&1){ if(y>=5&&y<9)dab(x,G1); } else ctext(dir[((m+k)>>1)&7],x,1,y,q<16?WHT:G2); }
  int r=y-11; if(r>=0&&r<4) span(103-r,2*r+1,G1); }
MZ static void ladder(int roll,int pt,int y){ int co=Q(roll+256),si=Q(roll); for(int k=-1;k<2;k++){ int o=k*13+pt,L=k?21:32; if(y<37+o-6||y>37+o+6)continue; for(int s=-1;s<2;s+=2){ int ax=103+((s*13*co-o*si)>>7),ay=37+((s*13*si+o*co)>>7),bx=103+((s*L*co-o*si)>>7),by=37+((s*L*si+o*co)>>7); ray(ax,ay,bx,by,y,k?G3:G2); if(k) ray(bx,by,bx,by-k*3,y,G3); } } }
/* two opposite pieces of a ring, turned to angle a */
static inline __attribute__((always_inline)) void arc(int cx,int cy,int r,int a,int y,int c){ int d=y-cy, co=Q(a+256), si=Q(a); for(int x=-r;x<=r;x++){ int q=x*x+d*d, e=x*co+d*si; if(e<0)e=-e; if(q<=r*r+r&&q>r*r-r&&e>r*108) dab(cx+x,c); } }
static void fpm(int x,int y0,int y){ ringc(x,y0,3,y,G1); if(y==y0){span(x-8,5,G1);span(x+4,5,G1);} if(y<=y0-4&&y>=y0-6)dab(x,G1); }
static int mode(void){ static const u8 a[6]={1,2,4,5,6,8}; int d=CFG[0xd4]; return d>5?1:a[d]; }
MZ static void hud(int y,World*w,int roll,int pt){ int m=mode(), met=CFG[0xc0]!=1, fix=GPS[0]==1&&(DIR&15)<9, spd=fix?GPS[4]:0, h=(ANG+4096)>>13&7; char b[12]; const char*un=met?"KM/H":"MPH";
  fpm(103,34,y); arc(103,34,10,w->t*9,y,G1); int fl=*(volatile u8*)0x200001e2;
  if(!fix&&m!=4){ int on=CFG[1]==1; frame(4,12,64,47,y,on?G3:GRY,PAN); if(on){ ctext("NAV ALIGN",34,16,y,G1); int n=(w->t/3)%9; if(y>=28&&y<33) for(int k=0;k<8;k++) span(11+k*6,4,k<n?G1:G4); ctext("GPS SCAN",34,37,y,G3); } else { ctext("GPS OFF",34,20,y,GRY); ctext("SCANNING",34,33,y,G3); } }
  else { heading(y); int alt=GPS[6]|GPS[7]<<8, neg=0;
    int X,V=0,N=0,D=9,Z=1,sp=0; const char*lb=un,*s=dir[h]; if(m==4){ X=70; V=*(volatile u8*)0x20000022; N=3; D=2; lb="VOLTS"; } else if(m==5){ X=s[1]?80:62; lb="HEADING"; }
    else if(m==2){ V=alt; N=digits(alt); neg=GPS[8]&&alt; X=N>3||neg?81:64; if(N>4-neg)Z=2; lb=met?"ALT M":"ALT FT"; }
    else { sp=1; V=spd; N=digits(V); Z=N>2; X=Z?64:N>1?58:38; if(y>=11&&y<=49){ span(0,9,PAN); if(y==11||y==49)span(0,9,G3); int k=y-(SWM>>5)&15; if(k==0)span(0,8,G1); else if(k==8)span(0,5,G2); } }
    frame(10,14,X,46,y,G1,PAN); if(sp){ int r=y<30?30-y:y-30; if(r<=5){ span(5+r,11-(5+r)+1,PAN); dab(5+r,G1); if(r==5)span(10,1,G1); } }
    if(m==5) for(int x=s[1]?22:27;*s;s++){ static const char o[]="NESW"; int k=0; while(o[k]!=*s)k++; GL(nesw,k,x,18,y,WHT); x+=nesw_W+1; }
    if(neg&&y>28&&y<32)span(14,9,WHT); num(V,N,D,Z,14+neg*12,Z>1?21:18,y,WHT); text(lb,14,51,y,G2);
    if(fix){ if(m-2u<4u){ char*q=put(b,spd); *q++=' '; while(*un)*q++=*un++; *q=0; } else { char*q=b; const char*a="ALT "; while(*a)*q++=*a++; if(GPS[8]&&alt)*q++='-'; put(q,alt); }          /* GPS[8]: below the sea */ text(b,173-tw(b),51,y,G2); int pi=PIT, r=y-52; if(pi<0)r=5-r; if((pi>10||pi<-10)&&m-4u>1u&&r>=0&&r<4) span(166-tw(b)-r,2*r+1,G1);
      int H=GPS[1],M=GPS[2]; if(H<24&&M<60){ char*q=put(b,H%12?H%12:12); *q++=':'; *q++='0'+M/10; *q++='0'+M%10; *q=0; text(b,12,2,y,WHT); text(H>=12?"PM":"AM",15+tw(b),2,y,G1); } } }
  int md=(*(volatile u8*)0x200003c4==0&&CFG[0xc9]==1)?1:CFG[0xc9]==0?2:0; static const char*const mn[3]={"HWY","CITY","ADV"}; text(mn[md],173-tw(mn[md]),1,y,G1); hl(149,173,9,y,G3);
  if(CFG[0xd7]==1||fl==2||fl==5){ text("QUIET",173-tw("QUIET"),12,y,CY); } else if(fl==9) text("BLOCKED",173-tw("BLOCKED"),12,y,AM); else { int n=(w->t>>2)%6; char s[5]="SCAN"; if(n<4)s[n+1]=0; text(s,173-tw("SCAN"),12,y,G2); } }
__attribute__((noinline)) static int dim(int c){ return c==AM?AMD:c==CY?CYD:c==XB?XD:c==G1?G3:c==RED?RDD:E2; }
static int kindof(int code){ return code==2?1:code==1?2:0; }          /* list codes: X, K, Ka */
static int hue(int code){ return code==1?XB:code==2?AM:code<=4?RED:CY; }
static int mph(void){ int v=GPS[0]==1?GPS[4]:0; return CFG[0xc0]!=1?v*5/8:v; }
/* in an alert the ground runs on, but the skyline stands still: only the low byte of the distance counts. back home it goes on from the same place */
static void advance(int still){ int v=GPS[0]==1?mph():45, m=SWM; SWM=still&&BANR&128?(m&~255)|(m+v*7/8+(v>0)&255):m+v*7/8+(v>0); }
/* which way the car points. a new GPS direction (there are eight) is a turn: bank, then level out. this is v195's rule, the one that worked on the road, but 2.4 s of full lean outlasted the turn. now it is hard over for about a second, half that for another, then level. a second step the same way means the corner is nearly done: it only holds the half lean a moment longer */
static inline __attribute__((always_inline)) void steer(void){ int v=GPS[4], raw=GPS[3], D=DIR, o=D&15, fix=GPS[0]==1, b=BKT, top=clampi(22+mph()/6,20,ONGND?20:32); if((TK&7)==0){ if(D<240)D+=16; if(o>8&&fix)D--; }
  if(fix&&raw<8&&v>2&&o<9&&raw!=o){ D=raw; if(o<8){ b=((raw-o)&7)>4?-top:top; if(b*BNK>0)D+=64; } }          /* the first direction after power-on: no lean, the nose swings there like in a turn */
  if(!fix||D>=96)b=0; BKT=clampi(b,-top,top); DIR=D; if((D&15)<8){ int e=(s16)((D<<13)-ANG); ANG+=e>228?e/10+228:e<-228?e/10-228:e; } }
#define VLAST PACK[0]
#define NW (*(volatile s8*)(PACK+1))
#define NN (*(volatile s8*)(PACK+2))
#define CLR PACK[3]
#define FLY 13                                /* pictures the jet takes to leave, 50 ms each */
#define CLO 26                                /* CLEAR opens when this many of its pictures are left: the jet has passed by then */
#define NH PACK[4]
static int ease(int e,int d){ return e/d+(e>0)-(e<0); }          /* one step of the way to a target e away: a d-th of it, but always at least 1 */
/* 4 mph or more between two GPS readings, a second apart, is hard on the brakes or the gas */
MZ static void nose(void){ int v=mph(), d=v-VLAST, a=d<0?-d:d; VLAST=v; if(GPS[0]==1&&a>3&&a<25){ NW=clampi(d*9,-100,70); NH=24; } if(NH)NH--; else NW=0; if(NH>24)NH=0; NN+=ease(NW-NN,5); }
/* bank with the car's turns, climb and dive with its hills. GPS gives eight headings and a height that wanders a few metres */
MZ static void fly(void){ int fix=GPS[0]==1; steer(); BNK+=ease((DIR>=48?BKT/2:BKT)-BNK,BKT?4:6);
  if((TK&7)==0){ int a=(GPS[6]|GPS[7]<<8)*4; if(!fix||GPS[8]||a>64000){ ALTF=0; } else { int f=ALTF; if(!f||a-f>1200||f-a>1200){ f=a; ALTS=a<<6; } int g=a-f; f+=ease(g,2); ALTF=f; ALTS+=((f<<6)-ALTS)/(g*g<2?4:16); } }
  int s=ALTF?(ALTF-(ALTS>>6)):0, dead=CFG[0xc0]==1?26:8, m=s<0?-s:s, now=PIT, want=m>dead||(now&&m>dead/2)?clampi(m*30/dead,14,112):0; if(s<0)want=-want; if((TK&1)==0) PIT=now+ease(want-now,6); }
static inline __attribute__((always_inline)) void rush(int v,int y){ int n=clampi((v-64)/2,0,16); if(v>70) for(int k=0;k<n;k++){ int g=k%3?1:-1, p=49+(SWM/4+k*37&63)*5/8, s=k*5%11*2-10, e=s<0?-s:s, L=clampi(9+(v-70)/2,9,20), d=(s<0?32-y:y-32)*28; if(d<p*e-28||d>(p+L)*e)continue; for(int i=0;i<L;i++) if(y==32+(p+i)*s/28) mist(88+g*(p+i),y,8+i*9/L,E5); } }
/* every flake has its own speed, size, sway and place, and a new place each time round */
/* these two stay in the main area: they run when the extra flash is damaged too */
/* how many flakes, and for each the row it is in now (bit 7: it is two rows high), once per picture */
 static int flakerows(u8*f){ int n=snowing(), a=TK, b=(SWM>>5)*2; if(ONGND&&n>6)n=6; for(int i=0;i<n;i++){ u32 h=i*i*0x9E3779B1u; int v=3+(h>>29); f[i]=((h>>8)+(a*v+b)/4&63)|(v>>3)<<7; } return n; }
 static void flake(int i,int y){ { u32 h=i*i*0x9E3779B1u; int v=3+(h>>29), p=(h>>8&0xffff)+(TK*v+(SWM>>5)*2)/4, r=y-p&63; if(r<=v>>3) span(((h>>4)+(p>>6&15)*(h>>20|1)+(Q(TK*v+i*99)>>5)&255),1+(v>>3),v>4?WHT:E5); } }
/* is a signal waiting to be read? the radar board's messages collect in a ring of 128 bytes and start with 0x80 + the kind: 1 to 9 are signals, 0x20 is only its sign of life, and a signal may stand right behind that: stock reads all there is in one go.
   the laser interrupt counts light pulses. stock looks at them from nine on, and only if laser is on in the menu: off, the count stays at nine for good */
#define RING ((volatile u8*)0x200007c4)       /* write place, read place, then the bytes. at +0x84: how far into a message stock has read, -1 between messages */
#define PULSES (*(volatile u8*)0x20000e8d)
#define LASERON (*(volatile u8*)0x200008f5)
__attribute__((minsize,noinline)) static int waiting(void){ int r=RING[1]; while(RING[0]!=r&&RING[r+2]==0xa0&&RING[0x84]>127) r=r+1&127; return (PULSES>8&&LASERON==1)||(RING[0]!=r&&(RING[0x84]<128||(u8)(RING[r+2]-0x81)<9)); }
#define CUT 128                               /* in SHIFT while the home screen rests: the last picture was cut short */
#define CALL(a) ((int(*)())((a)|1))
#define B8(a) (*(volatile u8*)(a))
/* while the boot film or the self test runs stock's main loop does not, so nobody listens. this does what that loop does: laser on (0x1089c), laser pulses (0x10748),
   radar messages (0xe250, which also sends the settings when the radar chip reports it is ready). true once there is anything to warn about, or a button is down.
   nothing is cleared: the main loop finds it all and sounds the alert */
#define BANDSEEN (*(volatile u32*)0x2000003f|*(volatile u32*)0x20000047|*(volatile u16*)0x20000030)       /* signal bars per band: X K Ka 6, MRCD - 8 9. then the laser's flag */
static int seen(void){ CALL(0x1089c)(); CALL(0x10748)(); CALL(0xe250)(); return BANDSEEN; }
void boot_wait(int n){ for(;n>0&&!seen();n-=20)delay(20); }          /* the 200 ms stock waits after film and self test. not when a signal is there */
int cut(void){ return seen()|key()|!*(volatile u32*)0x40004860|!*(volatile u32*)0x40004864; }          /* stock's key() sees volume and menu, the last two are mute and mark */
/* one engine of a jet seen from behind (side g; K has a single one in the middle) */
static void burn(int kind,int cx,int cy,int s,int roll,int more,int g,int y,int T){ static const u8 en[3]={25,0,14}, er[3]={13,19,9}; int fc=Q(roll+256), e=g*en[kind]*s>>10, ex=cx+(e*fc>>7), ey=cy+((e*Q(roll)+(kind==1?8:4)*s*fc/1024)>>7), r=(er[kind]+more)*s>>10;
  glow(ex,ey,r+2+(T&1),13,y,F3); disc(ex,ey,r,y,F2); disc(ex,ey,r*2/3,y,F1); disc(ex,ey,r/3,y,WHT); }
static int swayr(int t){ return (Q(t*8)*15)>>7; }
#include "nv_air.c"
static void scan1(int f){ (void)f; int t=tick(1); advance(0); skytick(); int cut=SHIFT; SHIFT=(t>>11)&3; int dn=SHIFT>>1, v=mph(), a=ALERT&127; World w;
  if(a){ int b=ST[10]; if(a==1){ OUTN=FLY+LEFT; OUTK=(OUTK&0xf8)|(3+(b==6||b==8?1:b==5?2:0)); } else { SMO=a==2?64:0; OUTN=0; } nopack(); VLAST=v; if(a<3)CLR=34; if(EVT%64==22)EVT|=32; ALERT=0; }
  int cl=CLR; if(cl>34)cl=0; if(cl)CLR=cl-1;
  int o=OUTN; if(o>FLY+LEFT)o=0; int q=FLY+LEFT-o, k=OUTK%8%3, tn=0, off=o; Trl tl[104]; if(o&&BANR&128) tn=trail(tl,k,q); if(q>=FLY)o=0; int jx=100+q*q*56/(FLY*FLY), jy=55-q*46/FLY, js=236-q*12, jr=q<4?0:clampi((q-3)*22,0,150); int red=SMO; SMO=red*3/4; nose(); int a0=ANG; fly(); a0-=ANG; if(a0>32768||a0<-32768) BANR^=64; int roll=swayr(t)*(50-(BNK<0?-BNK:BNK))/50+BNK, pt=((Q(t*5+300)*2)>>7)+(PIT+NN)/16; begin(&w,0,t,roll,pt,red>24?(red-24)*64/40:0); int pre[184]; w.pre=pre; w.first=cut<CUT?1:2; u8 ff[100], hd[64], nx[101]; int nf=flakerows(ff), snow=snowing(); for(int i=0;i<64;i++)hd[i]=0; for(int i=0;i<nf;i++){ int g=ff[i]&63; nx[i+1]=hd[g]; hd[g]=i+1; } { int m=mode(), n=GPS[4]; if(t>14&&(m==6||m==8)&&GPS[0]==1&&(DIR&15)<9) w.box=n>9?52:32; }
  Road rd; int D=99; if(w.bg){ rdset(&w,&rd); if(w.ev) D=rddepth(&w); }
  for(int z=0;z<60;z++){ int y=z+dn>59?59:z+dn; world(&w,y); if(w.bg==4&&!w.night&&!snow) shimmer(&w,y,0,0,0,0,0); if(tn&&o&&q>1) shimmer(&w,y,jx,jy+9,14,9,21);
    if(w.bg){ rdflat(&w,&rd,y); rddraw(&w,&rd,y,D,0); } else scenery(&w,y); if(w.ev>28) visitors(&w,y); rush(v,y); if(nf) for(int j=0;j<2;j++) for(int i=hd[y-j&63];i;i=nx[i]) if(!j||ff[i-1]>>7) flake(i-1,y); ladder(roll,pt,y); if(w.ev<29) visitors(&w,y); if(w.bg&&w.ev) rddraw(&w,&rd,y,D,1);
    if(tn) trailrow(tl,tn,y); if(o){ jet(k+3,jx,jy,js,jr,y,0); for(int g=-1;g<2;g+=2) burn(k,jx,jy,js,jr,0,g,y,t); }          /* the jet that leaves: from below, past the speed and away to the right. the same for every signal, however weak */
    { int q=(y<30?29-y:y-30)-t*3; if(q<0||t>14) hud(y,&w,roll,pt); else if(q<2) span(0,176,q?G4:G1); } if(cl>0&&cl<CLO&&(cl<CLO-7||cl&2)){ int h=cl>CLO-4?CLO-cl:cl<4?cl:4, W=33+(cl>CLO-7?cl-CLO+7:0)/2; if(y>=23-h*9/4&&y<=23+h*9/4) for(int i=-W;i<=W;i++) dab(103+i,y==23-h*9/4||y==23+h*9/4?G1:PAN); if(h>3) text2("CLEAR",103-tw("CLEAR"),16,y,WHT); }
    outp(z,&w); if(cut<CUT&&waiting()){ cut=2*CUT; break; } }          /* a signal does not wait for the scenery. never two pictures in a row, so the screen can not stand still */
  SHIFT=cut>CUT?CUT:0; if(off) OUTN=off-1; }
void my_scan(int f){ big(f,scan1); }
/* ---- alerts ---- */
#include "nv_turn.c"
/* one row of an alert, then the next beep if it is due. stock starts the next beep of a run from its main loop only (0x19bd0, does nothing while one is on),
   so a picture would hold it up and the beeps would come slower than stock's */
#define NEXTBEEP ((void(*)(void))0x19bd1)
static void outbeep(int y,World*w){ outp(y,w); NEXTBEEP(); }
static inline __attribute__((always_inline)) void pack(void){ const volatile u8*q=(const volatile u8*)0x2000088c; for(int k=0;k<3;k++){ volatile u8*s=PACK+k*4; if(q[k*8]){ s[0]=q[k*8];s[1]=q[k*8+1]>8?8:q[k*8+1];s[2]=q[k*8+2];s[3]=15; } else if(s[3]) s[3]--; } }
static void chips(int y){ static const char nm[9][3]={"","X","K","KA","KA","","MR","RT","RT"}; int n=0; for(int k=0;k<3;k++){ volatile u8*s=PACK+k*4; if(!s[3]||s[0]>8)continue; int y0=3+n++*9,r=y-y0; if(r<-1||r>7)continue; text(nm[s[0]],159,y0,y,hue(s[0]));
    if(r>=0&&r<7){ int d=s[2],w=d==1?r/2:d==2?(6-r)/2:(r<3?r:6-r); span(153-w,2*w+1,WHT); if(7-r<=s[1]||r==6) span(172,2,Q0+s[1]-!!s[1]); } } }
static void bars(int lv,int y,int st){ int r=y-52; if(r<0||r>6)return; int sh=(6-r)/2; for(int k=0;k<8;k++){ int on=k<lv; span(70+k*13+sh,10,on?(st==1?CYD:st==3?XD:st?GRY:r?Q0+k:U0+k):OFF); } }
static int flags(int w){ return w==3||w==8?1:w==4||w==6||w==7?2:w==2||w==5?3:w==9?4:0; }
__attribute__((noinline)) static void smallspd(int x,int y){ if(GPS[0]!=1)return; int v=GPS[4],n=digits(v),W=n*(n11_W+1)+5; x-=W; if(x<0)x=2; frame(x,44,x+W,58,y,G2,PAN); num(v,n,9,3,x+3,46,y,G1); }
static inline __attribute__((always_inline)) void radar(int y,int dr,int sm,int c){ int d=y-24, a=(AWAY&254)*4, ux=Q(a+256), uy=Q(a), dk=dim(c), sd=dr==3, L=sd?8:13, H=sd?6:7; if(y>41)return; disc(86,24,17,y,INK); ringc(86,24,11,y,dk);
  for(int x=-16;x<17;x++) if(x*x+d*d<256){ int p=x*ux+d*uy, k=x*uy-d*ux, X=86+x, m=sd?x:dr<2?-d:d, f=sd?d:x; if(sd&&m<0)m=-m; if(f<0)f=-f; if(!x||!d) dab(X,dk); if(k>=0&&k<p*2) mist(X,y,16-k*7/p,k<100?c:dk); int e=(sd?8:5)-m, g=m-15+sm/(sd?12:9); if(e>-2&&e<L+2&&f<(e<H?e+2:4)) dab(X,e>=0&&e<=L&&f<(e<H?e+1:3)?c:INK); g=g*g+f*f; if(m>0&&g<9) dab(X,g<((a/4-(sd?x>>31&128:dr<2?192:64)&255)<40?6:3)?WHT:INK); }
  ringc(86,24,17,y,c); }
static void scene(int T){ int t=T>>1, b=ST[10],lv=ST[11],dr=ST[12],mu=ST[13],f=FREQ; if(lv>8)lv=8; pack(); int sm=SMO,tg=lv*8; sm+=sm<tg?(tg-sm+7)/8:sm>tg?-((sm-tg+7)/8):0; SMO=sm;
  int raw=*(volatile u8*)0x200001e2, fl=flags(raw); if(!fl&&mu)fl=2; int live=!fl, lock=live&&lv>=6, on=(t&3)<2, kind=b==6||b==8?1:b==5?2:0; int base=b==7?RED:b==6?AM:b==5?XB:CY, col=fl==1?CY:fl==3?XB:fl?GRY:base;          /* XB, XD: the green of X and of SILENT. a colour of its own, so the HUD can have another colour (the installer) and no alert changes */

  /* INBOUND or OUTBOUND. a signal has to stay two bars lower for about a second before the jet turns away: stock lets the level sink a bar at a time and jump back up, and a jet that follows every swing is a mess.
     back up two bars: the word follows at once, the jet after 0.3 s, twice as fast. a turn is always flown to its end, and flares only fall on the way out and not again for 6 s.
     REFL: the level it compares with, and from bit 4 how long the change has lasted. TURN: 0 (coming) to 16 (going), and from bit 5 the wait before new flares */
  int aw=AWAY, tn=TURN, cd=tn>>5, back=0; tn&=31; if(!DEMO){ int r=REFL&15, h=REFL>>4, out=aw&1, d=out?lv-r:r-lv; if(d<0){ r=lv; d=0; } if(d<2)h=0; else { back=out; if(h<15&&(out||(T&3)))h++; if(h>=(out?6:15)&&(tn==0||tn==16)){ aw^=1; r=lv; h=0; } } REFL=r|h<<4; }
  AWAY=aw+(5+sm/6&~1); if(aw&1){ if(tn<16&&(tn+=1+back)>=16){ tn=16; if(!DEMO&&!cd)cd=7; } } else if(tn&&(tn-=2)<0)tn=0; if(cd&&!(T&15)&&(tn==0||tn==16))cd--; int nw=bigok()&&JT[4], v=tn; if(nw) v=t_step(aw&1,live,cd,DEMO,tn); TURN=tn|cd<<5; int away=tn>=8, yaw=tn<8?tn*31:-(16-tn)*31;
  World w; advance(1); int roll=(Q(T*9)*20)>>7; begin(&w,2,t,roll,-6+((Q(T*7)*2)>>7),live&&sm>30?(sm-30)*64/34:0); w.sc=0;
  int s=62+sm*28/8, cx=33+((Q(T*14)*5)>>8), cy=27+sm/16+((Q(T*19+200)*5)>>8), bw=clampi(5+sm*27/64+4,10,31), bh=clampi(9+sm*13/64,9,22)+(tg>sm&&!DEMO?(tg-sm)/2:0), fr=nw?roll:roll+yaw, fc=Q(fr+256), fs=Q(fr);
  Jet*J=bigok()?(Jet*)BIGS:0;          /* the other signals' jets, k 0-2, and the one in front, 3 */
  for(int k=0;J&&k<4;k++){ static const s8 px[3]={10,57,33},py[3]={10,11,7}; if(k>2){ if(!nw||!(v&15)) jprep(J+k,kind+((nw?v>15:away)?3:0),cx,cy,s,fr,fl==3?SIL:0); } else if(fl!=1&&PACK[k*4+3]){ int l=PACK[k*4+1]; jprep(J+k,kindof(PACK[k*4]),px[k]+(Q(T*10+k*340)*2>>7),py[k]+l/2+(Q(T*13+k*200)*2>>7),46+l*11,-roll+k*20,fl==3?SIL:0); } }
  List li={ITEMS,0,0}; if(nw&&(v||JT[1]<32)) t_draw(&li,kind,v,aw&1,cx,cy,s,fr,live,fl==3?SIL:0,T);
  for(int y=0;y<60;y++){ world(&w,y);
    if(fl!=1) for(int k=0;k<3;k++) if(PACK[k*4+3]){ if(J){ jrow(J+k,y); continue; } static const s8 px[3]={10,57,33},py[3]={10,11,7}; int l=PACK[k*4+1]; jet(kindof(PACK[k*4]),px[k]+(Q(T*10+k*340)*2>>7),py[k]+l/2+(Q(T*13+k*200)*2>>7),46+l*11,-roll+k*20,y,fl==3?SIL:0); }
    if(lock&&!v&&lv>=7&&!(T&8)) for(int g=-1;g<2;g+=2){ int q=(T&7)*9/2; ray(cx+g*(10+q/3),cy+3+q/2,cx+g*(13+q/2+3),cy+6+q,y,F1); }
    if(li.n) t_row(li.p,li.mid,y); if(nw&&v&15) t_jet(y); else if(J) jrow(J+3,y); else jet(kind+(away?3:0),cx,cy,s,fr,y,fl==3?SIL:0);
    if(nw) t_row(li.p+li.mid,li.n-li.mid,y); else if(live&&tn) for(int g=-1;g<2;g+=2){ if(away){ burn(kind,cx,cy,s,fr,tn<16?8:0,g,y,T); } if(tn<16&&(aw&1)&&!cd) for(int k=0;k<9;k+=3){ int q=tn-k; if(q>0) disc(cx+g*(4+q*(k+4)/4),cy+q*q/8-k,q<8?2:1,y,(q^k)&1?F0:F2); } }
    if(lock&&!v&&lv>=7&&!(t&2)) for(int g=-1;g<2;g+=2){ int x=cx+g*(s*10/256),yy=cy+2,r=y>yy?y-yy:yy-y; if(r<5){ span(x-(4-r)/2,(4-r)/2*2+1,r<2?F0:F1); if(!r)span(x-6,13,F0); } }
    brk(cx-bw,cy-bh,cx+bw,cy+bh,5,lock?2:1,y,lock&&!on?WHT:col);
    if(dr>=1&&dr<=3){ radar(y,dr,sm,col); ctext(dr==1?"FRONT":dr==2?"REAR":"SIDE",86,43,y,WHT); }
    if(b==7){ GL(l22,0,106,3,y,col); GL(l22,1,106+l22_W+1,3,y,col); } else if(b<7) GL(l22,b==6?0:2,106,3,y,col); else text2(b==8?"POP":b==10?"MRCD":b==11?"RT3":"RT4",b==10?104:106,7,y,col);
    chips(y); if(b>10) text2("GATSO",106,31,y,WHT); else if(f>9999) num(f,5,2,2,106,30,y,fl==1||fl==2?E5:WHT);
    bars(lv,y,fl); if(fl!=1) smallspd(0,y);
    const char*wd=(aw&1)&&!back&&(away||!lock)?"OUTBOUND":lock?"LOCKED":"INBOUND"; int wc=col; if(fl==1){ wd="FRIENDLY"; ctext(raw==3?"MUTE MEM":"AUTO MUTE",33,51,y,CY); } else if(fl==3) wd="SILENT"; else if(fl==4){ wd="BLOCKED"; wc=AM; } else if(fl){ wd="MUTED"; wc=WHT; }
    if(!lock) ctext(wd,33,1,y,wc); else if(y<9){ span(5,57,on?RED:RDD); plain(wd,33-tw(wd)/2,1,y,WHT); }
    if(lv>=8&&live&&on){ if(y==0||y==59)span(0,176,RED); else { dab(0,RED);dab(175,RED); } }
    outbeep(y,&w); } }
/* laser: one missile, one word. nothing crosses the letters */
__attribute__((noinline)) static void hazard(int y,int t,int on){ int r=y<4?y:y>55?59-y:-1; if(r<0)return; for(int x=0;x<176;x++) LINE[x]=((x+(y<4?y:59-y)+t)%14)<7?(on?RED:RDD):INK; }
static void missile(int cx,int cy,int R,int y,int on,int mu){ int r=y-cy; for(int g=-1;g<2;g+=2){ int a=r<0?-r:r; if(a>R*5/8&&a<=R*8/5){ int x=cx+g*a,th=1+R/12+(R*8/5-a)/4; span(x-th/2-1,th+2,INK); span(x-th/2,th,mu?GRY:E4); dab(x-g*th/2,E5); } }
  disc(cx,cy,R+1,y,INK); disc(cx,cy,R,y,E3); disc(cx-(R>5),cy-(R>5),R*7/8,y,E4); disc(cx,cy,R*3/4,y,E1); disc(cx,cy,R*5/8,y,mu?E2:RDD); disc(cx,cy,R*2/5,y,mu?GRY:on?RED:F3); if(R>5)disc(cx-R/5,cy-R/5,R/6,y,WHT); }
static void laser(int T){ int t=T>>1, mu=ST[13]||flags(*(volatile u8*)0x200001e2),id=ST[11],on=(t&7)<4; static const u8 nm[21]={0,0,12,3,5,8,10,8,14,16,18,20,23,26,5,28,30,31,34,31,37};
  char n[14]; int k=0; if(id<21&&CFG[0xa]!=1){ const char*p=(const char*)(0x7578+nm[id]*4); for(;p[k]&&k<13;k++){ char c=p[k]; if(c>='a'&&c<='z')c-=32; if(c=='_')c='-'; n[k]=c; } } n[k]=0;
  int sm=SMO; sm+=(64-sm+5)/6; SMO=sm; int F=PACK[0]; if(F<99)PACK[0]=F+1; int bx=mu?999:F*20-36; int R=4+sm*11/64+((t&2)?0:1), cx=31, cy=29; if(R>16)R=16; int q=T%20, D=30-q;
  for(int y=0;y<60;y++){ span(0,176,INK); int r=y-cy;
    if(!mu) for(int i=0;i<62;i++){ int X=i-cx,d=X*X+r*r; int e=R*R; int c=d<e*2?F3:d<e*3?F4:d<e*9/2?F5:0; if(c&&(c==F3||((i^y)&1)||(c==F4&&((i+t)&1)))) LINE[i]=c; }
    missile(cx,cy,R,y,on,mu);
    if(!mu){ int e=r<0?-r:r; if(e<=D){ int x=D-e; if(D>R+4){ dab(cx-x,WHT);dab(cx+x,WHT); if(cx-x-1>=0)dab(cx-x-1,RED);if(cx+x+1<62)dab(cx+x+1,RED);} } }
    for(int i=0;i<5;i++){ int x=64+i*(las_W+2); const u8*g=gly(las,i,las_H); dot(g,0,las_W,las_H,x+2,10,y,mu?OFF:RDD); dot(g,0,las_W,las_H,x,8,y,mu?GRY:x+9>bx?RED:WHT); }
    if(k){ if(y>=43&&y<53){ int w2=tw(n)+7; span(64,w2,mu?OFF:on?RED:RDD); } plain(n,68,45,y,WHT); } if(mu) text("MUTED",138,45,y,WHT); else smallspd(174,y+3);
    if(!mu) hazard(y,T,1); if(F<1&&bx<0) span(0,176,y>27&&y<32?WHT:RED); else if(bx<200) for(int i=-22;i<5;i++) mist(bx+i,y,i<0?17+i*3/4:16-i*3,i>-3&&i<2?WHT:i>-9?PNK:RED); out(y); NEXTBEEP(); } }
MZ static void camera(int T){ int t=T>>1, k=ST[10],d=FREQ/10*10,v=GPS[0]==1?GPS[4]:0,on=(t&7)<4; if(!d)d=10; int nd=digits(d), c=k==2?RED:k?AM:CY; World w; advance(1); begin(&w,2,t,0,-6,ALERT==4?64:0); w.sc=0;
  for(int y=0;y<60;y++){ world(&w,y);
    if(ALERT==4){ hazard(y,T,on); text2("OVERSPEED",10,8,y,on?WHT:RED); num(v,digits(v),9,v>99,122,17,y,WHT); text(CFG[0xc0]!=1?"KM/H":"MPH",122,46,y,AM); text("CHECK SPEED",11,30,y,AM); }
    else { for(int i=0;i<3;i++){ int r=(T+i*18)%54/2; if(y-21<=-r/3&&r>6) ringc(33,21,r,y,r<18?k?AM:CY:k?AMD:CYD); }
      if(k==2){ frame(24,10,42,50,y,E4,E1); for(int i=0;i<3;i++) disc(33,17+i*13,5,y,i?E2:on?RED:RDD); }
      else if(!k){ int r=y-22, h=r<0?-r:r, q=h<11?0:-1; if(r>=-10){ if(r<5) while((q+1)*(q+1)+r*r<=104)q++; else q=(46-y)*5/11; if(y<=46){ span(33-q-1,2*q+3,INK); span(33-q,2*q+1,CY); if(q>1) span(33+q/2+1,q-q/2,B1); } if(h<5) disc(33,22,4,y,on?WHT:PAN); } }          /* a spot the driver marked */
      else { int r=y-38; if(r>=0&&r<13){ span(23-r*5/12,21+r*5/6,E2); dab(23-r*5/12,E4);dab(43+r*5/12,E4); if(!r)span(23,21,E4);} if(y>=28&&y<38)span(31,5,E3); r=y-18; if(r>=0&&r<12){ int q=13-r*5/11; span(33-q,2*q+1,E3); dab(33-q,E5);dab(33+q,E5); if(!r)span(20,27,E5);} disc(33,23,2,y,on?RED:RDD); }
      brk(7,7,59,54,6,1,y,k?AM:CY); text(k==2?"RED LIGHT CAM":k?"SPEED CAM":"MARKED SPOT",70,3,y,c); hl(70,172,12,y,dim(c)); if(d<9991){ int x=num(d,nd,9,nd>3,72,19,y,WHT); text(ST[12]?"FT":"M",x+3,37,y,k?AM:CY); } text(k?"GROUND THREAT":"YOUR WAYPOINT",70,50,y,k?SN4:E5); smallspd(0,y); }
    outbeep(y,&w); } }
static void show(void){ int t=++BEAT; if(ALERT==2) laser(t); else if(ALERT>2) camera(t); else scene(t); }
static int quiet(void){ int q=QUIETN+1; if(q>200)q=200; QUIETN=q; return q; }          /* alert calls since the heartbeat last drew */
static void my_band(int b,int lv,int dr,int f,int mute){ int gone=lv<1; if(gone)lv=1;          /* stock's level runs out about a second before the alert does, with one last beep: never an empty bar while it still warns, and the jet leaves at once */
  int fresh=ALERT!=1||ST[10]!=b, nu=fresh||ST[12]!=dr||ST[13]!=mute; if(ALERT!=1) nopack(); if(fresh){ SMO=0;REFL=lv;AWAY=0;TURN=0; if(bigok()){ JT[0]=JT[2]=0; JT[1]=255; } } else if(gone&&!DEMO&&!(AWAY&1)&&!(TURN&31)){ AWAY|=1; REFL=1; }
  ST[10]=b;ST[11]=lv;ST[12]=dr;ST[13]=mute;FREQ=f;ALERT=1; int q=quiet();
  if(DEMO) return;          /* the self test paints for itself */
  if(q>5) SMO=(lv>8?8:lv)*8;
  if(q>5||nu) show(); }
static void my_laser(int mute){ int nu=ALERT!=2||ST[13]!=mute; ST[11]=*(volatile u8*)0x20000036; ST[13]=mute; if(ALERT!=2)PACK[0]=0; if(nu)SMO=0; ALERT=2; int q=quiet(); if(!DEMO) if(nu||q>3) show(); }
void my_alert(int a);
/* self test, in place of the stock routine: its calls, its voices or tones, its times. each band flies in, turns at full strength and leaves as in a real alert (flares, engines, OUTBOUND), in one even sweep */
static int selftest(void){ static const u16 fr[4]={10520,24150,34700,65535}, pa[4]={60,1,135,1050}; static const u8 pg[4]={6,5,4,2}, vo[4]={3,4,5,2}, wt[4]={18,17,24,15}, cf[4]={0xeb,0xec,0xed,0xf1};
  if(cut())return 1; CALL(0x225c)(); CALL(0x9794)(2); for(int i=0;i<15;i++){ delay(50); if(cut())return 1; } CALL(0x1b280)();
  for(int n=0;n<4;n++){ int g=CFG[1]==1, tn=CFG[cf[n]], k=CALL(0x14dee)(tn), v=CFG[5]==1, W=v?wt[n]:k, las=n==3, i=0; *(volatile u8*)0x200001e0=g?pg[n]:4; *(volatile u8*)0x20000edc=21;
    CALL(0x90d4)(las?4:n+5,las?-1:fr[n],las?1:8,las?0:n+1); *(volatile u8*)0x200001e2=1; DEMO=1; my_alert(g?pa[n]:135);
    int T=50*W+100*k+280, u=0; while(u<T){ if(cut()){ (*(void(**)(void))0x200000e4)(); CALL(0x1fae8)(); return 1; } if(i<3&&u>=i*(50*k+36)){ int q=k*35; *(volatile u8*)0x20000179=i==2?W:k; if(i++==2&&v) CALL(0x1fa68)(vo[n]); else { CALL(0x1fa68)(CALL(0x14d9c)(tn)); *(volatile u32*)0x40004928=0; *(volatile u16*)0x20000394=q<50?50:q; *(volatile u8*)0x20000392=1; } } MS=0; int s=u*144/T; if(s>70&&!las){ AWAY|=1; TURN=s>115?15:(s-70)/3; } if(s>72)s=144-s; if(s>64)s=64; if(!las){ ST[11]=s/8; SMO=s; } show(); int e=MS, d=e<47?50-e:3; if(d>T-u-e)d=T-u-e; if(d<0)d=0; delay(d); u+=e+d; } }
  return 0; }
/* cut short or not, it leaves nothing behind: a real signal from here on is a new one, and home has no alert to say CLEAR to */
MZ int my_self(void){ int r=selftest(); DEMO=0; ALERT=0; return r; }
/* what is left of the stock alert drawing routine at 0x77e0: the flags it keeps, none of its pictures. checked against the original by tools/statecheck.py */
MZ void my_state(volatile u8*s,int r7,int lvl){ int k=s[0], l=B8(0x20000364), e=B8(0x200001e2);
  if(l!=k){ if((k==2&&!B8(0x2000036d)&&B8(0x20000370)!=3)||(k==3&&l!=3&&!B8(0x2000036d)&&B8(0x20000370)!=2)) CALL(0x361c)(); r7=CALL(0x90a0)(k,l)!=1; B8(0x20000364)=k; }
  if(r7==1){ B8(0x20000363)=0; B8(0x20000362)=0; if(!CFG[0xdb]&&lvl==-1&&!CALL(0x57b4)(k)){ CALL(0x58c0)(); CALL(0x94c8)(B8(0x200001e0)); CALL(0x9668)(-1); CALL(0x9e68)(); } }
  B8(0x200001ab)=0; int z=r7==1&&(k==5||k==6||(k>9&&k<13)); if(e==2){ if(B8(0x200001b0)==1){ B8(0x20000365)=!B8(0x20000365); z=1; } } else B8(0x20000365)=0;
  if(z){ B8(0x200001b0)=0; *(volatile u16*)0x200001b2=0; }
  if(k==2||k==3) B8(0x200001e2)=k==2&&s[4]==2&&B8(0x20000397)==1?5:B8(0x2000036d)||B8(0x20000370)!=5-k?1:k+4;
  if(k==4){ int w=*(volatile int*)(s+4); if(w==1)B8(0x20000363)=0; else if(!w)B8(0x20000363)=1; int n=B8(0x20000362)+1; if(n==5){ n=0; B8(0x20000363)=!B8(0x20000363); } B8(0x20000362)=n; }
  if(k==10) *(volatile int*)(s+8)-=5000;
  CALL(0x5d30)(); }
/* every alert screen. The stock routine runs first, for its state and timing, with its drawing shut off */
extern void stock_alert(int); extern void stock_frame(int,int,int); extern void stock_flag(int);
void my_alert(int a){ volatile u8*s=(volatile u8*)0x20000abc; int k=s[0], sub=s[4]; if(k==2&&sub>2) return;
  if(k<2||k>12||k==9){ stock_alert(a); return; }
  GATE=SHUT; stock_alert(a); GATE=0; *(volatile u8*)0x20000361=0;          /* stock would put its own speed box back, over our picture, a moment after an alert starts */
  int w=*(volatile u8*)0x200001e2, mu=w==3||w==8;
  if(k==4) my_laser(mu); else if(k>4){ int f=*(volatile int*)(s+8); if(k>=10&&f>28000)f-=5000; my_band(k,s[4],s[12],f,mu); }
  else { int nu=ALERT!=(k==2?3:4)||ST[10]!=sub, q=QUIETN+1; QUIETN=q>200?200:q; ALERT=k==2?3:4; ST[10]=sub; ST[12]=s[8]; FREQ=*(volatile u16*)(s+6); if(nu||q>5) show(); }
  *(volatile u8*)0x200001ab=1; }                                   /* stock stops the heartbeat here; keep it for the animation */
void my_frame(int a,int b,int c){ if(CFG[0xd1]!=1){ stock_frame(a,b,c); return; } GATE=SHUT; stock_frame(a,b,c); GATE=0; }
void my_flag(int a){ if(CFG[0xd1]!=1) stock_flag(a); }

/* ---- menus and messages ---- */
#define MSG ((volatile u8*)0x20000acc)
static void glyphs(int y,int y0,int c){ int n=*(volatile int*)(MSG+0x2c),w=0; if(n>18)n=18; const u8*F=(const u8*)0x2c024; for(int i=0;i<n;i++) w+=F[MSG[i]*49]; int l=(176-w)/2, x; if(l<1)l=1; x=l;
  for(int i=0;i<n;i++){ const u8*g=F+MSG[i]*49; dot(g+1,2,g[0],24,x-1,y0,y,INK);dot(g+1,2,g[0],24,x+1,y0,y,INK);dot(g+1,2,g[0],24,x,y0+1,y,INK);dot(g+1,2,g[0],24,x,y0-1,y,INK); x+=g[0]; } x=l;
  for(int i=0;i<n;i++){ const u8*g=F+MSG[i]*49; dot(g+1,2,g[0],24,x,y0,y,c); x+=g[0]; } }
static void inkreset(void){ int*x=*(int**)0x200001a4; x[0]=0; x[1]=((int*)0x200001d8)[1]; }
static void head(const char*s,int y,int c,int w){ text(s,6,3,y,c); hl(6,169,13,y,G4); hl(6,6+w,13,y,c); }
/* one instrument page for the two big moments: a scope that closes on its target, a filled call-out, the news, and live readings under it */
static void scope(int y,int dk){ int d=y-30, hw=0; while((hw+1)*(hw+1)+d*d<=26*26)hw++; if(d<=26&&d>=-26) for(int i=-hw;i<=hw;i++) if((i^y)&1||hw-(i<0?-i:i)>1) LINE[30+i]=PAN; ringc(30,30,26,y,dk); ringc(30,30,14,y,G4); }
static void callout(const char*tag,int c,int dk,int wi,int y){ int tg=tw(tag)+13; if(y<4||y>14)return; int e=(14-y)/2; span(62+e,wi,c); if(wi==tg) plain(tag,69+e/4,6,y,INK); hl(62+wi+8,172,14,y,dk); }
/* kinds: 0 gps found, 1 gps lost, 2 self test, 3 mute memory, 4 auto mute memory, 5 asks whether to delete a mute memory, 6 mute on, 7 mute off, 8 a mute memory is deleted */
#define PRESSED ((int(*)(void))0x2501)()      /* any button down, the check stock makes for the second press */
#define HELD (*(volatile u8*)0x2000037c)      /* 1 until the button has been let go. stock sets it after its message is drawn; the card does so before, because it watches the button while it draws */
MZ static void card(int kind,int t0){ static const char*const tags[9]={"NAV LOCK","NO SIGNAL","WEAPONS CHECK","MUTE MEMORY","AUTO MUTE","MUTE MEMORY","SILENCED","SOUND ON","MUTE MEMORY"}, *const news[9]={"CONNECTED","NO GPS","SELF TEST","SILENCED","SILENCED","DELETE","MUTE ON","MUTE OFF","DELETED"}; int c=kind==1||kind==5?AM:kind>2&&kind<7?CY:G1, dk=dim(c), f=*(volatile u16*)0x20000090; const char*tag=tags[kind], *a=news[kind]; int tg=tw(tag)+13;
  static const s8 sat[4][2]={{-19,-14},{17,-18},{20,9},{-13,17}};
  if(kind>4)HELD=1; for(int p=0;p<=12;p+=1+(kind==1&&p<8&&p&1)){          /* NO GPS leaves four pictures out: its voice is long, and stock hears no signal until it ends */ World w; MS=0; begin(&w,1,t0+p,0,8,0); w.sc=0; w.ev=0; int k=12-p, cx=30, cy=30, bw=17+k*k/6+(p==11?-2:0), wi=p*tg/7; if(wi>tg)wi=tg;
    for(int y=0;y<60;y++){ world(&w,y); int d=y-cy; scope(y,dk); { int s=(p*85+128)&1023; ray(cx,cy,cx+(Q(s+256)*25>>7),cy+(Q(s)*25>>7),y,p<12?c:G4); }
      if(kind<2){ for(int i=0;i<4;i++) if(p>=i*2+1){ int sx=cx+sat[i][0],sy=cy+sat[i][1]; if(kind==0&&p>i*2+2) ray(cx,cy,sx,sy,y,(p<12&&(p+i)&1)?CY:G2); if(y==sy)span(sx-3,7,kind?GRY:CY); if(y==sy-1||y==sy+1){ span(sx-3,2,kind?GRY:CY); span(sx+2,2,kind?GRY:CY); dab(sx,WHT); } if(y==sy)dab(sx,WHT); }
        int q=y-(cy-5); if(q>=0&&q<11){ static const u8 pl[11]={0,0,0,1,3,5,5,0,1,2,2}; span(cx-pl[q],2*pl[q]+1,kind?GRY:WHT); } }
      else if(kind==2) jet(0,cx,cy,72+p*4,0,y,0);
      else { int off=kind!=5&&kind<7&&p>8, m=d<0?-d:d; if(!off) for(int i=0;i<3;i++) ringc(cx,cy,5+(i*7+p*2)%20,y,i?AMD:AM); if(m<8){ if(m<3)span(cx-7,4,WHT); int z=m>2?m-2:0; span(cx-4+z,8-z,WHT); } if(off) for(int i=0;i<3;i++) ray(cx-11+i,cy+11,cx+9+i,cy-11,y,i==1?RED:INK); }
      brk(cx-bw,cy-bw*3/4,cx+bw,cy+bw*3/4,5,p>10?2:1,y,p>10?WHT:c);
      if(p>1) callout(tag,p==8?WHT:c,dk,wi,y);
      if(p>4){ if(kind==4&&f>9999) num(f,5,2,2,66,21,y,CY); else textv(a,64,kind?20:26,y,WHT,kind?2:3); }
      if(p>6&&kind){ if(kind!=2) text(kind==1?"STILL SEARCHING":kind==5?"PRESS MUTE AGAIN":kind==6?"ON WATCH":kind==7?"AUDIO LIVE":kind>7?"ALERTS AGAIN":"MARKED FRIENDLY",64,47,y,c);
        else { static const char*const n[4]={"X","K","KA","LASER"}; static const u8 cl[4]={G1,AM,RED,RED}; int x=64; for(int i=0;i<4;i++){ int m=tw(n[i])+8, on=p>7+i; if(y>=42&&y<56){ if(on){ if(y>=43&&y<55)span(x,m,cl[i]); plain(n[i],x+4,46,y,INK); } else { frame(x,43,x+m-1,54,y,G3,PAN); plain(n[i],x+4,46,y,G3); } } x+=m+5; } } }
      outp(y,&w); if(kind>4&&(y&31)==25){ if(!PRESSED)HELD=0; else if(!HELD)return; } }
    if(kind==2?cut():key())return; int d=(kind==2?47:28)-MS; delay(d<2?2:d); } }          /* a step takes as long however fast it is drawn; delay() starts the counter over */
MZ void my_menu(int page){ inkreset(); if(MSG[0]==39&&MSG[1]==48&&(DIR&15)>8)DIR=8; cover(); OUTN=0; tick(2); World w; SWM+=40; int t=TK; begin(&w,1,t,0,8,0); w.sc=0; w.ev=0;
  int gps=MSG[0]=='G'-32&&MSG[1]=='P'-32&&MSG[2]=='S'-32, st=MSG[0]=='S'-32&&MSG[1]=='e'-32&&MSG[2]=='l'-32&&page==2, no=0; int n=*(volatile int*)(MSG+0x2c); for(int i=0;i+1<n&&i<17;i++) if((MSG[i]=='N'-32&&MSG[i+1]=='o'-32)||(MSG[i]=='O'-32&&MSG[i+1]=='f'-32)) no=1;
  int mm=0; if(n>10&&n<17&&MSG[n-1]=='y'-32) mm=MSG[0]=='M'-32?3:MSG[0]=='A'-32?4:0; if(n==16&&MSG[4]=='M'-32&&MSG[15]=='?'-32) mm=5; if((n==7||n==8)&&MSG[1]=='u'-32) mm=n-1; if(page==4)mm=8; if(page==4||(page==2&&(gps||st||mm))){ card(mm?mm:st?2:no?1:0,t); return; }
  int own=page==3, set=page==1||own, pos=((int(*)(int))0x5b85)(CFG[0])*10/11; const char*tag=gps&&!own?"NAVIGATION":set?"SETTINGS":"SHIMRADAR";          /* stock works the position out in the code we skip */
  int c=gps&&no?AM:G1;
  for(int y=0;y<60;y++){ world(&w,y); head(tag,y,c,54); if(set&&(own||*(volatile u8*)0x2000033c==1)){ hl(90,169,7,y,G3); int r=y-3,k=90+clampi(pos,0,79); if(r>=0&&r<8) span(k-(8-r)/2,8-r,WHT); } if(!own)glyphs(y,20,WHT); else if(y>16&&y<58)span(2,172,INK); brk(2,17,173,57,7,1,y,c==AM?AMD:G3); outp(y,&w); } }
#define CARDN 7                               /* 50 ms steps a card takes, as in patch.py */
/* "Delete Completed" after the second press on a friendly signal (0x309e; stock says the same words in five other places, and those keep the plain page). stock starts the voice first and we draw while it speaks:
   the card's steps come off its wait, so no longer deaf than stock. with the voice off stock does not wait at all and nobody could read it: ten steps more then. press: as for the other cards */
void my_del(void){ volatile u8*n=(volatile u8*)0x20000179; if(!*n)*n=CARDN+10; CALL(0x2d5c)(); CALL(0x9794)(4); B8(0x20000386)=0; }
__attribute__((naked)) void t_del(void){ __asm__("bl my_del\n movs r4,%0\n b.w del_end"::"i"(CARDN)); }
/* the expert pages that stock draws itself (rear balance, K filter): it used to put its position line there. now our page, and our colours for what it writes */
void my_item(void){ my_menu(3); volatile u32*c=(volatile u32*)0x200001d8, *pen=*(volatile u32*volatile*)0x200001a4; c[0]=c[1]=pen[1]=0xffff; pen[0]=0; }
MZ void my_vol(int lv,int tmp){ inkreset(); cover(); OUTN=0; tick(2); if(lv>8)lv=8; World w; begin(&w,1,TK,0,8,0); w.sc=0; w.ev=0;
  const char*tag=tmp?"TEMP VOLUME":"VOLUME"; int c=lv>6?RED:lv?G1:CY;
  for(int y=0;y<60;y++){ world(&w,y); scope(y,dim(c)); callout(tag,c,G3,tw(tag)+13,y); num(lv,1,9,0,20,18,y,WHT);
    for(int k=0;k<8;k++){ int on=k<lv, h=5+k*3, a=384+k*110; disc(30+(Q(a+256)*21>>7),30+(Q(a)*21>>7),2,y,on?Q0+k:OFF); if(y<=45&&y>=44-h){ int x=62+k*13+(44-y)/4; span(x-1,13,INK); if(y<45&&y>44-h) span(x,11,on?(y==45-h?U0+k:Q0+k):OFF); } }
    text(lv?"AUDIO LIVE":"SILENCED",64,49,y,c); outp(y,&w); } }
void my_bg(int x,int y,int w,int h,unsigned p){ (void)x;(void)w;(void)h;(void)p; if(GATE==SHUT) return; cover(); for(y=0;y<60;y++){ span(0,176,INK); brk(1,1,174,58,7,1,y,G3); out(y); } }
/* ---- take-off ---- */
R6 static void runway(int y,int hy,int v,int shx){ int d=y-hy; if(d<=0)return; int e=4+d*3/2; span(88+shx-e,2*e+1,RW); 
  for(int k=0;k<9;k++){ int z=k*64-(v&63)+10; if(z<4)continue; int yy=600/z, y2=600/(z+24); if(d<=yy&&d>y2) span(88+shx-d/20,d/10+1,T1); int r=yy/9; for(int g=-1;g<2;g+=2) disc(88+shx+g*(5+yy*7/4),hy+yy,r>4?4:r,y,yy>26?F1:RL); } }
/* one shot of three seconds: rolling, up and away, the camera rises after the jet into deep space, and the name lights up. u is milliseconds */
void galaxy(int u,int pan,int gx,int gy,int gl,const u16*p,void*w,void(*bg)(void*,int));
int ss(int v);
R1 static void film(void*W,int y){ World*w=W; int u=w->eu, hy=w->hy>>8, v=u<350?0:u-350, sh=u<350?(u/35&1?1:-1):0; if(hy-y<96&&hy<76) { world(w,y); for(int x=0;x<176;x++) if(issky(x)) LINE[x]=255; runway(y,hy,v*v/420,sh); } else for(int x=0;x<176;x++) LINE[x]=255;
  if(w->first<0){ cv_row(w,y); return; } int s=w->sx, cx=w->mk+sh; if(s<16)return; jet(6,cx,w->sy,s,w->ex,y,s<80?E4:0); for(int g=-1;g<2;g+=2) disc(cx+(g*(s*400>>13)*Q(w->ex+256)>>7),w->sy+(g*(s*400>>13)*Q(w->ex)>>7),s/45,y,F1); }          /* without the extra memory: the flat jet */
/* a spot the driver marked: the GPS chip announces it again each time it has lost it and found it (a bend, a red light, slow traffic), and stock then speaks and shows the page again.
   MARK follows the last one announced: 1080 + how far off it should be by now, in units of 1/3.6 metre, less the speed (km/h) at each fix; 0 = none, or 300 metres past it. the same spot, give or take 60 m, is not announced twice. it lives at the far end of the stack, 1500 bytes under the deepest use */
#define MARK (*(volatile u16*)0x20000ef8)
MZ u32 my_spot(int k){ volatile u8*b=(volatile u8*)0x20000618; int m=MARK, e=(b[0x96]&127|(b[0x97]&127)<<7)*18/5, x=m<1080?0:m-1080; if(k==2) MARK=e+1080; if(k!=2||!m||e>x+216||e<x-216) B8(0x20000051)=k; return 0x20000618; }
MZ unsigned long long my_fix(void){ int m=MARK, v=GPS[0]==1?GPS[4]:0; MARK=m>v?m-v:0; return 0x2000008900000001ull; }
MZ static void film1(int a){ (void)a; u32 n=0; for(volatile u32*p=(volatile u32*)0x20001ef8;p<(volatile u32*)0x20001fe0;){ n=n*33+*p; *p++=0; }          /* all of our memory but the colours, which every picture sets */
  MARK=0; PHV=4300; DIR=15; CLPE=22; World w; int u=0, set=0, hi=highok(), cv=hi&&bigok();
  while(u<2700){ if(u>=1260&&!set){ set=1; CALL(0xd994)(); CALL(0xd31c)(); }          /* the radar chip gets its settings 1.3 s in, about when stock sends them, in case it said it was ready before anyone listened */
    MS=0; if(cut())break; int pan=100-(ss((u-500)*256/1080)*100>>8), v=u<350?0:u-350, k=ss((u-350)*256/1250); TK=0; SWM=v*v/450; begin(&w,-1,u/35,0,0,0); w.red=40; w.ev=0; w.sc=0; w.eu=u; w.hy=(30+100-pan)*256;
    w.sx=300*160/(160+(v*v>>10))-v/70; w.mk=88+(k*40>>8); w.sy=40-(k*27>>8)-(Q(k*2)*4>>7); w.ex=Q(k*2)*50>>7; int gl=u<1300?0:u<1500?(u-1300)*3:u<1700?600-(u-1500)*12/5:120;
    w.first=0; if(cv&&guard(&w,(void(*)(void*))c_film)){ u+=MS+1; continue; }          /* left half way: a signal ends the film (cut, above), any other message only starts the picture over */
    galaxy(u,pan,w.mk,w.sy,gl,pal,&w,film); if(cut())break; int e=MS, d=e<34?36-e:2; delay(d); u+=e+d; }   /* the wait starts the counter over, so add up as we go */
  TK=0; SWM=n>>8; { u32 r=dice(); int b=opt.bg; BANR=(r>>13&3)|(hi?128|(b<4?b:r>>9&3)<<4:0); PHV=opt.start; } }
MZ void boot_anim(void){ big(0,film1); }
/* BANR: bits 0-2 the banner, bit 3 the landmark waits (bghold), bit 7 the extra flash is whole, 4-5 the background of this drive, 6 which half of its loop (turned over when the heading passes north).
   SWM: the junk left in memory at power-on is one more thing that differs: it says where the scenery starts, and goes into dice() */
/* ms until stock has to start its next beep. its sounds wait in a ring of 30, 12 bytes each: the number at +2 (below 0 is a pause), the time left at +4. an empty ring: 99, nothing on, or 0 if we were waiting for its next beep (w): stock fills it a moment later */
static int soundleft(int w){ const volatile int*q=(const volatile int*)0x200003a0; int i=q[0], r=0; if(i==q[1])return w?0:99; do{ r+=*(volatile int*)(0x20000d28+12*i); i=i<29?i+1:0; }while(i!=q[1]&&r<99&&*(volatile s16*)(0x20000d26+12*i)<0); return r; }
#define BEAT (*(volatile u16*)0x200001ae)          /* stock's count to the next heartbeat, 50 */
/* 50 ms heartbeat. stock starts the next beep only between two of our pictures: a picture that would still be on when a beep ends waits and comes right after the next one has started (at most four short waits, then it comes anyway).
   OUTN in an alert: how long the last picture took, in 4 ms steps, times 16, plus the waits so far. after a picture of more than 40 ms one beat is left out */
void my_tick(void){ volatile u8*go=(volatile u8*)0x200001ac; if(!*(volatile u8*)0x200001c6||!*go) return; *go=0; int m=*(volatile u8*)0x20000349;
  if(m==1&&CFG[0xd1]==1) my_scan(0); else if(m==2&&ALERT-1u<4){ int o=OUTN, n=o&15, p=(o>>4)*4+4, r=soundleft(n); if(r<p&&n<4){ OUTN=o+1; BEAT=r<46?47-r:0; return; } if(p>43&&!n){ OUTN=o+1; return; }
    QUIETN=0; if(n) BEAT=10; int a=MS; show(); a=(u16)(MS-a); OUTN=(a>60?15:a/4)<<4; } }
__attribute__((naked)) void lcd_x(int x){ __asm__("movs r1,#0x15\n mov.w r2,#0x60000000\n strb r1,[r2]\n strb r0,[r2,#1]\n movs r1,#0xaf\n strb r1,[r2,#1]\n bx lr\n .ltorg"); }
__attribute__((naked)) void lcd_y(int y){ __asm__("movs r1,#0x75\n mov.w r2,#0x60000000\n strb r1,[r2]\n strb r0,[r2,#1]\n movs r1,#0x3b\n strb r1,[r2,#1]\n bx lr\n .ltorg"); }
__attribute__((naked)) void lcd_px(int c){ __asm__("push {r3}\n ldr r3,=0x20001f00\n ldrh.w r1,[r3,#0xc6]\n movw r2,#0xa55a\n cmp r1,r2\n beq 1f\n uxth r0,r0\n lsrs r1,r0,#8\n mov.w r2,#0x60000000\n strb r1,[r2,#1]\n strb r0,[r2,#1]\n1: pop {r3}\n bx lr\n .ltorg"); }
__attribute__((naked)) void t_clr(void){ __asm__("ldr r0,=0x20001f00\n movs r1,#0\n strh.w r1,[r0,#0xc6]\n push {r4,lr}\n movs r0,#0\n b.w clr_resume\n .ltorg"); }

__attribute__((naked)) void t_menu(void){ __asm__("mov r0,r7\n bl my_menu\n b.w menu_end"); }
__attribute__((naked)) void t_vol(void){ __asm__("ldr r0,=0x200003b0\n ldrb r0,[r0]\n movs r1,#0\n bl my_vol\n b.w vol_end\n .ltorg"); }
__attribute__((naked)) void t_tvol(void){ __asm__("ldr r0,=0x200003b4\n ldrb r0,[r0]\n movs r1,#1\n bl my_vol\n b.w tvol_end\n .ltorg"); }
/* left panel: skipped whenever I paint it myself */
/* stock's home page asks here whether it is in dark mode. there, and with Main Display on time or mode only, stock draws the page and my_scan never runs: so an alert that has ended is forgotten here, and the sky of the next one gets its time of day */
int my_home(void){ DEMO=0; int d=CALL(0x8cf8)(); if(d==1||CFG[0xd1]!=1){ if(ALERT){ nopack(); if(EVT%64==22)EVT|=32; ALERT=SMO=OUTN=CLR=0; } skytick(); } return d; }
__attribute__((naked)) void t_left(void){ __asm__("push {r0,r2}\n ldr r1,=0x20001f08\n ldrb r1,[r1]\n cbnz r1,2f\n adds r1,r0,#1\n bne 1f\n ldr r1,=0x20000349\n ldrb r1,[r1]\n cmp r1,#1\n bne 1f\n ldr r1,=0x200008ec\n ldrb.w r1,[r1,#0xd1]\n cmp r1,#1\n bne 1f\n pop {r0,r2}\n bx lr\n"
 "2: pop {r0,r2}\n bx lr\n1: pop {r0,r2}\n push {r4,r5,r6,lr}\n mov r5,r0\n b.w left_resume\n .ltorg"); }

__attribute__((naked)) void stock_alert(int a){ __asm__("push {r4,r5,r6,lr}\n mov r4,r0\n b.w alert_resume"); }
__attribute__((naked)) void stock_frame(int a,int b,int c){ __asm__("b.w frame_entry"); }
__attribute__((naked)) void stock_flag(int a){ __asm__("b.w flag_entry"); }

