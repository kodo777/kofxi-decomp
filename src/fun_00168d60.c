#include "symbols.h"

extern unsigned short *FUN_0018de30(int a, int b);

/* FUN_00168d60 0x168D60, 176 bytes */
int FUN_00168d60(Actor *obj, unsigned short flags)
{
    unsigned short *p = FUN_0018de30(obj->hea, 5);
    unsigned char idx;
    if (flags & 0x100) idx = 0;
    else if (flags & 0x200) idx = 1;
    else if (flags & 0x400) idx = 2;
    else if (flags & 0x800) idx = 3;
    else idx = 0;
    return FUN_0018ad40(obj->id) >= p[(unsigned char)idx] * 2;
}
