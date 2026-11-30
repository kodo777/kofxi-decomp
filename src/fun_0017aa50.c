#include "symbols.h"

extern signed char g_9ba218;
extern int FUN_0014e3f0(int, int);

/* fun_0017aa50 0x17AA50, 96 bytes */
/* desc: Script command that plays sound 0x700|id and stores the returned value in a per-id slot. */
void *result_cmdPlaySoundBank7(short *p)
{
    int v = p[1];
    if (g_9ba218 == 0) {
        g_9bb600[p[1]] = FUN_0014e3f0((v & 0xFF) | 0x700, 0);
    }
    return p + 2;
}
