#include "symbols.h"

/* FUN_00321ac0 0x321AC0, 144 bytes */
int FUN_00321ac0(short *a, int *b, unsigned char kind)
{
    int y;
    int x;
    y = a[0];
    x = a[1];
    switch (kind) {
    case 1:
        b[2] = 0;
        b[4] = y << 8;
        b[6] = 0;
        b[12] = 0;
        b[9] = 0;
        ((char *)b)[32] = 16;
        ((short *)b)[32] = x >> 8;
        b[17] = 0;
        break;
    case 2:
        b[3] = 0;
        b[5] = y << 8;
        b[7] = 0;
        b[13] = 0;
        b[10] = 0;
        ((char *)b)[33] = 16;
        ((short *)b)[33] = x >> 8;
        b[18] = 0;
        break;
    }
    return 4;
}
