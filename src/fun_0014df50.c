#include "symbols.h"

/* snd_resolveSeGroup1First 0x14DF50, 16 bytes */
/* desc: Replaces a sound code with the first group 1 effect. */
int snd_resolveSeGroup1First(int a)
{
    return (a & ~0xFFF) | 0x100;
}
