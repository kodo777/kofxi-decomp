#include "symbols.h"

extern char *FUN_0018d740(unsigned short a);

/* FUN_0018e310 0x18E310, 80 bytes */
int FUN_0018e310(unsigned char a, unsigned char b)
{
    char *p = FUN_0018d740(a);
    return p ? (int)p + *(unsigned short *)(p + b * 2) : 0;
}
