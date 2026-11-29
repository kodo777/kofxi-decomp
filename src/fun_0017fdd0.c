#include "symbols.h"

/* FUN_0017fdd0 0x17FDD0, 96 bytes */
unsigned char FUN_0017fdd0(Actor *p, unsigned char k)
{
    switch ((unsigned char)(k - 28)) {
    case 0:
        return !(p->b280 & 0x80);
    case 1:
        if (p->b280 & 0x40)
            return 0;
        return 2;
    case 2:
        return 3;
    default:
        return 0;
    }
}
