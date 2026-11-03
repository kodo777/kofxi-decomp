#include "symbols.h"

typedef struct {
    int pad0[2];
    int f8, fC, f10, f14, f18, f1C;
    unsigned char b20, b21;
    short pad22;
    int f24, f28, f2C, f30, f34;
} S321940;

/* FUN_00321940 0x321940, 128 bytes */
int FUN_00321940(short *a, S321940 *s, int mode)
{
    short v = *a;
    unsigned char m = mode;
    switch (m) {
    case 1:
        s->f8 = 0;
        s->f10 = 0;
        s->f18 = 0;
        s->f30 = v;
        s->f24 = 0;
        s->b20 = 4;
        break;
    case 2:
        s->fC = 0;
        s->f14 = 0;
        s->f1C = 0;
        s->f34 = v;
        s->f28 = 0;
        s->b21 = 4;
        break;
    }
    return 2;
}
