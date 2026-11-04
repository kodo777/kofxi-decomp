#include "symbols.h"

extern int FUN_00183340(int a, int b);

/* FUN_00183600 0x183600, 144 bytes */
int FUN_00183600(int arg0, int arg1)
{
    int i = 0;
    int *q = (int *)&g_sides[arg1];
    for (; i < 6; i++, q++) {
        int *p = (int *)q[0x2a];
        if (p != 0 && FUN_00183340(p[4], arg0) != 0) {
            return 1;
        }
    }
    return 0;
}
