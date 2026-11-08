#include "symbols.h"

extern void FUN_0018f8d0(int a, int b);
extern void FUN_001900c0(int a);

/* FUN_00190c80 0x190C80, 160 bytes */
void FUN_00190c80(int *arg)
{
    int s = *(int *)arg[4] & 1;
    unsigned char *p;
    FUN_0018f8d0(s, 0);
    p = (unsigned char *)((char *)&g_sides[0].b05 + s * 0x248);
    if (*p >= 2) {
        FUN_0018f8d0(s, 1);
    }
    if (*p >= 3) {
        FUN_0018f8d0(s, 2);
    }
    FUN_001900c0(s);
}
