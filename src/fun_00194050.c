#include "symbols.h"

extern void (*D_365CD0[])(Actor *);

/* actor_runBoxMaskHandlerBits23 0x194050, 160 bytes */
/* desc: If flag 0x20 is set, calls the handler selected by bits 2-3 of the byte at 0x39E. */
void actor_runBoxMaskHandlerBits23(Actor *a)
{
    if (a->flags270 & 0x20) {
        D_365CD0[(unsigned short)((a->boxModeBits & 0xc) >> 2)](a);
    }
}

void FUN_001940a0(Actor *a)
{
}

void FUN_001940b0(Actor *a)
{
    a->collisionFlags &= 0xfcff;
}

void FUN_001940c0(Actor *a)
{
    a->collisionFlags |= 0x200;
}

void FUN_001940d0(Actor *a)
{
    a->collisionFlags |= 0x200;
    a->collisionFlags &= 0xfeff;
}
