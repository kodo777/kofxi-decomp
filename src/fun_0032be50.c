#include "symbols.h"

extern float FUN_0019f230(void);

/* obj_scriptOpSetVarRandom 0x32BE50, 192 bytes */
/* desc: Script op that sets an object script variable to a random value scaled by the argument. */
int obj_scriptOpSetVarRandom(unsigned short *a, char *b)
{
    unsigned short i = a[0];
    unsigned int n = a[1];
    ((unsigned short *)(b + 578))[i] = (unsigned short)((float)n * FUN_0019f230());
    return 2;
}
