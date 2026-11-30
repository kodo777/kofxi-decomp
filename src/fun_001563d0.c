#include "symbols.h"

/* desc: Turns an offset pair into a position relative to the object, adding or subtracting by its flip bits. */
int fx_applyFacingOffset(unsigned char *p, short *a, short *b) {
    if (p == 0) return 0;
    if (p[140] & 2) *a = *(short *)p + *a;
    else *a = *(short *)p - *a;
    if (p[140] & 1) *b = *(short *)(p + 2) + *b;
    else *b = *(short *)(p + 2) - *b;
    return 1;
}
