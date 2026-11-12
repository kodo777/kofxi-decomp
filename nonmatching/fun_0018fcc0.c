/* NON-MATCHING best attempt: best 47.7%: 8-vertex (x,y,z,color) quad built per-field from 6 separate stride-0x80 arrays at 0x9BC9C0..FC + table 0x364D00; ours 472 vs 488 bytes, early interleaved stores/idx (t/112) scheduling and reg alloc (a3 for i<<7) differ; tried struct-base ptr (worse), per-field externs, locals order, explicit t local */
#include "symbols.h"

typedef struct GV {
    float x, y, z;
    unsigned int c;
} GV;

typedef struct GF { float f; char pad[0x7c]; } GF;
typedef struct GH { unsigned short h; char pad[0x7e]; } GH;

extern GF D_9BC9C0[];
extern GF D_9BC9C4[];
extern GF D_9BC9C8[];
extern GF D_9BC9D0[];
extern GF D_9BC9D8[];
extern GH D_9BC9FC[];
extern unsigned int D_364D00[];
extern void FUN_00304b30(GV *v, int n, int m);

/* FUN_0018fcc0 0x18FCC0, 496 bytes */
void FUN_0018fcc0(int i)
{
    GV v[8];
    int t = g_sides[i].i38;
    int idx = t / 112;
    float x0 = D_9BC9C0[i].f;
    float x1 = D_9BC9D8[i].f;
    float y0 = D_9BC9C4[i].f;
    float y1 = D_9BC9D0[i].f;
    float xm;
    unsigned int c1, c2;
    float z;

    v[0].x = x0; v[1].x = x0;
    v[0].y = y0;
    v[6].x = x1; v[7].x = x1;
    xm = x0 + (x1 - x0) * ((float)(t % 112) / 112.0f);
    v[2].x = v[3].x = v[4].x = v[5].x = xm;
    if (g_9cb280 == 1) y1 = y1 + 1.0f;
    v[1].y = y1;
    z = D_9BC9C8[i].f;
    c1 = D_364D00[idx + 1] | (D_9BC9FC[i].h << 24);
    c2 = D_364D00[idx];
    v[2].y = y0; v[3].y = y1; v[4].y = y0; v[5].y = y1;
    v[6].y = y0; v[7].y = y1;
    v[0].z = v[1].z = v[2].z = v[3].z = v[4].z = v[5].z = v[6].z = v[7].z = z;
    v[0].c = v[1].c = v[2].c = v[3].c = v[4].c = c1;
    v[5].c = c2;
    if (idx != 0) v[5].c = c2 | (D_9BC9FC[i].h << 24);
    v[6].c = v[7].c = v[5].c;
    FUN_00304b30(v, 8, 1);
}
