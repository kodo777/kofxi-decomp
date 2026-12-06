#include "symbols.h"

extern void (*D_365CC0[])(Actor *);

/* actor_runBoxMaskHandlerBits67 0x193FB0, 160 bytes */
/* desc: If flag 0x20 is set, calls the handler selected by bits 6-7 of the byte at 0x39E. */
void actor_runBoxMaskHandlerBits67(Actor *a)
{
    if (a->flags270 & 0x20) {
        D_365CC0[(unsigned short)((a->boxActiveBits & 0xc0) >> 6)](a);
    }
}

void FUN_00194000(Actor *a)
{
}

void FUN_00194010(Actor *a)
{
    a->collisionFlags &= 0xfff9;
}

void FUN_00194020(Actor *a)
{
    a->collisionFlags |= 4;
}

void FUN_00194030(Actor *a)
{
    a->collisionFlags |= 4;
    a->collisionFlags &= 0xfffd;
}
