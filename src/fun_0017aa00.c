#include "symbols.h"

extern unsigned char FUN_0014e3f0(int, int);

/* result_cmdPlaySoundBank4 0x17AA00, 80 bytes */
/* desc: Script command that plays sound 0x400|id and stores the returned value in the work. */
void *result_cmdPlaySoundBank4(unsigned char *a0, unsigned char *a1)
{
    a1[190] = FUN_0014e3f0(a0[2] | 0x400, 0);
    return a0 + 4;
}
