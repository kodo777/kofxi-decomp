#include "symbols.h"

int FUN_001563d0(unsigned char *p, short *a, short *b) {
    if (p == 0) return 0;
    if (p[140] & 2) *a = *(short *)p + *a;
    else *a = *(short *)p - *a;
    if (p[140] & 1) *b = *(short *)(p + 2) + *b;
    else *b = *(short *)(p + 2) - *b;
    return 1;
}
