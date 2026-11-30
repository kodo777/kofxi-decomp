#include "symbols.h"

/* fx_paramLoadFixed88 0x161D40, 112 bytes */
/* desc: loader table entry 2: sets one channel from an 8.8 fixed value and clears velocity and acceleration */
int fx_paramLoadFixed88(unsigned short *a, float *b, unsigned char c)
{
    float f = fx_fixed88ToFloat(*a);
    switch (c) {
    case 1:
        b[0] = f;
        b[2] = 0;
        b[4] = 0;
        break;
    case 2:
        b[1] = f;
        b[3] = 0;
        b[5] = 0;
        break;
    }
    return 2;
}
