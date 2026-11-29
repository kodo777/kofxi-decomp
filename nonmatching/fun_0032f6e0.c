/* NON-MATCHING best attempt: best 98.6%: left = lbu flags(0x70) scheduled before sll of c (target after; c lhu into a1 reused) and case float coloring (target dy->f1, v1-672->f3, g_9b4534->f4, 0.0f->f2; ours 0.0f always gets f1, dy f4). No effect (98.6%): float decl order f4,f3,f1; temp assignment order (g first / dy first / fl before g); swapping eh/cw source order. Worse: inlining (float)(v1-672)*g_9b4534 without temps 98.5%; named float fz=0.0f local 97.6% (+8 bytes). Untried: permuter on the float block, pragma sweep, top-level fl=p->flags with case-local xor */
#include "symbols.h"
#include "camera.h"

typedef struct S32f6e0 {
    int x;
    int y;
    char pad8[4];
    unsigned short c;
    unsigned short e;
    char pad10[0x4a];
    unsigned char f5a;
    char pad5b[5];
    int f60;
    char pad64[4];
    float f68;
    float f6c;
    unsigned char flags;
} S32f6e0;

unsigned char gfx_alphaByStageX(short a);
void FUN_0032e0f0(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k, int l);
void FUN_0032f250(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k, int l);

/* FUN_0032f6e0 0x32F6E0, 816 bytes */
void FUN_0032f6e0(S32f6e0 *p)
{
    int x = p->x;
    int y = p->y;
    int px, py;
    int eh, cw;
    int s1, s6;
    int t1, t3;
    int s0, s7, s8, a3;
    int mode;
    int d;
    int v1;
    int fl;
    int dy;
    float f4, f3, f1;

    cw = p->c << 3;
    eh = p->e << 3;
    px = 0.0f + (float)x + p->f68 * (float)cw;
    py = 0.0f + (float)y + p->f6c * (float)eh;
    if (p->flags & 2) {
        s6 = 0;
        s1 = (cw << 4) - 8;
    } else {
        s6 = cw << 4;
        s1 = 8;
    }
    if (p->f5a) {
        d = g_cam.viewTop;
        dy = py - y;
        v1 = py + d;
        mode = g_9b4530;
        switch (mode) {
        case 0:
        case 2:
            f1 = (float)dy;
            f3 = (float)(v1 - 672);
            fl = p->flags;
            f4 = g_9b4534;
            py = 0.0f + 672.0f + f3 * f4;
            y = 0.0f + (float)py - f1 * f4;
            break;
        case 1:
        case 3:
            f1 = (float)dy;
            f3 = (float)(v1 - 672);
            fl = p->flags ^ 1;
            f4 = g_9b4534;
            y = 0.0f + 672.0f - f3 * f4;
            py = 0.0f + (float)y + f1 * f4;
            break;
        }
        y -= d;
        py -= d;
        switch (mode) {
        case 0:
        case 1:
            s0 = 0;
            s8 = 0;
            s7 = 0;
            a3 = (gfx_alphaByStageX(v1) + 1) >> 1;
            break;
        case 2:
        case 3:
            s0 = 128;
            s8 = s0;
            s7 = s0;
            a3 = (gfx_alphaByStageX(v1) + 1) >> 1;
            break;
        }
        if (fl & 1) {
            t3 = 0;
            t1 = (p->e << 7) - 8;
        } else {
            t1 = 8;
            t3 = p->e << 7;
        }
        if (p->f60 == 0x2000) {
            FUN_0032e0f0(x, y, px, py, s1, t1, s6, t3, s7, s8, s0, a3);
        } else {
            FUN_0032f250(x, y, px, py, s1, t1, s6, t3, s7, s8, s0, a3);
        }
    }
}
