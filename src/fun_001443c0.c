#include "symbols.h"

extern void aft_start(int, int, int, int, int, int);

/* FUN_001443c0 0x1443C0, 96 bytes */
int FUN_001443c0(unsigned short *a, unsigned char *b)
{
    if (b[0x438] & 2) {
        aft_start(*(int *)(b + 0xdc), a[0], a[1], a[2], a[3], 0);
        *(int *)(b + 0x498) |= 0x200;
    }
    return 4;
}
