/* NON-MATCHING best attempt: best 84.9%: 1008 vs 996 bytes; remaining diffs are early load/address scheduling (per-field D_9bcbxx loads before the 9cb280 test, t0/t1 /112 order), g_sides+0x28/0x154/0x156 address-register order, z/alpha load placement. Found: loop must be do-while with ptr+=6 to avoid CW unrolling; 33.600002f for 0x42066667; per-field 2D arrays [side][3] stride 0x40 */
#include "symbols.h"
#include "scene.h"

typedef struct QF { float f; char pad[0x3c]; } QF;
typedef struct QB { unsigned char b; char pad[0x3f]; } QB;

typedef struct GV {
    float x, y, z;
    unsigned int c;
} GV;

extern QF D_9bcbc0[][3];
extern QF D_9bcbc4[][3];
extern QF D_9bcbc8[][3];
extern QF D_9bcbcc[][3];
extern QF D_9bcbd0[][3];
extern QF D_9bcbd8[][3];
extern QF D_9bcbe4[][3];
extern QB D_9bcbfc[][3];
extern void FUN_00304b30(GV *v, int n, int m);
extern int FUN_003542b0(void);

#define SIDEB(fld) (*((unsigned char *)&g_sides[0].fld + side * 0x248))
#define MEMS(fld) (*(short *)((char *)&g_sides[0].member[0].fld + side * 0x248 + sel * 0x20))

/* FUN_0018f8d0 0x18F8D0, 1008 bytes */
void FUN_0018f8d0(int side, int idx)
{
    GV v[12];
    int i;
    float t0, t1, ex, ey, x0, y0, y1, d, z;
    unsigned int col, al;
    unsigned char sel;
    short sa, sb;
    GV *p;
    float e;

    if (FUN_003542b0() != 0) return;
    sel = *((unsigned char *)&g_sides[0].b28 + side * 0x248 + idx);
    sa = MEMS(s08);
    sb = MEMS(s0a);
    t0 = sa;
    t1 = sb;
    if (t0 < 0.0f) t0 = 0.0f;
    if (t1 < 0.0f) t1 = 0.0f;
    x0 = D_9bcbc0[side][idx].f;
    e = D_9bcbd8[side][idx].f;
    y1 = D_9bcbcc[side][idx].f;
    d = e - x0;
    v[0].x = x0;
    v[1].x = y1;
    if (side != 0) {
        v[0].x = x0 - 1.0f;
        v[1].x = y1 - 1.0f;
    }
    v[10].x = e;
    t0 = t0 / 112.0f;
    v[11].x = D_9bcbe4[side][idx].f;
    t1 = t1 / 112.0f;
    v[0].y = D_9bcbc4[side][idx].f;
    v[1].y = D_9bcbd0[side][idx].f;
    ex = v[0].x + d * t0;
    ey = v[0].x + d * t1;
    v[2].x = ex; v[3].x = ex; v[4].x = ex; v[5].x = ex;
    v[6].x = ey; v[7].x = ey; v[8].x = ey; v[9].x = ey;
    if (g_9cb280 == 1) v[1].y = v[1].y + 1.0f;
    v[2].y = v[0].y; v[3].y = v[1].y; v[4].y = v[0].y; v[5].y = v[1].y;
    v[6].y = v[0].y; v[7].y = v[1].y; v[8].y = v[0].y; v[9].y = v[1].y;
    v[10].y = v[0].y; v[11].y = v[1].y;
    z = D_9bcbc8[side][idx].f;
    p = v;
    i = 0;
    do {
        p->z = z;
        i += 6;
        p[1].z = z; p[2].z = z;
        p[3].z = z; p[4].z = z; p[5].z = z;
        p += 6;
    } while (i < 12);
    al =D_9bcbfc[side][idx].b;
    if (idx == 0) {
        if (MEMS(s0e) < 12 && (g_9bda70 & 1)) col = 0xFFFFFF;
        else if ((float)MEMS(s0e) <= 33.600002f && (g_9bda70 & 4)) col = 0xFFFFFF;
        else if (sel == SIDEB(b01)) col = 0x11FD43;
        else if (g_settings.playStyle != 0) col = 0x11FD43;
        else col = 0xFCB212;
    } else {
        if (sel == SIDEB(b01)) col = 0x11FD43;
        else if (g_settings.playStyle != 0) col = 0x11FD43;
        else col = 0xFCB212;
    }
    al = al << 24;
    v[0].c = col | al; v[1].c = col | al; v[2].c = col | al; v[3].c = col | al;
    v[4].c = al | 0xFF0000; v[5].c = al | 0xFF0000; v[6].c = al | 0xFF0000; v[7].c = al | 0xFF0000;
    v[8].c = 0; v[9].c = 0; v[10].c = 0; v[11].c = 0;
    FUN_00304b30(v, 12, 1);
}
