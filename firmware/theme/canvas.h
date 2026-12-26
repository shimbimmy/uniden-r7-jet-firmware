/* the canvas, for shark.c and hot.c */
#define CW 176
#define CH 60
#define CV ((u8*)0x20008000u)          /* the picture */
#define CZ (CV+CW*CH)                    /* how near each dot is, for solids */
#define CD (CZ+CW*CH)                    /* smoke: how thick, two dots wide a cell */
#define CL_ (CD+CW*CH/2)                 /* and how much light it catches */
#define CHZ ((s16*)(CL_+CW*CH/2))        /* the row of the horizon in each column */
#define CSK ((s16*)(CL_+CW*CH/2)+CW)     /* the top of what stands on it */
#define LT 240
static inline __attribute__((always_inline)) int cmask(int m,int x,int y){ int h=CHZ[x], k=CSK[x]; return !m||m==5||(m==1?y>h+1:m==2?y>=k&&y<=h+1:m==3?y<k:y>=k); }
static inline __attribute__((always_inline)) int clv(int v,int d){ v=v*4+d*16-5>>8; return v>4?4:v; }
typedef struct{ s16 x,y,z,f; } Pt;          /* a corner on the screen: 1/16 px, and how near it is (0-255) */
typedef struct{ int x,s,c,Z,h0,tr; } Cam;          /* Z: how far away, 1/16 unit */
#define EYE 82
#define FOC 95
/* which spot of the ground lies under dot x, y, in the thing's own units */
int c_un(const Cam*m,int x,int y,int cz,int*A,int*B);
typedef struct{ u8*px,*zb; int W,H; Pt*T; const s8(*v)[3]; int lx,ly,lz; const u8(*ct)[4]; int flip,sh,th; } Solid;          /* l: the light, as the model sees it. ct: for each colour of the model its three tones, and how much nearer it counts. sh: the bit of a panel's last byte that says: once more, mirrored. th: how squarely a panel must face the light for its brightest tone */
