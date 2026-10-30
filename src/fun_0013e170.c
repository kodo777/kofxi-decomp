#include "symbols.h"

extern unsigned char g_415c58;

/* FUN_0013e170 0x13E170, 48 bytes */
int FUN_0013e170(void)
{
    unsigned char v = g_415c58;
    if (v > 7) {
        v = 7;
        g_415c58 = 7;
    }
    return v;
}
