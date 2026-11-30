#include "symbols.h"

typedef struct { char pad[0x18]; int f18, f1c, f20, f24, f28, f2c; char b30, b31; char p[2]; int f34, f38, pad3c, f40, f44; } S160d50;

/* actor_vecLoadMode8 0x160D50, 128 bytes */
/* desc: Movement-vector loader that stores the raw value at +0x40/+0x44, zeroes speed and sets the axis flags to 8. */
int actor_vecLoadMode8(short *p, S160d50 *s, unsigned char k)
{
    short v = *p;
    switch (k) {
    case 1:
        s->f28 = 0;
        s->f18 = 0;
        s->f20 = 0;
        s->f40 = v;
        s->f34 = 0;
        s->b30 = 8;
        break;
    case 2:
        s->f2c = 0;
        s->f1c = 0;
        s->f24 = 0;
        s->f44 = v;
        s->f38 = 0;
        s->b31 = 8;
        break;
    }
    return 2;
}
