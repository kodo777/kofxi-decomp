#include "symbols.h"

typedef struct {
    int pad0[2];
    int f8, fC, f10, f14, f18, f1C;
    unsigned char b20, b21;
    short pad22;
    int f24, f28, f2C, f30, f34;
} S3219c0;

/* FUN_003219c0 0x3219c0, 128 bytes */
int FUN_003219c0(short *a, S3219c0 *s, int mode)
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
        s->b20 = 8;
        break;
    case 2:
        s->fC = 0;
        s->f14 = 0;
        s->f1C = 0;
        s->f34 = v;
        s->f28 = 0;
        s->b21 = 8;
        break;
    }
    return 2;
}
