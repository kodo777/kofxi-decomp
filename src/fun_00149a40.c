#include "symbols.h"

extern unsigned char *FUN_00189fe0(int p);

/* FUN_00149a40 0x149A40, 80 bytes */
int FUN_00149a40(void *a, unsigned char *b)
{
    unsigned char *o = FUN_00189fe0(*(int *)(b + 220));
    b[140] &= 0xfc;
    b[140] |= o[140] & 3;
    return 0;
}
