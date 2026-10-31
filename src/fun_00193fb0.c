#include "symbols.h"

typedef struct { char p0[0x270]; unsigned flags; char p1[0x39e - 0x274]; unsigned char b; char p2[5]; unsigned short h; } O193;
extern void (*D_365CC0[])(O193 *);

/* FUN_00193fb0 0x193FB0, 160 bytes */
void FUN_00193fb0(O193 *a)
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
