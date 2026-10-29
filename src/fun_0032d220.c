#include "symbols.h"

/* FUN_0032d220 0x32D220, 128 bytes */
extern unsigned char g_9e9700[];
extern int g_9e9708[];
void FUN_001a4db0(int);

void FUN_0032d220(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (g_9e9708[i] != 0) {
            FUN_001a4db0(g_9e9708[i]);
        }
        g_9e9700[i] = 0xFF;
        g_9e9708[i] = 0;
    }
}
