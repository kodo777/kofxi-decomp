#include "symbols.h"

extern int FUN_0018dd60(unsigned short a);

/* FUN_0018dda0 0x18DDA0, 80 bytes */
int FUN_0018dda0(unsigned char a, unsigned char b)
{
    int p = FUN_0018dd60(a);
    return p ? p + *(unsigned short *)(p + b * 2) : 0;
}
