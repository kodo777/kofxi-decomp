#include "symbols.h"

void FUN_0014e3f0(int, int);
void FUN_002099d0(SceneFn fn);
int FUN_001a3420(int, int, int);

/* FUN_00344650 0x344650, 128 bytes */
void FUN_00344650(void)
{
    volatile unsigned short *t = (volatile unsigned short *)&g_1dfbe90;
    *t -= 1;
    if (*t == 0) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(g_92f78c);
    }
    if (FUN_001a3420(3, 0, 0x2000) != 0) {
        FUN_0014e3f0(0x126, 0);
        FUN_002099d0(g_92f78c);
    }
}
