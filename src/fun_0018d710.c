#include "symbols.h"

/* snd_getGroup0SeTable 0x18D710, 16 bytes */
/* desc: Returns the resource pointer used as the sound-effect table for group 0. */
int snd_getGroup0SeTable(void)
{
    return g_9bbc10[2][0];
}
