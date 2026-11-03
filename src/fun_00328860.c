#include "symbols.h"

typedef struct S328860 { char pad0[0xd4]; unsigned short flags; } S328860;

/* FUN_00328860 0x328860, 48 bytes */
int FUN_00328860(unsigned short *src, S328860 *p)
{
    p->flags &= 0xfffc;
    p->flags |= (*src & 3);
    return 1;
}
