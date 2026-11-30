#include "symbols.h"

/* snd_getGroup4SeTable 0x18D730, 16 bytes */
/* desc: Returns the resource pointer used as the sound-effect table for group 4. */
int snd_getGroup4SeTable(void)
{
    return g_9bbc10[1][1];
}
