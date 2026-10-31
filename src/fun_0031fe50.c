#include "symbols.h"

#define G_V (*(volatile short *)&g_9bdb22)

/* FUN_0031fe50 0x31FE50, 80 bytes */
void FUN_0031fe50(void)
{
    int m;
    if (G_V <= 0) {
        G_V = 0;
    }
    m = g_92f102 - 480;
    if (G_V >= m) {
        G_V = m;
    }
}
