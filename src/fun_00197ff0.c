#include "symbols.h"

extern int g_9bd3a0;
extern int g_9bd3b0[32];
extern int g_9bd430[32];

/* file_resetLoadStatus 0x197FF0, 144 bytes */
/* desc: Resets the 32 load status entries and the active load count. */
void file_resetLoadStatus(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        g_9bd430[i] = -1;
    }
    for (i = 0; i < 32; i++) {
        g_9bd3b0[i] = 0;
    }
    g_9bd3a0 = 0;
}
