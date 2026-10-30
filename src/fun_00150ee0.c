#include "symbols.h"

/* FUN_00150ee0 0x150EE0, 64 bytes */
void FUN_00150ee0(int *p, int a, int b, int c, int d, unsigned int e)
{
    unsigned int hi = (e & 0xff) << 24;
    p[5] = a | hi;
    p[6] = 0;
    p[12] = b | hi;
    p[13] = 0;
    p[19] = c | hi;
    p[20] = 0;
    p[26] = d | hi;
    p[27] = 0;
}
