#include "symbols.h"
#include "scene.h"

typedef struct GV {
    float x, y, z;
    unsigned int c;
} GV;

extern void FUN_00304b30(GV *v, int n, int m);
extern int challenge_isFlag8000Set(void);

#define SIDEB(fld) (*((unsigned char *)&g_sides[0].fld + side * 0x248))
/* the bar's quad g_bc1_0[side].member[idx], its field address formed from &member[0].fld (keeps the original's
   per-field address constants under opt_addtogetherconstantpartsoftreeexpressions off) */
#define BAR_AT(fld) ((char *)&g_bc1_0[0].member[0].fld + side * (int)sizeof(HudSideBars) + idx * (int)sizeof(HudQuad))
#define BAR(fld) (*(float *)BAR_AT(fld))
#define MEMS(fld) (*(short *)((char *)&g_sides[0].member[0].fld + side * 0x248 + sel * 0x20))

/* FUN_0018f8d0 0x18F8D0, 1008 bytes */
#pragma push
#pragma opt_addtogetherconstantpartsoftreeexpressions off
void FUN_0018f8d0(int side, int idx)
{
    unsigned int col;
    int i;
    short sa, sb;
    unsigned char sel;
    unsigned char al;
    float t1, t0, d, e, y1, x0, z;
    GV v[12];

    if (challenge_isFlag8000Set() != 0) return;
    sel = *(idx + ((unsigned char *)&g_sides[0].b28 + side * 0x248));
    sa = MEMS(s08);
    sb = MEMS(s0a);
    t0 = sa;
    t1 = sb;
    if (t0 < 0.0f) t0 = 0.0f;
    if (t1 < 0.0f) t1 = 0.0f;
    x0 = BAR(v[0].x);
    e = BAR(v[2].x);
    y1 = BAR(v[1].x);
    d = e - x0;
    v[0].x = x0;
    v[1].x = y1;
    if (side != 0) {
        v[0].x = x0 - 1.0f;
        v[1].x = y1 - 1.0f;
    }
    v[10].x = e;
    x0 = v[0].x;
    v[2].x = x0 + d * (t0 / 112.0f);
    v[3].x = v[2].x; v[4].x = v[2].x; v[5].x = v[2].x;
    v[6].x = x0 + d * (t1 / 112.0f);
    v[7].x = v[6].x; v[8].x = v[6].x; v[9].x = v[6].x;
    v[11].x = BAR(v[3].x);
    v[0].y = BAR(v[0].y);
    v[1].y = BAR(v[1].y);
    if (g_9cb280 == 1) v[1].y = v[1].y + 1.0f;
    v[2].y = v[0].y; v[3].y = v[1].y; v[4].y = v[0].y; v[5].y = v[1].y;
    v[6].y = v[0].y; v[7].y = v[1].y; v[8].y = v[0].y; v[9].y = v[1].y;
    v[10].y = v[0].y; v[11].y = v[1].y;
    z = g_bc1_0[0].member[0].v[0].z;
    for (i = 0; i < 12; i++) v[i].z = z;
    al = *(unsigned char *)BAR_AT(alpha);   /* the low byte of the u16 alpha (lbu) */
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
    v[9].c = v[8].c; v[10].c = v[8].c; v[11].c = v[8].c;
    FUN_00304b30(v, 12, 1);
}
#pragma pop
