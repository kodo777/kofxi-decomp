#include "symbols.h"

extern int FUN_00171ab0(int a);
extern void FUN_0016a220(int a, int b, int c, int d);

/* FUN_0013fa60 0x13FA60, 144 bytes */
void FUN_0013fa60(int n, char *o)
{
    int r;
    if (*(int *)(o + 0x214) != 0) {
        *(short *)(o + 0x20c) = 1;
        *(int *)(o + 0x214) = 0;
        *(int *)(o + 0x238) = 0;
        *(int *)(o + 0x220) = 0;
        *(short *)(o + 0x22a) = *(short *)(o + 0x228);
        *(short *)(o + 0x228) = 0;
    }
    r = FUN_00171ab0(*(int *)(o + 0xdc));
    if (n / 5 != 0) {
        FUN_0016a220(r, 6, 0, 1);
    }
}
