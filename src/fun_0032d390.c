#include "symbols.h"

/* FUN_0032d390 0x32D390, 64 bytes */
extern unsigned char g_9e9700[];

int FUN_0032d390(void)
{
    int n = 0;
    int i;
    for (i = 0; i < 3; i++) {
        if (g_9e9700[i] == 0xFF) {
            n++;
        }
    }
    return n;
}
