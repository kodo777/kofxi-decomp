#include "symbols.h"

typedef struct { char pad[0x18]; int f18, f1c, f20, f24, f28, f2c; char b30, b31; char p[2]; int f34, f38, pad3c, f40, f44; } S160dd0;

/* actor_vecLoadOffset 0x160DD0, 128 bytes */
/* desc: Movement-vector loader for a one-off position offset (high byte) on one axis, with velocity cleared. */
int actor_vecLoadOffset(short *p, S160dd0 *s, unsigned char k)
{
    short v = *p;
    switch (k) {
    case 1:
        s->f28 = v >> 8;
        s->f18 = 0;
        s->f20 = 0;
        s->f40 = 0;
        s->f34 = 0;
        s->b30 = 1;
        break;
    case 2:
        s->f2c = v >> 8;
        s->f1c = 0;
        s->f24 = 0;
        s->f44 = 0;
        s->f38 = 0;
        s->b31 = 1;
        break;
    }
    return 2;
}
