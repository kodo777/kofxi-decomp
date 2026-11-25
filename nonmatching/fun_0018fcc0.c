/* NON-MATCHING best attempt: best 58.6%: optsweep hint 'peephole off' is wrong here (54.9%, 492 bytes: adds andi 0xff/0xffff zero-extends after lbu/lhu the target lacks); swapping madd operand order (frac*(x1-x0)) changes nothing; y as six pairwise statements v[2].y=v[0].y; v[3].y=v[1].y; ... now gives target's y store order 34,44,54,74,64,84 (kept, still 58.6%). Remaining: target computes idx (sra+srl sign add, kept in v0 to the beqz) right after the x loads and before the y0 load, and does mfhi for t%112 after the g_9cb280 lbu; ours computes idx late, t in a4 vs t0, i<<7 in a1 vs a3; D[idx+1] loaded (a2) before the lhu of g_bc7_s in target */
#include "symbols.h"

typedef struct GV {
    float x, y, z;
    unsigned int c;
} GV;

typedef struct GF { float f; char pad[0x7c]; } GF;
typedef struct GH { unsigned short h; char pad[0x7e]; } GH;

extern GF g_bc7_0[];
extern GF g_bc7_1[];
extern GF g_bc7_2[];
extern GF g_bc7_4[];
extern GF g_bc7_6[];
extern GH g_bc7_s[];
#define D_9BC9C0 g_bc7_0
#define D_9BC9C4 g_bc7_1
#define D_9BC9C8 g_bc7_2
#define D_9BC9D0 g_bc7_4
#define D_9BC9D8 g_bc7_6
#define D_9BC9FC g_bc7_s
extern unsigned int D_364D00[];
extern void FUN_00304b30(GV *v, int n, int m);

/* FUN_0018fcc0 0x18FCC0, 496 bytes */
void FUN_0018fcc0(int i)
{
    GV v[8];
    int t = g_sides[i].i38;
    int idx = t / 112;
    unsigned int a;
    float x0 = D_9BC9C0[i].f;
    float x1 = D_9BC9D8[i].f;

    v[1].x = v[0].x = x0;
    v[0].y = D_9BC9C4[i].f;
    v[7].x = v[6].x = x1;
    v[1].y = D_9BC9D0[i].f;
    v[5].x = v[4].x = v[3].x = v[2].x =
        x0 + ((float)(t % 112) / 112.0f) * (x1 - x0);
    if (g_9cb280 == 1) v[1].y += 1.0f;
    v[2].y = v[0].y;
    v[3].y = v[1].y;
    v[4].y = v[0].y;
    v[5].y = v[1].y;
    v[6].y = v[0].y;
    v[7].y = v[1].y;
    v[7].z = v[6].z = v[5].z = v[4].z = v[3].z = v[2].z = v[1].z = v[0].z = D_9BC9C8[i].f;
    a = D_9BC9FC[i].h << 24;
    v[3].c = v[2].c = v[1].c = v[0].c = D_364D00[idx + 1] | a;
    v[4].c = D_364D00[idx];
    if (idx != 0) v[4].c = D_364D00[idx] | a;
    v[7].c = v[6].c = v[5].c = v[4].c;
    FUN_00304b30(v, 8, 1);
}
