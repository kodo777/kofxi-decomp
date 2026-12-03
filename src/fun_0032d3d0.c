#include "symbols.h"

/* file_findFreeCharaCacheSlot 0x32D3D0, 64 bytes */
extern unsigned char g_9e9700[];

/* desc: Returns the index of the first empty character data cache entry, or -1. */
int file_findFreeCharaCacheSlot(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (g_9e9700[i] == 0xFF) {
            return i;
        }
    }
    return -1;
}
