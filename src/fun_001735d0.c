#include "symbols.h"

/* pad_matchInputMask 0x1735D0, 128 bytes */
/* desc: Tests an input value against required and allowed button masks, requiring all or any of the required bits. */
int pad_matchInputMask(unsigned int a, unsigned short b, unsigned short c, int d)
{
    unsigned short x;
    if (a != 0) {
        x = a;
        if (x & ~c)
            return 0;
        if (d != 0) {
            if (b != (b & x))
                return 0;
        } else {
            if (!(x & b))
                return 0;
        }
    } else {
        if ((unsigned short)a != b)
            return 0;
    }
    return 1;
}
