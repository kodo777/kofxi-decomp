#include "symbols.h"

typedef struct { char p0[0x270]; unsigned flags; char p1[0x39e - 0x274]; unsigned char b; char p2[5]; unsigned short h; } O193;
extern void (*D_365CC0[])(O193 *);

/* actor_runBoxMaskHandlerBits67 0x193FB0, 160 bytes */
/* desc: If flag 0x20 is set, calls the handler selected by bits 6-7 of the byte at 0x39E. */
void actor_runBoxMaskHandlerBits67(O193 *a)
{
    if (a->flags & 0x20) {
        D_365CC0[(unsigned short)((a->b & 0xc0) >> 6)](a);
    }
}

void FUN_00194000(O193 *a)
{
}

void FUN_00194010(O193 *a)
{
    a->h &= 0xfff9;
}

void FUN_00194020(O193 *a)
{
    a->h |= 4;
}

void FUN_00194030(O193 *a)
{
    a->h |= 4;
    a->h &= 0xfffd;
}
