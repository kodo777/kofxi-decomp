/* NON-MATCHING best attempt: best 90.2%: sizes equal (520). Remaining: madd.s/add.s operand order (swapping source operands had no effect), c1 table lw must precede lhu of D_9BCA3C (ours loads lhu first), D_364D24 base used for tbl[idx+1]. Fixed vs sibling 18fcc0: field is Side.i3c, verts 0-3 get c1, v4 gets tbl[idx] (|= h<<24 if idx), v5-7 copy v4, y/z loads after x interpolation. Sibling 0x18fcc0 likely same fix. */
#include "symbols.h"

typedef struct GV {
    float x, y, z;
    unsigned int c;
} GV;

typedef struct GF { float f; char pad[0x7c]; } GF;
typedef struct GH { unsigned short h; char pad[0x7e]; } GH;

extern GF D_9BCA00[];
extern GF D_9BCA04[];
extern GF D_9BCA08[];
extern GF D_9BCA10[];
extern GF D_9BCA18[];
extern GH D_9BCA3C[];
extern unsigned int D_364D20[];
extern void FUN_00304b30(GV *v, int n, int m);

/* FUN_0018feb0 0x18FEB0, 528 bytes */
void FUN_0018feb0(int i)
{
    GV v[8];
    int t = g_sides[i].i3c;
    int idx = t / 112;
    float x0 = D_9BCA00[i].f;
    float x1 = D_9BCA18[i].f;
    float xm;
    float y0, y1, z;
    unsigned int c1;

    v[0].x = x0;
    v[6].x = x1;
    v[7].x = x1;
    xm = x0 + ((float)(t % 112) / 112.0f) * (x1 - x0);
    v[1].x = x0;
    v[2].x = xm;
    v[3].x = xm;
    v[4].x = xm;
    v[5].x = xm;
    v[0].y = D_9BCA04[i].f;
    y1 = D_9BCA10[i].f;
    v[1].y = y1;
    if (g_9cb280 == 1) v[1].y = 1.0f + y1;
    y0 = v[0].y;
    y1 = v[1].y;
    z = D_9BCA08[i].f;
    v[2].y = y0; v[3].y = y1; v[4].y = y0; v[5].y = y1;
    v[6].y = y0; v[7].y = y1;
    v[0].z = z; v[1].z = z; v[2].z = z; v[3].z = z;
    v[4].z = z; v[5].z = z; v[6].z = z; v[7].z = z;
    if (idx >= 2 && (g_9bda70 & 1)) idx = 4;
    c1 = D_364D20[idx + 1];
    v[0].c = c1 | (D_9BCA3C[i].h << 24);
    v[1].c = v[0].c; v[2].c = v[0].c; v[3].c = v[0].c;
    v[4].c = D_364D20[idx];
    if (idx != 0) v[4].c |= (D_9BCA3C[i].h << 24);
    v[5].c = v[4].c;
    v[6].c = v[4].c;
    v[7].c = v[4].c;
    FUN_00304b30(v, 8, 1);
}
