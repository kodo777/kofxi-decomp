#include "symbols.h"

typedef struct {
    int pad0[2];
    int f8, fC, f10, f14, f18, f1C;
    unsigned char b20, b21;
    short pad22;
    int f24, f28, f2C, f30, f34;
} S321a40;

/* obj_paramLoadOffset 0x321a40, 128 bytes */
/* desc: Script parameter loader that sets an axis one-shot position offset from the high byte and clears its velocity. */
int obj_paramLoadOffset(short *a, S321a40 *s, int mode)
{
    short v = *a;
    unsigned char m = mode;
    switch (m) {
    case 1:
        s->f8 = v >> 8;
        s->f10 = 0;
        s->f18 = 0;
        s->f30 = 0;
        s->f24 = 0;
        s->b20 = 1;
        break;
    case 2:
        s->fC = v >> 8;
        s->f14 = 0;
        s->f1C = 0;
        s->f34 = 0;
        s->f28 = 0;
        s->b21 = 1;
        break;
    }
    return 2;
}
