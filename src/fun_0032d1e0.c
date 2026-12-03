#include "symbols.h"

extern unsigned char g_9e9700[];
extern int g_9e9708[];

/* file_clearCharaCache 0x32D1E0, 64 bytes */
/* desc: Marks the three-entry character data cache as empty without freeing blocks. */
void file_clearCharaCache(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        g_9e9700[i] = 0xFF;
        g_9e9708[i] = 0;
    }
}
