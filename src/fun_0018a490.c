#include "symbols.h"

extern unsigned char FUN_0018a1c0(void);
extern unsigned char sides_getB06Mask(void);

/* FUN_0018a490 0x18A490, 144 bytes */
int FUN_0018a490(void)
{
    unsigned char a = FUN_0018a1c0() & 3;
    int b = sides_getB06Mask() & 3;

    if (b == 0) {
        return 2;
    }
    if ((a & 1) && ((unsigned char)b & 1)) {
        return 1;
    }
    if ((a & 2) && ((unsigned char)b & 2)) {
        return 1;
    }
    return 0;
}
