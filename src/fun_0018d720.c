#include "symbols.h"

/* snd_getGroup1SeTable 0x18D720, 16 bytes */
/* desc: Returns the group 1 resource pointer that is used as a table of 8-byte sound effect records. */
int snd_getGroup1SeTable(void)
{
    return g_9bbc10[2][1];
}
