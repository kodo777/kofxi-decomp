#include "symbols.h"

extern int actor_runParamLoader(int a, int b, short x, short y, int e);

/* fun_00189760 0x189760, 112 bytes */
void FUN_00189760(short a, short b, short c, short d, int e)
{
    actor_runParamLoader(1, 3, a, b, e);
    actor_runParamLoader(2, 4, c, d, e);
}
