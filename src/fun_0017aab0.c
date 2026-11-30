#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* result_cmdPlaySoundBank1 0x17AAB0, 64 bytes */
/* desc: Script command that plays sound 0x100|id. */
unsigned char *result_cmdPlaySoundBank1(unsigned char *a0)
{
    FUN_0014e3f0(a0[2] | 0x100, 0);
    return a0 + 4;
}
