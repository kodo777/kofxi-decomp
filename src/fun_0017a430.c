#include "symbols.h"

/* result_cmdReleaseSlot 0x17A430, 112 bytes */
/* desc: Script command that releases the slot recorded for a script id, if any, and forgets it. */
char *result_cmdReleaseSlot(short *p)
{
    signed char v = g_9bb600[p[1]];
    if (v == -1) {
        return (char *)p + 4;
    }
    slots_releaseIndex(0, v & 0xff);
    g_9bb600[p[1]] = -1;
    return (char *)p + 4;
}
