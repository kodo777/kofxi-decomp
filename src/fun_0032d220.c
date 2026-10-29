#include "symbols.h"

/* FUN_0032d220 0x32D220, 128 bytes */
extern unsigned char g_9e9700[];
extern int g_9e9708[];
void pool_freeBlockCoalesce(int);

void FUN_0032d220(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (g_9e9708[i] != 0) {
            pool_freeBlockCoalesce(g_9e9708[i]);
        }
        g_9e9700[i] = 0xFF;
        g_9e9708[i] = 0;
    }
}
