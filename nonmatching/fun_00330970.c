/* NON-MATCHING best attempt: best 98.1%: FUN_00352ee0(s0, (short)s2) in the mode-7 branch (int c, instead of the short copy s1) keeps c live across the earlier draw calls: c now gets a callee-saved reg, 4 sq like target, same size (96.5 -> 98.1%). Not a group D (delay-slot) problem: branch-likely/slots all match; only register names differ. Left: s-reg order (target p=s3,c=s2,sy=s1,b=s0; ours p=s1,c=s3) and st held in v0 vs a1 through case 1 (target temps v1/a1/a2) - likely partly b198 stack residue. Tried this round, no gain: local decl order (2 orders, 96.4 identical before the fix), c load before b (98.0), (short)c also in the final draw call (93.1, 4 bytes larger). Permuter candidate (reg alloc) from this 98.1% source. [2026-12-13: task_destroy(a): the original passes the task in a0 (passthrough census), 98.1 -> 99.0%] */
#include "symbols.h"

extern char s_3d189c[], s_3d18a8[], s_3d18b4[], s_3d18c0[], s_3d18cc[], s_3d18d8[], s_3d18e4[];
extern void gfx_drawUiPartZ(void *, int, int, int);
extern void FUN_00352ee0(int, int);

typedef struct {
    char pad0;
    signed char st;
    short b;
    short c;
} Slot;

typedef struct {
    char pad[16];
    Slot *p;
} Arg;

/* FUN_00330970 0x330970, 976 bytes */
void FUN_00330970(Arg *a)
{
    Slot *p;
    int s2;
    short s1;
    short s0;

    p = a->p;
    s0 = p->b;
    s2 = p->c;
    switch (p->st) {
    case 0:
        if (g_1dde818 == 1) {
            s2 = (short)(s2 + 6);
            if (s2 >= 16) {
                s2 = 16;
                g_1dde810 |= 1;
                p->st++;
            }
        }
        break;
    case 1:
        if (g_gameMode == 8) {
            switch (g_1dde818) {
            case 3: case 4: case 5: case 7:
                p->st++;
                break;
            }
        } else {
            switch (g_1dde820) {
            case 15: case 16: case 17: case 18:
                if (g_1dde818 >= 9)
                    p->st++;
                break;
            case 19:
                if (g_1dde818 == 9) {
                    p->st++;
                } else if (g_1dde818 >= 10) {
                    task_destroy(a);
                    return;
                }
                break;
            default:
                if (g_1dde818 >= 3)
                    p->st++;
                break;
            }
        }
        break;
    case 2:
        s2 = (short)(s2 - 6);
        if (s2 < -63) {
            g_1dde810 |= 1;
            task_destroy(a);
            return;
        }
        break;
    }
    p->b = s0;
    s1 = s2;
    p->c = s2;
    gfx_drawUiPartZ(s_3d189c, p->b, s1, -22457);
    if (g_gameMode == 8) {
        gfx_drawUiPartZ(s_3d189c, p->b, s1, -22457);
        gfx_drawUiPartZ(s_3d18e4, s0 + 64, s1, -22457);
        gfx_drawUiPartZ(s_3d18a8, s0 + 288, s1, -22457);
    } else if (g_gameMode == 7) {
        FUN_00352ee0(s0, (short)s2);
    } else {
        gfx_drawUiPartZ(s_3d189c, p->b, s1, -22457);
        switch (g_1dde820) {
        case 0:
            gfx_drawUiPartZ(s_3d18b4, s0 + 64, s1, -22457);
            break;
        case 1: case 2: case 3: case 4: case 5: case 13:
            gfx_drawUiPartZ(s_3d18c0, s0 + 64, s1, -22457);
            break;
        case 7: case 8: case 9: case 10: case 11: case 12:
            gfx_drawUiPartZ(s_3d18d8, s0 + 64, s1, -22457);
            break;
        case 14: case 15: case 16: case 17:
            gfx_drawUiPartZ(s_3d18cc, s0 + 64, s1, -22457);
            break;
        }
        gfx_drawUiPartZ(s_3d18a8, s0 + 288, s1, -22457);
    }
}
