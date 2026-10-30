#include "symbols.h"

/* FUN_00324230 0x324230, 48 bytes */
void FUN_00324230(unsigned int *p, unsigned char a)
{
    unsigned int v = (p[5] & 0xFFFFFF) | (a << 24);
    p[5] = v;
    p[12] = v;
    p[19] = v;
    p[26] = v;
}
