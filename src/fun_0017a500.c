#include "symbols.h"

extern unsigned char g_9bac60[];

/* FUN_0017a500 0x17A500, 48 bytes */
int FUN_0017a500(int a, int *b)
{
    unsigned char *p = (unsigned char *)((unsigned)b[7] >> 12) - 1;
    p = g_9bac60 + (int)p;
    *p &= 0xFB;
    return a + 2;
}
