#include "symbols.h"

extern int FUN_00183340(int a, int b);

/* FUN_00183570 0x183570, 144 bytes */
int FUN_00183570(int arg0, int arg1)
{
    int i;
    for (i = 0; i < 3; i++) {
        int *p = g_sides[arg1].memberPtr[i];
        if (p != 0 && FUN_00183340(p[4], arg0) != 0) {
            return 1;
        }
    }
    return 0;
}
