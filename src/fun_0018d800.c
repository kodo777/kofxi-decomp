#include "symbols.h"


/* FUN_0018d800 0x18D800, 80 bytes */
char *FUN_0018d800(unsigned short a, unsigned char b)
{
    char *p = g_charRes[g_charSlot[a]].f40;
    return p + *(unsigned short *)(p + b * 2);
}
