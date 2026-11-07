#include "symbols.h"

extern unsigned short *FUN_0018de30(int a, int b);
extern unsigned short FUN_0018ad40(int a);

/* FUN_00168d60 0x168D60, 176 bytes */
int FUN_00168d60(char *obj, unsigned short flags)
{
    unsigned short *p = FUN_0018de30(*(unsigned short *)(obj + 0xEA), 5);
    unsigned char idx;
    if (flags & 0x100) idx = 0;
    else if (flags & 0x200) idx = 1;
    else if (flags & 0x400) idx = 2;
    else if (flags & 0x800) idx = 3;
    else idx = 0;
    return FUN_0018ad40(*(int *)(obj + 0xDC)) >= p[(unsigned char)idx] * 2;
}
