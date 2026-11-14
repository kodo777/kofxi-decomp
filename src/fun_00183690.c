#include "symbols.h"

extern int FUN_00183340(int a, int b);

/* FUN_00183690 0x183690, 176 bytes */
int FUN_00183690(int arg0, int arg1)
{
    int i = 0;
    int *q = (int *)&g_sides[arg1];
    for (; i < (g_settings.opt0 == 1 ? 8 : 16); q++, i++) {
        int *p = (int *)q[0x40];
        if (p != 0 && FUN_00183340(p[4], arg0) != 0) {
            return 1;
        }
    }
    return 0;
}
