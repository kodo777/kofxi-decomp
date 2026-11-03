#include "symbols.h"

extern unsigned char g_9bac60[];
extern int g_9baf70[][3];

/* FUN_0017a4a0 0x17A4A0, 96 bytes */
void *FUN_0017a4a0(short *p)
{
    int idx = p[1] - 1;
    if (!(g_9bac60[idx] & 0x20) && g_9baf70[idx][0] == 0) {
        g_9bac60[idx] |= 4;
    }
    return p + 2;
}
