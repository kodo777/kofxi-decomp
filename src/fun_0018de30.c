#include "symbols.h"

extern int FUN_0018ddf0(unsigned short a);

/* FUN_0018de30 0x18DE30, 80 bytes */
int FUN_0018de30(unsigned char a, unsigned char b)
{
    int base = FUN_0018ddf0(a);
    unsigned short off;
    if (base != 0) {
        off = *(unsigned short *)(base + b * 2);
        if (off != 0xffff) base += off;
        else base = 0;
    } else base = 0;
    return base;
}
