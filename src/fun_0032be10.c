#include "symbols.h"

/* obj_scriptOpSetFlipX 0x32BE10, 64 bytes */
/* desc: Script op that sets or clears the object's X flip bit according to its argument. */
int obj_scriptOpSetFlipX(unsigned short *a, unsigned char *b)
{
    switch (*a) {
    case 0:
        b[0x78] |= 2;
        break;
    case 1:
        b[0x78] &= 0xFD;
        break;
    }
    return 1;
}
