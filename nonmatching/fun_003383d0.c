/* NON-MATCHING best attempt: best 77.3%: s0/s1 swapped (target pad=s0, s=s1; ours opposite, declaration order/register/assign order did not change it); target duplicates the g_1dde8f0 cursor update tail; size 1928 vs 1960. Jump table 0x404ca0-0x404ccc, tables g_3d2e90.. added */
#include "symbols.h"
#include "practice.h"

extern int FUN_001a3420(int, int, int);
extern int FUN_00336a10(int, signed char);
extern int FUN_003369a0(int, signed char);
extern signed char FUN_003365e0(signed char, signed char, signed char);
extern signed char FUN_003366d0(signed char, signed char, signed char);
extern unsigned char FUN_00336e50(unsigned char *, unsigned char);
extern void FUN_0014e3f0(int, int);
extern void FUN_00155ca0(int);
extern int *FUN_0018a040(int);
extern void FUN_003302f0(void);
extern void FUN_003392e0(void);
extern void FUN_0033a790(void);
extern void FUN_00339a90(int);
extern void FUN_00339be0(int);
extern unsigned short g_9bea26;
extern unsigned char *g_3d2e90[];
extern signed char g_3d2ec0[];
extern unsigned char *g_3d2ef0[];
extern signed char g_3d2f20[];
extern unsigned char *g_3d2f40[];
extern signed char g_3d2f78[];
extern int g_1dde8f0;
extern unsigned char g_1dde880;
extern unsigned char g_9e9730;

/* FUN_003383d0 0x3383D0, 1968 bytes */
void FUN_003383d0(int a)
{
    register unsigned char s;
    register unsigned short pad;
    unsigned char *p;

    if (g_practice.o0 == 1) {
        pad = FUN_001a3420(2, 2, 0);
        s = 3;
    } else {
        pad = FUN_001a3420(g_9e9748, 2, 0);
        s = g_9e9748 + 1;
    }
    if (FUN_001a3420(g_9e9748, 0, 8)) {
        FUN_00155ca0(a);
        g_1dde818 = 3;
        return;
    }
    if (pad & 1) {
        practice_resetOpts();
        FUN_0014e3f0(0x126, 0);
    }
    if (g_1dde8f0 == 0) {
        if (!FUN_001a3420(2, 1, 0x2000)) {
            g_1dde8f0 = (signed char)FUN_003365e0(g_1dde8f0, 15, s);
        }
    } else {
        g_1dde8f0 = (signed char)FUN_003365e0(g_1dde8f0, 15, s);
    }
    if ((pad & 0xa0) && !(pad & 0x50)) {
        switch (g_1dde8f0) {
        case 1:
            g_practice.o0 = FUN_003366d0(g_practice.o0, 3, s);
            break;
        case 2:
            if (g_practice.o0 != 1 && g_practice.o0 != 2) {
                g_practice.o1 = FUN_003366d0(g_practice.o1, 12, s);
            }
            break;
        case 3:
            if (g_practice.o0 != 1 && g_practice.o0 != 2 && g_practice.o1 != 11) {
                p = g_3d2e90[g_practice.o1];
                g_practice.o2 = p[FUN_003366d0(FUN_00336e50(p, g_practice.o2), g_3d2ec0[g_practice.o1], s)];
            }
            break;
        case 4:
            if (g_practice.o0 != 2 && !(g_practice.o0 == 0 && g_practice.o1 == 11)) {
                g_practice.o3 = FUN_003366d0(g_practice.o3, 2, s);
            }
            break;
        case 5:
            if (g_practice.o0 != 1 && g_practice.o0 != 2 && g_practice.o1 != 7 && g_practice.o1 != 8
                && g_practice.o1 != 10 && g_practice.o1 != 11) {
                p = g_3d2f40[g_practice.o1];
                g_practice.o4 = p[FUN_003366d0(FUN_00336e50(p, g_practice.o4), g_3d2f78[g_practice.o1], s)];
            }
            break;
        case 6:
            g_practice.o5 = FUN_003366d0(g_practice.o5, 2, s);
            break;
        case 7:
            g_practice.o6 = FUN_003366d0(g_practice.o6, 4, s);
            break;
        case 8:
            if (g_practice.o5 == 1) {
                g_practice.o8 = FUN_003366d0(g_practice.o8, 5, s);
            }
            break;
        case 9:
            g_practice.o9 = FUN_003366d0(g_practice.o9, 18, s);
            break;
        case 10:
            if (g_practice.o0 != 2) {
                if (g_practice.o1 == 11 && g_practice.oA == 0) {
                    if (pad & 0x80) {
                        g_practice.oA = 2;
                    } else {
                        g_practice.oA = 1;
                    }
                } else {
                    p = g_3d2ef0[g_practice.o1];
                    g_practice.oA = p[FUN_003366d0(FUN_00336e50(p, g_practice.oA), g_3d2f20[g_practice.o1], s)];
                }
            }
            break;
        }
        practice_clampOpts();
    } else {
        if (FUN_00336a10(0x2000, g_9e9748 + 1) && g_1dde8f0 == 0) {
            if (g_1dde818 == 2) {
                FUN_0014e3f0(0x126, 0);
                FUN_00155ca0(a);
                g_1dde818 = 3;
                return;
            }
        } else if (FUN_003369a0(0x2000, s) && g_1dde818 == 2) {
            int n = g_1dde8f0;
            if (n == 11) {
                int *x = FUN_0018a040(0);
                int *y = FUN_0018a040(1);
                if (!(x[0x48c / 4] & 0x6000) && !(y[0x48c / 4] & 0x6000)
                    && !(x[0x494 / 4] & 0x10000) && !(y[0x494 / 4] & 0x10000)) {
                    FUN_0014e3f0(0x126, 0);
                    FUN_003302f0();
                    g_1dde818 = 7;
                    g_1dde8f0 = 0;
                    g_1dde880 = 0;
                    g_9e95c0 = 9;
                    if (g_practice.o0 == 1) {
                        if (FUN_003369a0(0x2000, 1)) {
                            g_9e9730 = 0;
                        } else {
                            g_9e9730 = 1;
                        }
                        FUN_0033a790();
                        g_1dde880 = 1;
                    } else {
                        if (g_practice.o0 == 2) {
                            g_practice.o0 = 0;
                            FUN_0033a790();
                            g_1dde880 = 2;
                        }
                        g_9e9730 = g_9e9748;
                    }
                    FUN_00155ca0(a);
                }
            } else if (n == 12) {
                FUN_0014e3f0(0x126, 0);
                g_1dde818 = 6;
                FUN_003302f0();
                FUN_00155ca0(a);
            } else if (n == 14) {
                FUN_0014e3f0(0x126, 0);
                *(int *)&g_1dde8e8 = 0;
                scene_change((SceneFn)FUN_00339be0, a);
            } else if (n == 13) {
                FUN_0014e3f0(0x126, 0);
                *(int *)&g_1dde8e8 = 0;
                scene_change((SceneFn)FUN_00339a90, a);
            }
        }
    }
    FUN_003392e0();
}
