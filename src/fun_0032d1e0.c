#include "symbols.h"

extern unsigned char g_9e9700[];
extern int g_9e9708[];

/* FUN_0032d1e0 0x32D1E0, 64 bytes */
void FUN_0032d1e0(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        g_9e9700[i] = 0xFF;
        g_9e9708[i] = 0;
    }
}
