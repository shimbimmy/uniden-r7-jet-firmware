/* five new visitors: black hole, street race, shark fin, sandstorm, stampede. one file each */
static int moonlit(World*w,int i,int r);
static u32 hs(u32 n){ return n*0x9E3779B1u>>24; }                                                             /* 0-255, looks random */
static int rise(World*w,int x){ return clampi((w->hy+(x-88)*w->tr>>8)-37,-4,2); }                              /* how far the ground here has tilted up or down */
#include "nv_hole.c"
#include "nv_mesh.c"
#include "nv_race.c"
#include "nv_sky.c"
#include "nv_fin.c"
#include "nv_sand.c"
#include "nv_herd.c"
