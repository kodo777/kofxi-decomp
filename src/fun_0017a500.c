#include "symbols.h"

extern unsigned char g_9bac60[];

/* result_cmdClearOwnResFlag4 0x17A500, 48 bytes */
/* desc: Script command that clears flag value 4 on the resource index taken from the object's word at 0x1C. */
int result_cmdClearOwnResFlag4(int a, int *b)
{
    unsigned char *p = (unsigned char *)((unsigned)b[7] >> 12) - 1;
    p = g_9bac60 + (int)p;
    *p &= 0xFB;
    return a + 2;
}
