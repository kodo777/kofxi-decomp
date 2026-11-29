#include "symbols.h"

extern void bullet_initHoming(int a, int b);

/* bullet_cmdInitHoming 0x148E30, 48 bytes */
/* desc: Script command that initialises homing toward the current target. */
int bullet_cmdInitHoming(int a0, int a1, int a2)
{
    bullet_initHoming(a1, a2);
    return 0;
}
