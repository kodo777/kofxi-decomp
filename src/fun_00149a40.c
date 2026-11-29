#include "symbols.h"

extern unsigned char *FUN_00189fe0(int p);

/* bullet_cmdCopyOwnerFlipBits 0x149A40, 80 bytes */
/* desc: Script command that copies the low two bits of the owner's byte at +0x8C into the object. */
int bullet_cmdCopyOwnerFlipBits(void *a, unsigned char *b)
{
    unsigned char *o = FUN_00189fe0(*(int *)(b + 220));
    b[140] &= 0xfc;
    b[140] |= o[140] & 3;
    return 0;
}
