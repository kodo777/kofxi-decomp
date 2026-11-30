#include "symbols.h"

extern int actor_runParamLoader(int a, int b, short x, short y, int e);

/* fun_00189760 0x189760, 112 bytes */
/* desc: Runs the parameter loader twice to set one pair of values for each of two motion components. */
void actor_loadVelAccel(short a, short b, short c, short d, int e)
{
    actor_runParamLoader(1, 3, a, b, e);
    actor_runParamLoader(2, 4, c, d, e);
}
