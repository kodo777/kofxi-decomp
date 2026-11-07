#include "symbols.h"

extern int side_getMemberM01(int);
extern int charRes_get(int);

/* FUN_0019ca50 0x19ca50, 176 bytes */
void FUN_0019ca50(char *p, unsigned short idx)
{
    int t;
    *(unsigned int *)(p + 0x498) |= 0x08000000;
    *(int *)(p + 0xe0) = *(int *)(p + 0xdc);
    *(unsigned int *)(p + 0x49c) &= ~0x70;
    if (((struct { unsigned short a; unsigned short v; unsigned short b; unsigned short c; } *)(p + 0x100))[idx].v & 2) {
        *(short *)(p + 0xe8) = 0xcd;
    } else {
        *(short *)(p + 0xe8) = 0;
        t = *(int *)(p + 0xe0);
        *(int *)(p + 0xe4) = t;
        *(unsigned short *)(p + 0xea) = side_getMemberM01(t) & 0xff;
        *(int *)(p + 0x9c) = charRes_get(*(unsigned short *)(p + 0xea));
        *(unsigned int *)(p + 0x498) &= ~0x08000000;
    }
}
