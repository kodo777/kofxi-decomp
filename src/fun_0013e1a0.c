#include "symbols.h"

extern unsigned char g_415c50;

/* FUN_0013e1a0 0x13E1A0, 48 bytes */
int FUN_0013e1a0(void)
{
    unsigned char v = g_415c50;
    if (v > 7) {
        v = 7;
        g_415c50 = v;
    }
    return v;
}
