#include "symbols.h"

extern unsigned char g_9bdaa0;

/* FUN_001a0790 0x1A0790, 224 bytes */
void FUN_001a0790(void)
{
    unsigned char i;
    for (i = 0; i < g_9bdaa0; i++) {
        g_9bdac0[i] = g_9bdab8[i];
    }
}
