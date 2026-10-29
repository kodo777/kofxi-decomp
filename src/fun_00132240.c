#include "symbols.h"

extern unsigned char g_415aa0[64];

/* FUN_00132240 0x132240, 80 bytes */
void FUN_00132240(void)
{
    int i;
    for (i = 0; i < 64; i++) {
        g_415aa0[i] = 0;
    }
}
