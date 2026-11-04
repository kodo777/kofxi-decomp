#include "symbols.h"

extern int FUN_0013db70(char *o);
extern void FUN_00140740(int a, char *o);

/* FUN_0013d2d0 0x13D2D0, 144 bytes */
int FUN_0013d2d0(char *o)
{
    int a;
    int b;
    if (FUN_0013db70(o) <= 0) {
        a = *(int *)(o + 0x23c) & ~0x10;
        b = a & ~0x20;
        *(int *)(o + 0x23c) = a;
        *(int *)(o + 0x23c) = b;
        *(int *)(o + 0x23c) = b | 0x2000;
        return 0;
    } else {
        int f = *(int *)(o + 0x23c);
        if (!(f & 0x40)) {
            *(int *)(o + 0x23c) = f | 0x40;
            *(int *)(o + 0x214) = 1;
            FUN_00140740(3, o);
        }
        return 1;
    }
}
