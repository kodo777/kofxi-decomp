/* NON-MATCHING best attempt: best 99.9%: pragma opt_dead_assignments off + v[1].y += 1.0f (fixed add.s swap) + calib row 0x364D24 D_364D24 (re-add). Left: t in r12 vs r8 and madd.s fs/ft swapped; lerp operand orders invariant. Next: permuter (register-only), or temp for frac/d */
/* NON-MATCHING best attempt: best 99.9% (with calib row 0x364D24 D_364D24, removed when parked: re-add it first).
   #pragma opt_dead_assignments off (push/pop) fixed the scheduling; `v[1].y += 1.0f` fixed add.s (y1+1.0f / 1.0f+y1 did not).
   Left: t in r12 (target t0) vs r8 (a4); madd.s fs/ft swapped (target d*frac: fs=sub.s result f2).
   Lerp operand orders x0+d*frac, frac*d+x0, d*frac+x0 all give the same madd.s. */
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
#pragma push
#pragma opt_dead_assignments off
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
    xm = x0 + (x1 - x0) * ((float)(t % 112) / 112.0f);
    v[1].x = x0;
    v[2].x = xm;
    v[3].x = xm;
    v[4].x = xm;
    v[5].x = xm;
    v[0].y = g_bc9_1[i].f;
    y1 = g_bc9_4[i].f;
    v[1].y = y1;
    if (g_9cb280 == 1) v[1].y += 1.0f;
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
#pragma pop
