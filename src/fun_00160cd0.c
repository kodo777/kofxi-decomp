#include "symbols.h"

/* actor_vecLoadMode4 0x160CD0, 128 bytes */
/* desc: Movement-vector loader that stores the value at +0x40/+0x44 for the selected axis, zeroes its speed and acceleration and
 * sets the axis flags to 4. */
int actor_vecLoadMode4(short *a, int *p, unsigned char k)
{
    short v = *a;
    switch (k) {
    case 1:
        p[10] = 0;
        p[6] = 0;
        p[8] = 0;
        p[16] = v;
        p[13] = 0;
        ((char *)p)[48] = 4;
        break;
    case 2:
        p[11] = 0;
        p[7] = 0;
        p[9] = 0;
        p[17] = v;
        p[14] = 0;
        ((char *)p)[49] = 4;
        break;
    }
    return 2;
}
