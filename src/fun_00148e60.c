#include "symbols.h"

extern void bullet_updateHoming(int a, int b);

/* bullet_cmdUpdateHoming 0x148E60, 48 bytes */
/* desc: Script command that steers the object toward the current homing target. */
int bullet_cmdUpdateHoming(int a, int b, int c)
{
    bullet_updateHoming(b, c);
    return 0;
}
