/* NON-MATCHING best attempt: no new gain: float g user var (initialized/assigned before case), zero user var, declaration order variants stay 98.6% or below; creation order g<zero<dy not achieved. */
/* NON-MATCHING best attempt: best 98.6%: same 18 words (c lhu a2 vs a1 + lbu flags scheduled before sll; case floats dy f4/g f2/zero f1 vs f1/f4/f2). Tried 2026-12-15: the case '0.0f +' terms are compiler-generated (ACC zero for adda/madd), dropping them gives identical code (kept dropped); target colour order needs creation g < zero < dy, but inlining (float)dy after the first madd statement (either position) gives 87.3% (beql/xori: dy cvt is no longer the case head); pragma opt_propagation off 98.5%, opt_common_subs off 78.6%; eh before cw no change. Next: find a way to number the dy cvt after the codegen zero while keeping it first in source order (zero is a codegen value; maybe a float user var for g declared first) */
#include "symbols.h"
#include "port.h"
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
    /* s0, s7, s8, a3 and fl are set only for g_9b4530 (mode) 0..3: stage_loadShadowParams sets 1 or 3 for stages 9 and
       up and takes the stage file's value (parameter section 3, +12) below 9. For another value the original passes
       garbage (a3: what the caller left there; s0/s7/s8: the caller's own). 0 until the per-stage values are read
       (docs/PORT-STATCHECK.md 'Uninitialized locals'). */
    int s0 PORT_UNINIT(0), s7 PORT_UNINIT(0), s8 PORT_UNINIT(0), a3 PORT_UNINIT(0);
    int mode;
    int d;
    int v1;
    int fl PORT_UNINIT(0);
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
            py = 672.0f + f3 * f4;
            y = (float)py - f1 * f4;
            break;
        case 1:
        case 3:
            f1 = (float)dy;
            f3 = (float)(v1 - 672);
            fl = p->flags ^ 1;
            f4 = g_9b4534;
            y = 672.0f - f3 * f4;
            py = (float)y + f1 * f4;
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
