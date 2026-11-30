#include "symbols.h"

extern unsigned char g_9e9700[];
extern int g_9e9708[];
extern void pool_freeBlockCoalesce(int p);

/* file_freeCachedCharaData 0x32D300, 144 bytes */
/* desc: Frees the character's cached data block and empties its cache entry. */
void file_freeCachedCharaData(int a)
{
    int i;
    int id = a & 0xff;
    if (id == 0xff) return;
    for (i = 0; i < 3; i++) {
        if (g_9e9700[i] == id) {
            pool_freeBlockCoalesce(g_9e9708[i]);
            g_9e9708[i] = 0;
            g_9e9700[i] = 0xff;
        }
    }
}
