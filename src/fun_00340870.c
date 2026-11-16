#include "divcheck.h"
#include "symbols.h"

extern int g_1ddea6c;
extern int g_3d3ee8[];
extern int FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int FUN_00341640(int);
extern int FUN_003367c0(signed char, signed char);
extern int FUN_00336520(signed char, signed char);
extern void FUN_003424c0(void);
extern void FUN_00153870(void);
extern void FUN_0032fdc0(void);
extern char s_404f08[];
extern void task_create(void *fn, char *name, int a, int b, int c);

/* FUN_00340870 0x340870, 1440 bytes */
void FUN_00340870(int arg)
{
    unsigned v = FUN_001a3420(2, 2, 0) & 0xffff;
    int go = 0;
    if (v & 0x200) {
        FUN_0014e3f0(0x126, 0);
        g_1ddea6c = 1;
        g_1dde818 = 3;
        g_1dde810 = 0;
        FUN_00155ca0(arg, 1);
        return;
    } else if (v & 0x100) {
        FUN_0014e3f0(0x126, 0);
        g_1ddea6c = -1;
        g_1dde818 = 3;
        g_1dde810 = 0;
        FUN_00155ca0(arg, -1);
        return;
    } else if (v & 0x2000) {
        if (g_1ddea7c) {
            FUN_0014e3f0(0x126, 0);
            g_1dde818 = 10;
            g_1dde810 = 0;
            FUN_00155ca0(arg, 10);
            return;
        }
        switch (g_1dde820) {
        case 15:
        case 16:
            if (FUN_00341640(g_1ddea68)) {
                FUN_0014e3f0(0x126, 0);
                g_1dde7e8 = 0;
                g_1dde818 = 9;
                g_1dde810 = 0;
                FUN_00155ca0(arg, 9);
                task_create(FUN_0032fdc0, s_404f08, 0, 0, 0);
                return;
            }
            break;
        case 17:
            if (g_1ddea68 + g_1ddea64 * 9 < 16) {
                if (FUN_00341640(g_1ddea68)) {
                    FUN_0014e3f0(0x126, 0);
                    FUN_003424c0();
                    FUN_00153870();
                }
            } else if (FUN_00341640(g_1ddea68)) {
                FUN_0014e3f0(0x126, 0);
                g_1dde7e8 = 0;
                g_1dde818 = 9;
                g_1dde810 = 0;
                FUN_00155ca0(arg, 9);
                task_create(FUN_0032fdc0, s_404f08, 0, 0, 0);
                return;
            }
            break;
        }
    } else if (v & 0x4000) {
        FUN_0014e3f0(0x13e, 0);
        g_1dde818 = 10;
        g_1dde810 = 0;
        FUN_00155ca0(arg, 10);
        return;
    }
    {
        unsigned t = g_1ddea78;
        unsigned a = g_3d3ee8[t];
        unsigned b = g_3d3ee8[t + 4];
        int x, s3, s2, s1, s0;
        if ((g_1ddea64 + 1) * a >= b) {
            a = b % a;
        }
        if (g_1ddea78 == 2) {
            if (a == 0) {
                s3 = 3;
                s2 = 3;
            } else {
                s3 = (int)a % 3;
                s2 = (int)a / 3;
            }
            x = g_1ddea68 % 3;
            s1 = g_1ddea68 / 3;
            if (s1 >= s2) {
                s0 = (signed char)FUN_003367c0(x, s3);
            } else {
                s0 = (signed char)FUN_003367c0(x, 3);
            }
            if (s0 >= s3) {
                s1 = (signed char)FUN_00336520(s1, s2 + 1);
                g_1ddea7c = s1 == s2;
            } else {
                if (s2 > 0) {
                    s1 = (signed char)FUN_00336520(s1, 4);
                }
                g_1ddea7c = s1 == 3;
            }
            g_1ddea68 = s0 + s1 * 3;
        } else {
            if (a == 0) {
                s2 = 6;
                s1 = 3;
            } else {
                s2 = (int)a % 6;
                s1 = (int)a / 6;
            }
            x = g_1ddea68 % 6;
            s3 = g_1ddea68 / 6;
            if (s3 >= s1) {
                s0 = (signed char)FUN_003367c0(x, s2);
            } else {
                s0 = (signed char)FUN_003367c0(x, 6);
            }
            if (s0 >= s2) {
                s3 = (signed char)FUN_00336520(s3, s1 + 1);
                g_1ddea7c = s3 == s1;
            } else if (s1 > 0) {
                s3 = (signed char)FUN_00336520(s3, 4);
                g_1ddea7c = s3 == 3;
            } else {
                s3 = (signed char)FUN_00336520(s3, 2);
                g_1ddea7c = s3 == 1;
            }
            g_1ddea68 = s0 + s3 * 6;
        }
    }
}
