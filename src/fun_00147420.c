#include "symbols.h"

extern char *FUN_00189ec0(int v);

/* bullet_cmdSetSideObjBits22 0x147420, 64 bytes */
/* desc: Script command that sets bits in the halfword at +0x22 of the object returned by FUN_00189ec0. */
int bullet_cmdSetSideObjBits22(unsigned short *a, char *b)
{
    char *p = FUN_00189ec0(*(int *)(b + 220));
    *(unsigned short *)(p + 34) |= *a;
    return 1;
}
