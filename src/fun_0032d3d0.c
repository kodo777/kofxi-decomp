#include "symbols.h"

/* FUN_0032d3d0 0x32D3D0, 64 bytes */
extern unsigned char g_9e9700[];

int FUN_0032d3d0(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (g_9e9700[i] == 0xFF) {
            return i;
        }
    }
    return -1;
}
