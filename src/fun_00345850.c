#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern unsigned short FUN_001a3420(int, int, int);
extern void FUN_001a48c0(int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(int);
extern void task_setOrCreate(void *, int);
extern char D_343FF0[];
extern void FUN_003445c0(void);
extern void FUN_00344840(void);
extern int g_1dfbe80;
extern int g_1dfbe84;

/* D_345850 0x345850, 288 bytes */
void D_345850(void)
{
    int a, b, c;
    int r;
    FUN_0011ee38(0, 0, &a, 0, &b);
    FUN_0011ed18(0, 0, &c);
    if (a != 2 || c == -1) {
        FUN_001a48c0(0x39);
        task_setOrCreate(D_343FF0, 1);
        FUN_00156350((int)FUN_003445c0, (SceneFn)FUN_00344840);
    } else {
        r = FUN_001a3420(3, 0, 0);
        if (r & 0xA0) {
            g_1de4378 = (g_1de4378 != 0) ^ 1;
        }
        if (r & 0x2000) {
            if (g_1de4378 == 0) {
                FUN_0014e3f0(0x126, 0);
                FUN_002099d0(g_1dfbe80);
            } else {
                FUN_0014e3f0(0x13E, 0);
                FUN_002099d0(g_1dfbe84);
            }
        }
    }
}
