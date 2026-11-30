#include "symbols.h"

extern char *actor_getCharFrameAttrTable(unsigned short a);

/* FUN_0018e310 0x18E310, 80 bytes */
int FUN_0018e310(unsigned char a, unsigned char b)
{
    char *p = actor_getCharFrameAttrTable(a);
    return p ? (int)p + *(unsigned short *)(p + b * 2) : 0;
}
