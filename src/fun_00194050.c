#include "symbols.h"

typedef struct { char p0[0x270]; unsigned flags; char p1[0x3a1 - 0x274]; unsigned char b; char p2[2]; unsigned short h; } O194;
extern void (*D_365CD0[])(O194 *);

/* FUN_00194050 0x194050, 160 bytes */
void FUN_00194050(O194 *a)
{
    if (a->flags & 0x20) {
        D_365CD0[(unsigned short)((a->b & 0xc) >> 2)](a);
    }
}

void FUN_001940a0(O194 *a)
{
}

void FUN_001940b0(O194 *a)
{
    a->h &= 0xfcff;
}

void FUN_001940c0(O194 *a)
{
    a->h |= 0x200;
}

void FUN_001940d0(O194 *a)
{
    a->h |= 0x200;
    a->h &= 0xfeff;
}
