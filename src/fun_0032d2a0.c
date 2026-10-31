#include "symbols.h"

extern unsigned char g_9e9700[];
extern int g_9e9708[];

/* FUN_0032d2a0 0x32D2A0, 96 bytes */
int FUN_0032d2a0(unsigned int id)
{
    int i;
    id &= 0xff;
    if (id == 0xff) return 0;
    for (i = 0; i < 3; i++) {
        if (g_9e9700[i] == id) return g_9e9708[i];
    }
    return 0;
}
