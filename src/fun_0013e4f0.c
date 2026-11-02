#include "symbols.h"

extern unsigned char *FUN_0018dcc0(int a, int b);

/* FUN_0013e4f0 0x13E4F0, 80 bytes */
unsigned char FUN_0013e4f0(void)
{
    unsigned char *p = FUN_0018dcc0(255, 0);
    if (p == 0) {
        return 0;
    }
    {
        int off = g_415cc0 * 9 + 8;
        return *(unsigned char *)((int)p + off);
    }
}
