#include "symbols.h"

extern unsigned char g_9bdb10;
extern unsigned char g_9bdaf8;
extern unsigned char g_9bdae8;
extern unsigned char g_9bdaa0;

/* FUN_001a0910 0x1A0910, 272 bytes */
void FUN_001a0910(void)
{
    int i;
    if (g_9bdb10 != 0) {
        g_9bdb00 = g_9bdb10;
    }
    g_9bdb10 = 0;
    g_9bdaf8 = 0;
    g_9bdb08 = 0;
    g_9bdae8 = 0;
    for (i = 0; i < g_9bdaa0; i++) {
        g_9bdb50[i * 0x248 + 10] = 0;
    }
}
