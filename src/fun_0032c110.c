#include "symbols.h"

extern char *task_getParentWork(int c);
extern float rand_gameUnitFloat(void);

/* obj_scriptOpSetParentVarRandom 0x32C110, 208 bytes */
/* desc: Script op that sets a parent script variable to a random value scaled by the argument. */
int obj_scriptOpSetParentVarRandom(unsigned short *p, int unused, int c)
{
    unsigned short a = p[0];
    unsigned int b = p[1];
    char *s = task_getParentWork(c);
    float f = rand_gameUnitFloat();
    ((unsigned short *)(s + 0x242))[a] = (unsigned short)((float)b * f);
    return 2;
}
