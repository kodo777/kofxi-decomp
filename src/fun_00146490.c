#include "symbols.h"

extern int *FUN_00189f60(int a);
extern void bullet_transferToSide(int a, int b, int c);

/* fun_00146490 0x146490, 112 bytes */
int FUN_00146490(int unused, char *p)
{
    int *q = (int *)FUN_00189f60(*(int *)(p + 0xdc))[4];
    int f = *(int *)(p + 0xdc);
    if (f & 0x600c00) {
        bullet_transferToSide(f, *(unsigned char *)(p + 0x5e4), *(int *)((char *)q + 0xdc));
    } else {
        *(int *)(p + 0xdc) = (f & ~0xc) | (*(int *)((char *)q + 0xdc) & 0xc);
    }
    return 0;
}
