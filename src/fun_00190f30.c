/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9bc8a0 g_9bc8a0_shared_h
#define g_1d4d918 g_1d4d918_shared_h
#define director_createCtrlTask director_createCtrlTask_shared_h
#define g_9bdb10 g_9bdb10_shared_h
#define g_9bda60 g_9bda60_shared_h
#define g_415c60 g_415c60_shared_h
#define g_9ba208 g_9ba208_shared_h
#include "symbols.h"
#undef g_9bc8a0
#undef g_1d4d918
#undef director_createCtrlTask
#undef g_9bdb10
#undef g_9bda60
#undef g_415c60
#undef g_9ba208

typedef struct {
    int unk[4];
    void *work;
} Task190f30;
extern unsigned int g_1d4d918;
Task190f30 *director_createCtrlTask(int i, int mode, int slot);
int director_isCtrlDone(int a, int b);
typedef struct {
    float x, y, z;
} Pos3190f30;
extern Pos3190f30 g_9bc8a0[3];
void *side_getMemberField10(int side, int m);
typedef struct {
    int count;
    void *ptr;
    char data[576];
} Batch190f30;
void gfx_addSpriteEntryEx(Batch190f30 *batch, short n, short x, short y, float z, unsigned short u, unsigned short v, short w, short h, unsigned short a4, unsigned short a5, unsigned char a6, float sx, float sy, unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3, short cx, short cy, short a76, short a80, short a84, short a88, int a92);
typedef struct {
    char unk0[1260];
    short h4ec;
    short h4ee;
} Hitgauge190f30;
typedef struct {
    char unk0[16];
    unsigned short angle;
    char unk18[4];
    short h16;
    char unk24[160];
    unsigned char step;
    char unk185;
    char blink;
} Timework190f30;
extern unsigned char g_9bda50;
extern unsigned char g_9bdb10;
extern short g_9bda60[5];
extern unsigned short g_415c60;
extern unsigned int g_9ba208[];
extern short g_9bd9b8;
extern signed char g_9bcec8;
extern unsigned char g_9bcec0;
extern short g_364ca0[][9];
extern char s_364290[];
void gfx_drawSpriteList(void *tex, void *v, int n, float x, float y, float z);
typedef struct { int count; void *ptr; } Bat190f30;
extern char s_364290[];

/* hud_timerTask 0x190F30, 2192 bytes */
/* desc: TIMER task that counts down the round time, starts its director controls and draws the timer sprite at an angle moved by
 * both sides' actor values. */
void hud_timerTask(Task190f30 *t)
{
 Timework190f30 *w; short x; char data[0x248]; int i; short y; short s; int d; int u36; short ww; int u48; int u12; int col; int u32v; int j; Bat190f30 batch; short hh; Hitgauge190f30 *f; int draw; short u54; char lvl; short tgt;
 u54 = 0;
    lvl = 0;
    col = 0x80FCB212;
    w = t->work;
    batch.count = 0;
    batch.ptr = data;
    if (!(g_1d4d918 & 0x10000)) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                f = side_getMemberField10(i, j);
                if (f) {
                    d = f->h4ec;
                    if (d != 0) {
                        if (i) {
                            g_9bd9b8 = g_9bd9b8 - d;
                        } else {
                            g_9bd9b8 = g_9bd9b8 + d;
                        }
                    }
                    if (g_9bd9b8 <= -90) {
                        g_9bd9b8 = -90;
                    }
                    if (g_9bd9b8 >= 90) {
                        g_9bd9b8 = 90;
                    }
                    if (lvl < f->h4ee) {
                        lvl = f->h4ee;
                    }
                    f->h4ec = 0;
                    f->h4ee = 0;
                    if (lvl) {
                        g_9bcec8 = 0;
                        g_9bcec0 = lvl;
                    }
                }
            }
        }
    }
    if (g_9bcec8 >= 0) {
        s = g_364ca0[g_9bcec0][g_9bcec8];
        g_9bcec8++;
    } else {
        s = 0;
    }
    if (s == 100) {
        g_9bcec8 = -1;
        g_9bcec0 = 0;
        s = 0;
    }
    if (g_9bcec8 == -1 && (g_1d4d918 & 256)) {
        switch (g_9bda50) {
        case 0:
            tgt = 90;
            break;
        case 1:
            tgt = -90;
            break;
        case 2:
            if ((g_9bdb10 & 3) == 3) {
                tgt = 0;
            } else if ((g_9bdb10 & 3) == 1) {
                tgt = -90;
            } else {
                tgt = 90;
            }
            break;
        case 3:
        default:
            break;
        }
        s = tgt - g_9bd9b8;
        if (s >= 4) {
            s = 4;
        } else if (s <= -4) {
            s = -4;
        }
        g_9bd9b8 += s;
        s = 0;
    }
    w->angle = g_9bd9b8 + s;
    g_9bda60[3] = g_9bda60[0];
    if (g_1d4d918 & 4) {
        if (!(g_1d4d918 & ~7)) {
            if (g_9bda60[1] >= 0) {
                g_9bda60[4]++;
                if (!(g_9ba208[0] & 16)) {
                    g_9bda60[1]--;
                    if (g_9bda60[1] < 0) {
                        g_9bda60[1] = g_9bda60[2];
                        g_9bda60[0]--;
                    }
                    if (g_9bda60[0] < 0) {
                        g_1d4d918 |= 0x40000;
                        g_9bda60[0] = 0;
                    }
                }
            }
        }
    }
    g_415c60 = g_9bda60[0];
    if (g_9bda60[3] != g_9bda60[0]) {
        if (g_9bda60[0] <= 10) {
            w->step = 32;
        } else {
            w->step = 16;
        }
    }
    switch (w->step) {
    case 0:
        director_createCtrlTask(37, 1, 2);
        w->step = 1;
    case 1:
        if (director_isCtrlDone(37, 2)) {
            if (g_9bda60[0] <= 10) {
                w->step = 32;
            } else {
                w->step = 16;
            }
        }
        break;
    case 16:
        if (g_9bda60[0] % 10 == 9) {
            director_createCtrlTask(39, 1, 2);
        } else {
            director_createCtrlTask(41, 1, 2);
        }
        w->step = 17;
    case 17:
        break;
    case 32:
        if (g_9bda60[0] % 10 == 9) {
            director_createCtrlTask(40, 1, 2);
        } else {
            director_createCtrlTask(42, 1, 2);
        }
        w->step = 33;
    case 33:
        break;
    }
    if (g_9bd9b8 > 0) {
        col = 0x80FF0000;
    }
    if (g_9bd9b8 < 0) {
        col = 0x800000FF;
    }
    x = g_9bc8a0[0].x;
    y = g_9bc8a0[0].y;
    hh = (g_9bc8a0[1].y - g_9bc8a0[0].y) / 2.0f;
    draw = 1;
    if (g_9bda60[0] <= 10) {
        if (!(g_1d4d918 & 0x10100)) {
            if (w->blink & 4) {
                draw = 1;
            } else {
                draw = 0;
            }
            w->blink++;
        }
    }
    if (g_9bc8a0[0].z == 0.0f) {
        draw = 0;
    }
    if (draw) {
        if (g_settings.opt3 == 1) {
            gfx_addSpriteEntryEx((Batch190f30 *)&batch, 1, x, y, 0.0f, 0, 0, 128, 64, 0, 0, 0, 1.0f, 1.0f, 128, 128, -1, -1, -1, -1, 64, 64, 0, 0, 0, (short)w->angle, 8192);
            gfx_addSpriteEntryEx((Batch190f30 *)&batch, 1, x, y + hh, 0.01f, 0, 64, 128, 64, 0, 0, 0, 1.0f, 1.0f, 128, 128, col, col, col, col, 64, 0, 0, 0, 0, (short)w->angle, 8192);
            gfx_addSpriteEntryEx((Batch190f30 *)&batch, 3, x, y + hh, 0.01f, 0, 64, 128, 64, 0, 0, 0, 1.0f, 1.0f, 128, 128, -1, -1, -1, -1, 64, 0, 0, 0, 0, (short)w->angle, 0);
        } else {
            gfx_addSpriteEntryEx((Batch190f30 *)&batch, 1, x, y, 0.0f, 0, 0, 128, 64, 0, 0, 0, 1.0f, 1.0f, 128, 128, -1, -1, -1, -1, 64, 64, 0, 0, 0, 0, 8192);
        }
    }
    w->h16 += 4;
    if (w->h16 >= 0) {
        w->h16 = 0;
    }
    gfx_drawSpriteList(s_364290, data, batch.count, 0.0f, 0.0f, g_9bc8a0[0].z);
}
