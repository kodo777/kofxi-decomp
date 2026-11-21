/* NON-MATCHING best attempt: best 96.0%: FIXED 302ea0 call: it takes 12 int args like the other callers, (0,0,-22497,640,448,0,0,32,32,112,0,0) - 8th and 9th are both 32 (t3 reused for the 0(sp) store); switch case order fixed by listing cases ascending 2..13 (CW emits descending); int s = g_1dde820 local for the first 3 tests keeps it in a reg. Remaining: (1) head: target lbu a1 before lw s0 (lw in bnez delay slot, non-likely) - try assigning s before p, or if/else-if chain; (2) tail: target slti v0,v1,90 + bnezl (v+270 in delay), ours slti at + beqzl - untried: swap to v >= 90 ? v - 90 : v + 270 or pass p[4] expression directly */
#include "symbols.h"

extern unsigned char g_1dfbf18;
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_00302d10(int);
extern void FUN_00302bf0(void *, int, int, int, int);
extern char s_3d1890[];

/* FUN_00331180 0x331180, 736 bytes */
void FUN_00331180(int *arg0)
{
    int *p = (int *)arg0[4];
    int v;
    int s = g_1dde820;

    if (s == 0) {
        if (g_1dde818 == 10) {
            FUN_00155ca0();
            return;
        }
    }
    if (s == 19) {
        if (g_1dde818 == 10) {
            FUN_00155ca0();
            return;
        }
    }
    if (s == 18) {
        FUN_00155ca0();
        return;
    }
    FUN_0030d4f0();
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
        FUN_00302d10(19);
    else if (g_1dfbf18 == 0)
        FUN_00302d10(19);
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
        if (v < 90)
            v += 270;
        else
            v -= 90;
        FUN_00302bf0(s_3d1890, 432, 16, -22457, v);
    }
}
