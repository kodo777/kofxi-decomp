#include "symbols.h"

extern char *actor_getCharHitTable(unsigned short a, unsigned char b);

/* FUN_0018d850 0x18D850, 64 bytes */
short FUN_0018d850(unsigned short a, unsigned char b, unsigned char c)
{
    char *p = actor_getCharHitTable(a, b);
    return *(short *)(p + c * 6 + 2);
}
