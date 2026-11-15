#include "symbols.h"

extern char s_404658[];
extern char s_404648[];
extern void *task_create(void *fn, char *name, int a, int b, int c);
extern void FUN_00331180(void);
extern void FUN_0032fe70(void);
extern void FUN_0032fcd0(void);
extern void FUN_0014cb80(int id);
extern void FUN_0030d630();
extern void FUN_0030d680(int a, void *b);
extern void FUN_00330010(void *a, int b, signed char c, int d, int e, int f);
extern void FUN_0032ff70(void *a, int b, signed char c, int d, int e, int f);
extern int FUN_00336520(signed char a, int b);
extern int FUN_003367c0(signed char a, int b);
extern int FUN_003369a0(unsigned short a, signed char b);
extern int FUN_001a3210(void);
extern void FUN_0014e3f0(int a, int b);
extern void FUN_00153870(void);
extern void FUN_001a1c70(void);
extern void FUN_001a4b00(void);
extern void FUN_0032c7d0(void);
extern void FUN_0031f300(void);
extern void FUN_003302f0(void);
extern void FUN_00331460(signed char p);
extern void FUN_00330d40(void);

void FUN_003303d0(void)
{
    int s0;
    int *p;

    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        g_1dde808 = (s_404658 + g_1dde7f8 * 6)[g_1dde800];
        g_1dde7c0 = 3;
        p =(int *)((int *)task_create(FUN_00331180, s_404648, 0, 0x34, 0))[4];
        s0 = g_1dde808;
        p[2] = s0;
        p[4] = 90;
        p[3] = 1;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        FUN_0030d680(s0, p);
        g_1dde818 += 1;
        FUN_0014cb80(15);
        break;
    case 9:
        FUN_0032fcd0();
        g_1dde808 = (s_404658 + g_1dde7f8 * 6)[g_1dde800];
        g_1dde7c0 = 3;
        FUN_0030d630(3);
        g_1dde818 = 1;
        FUN_0014cb80(15);
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 6) {
            if (g_1dde7c8 == 5)
                FUN_00330010(FUN_00330d40, 0, g_1dde7c8, -288, g_1dde7c8 * 32 + 192, 32);
            else
                FUN_0032ff70(FUN_00330d40, 0, g_1dde7c8, -288, g_1dde7c8 * 32 + 192, 32);
            g_1dde7c8 += 1;
        }
        if (!(g_1dde7d0 & 3)) {
            if (--g_1dde7c0 >= 0)
                FUN_0032ff70(FUN_00330d40, 1, g_1dde7c0 + 6, 640, g_1dde7c0 * 32 + 288, 352);
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2))
            g_1dde818 += 1;
        g_1dde7d0 += 1;
        break;
    case 2:
        g_1dde800 = (signed char)FUN_00336520(g_1dde800, 6);
        g_1dde7f8 = (signed char)FUN_003367c0(g_1dde7f8, 2);
        g_1dde808 = (s_404658 + g_1dde7f8 * 6)[g_1dde800];
        if (g_1dde800 < 3 && FUN_001a3210()) {
            g_1dde7f8 = 0;
            g_1dde808 = s_404658[g_1dde800];
        }
        s0 = 0;
        if (FUN_003369a0(0x2000, 1))
            s0 = 1;
        else if (FUN_003369a0(0x2000, 2))
            s0 = 2;
        else if (FUN_003369a0(0x4000, 3)) {
            g_1dde818 += 1;
            FUN_0014e3f0(318, 0);
            FUN_00153870();
            FUN_001a1c70();
            FUN_001a4b00();
            FUN_0032c7d0();
            FUN_0031f300();
            slots_resetGlobals();
            break;
        }
        if (s0) {
            if ((g_1dde808 == 1 || g_1dde808 == 3 || g_1dde808 == 5) && FUN_001a3210())
                break;
            FUN_0014e3f0(294, 0);
            slots_resetGlobals();
            g_9e9720 = s0 - 1;
            FUN_003302f0();
            FUN_0030d630();
            if (g_1dde808 != 11 && g_1dde808 != 7 && g_1dde808 != 10) {
                task_create(FUN_0032fe70, s_404648, 0, 0, 0);
                g_1dde7e8 = 0;
                g_1dde818 = 4;
            } else {
                g_1dde818 = 5;
            }
        }
        break;
    case 4:
        if (g_1dde810 & 12) {
            g_gameMode = g_1dde808;
            FUN_00331460(g_9e9720);
            g_1dde800 = 0;
            g_1dde7f8 = 0;
            g_1dde818 = 10;
        }
        break;
    case 5:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_gameMode = g_1dde808;
            FUN_00331460(g_9e9720);
            g_1dde818 = 0;
        }
        break;
    }
}
