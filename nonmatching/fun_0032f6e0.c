/* NON-MATCHING best attempt: best 99.0%: only 3 words left (scheduling, prologue block): lbu flags 112(a0) is scheduled before the two sll (e<<3, c<<3), target has it after both, so c gets a2 instead of a1 (c and flags interfere only because of that order). Case float registers solved 2026-12-23: no float locals, g_9b4534 written twice, (float)dy inline in the 2nd statement and 'fl = p->flags' LAST in each case (17 differing words -> 3; with fl first the xori/sw becomes the case head, beql). Tried for the 3 words: int flags local (no change), e<<3 inline (no change), sibling-style int initialisers as in gfx_drawSpriteCell 0x32F4B0 with the old case bodies (no change), py before px (worse, length changes). Next: sibling 0x32F4B0 has the wanted order (sll, sll, lbu): find what lowers the lbu's priority or raises the slls' in the pre-colouring pass; untested: unsigned char flags local, w/h kept unscaled */
#include "symbols.h"
#include "perm.h"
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
    int cw;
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

    /* PERM region: prologue: lbu flags scheduled before both sll (target after), c gets a2 not a1 */
    PERM_RANDOMIZE(
    cw = p->c << 3;
    px = 0.0f + (float)x + p->f68 * (float)cw;
    py = 0.0f + (float)y + p->f6c * (float)(p->e << 3);
    if (p->flags & 2) {
        s6 = 0;
        s1 = (cw << 4) - 8;
    } else {
        s6 = cw << 4;
        s1 = 8;
    }
    )
    if (p->f5a) {
        d = g_cam.viewTop;
        dy = py - y;
        v1 = py + d;
        mode = g_9b4530;
        switch (mode) {
        case 0:
        case 2:
            py = 672.0f + (float)(v1 - 672) * g_9b4534;
            y = (float)py - (float)dy * g_9b4534;
            fl = p->flags;
            break;
        case 1:
        case 3:
            y = 672.0f - (float)(v1 - 672) * g_9b4534;
            py = (float)y + (float)dy * g_9b4534;
            fl = p->flags ^ 1;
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
