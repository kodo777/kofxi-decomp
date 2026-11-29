#include "symbols.h"
extern volatile unsigned short g_1dfbe96;

/* FUN_003504f0 0x3504f0, 64 bytes */
void FUN_003504f0(void)
{
    g_1dfbe96 = g_1dfbe96 - 1;
    if (g_1dfbe96 == 0) {
        net_abortSession(13);
    }
}
