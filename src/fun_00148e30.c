#include "symbols.h"

extern void bullet_initHoming(int a, int b);

/* FUN_00148e30 0x148E30, 48 bytes */
int FUN_00148e30(int a0, int a1, int a2)
{
    bullet_initHoming(a1, a2);
    return 0;
}
