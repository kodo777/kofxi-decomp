/* NON-MATCHING best attempt: best 90.2%: globals now g_bc9_* (D_9BCAxx names gone, old attempt no longer linked); target uses separate D_364D24 symbol (needs calib row). Remaining diffs invariant to source: t in r12 vs r8, madd.s and add.s fs/ft swapped, D_364D24 lw before lhu of g_bc9_s. Tried operand orders of interpolation (x0+frac*d, x0+d*frac, d*frac+x0), y1+1.0f both ways, c1 temp before h temp: no change. Next: permuter, or a float temp for d=x1-x0 / frac declared first. */
/* NON-MATCHING best attempt: best 90.2%. Needs calib row 0x364D24 D_364D24 (removed when parked). Globals renamed D_9BCAxx -> g_bc9_*.
   Diffs: t loaded into r12 (target) vs r8; madd.s fs/ft swapped; add.s fs/ft swapped; D_364D24 lw before lhu of g_bc9_s.
   Tried without effect on these: x0+frac*d, x0+d*frac, d*frac+x0; y1+1.0f vs 1.0f+y1; separate D_364D24[] array; c1 temp before h temp. */
#include "symbols.h"

typedef struct GV {
    float x, y, z;
    unsigned int c;
} GV;

typedef struct GF { float f; char pad[0x7c]; } GF;
typedef struct GH { unsigned short h; char pad[0x7e]; } GH;

extern GF g_bc9_0[];
extern GF g_bc9_1[];
extern GF g_bc9_2[];
extern GF g_bc9_4[];
extern GF g_bc9_6[];
extern GH g_bc9_s[];
extern unsigned int D_364D20[];
extern unsigned int D_364D24[];
extern void FUN_00304b30(GV *v, int n, int m);

/* FUN_0018feb0 0x18FEB0, 528 bytes */
void FUN_0018feb0(int i)
{
    GV v[8];
    int t = g_sides[i].i3c;
    int idx = t / 112;
    float x0 = g_bc9_0[i].f;
    float x1 = g_bc9_6[i].f;
    float xm;
    float y0, y1, z;
    unsigned int c1, h;

    v[0].x = x0;
    v[6].x = x1;
    v[7].x = x1;
    xm = (x1 - x0) * ((float)(t % 112) / 112.0f) + x0;
    v[1].x = x0;
    v[2].x = xm;
    v[3].x = xm;
    v[4].x = xm;
    v[5].x = xm;
    v[0].y = g_bc9_1[i].f;
    y1 = g_bc9_4[i].f;
    v[1].y = y1;
    if (g_9cb280 == 1) v[1].y = y1 + 1.0f;
    y0 = v[0].y;
    y1 = v[1].y;
    z = g_bc9_2[i].f;
    v[2].y = y0; v[3].y = y1; v[4].y = y0; v[5].y = y1;
    v[6].y = y0; v[7].y = y1;
    v[0].z = z; v[1].z = z; v[2].z = z; v[3].z = z;
    v[4].z = z; v[5].z = z; v[6].z = z; v[7].z = z;
    if (idx >= 2 && (g_9bda70 & 1)) idx = 4;
    c1 = D_364D24[idx];
    h = g_bc9_s[i].h << 24;
    v[0].c = c1 | h;
    v[1].c = v[0].c; v[2].c = v[0].c; v[3].c = v[0].c;
    v[4].c = D_364D20[idx];
    if (idx != 0) v[4].c |= h;
    v[5].c = v[4].c;
    v[6].c = v[4].c;
    v[7].c = v[4].c;
    FUN_00304b30(v, 8, 1);
}
