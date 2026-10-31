#include "symbols.h"

/* FUN_001a30f0 0x1A30F0, 64 bytes */
void FUN_001a30f0(unsigned char a, unsigned char b)
{
    int off = a * 0xA0;
    *(int *)((char *)&g_9be8e0 + off) = 1;
    *(unsigned short *)((char *)&g_9be8e4 + off) = b;
}
