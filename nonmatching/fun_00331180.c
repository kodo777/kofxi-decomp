/* NON-MATCHING best attempt: best 98.5%: FIXED tail by 'if (v >= 90) v -= 90; else v += 270;' (96->96.5); FIXED head lw s0 order by assigning p = arg0[4] AFTER the first if (s==0 && g818==10 return) block (96.5->98.5; nested vs && same). Remaining: target puts lw s0 in delay slot of non-likely bnez a1 (first test) and li v0,19 at the branch target + bnel li 19 in the inner test; ours bnezl a1 (li 19 in delay), inner bne+nop, lw s0 at the join (1 extra insn). Tried: s declared before/after p, unsigned char s (worse), separate decl/assign. Untried: p assigned inside the s==0 branch and again after, permuter (few non-register words) [2026-12-13: task_destroy(arg0) passes the task explicitly (passthrough census; score unchanged)] */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_drawUiPartRotated FUN_00302bf0_shared_h
#define gfx_drawUiFullScreenImage FUN_00302d10_shared_h
#include "symbols.h"
#undef gfx_drawUiPartRotated
#undef gfx_drawUiFullScreenImage

extern unsigned char g_1dfbf18;
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void gfx_drawUiFullScreenImage(int);
extern void gfx_drawUiPartRotated(void *, int, int, int, int);
extern char s_3d1890[];

/* FUN_00331180 0x331180, 736 bytes */
void FUN_00331180(int *arg0)
{
    int *p;
    int v;
    int s;

    s = g_1dde820;

    if (s == 0) {
        if (g_1dde818 == 10) {
            task_destroy(arg0);
            return;
        }
    }
    p = (int *)arg0[4];
    if (s == 19) {
        if (g_1dde818 == 10) {
            task_destroy(arg0);
            return;
        }
    }
    if (s == 18) {
        task_destroy(arg0);
        return;
    }
    stage_requestDraw();
    switch (g_1dde820) {
    case 2: case 3: case 4: case 5:
    case 8: case 9: case 10: case 11: case 12: case 13:
        FUN_00302ea0(0, 0, -22497, 640, 448, 0, 0, 32, 32, 112, 0, 0);
        break;
    case 19:
        if (g_1dfbf18 == 0)
            FUN_00302ea0(0, 0, -22497, 640, 448, 0, 0, 32, 32, 112, 0, 0);
        break;
    }
    if (g_1dde820 != 19)
        gfx_drawUiFullScreenImage(19);
    else if (g_1dfbf18 == 0)
        gfx_drawUiFullScreenImage(19);
    if (g_1dde820 == 0 || g_1dde820 == 1 || g_1dde820 == 14) {
        if (p[2] != g_1dde808) {
            p[5] = 5;
            p[2] = g_1dde808;
        }
        if (p[5] >= 0) {
            if (p[4] >= 166)
                p[3] = -p[3];
            if (p[4] < 16)
                p[3] = 1;
            p[4] = p[4] + p[3];
            p[5] = p[5] - 1;
        }
        v = p[4];
        if (v >= 90)
            v -= 90;
        else
            v += 270;
        gfx_drawUiPartRotated(s_3d1890, 432, 16, -22457, v);
    }
}
