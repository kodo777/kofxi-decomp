/* NON-MATCHING best attempt: best 98.6%: group D rule not broken: branch layout already identical (case heads beq+nop: the head instruction mtc1 t0 depends on dy computed before the switch, so no branch-likely; inlining (float)(py-y) per case gives 90.2% with beql/xori copies, confirming dy is a pre-switch local). Left is register allocation only: c lhu into a1 not coalesced with cw (lbu flags scheduled after sll in target) and case float coloring (target dy f1, v1-672 f3, g f4, 0.0f f2; ours dy f4, g f2, 0.0f f1). Tried 2026-12-12: top-level fl=p->flags + case fl^=1 (worse, fl to s-reg/stack); block-scoped case floats (worse); g_9b4534 inline without temp (98.6, no change); explicit int c=p->c temp (no change); inline (float)(py-y) (90.2%). Next: permuter on float block only, pragma sweep */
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
