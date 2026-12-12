/* NON-MATCHING best attempt: declsweep 2026-12-11: declaration order reverse gives 92.79% (was 91.18% as saved); best 91.3%: optsweep pragma opt_addtogetherconstantpartsoftreeexpressions off took 87.6% -> 91.3% (saved file has it). Saved code is 91.2%: moving 'unsigned int col' to the last local declaration puts col in a0 as in target (fixes all ori a0 lines); but the saved zero chain v[8].c=0; v[11]=v[10]=v[9]=v[8].c reloads v[8] (+1 insn) - next step: revert that to 'v[8].c=0; v[11].c=v[10].c=v[9].c=0;' (the 91.3% form) and keep the col move. Chain v[11]=v[10]=v[9]=v[8]=0 and col=MEMS(guardGauge) reuse changed nothing. Remaining: target keeps 0 in v0 (move v0,zero) for cc/dc/ec stores; v[10].x swc1 0xd0 before first div.s; FP regs t0/t1 f4/f7 (ours f3/f2) and t0..t3 int regs (ours a4..a7) */
#include "symbols.h"
#include "scene.h"

typedef struct QF { float f; char pad[0x3c]; } QF;
typedef struct QB { unsigned char b; char pad[0x3f]; } QB;

typedef struct GV {
    float x, y, z;
    unsigned int c;
} GV;

extern QF g_bc1_0[][3];
extern QF g_bc1_1[][3];
extern QF g_bc1_2[][3];
extern QF g_bc1_3[][3];
extern QF g_bc1_4[][3];
extern QF g_bc1_6[][3];
extern QF g_bc1_9[][3];
extern QB g_bc1_s[][3];
extern void FUN_00304b30(GV *v, int n, int m);
extern int challenge_isFlag8000Set(void);

#define SIDEB(fld) (*((unsigned char *)&g_sides[0].fld + side * 0x248))
#define MEMS(fld) (*(short *)((char *)&g_sides[0].member[0].fld + side * 0x248 + sel * 0x20))

/* FUN_0018f8d0 0x18F8D0, 1008 bytes */
#pragma push
#pragma opt_addtogetherconstantpartsoftreeexpressions off
void FUN_0018f8d0(int side, int idx)
{
    unsigned int col;
    float e;
    GV *p;
    short sa, sb;
    unsigned char sel;
    unsigned char al;
    float t0, t1, ex, ey, x0, y0, y1, d, z;
    int i;
    GV v[12];

    if (challenge_isFlag8000Set() != 0) return;
    sel = *(idx + ((unsigned char *)&g_sides[0].b28 + side * 0x248));
    sa = MEMS(s08);
    sb = MEMS(s0a);
    t0 = sa;
    t1 = sb;
    if (t0 < 0.0f) t0 = 0.0f;
    if (t1 < 0.0f) t1 = 0.0f;
    x0 = g_bc1_0[side][idx].f;
    e = g_bc1_6[side][idx].f;
    y1 = g_bc1_3[side][idx].f;
    d = e - x0;
    v[0].x = x0;
    v[1].x = y1;
    if (side != 0) {
        v[0].x = x0 - 1.0f;
        v[1].x = y1 - 1.0f;
    }
    v[10].x = e;
    t0 = t0 / 112.0f;
    v[11].x = g_bc1_9[side][idx].f;
    t1 = t1 / 112.0f;
    v[0].y = g_bc1_1[side][idx].f;
    v[1].y = g_bc1_4[side][idx].f;
    ex = v[0].x + d * t0;
    ey = v[0].x + d * t1;
    v[2].x = ex; v[3].x = ex; v[4].x = ex; v[5].x = ex;
    v[6].x = ey; v[7].x = ey; v[8].x = ey; v[9].x = ey;
    if (g_9cb280 == 1) v[1].y = v[1].y + 1.0f;
    v[2].y = v[0].y; v[3].y = v[1].y; v[4].y = v[0].y; v[5].y = v[1].y;
    v[6].y = v[0].y; v[7].y = v[1].y; v[8].y = v[0].y; v[9].y = v[1].y;
    v[10].y = v[0].y; v[11].y = v[1].y;
    z = g_bc1_2[0][0].f;
    p = v;
    i = 0;
    do {
        p->z = z;
        i += 6;
        p[1].z = z; p[2].z = z;
        p[3].z = z; p[4].z = z; p[5].z = z;
        p += 6;
    } while (i < 12);
    al = g_bc1_s[side][idx].b;
    if (idx == 0) {
        if (MEMS(guardGauge) < 12 && (g_9bda70 & 1)) col = 0xFFFFFF;
        else if ((float)MEMS(guardGauge) <= 33.600002f && (g_9bda70 & 4)) col = 0xFFFFFF;
        else if (sel == SIDEB(b01)) col = 0x11FD43;
        else if (g_settings.playStyle != 0) col = 0x11FD43;
        else col = 0xFCB212;
    } else {
        if (sel == SIDEB(b01)) col = 0x11FD43;
        else if (g_settings.playStyle != 0) col = 0x11FD43;
        else col = 0xFCB212;
    }
    v[0].c = v[1].c = v[2].c = v[3].c = col | (al << 24);
    v[4].c = (al << 24) | 0xFF0000; v[5].c = (al << 24) | 0xFF0000; v[6].c = (al << 24) | 0xFF0000; v[7].c = (al << 24) | 0xFF0000;
    v[8].c = 0;
    v[11].c = v[10].c = v[9].c = v[8].c;
    FUN_00304b30(v, 12, 1);
}
#pragma pop
