#include "symbols.h"

extern unsigned char g_9e9700[];
extern int g_9e9708[];

/* file_findCachedCharaData 0x32D2A0, 96 bytes */
/* desc: Returns the cached data block for a character id from the three-entry cache, or 0. */
int file_findCachedCharaData(unsigned int id)
{
    int i;
    id &= 0xff;
    if (id == 0xff) return 0;
    for (i = 0; i < 3; i++) {
        if (g_9e9700[i] == id) return g_9e9708[i];
    }
    return 0;
}
