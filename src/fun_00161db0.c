#include "symbols.h"

/* fx_paramLoadVelAccel 0x161DB0, 96 bytes */
/* desc: loader table entry 3: reads two shorts times 4 into one channel's velocity and acceleration */
int fx_paramLoadVelAccel(short *a, int *b, unsigned char c)
{
    int x = a[0];
    int y = a[1];
    switch (c) {
    case 1:
        b[2] = x * 4;
        b[4] = y * 4;
        break;
    case 2:
        b[3] = x * 4;
        b[5] = y * 4;
        break;
    }
    return 4;
}
